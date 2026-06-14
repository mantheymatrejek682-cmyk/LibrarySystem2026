#include "library.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstdlib>
#include <sys/stat.h>

#ifdef _WIN32
    #include <direct.h>
    #define MKDIR(path) _mkdir(path)
#else
    #include <sys/stat.h>
    #define MKDIR(path) mkdir(path, 0755)
#endif

// ==================== 构造与析构 ====================

LibrarySystem::LibrarySystem()
    : currentUser(nullptr), nextRecordId(1), running(true) {
}

LibrarySystem::~LibrarySystem() {
    cleanup();
}

void LibrarySystem::cleanup() {
    for (auto u : users) delete u;
    for (auto b : books) delete b;
    for (auto r : records) delete r;
    users.clear();
    books.clear();
    records.clear();
}

// ==================== 数据持久化 ====================

void LibrarySystem::ensureDataDir() {
    MKDIR("data");
}

void LibrarySystem::loadData() {
    ensureDataDir();
    std::string line;

    // --- 加载用户数据 ---
    // 格式: id|name|password|role|extra
    std::ifstream userFile("data/users.txt");
    if (userFile.is_open()) {
        while (std::getline(userFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string id, name, pwd, role, extra;
            std::getline(ss, id, '|');
            std::getline(ss, name, '|');
            std::getline(ss, pwd, '|');
            std::getline(ss, role, '|');
            std::getline(ss, extra, '|');  // 借阅ISBN列表或部门

            if (role == "Admin") {
                users.push_back(new Admin(id, name, pwd, extra));
            } else if (role == "Reader") {
                Reader* r = new Reader(id, name, pwd);
                // 恢复已借阅的ISBN列表（逗号分隔）
                if (!extra.empty()) {
                    std::stringstream issns(extra);
                    std::string isbn;
                    while (std::getline(issns, isbn, ',')) {
                        if (!isbn.empty()) r->addBorrowedIsbn(isbn);
                    }
                }
                users.push_back(r);
            }
        }
        userFile.close();
    } else {
        // 首次运行：创建默认管理员账户
        users.push_back(new Admin("admin", "System Admin", "admin", "Library"));
    }

    // --- 加载图书数据 ---
    // 格式: type|isbn|title|author|publisher|year|available|extra...
    std::ifstream bookFile("data/books.txt");
    if (bookFile.is_open()) {
        while (std::getline(bookFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string type;
            std::getline(ss, type, '|');

            if (type == "PAPER") {
                std::string isbn, title, author, publisher, yearStr, pagesStr, coverType, availStr;
                std::getline(ss, isbn, '|');
                std::getline(ss, title, '|');
                std::getline(ss, author, '|');
                std::getline(ss, publisher, '|');
                std::getline(ss, yearStr, '|');
                std::getline(ss, availStr, '|');
                std::getline(ss, pagesStr, '|');
                std::getline(ss, coverType, '|');
                books.push_back(new PaperBook(isbn, title, author, publisher,
                    std::stoi(yearStr), std::stoi(pagesStr), coverType,
                    availStr == "1"));
            } else if (type == "EBOOK") {
                std::string isbn, title, author, publisher, yearStr, availStr, sizeStr, format;
                std::getline(ss, isbn, '|');
                std::getline(ss, title, '|');
                std::getline(ss, author, '|');
                std::getline(ss, publisher, '|');
                std::getline(ss, yearStr, '|');
                std::getline(ss, availStr, '|');
                std::getline(ss, sizeStr, '|');
                std::getline(ss, format, '|');
                books.push_back(new EBook(isbn, title, author, publisher,
                    std::stoi(yearStr), std::stod(sizeStr), format,
                    availStr == "1"));
            } else if (type == "JOURNAL") {
                std::string isbn, title, author, publisher, yearStr, availStr,
                           volStr, issueStr, field;
                std::getline(ss, isbn, '|');
                std::getline(ss, title, '|');
                std::getline(ss, author, '|');
                std::getline(ss, publisher, '|');
                std::getline(ss, yearStr, '|');
                std::getline(ss, availStr, '|');
                std::getline(ss, volStr, '|');
                std::getline(ss, issueStr, '|');
                std::getline(ss, field, '|');
                books.push_back(new Journal(isbn, title, author, publisher,
                    std::stoi(yearStr), std::stoi(volStr), std::stoi(issueStr),
                    field, availStr == "1"));
            }
        }
        bookFile.close();
    }

    // --- 加载借阅记录 ---
    // 格式: id|userId|bookIsbn|borrowDate|dueDate|returnDate|returned
    std::ifstream recordFile("data/records.txt");
    if (recordFile.is_open()) {
        while (std::getline(recordFile, line)) {
            if (line.empty()) continue;
            std::stringstream ss(line);
            std::string idStr, userId, bookIsbn, borrowDate, dueDate, returnDate, returnedStr;
            std::getline(ss, idStr, '|');
            std::getline(ss, userId, '|');
            std::getline(ss, bookIsbn, '|');
            std::getline(ss, borrowDate, '|');
            std::getline(ss, dueDate, '|');
            std::getline(ss, returnDate, '|');
            std::getline(ss, returnedStr, '|');

            int rid = std::stoi(idStr);
            BorrowRecord* rec = new BorrowRecord(rid, userId, bookIsbn, borrowDate, dueDate);
            if (returnedStr == "1") {
                rec->markReturned(returnDate);
            }
            records.push_back(rec);
            if (rid >= nextRecordId) nextRecordId = rid + 1;
        }
        recordFile.close();
    }
}

void LibrarySystem::saveData() {
    ensureDataDir();

    // --- 保存用户 ---
    std::ofstream userFile("data/users.txt");
    for (const auto u : users) {
        userFile << u->getId() << "|" << u->getName() << "|"
                 << u->getPassword() << "|" << u->getRole() << "|";
        if (u->getRole() == "Reader") {
            Reader* r = dynamic_cast<Reader*>(u);
            const auto& isbns = r->getBorrowedIsbns();
            for (size_t i = 0; i < isbns.size(); i++) {
                if (i > 0) userFile << ",";
                userFile << isbns[i];
            }
        } else if (u->getRole() == "Admin") {
            Admin* a = dynamic_cast<Admin*>(u);
            userFile << a->getDepartment();
        }
        userFile << "\n";
    }
    userFile.close();

    // --- 保存图书（多态序列化） ---
    std::ofstream bookFile("data/books.txt");
    for (const auto b : books) {
        bookFile << b->serialize() << "\n";
    }
    bookFile.close();

    // --- 保存借阅记录 ---
    std::ofstream recordFile("data/records.txt");
    for (const auto r : records) {
        recordFile << r->serialize() << "\n";
    }
    recordFile.close();
}

// ==================== 查询辅助 ====================

User* LibrarySystem::findUserById(const std::string& id) {
    for (auto u : users) {
        if (u->getId() == id) return u;
    }
    return nullptr;
}

Book* LibrarySystem::findBookByIsbn(const std::string& isbn) {
    for (auto b : books) {
        if (b->getIsbn() == isbn) return b;
    }
    return nullptr;
}

std::vector<Book*> LibrarySystem::searchBooks(const std::string& keyword) {
    std::vector<Book*> results;
    std::string kwLower = keyword;
    std::transform(kwLower.begin(), kwLower.end(), kwLower.begin(), ::tolower);

    for (auto b : books) {
        std::string title = b->getTitle();
        std::string author = b->getAuthor();
        std::string isbn = b->getIsbn();
        std::transform(title.begin(), title.end(), title.begin(), ::tolower);
        std::transform(author.begin(), author.end(), author.begin(), ::tolower);

        if (title.find(kwLower) != std::string::npos ||
            author.find(kwLower) != std::string::npos ||
            isbn.find(kwLower) != std::string::npos) {
            results.push_back(b);
        }
    }
    return results;
}

std::vector<BorrowRecord*> LibrarySystem::getRecordsByUser(const std::string& userId) {
    std::vector<BorrowRecord*> result;
    for (auto r : records) {
        if (r->getUserId() == userId) result.push_back(r);
    }
    return result;
}

std::vector<BorrowRecord*> LibrarySystem::getActiveRecordsByUser(const std::string& userId) {
    std::vector<BorrowRecord*> result;
    for (auto r : records) {
        if (r->getUserId() == userId && !r->isReturned()) result.push_back(r);
    }
    return result;
}

void LibrarySystem::displayBooks(const std::vector<Book*>& bookList) {
    if (bookList.empty()) {
        std::cout << "  (No books found)\n";
        return;
    }
    for (size_t i = 0; i < bookList.size(); i++) {
        std::cout << "  " << (i + 1) << ". ";
        bookList[i]->display();  // ★ 多态调用：根据实际类型分发到对应 display()
    }
}

void LibrarySystem::checkOverdueBooks(Reader* reader) {
    std::string today = BorrowRecord::getCurrentDate();
    int overdueCount = 0;
    for (auto r : records) {
        if (r->getUserId() == reader->getId() && !r->isReturned() && r->isOverdue(today)) {
            if (overdueCount == 0) {
                std::cout << "\n  ⚠ WARNING: You have overdue book(s):\n";
            }
            Book* b = findBookByIsbn(r->getBookIsbn());
            std::cout << "    - \"" << (b ? b->getTitle() : r->getBookIsbn())
                      << "\" was due on " << r->getDueDate() << "\n";
            overdueCount++;
        }
    }
    if (overdueCount > 0) {
        std::cout << "  Please return them as soon as possible!\n";
    }
}

// ==================== 登录与注册 ====================

void LibrarySystem::loginScreen() {
    std::string id, password;
    std::cout << "\n";
    std::cout << "+========================================+\n";
    std::cout << "|       LIBRARY MANAGEMENT SYSTEM        |\n";
    std::cout << "+========================================+\n";
    std::cout << "|            USER LOGIN                  |\n";
    std::cout << "+========================================+\n";
    std::cout << "User ID: ";
    std::getline(std::cin, id);
    std::cout << "Password: ";
    std::getline(std::cin, password);

    User* user = findUserById(id);
    if (user && user->checkPassword(password)) {
        currentUser = user;
        std::cout << "\n✅ Login successful! Welcome, "
                  << user->getName() << " (" << user->getRole() << ")\n";

        // 如果是读者，检查逾期
        if (user->getRole() == "Reader") {
            checkOverdueBooks(dynamic_cast<Reader*>(user));
        }
    } else {
        std::cout << "\n❌ Invalid credentials. Please try again.\n";
        currentUser = nullptr;
    }
}

void LibrarySystem::registerScreen() {
    std::string id, name, password;
    std::cout << "\n";
    std::cout << "+========================================+\n";
    std::cout << "|          READER REGISTRATION           |\n";
    std::cout << "+========================================+\n";

    std::cout << "Enter new User ID: ";
    std::getline(std::cin, id);

    if (findUserById(id)) {
        std::cout << "❌ User ID already exists. Please choose another.\n";
        return;
    }

    std::cout << "Enter your name: ";
    std::getline(std::cin, name);
    std::cout << "Enter password: ";
    std::getline(std::cin, password);

    users.push_back(new Reader(id, name, password));
    std::cout << "✅ Registration successful! You can now log in.\n";
}

// ==================== 管理员功能 ====================

void LibrarySystem::adminAddBook() {
    std::cout << "\n--- Add New Book ---\n";
    std::cout << "Book type (1=PaperBook, 2=EBook, 3=Journal): ";

    int typeChoice;
    std::cin >> typeChoice;
    std::cin.ignore();

    std::string isbn, title, author, publisher;
    int year;

    std::cout << "ISBN: "; std::getline(std::cin, isbn);

    if (findBookByIsbn(isbn)) {
        std::cout << "❌ A book with this ISBN already exists.\n";
        return;
    }

    std::cout << "Title: "; std::getline(std::cin, title);
    std::cout << "Author: "; std::getline(std::cin, author);
    std::cout << "Publisher: "; std::getline(std::cin, publisher);
    std::cout << "Year: "; std::cin >> year;
    std::cin.ignore();

    switch (typeChoice) {
        case 1: {
            int pages;
            std::string coverType;
            std::cout << "Pages: "; std::cin >> pages;
            std::cin.ignore();
            std::cout << "Cover type (Hardcover/Paperback): ";
            std::getline(std::cin, coverType);
            books.push_back(new PaperBook(isbn, title, author, publisher,
                                          year, pages, coverType));
            break;
        }
        case 2: {
            double fileSize;
            std::string format;
            std::cout << "File size (MB): "; std::cin >> fileSize;
            std::cin.ignore();
            std::cout << "Format (PDF/EPUB/MOBI): ";
            std::getline(std::cin, format);
            books.push_back(new EBook(isbn, title, author, publisher,
                                      year, fileSize, format));
            break;
        }
        case 3: {
            int volume, issue;
            std::string field;
            std::cout << "Volume: "; std::cin >> volume;
            std::cout << "Issue: "; std::cin >> issue;
            std::cin.ignore();
            std::cout << "Field: "; std::getline(std::cin, field);
            books.push_back(new Journal(isbn, title, author, publisher,
                                        year, volume, issue, field));
            break;
        }
        default:
            std::cout << "❌ Invalid book type.\n";
            return;
    }

    std::cout << "✅ Book added successfully.\n";
}

void LibrarySystem::adminDeleteBook() {
    std::cout << "\n--- Delete Book ---\n";
    std::cout << "Enter ISBN of book to delete: ";
    std::string isbn;
    std::getline(std::cin, isbn);

    // 检查是否有人正在借阅
    for (auto r : records) {
        if (r->getBookIsbn() == isbn && !r->isReturned()) {
            std::cout << "❌ Cannot delete: book is currently borrowed.\n";
            return;
        }
    }

    for (auto it = books.begin(); it != books.end(); ++it) {
        if ((*it)->getIsbn() == isbn) {
            std::cout << "Deleting: ";
            (*it)->display();
            delete *it;
            books.erase(it);
            std::cout << "✅ Book deleted successfully.\n";
            return;
        }
    }
    std::cout << "❌ Book not found.\n";
}

void LibrarySystem::adminSearchBooks() {
    std::cout << "\n--- Search Books ---\n";
    std::cout << "Enter keyword (title/author/ISBN): ";
    std::string keyword;
    std::getline(std::cin, keyword);

    auto results = searchBooks(keyword);
    std::cout << "\nFound " << results.size() << " result(s):\n";
    displayBooks(results);  // ★ 多态显示
}

void LibrarySystem::adminListAllBooks() {
    std::cout << "\n--- All Books (" << books.size() << " total) ---\n";
    displayBooks(books);  // ★ 多态显示：PaperBook/EBook/Journal 各显其形
}

void LibrarySystem::adminListAllUsers() {
    std::cout << "\n--- All Users (" << users.size() << " total) ---\n";
    for (size_t i = 0; i < users.size(); i++) {
        std::cout << "  " << (i + 1) << ". ";
        users[i]->display();  // ★ 多态调用
    }
}

void LibrarySystem::adminViewAllRecords() {
    std::cout << "\n--- All Borrow Records (" << records.size() << " total) ---\n";
    if (records.empty()) {
        std::cout << "  (No records)\n";
        return;
    }
    for (const auto r : records) {
        std::cout << "  ";
        r->display();
    }
}

void LibrarySystem::adminAddNewAdmin() {
    std::string id, name, password, dept;
    std::cout << "\n--- Add New Admin ---\n";
    std::cout << "New Admin ID: "; std::getline(std::cin, id);
    if (findUserById(id)) {
        std::cout << "❌ User ID already exists.\n";
        return;
    }
    std::cout << "Name: "; std::getline(std::cin, name);
    std::cout << "Password: "; std::getline(std::cin, password);
    std::cout << "Department: "; std::getline(std::cin, dept);
    users.push_back(new Admin(id, name, password, dept));
    std::cout << "✅ Admin account created.\n";
}

void LibrarySystem::adminLoop() {
    while (running && currentUser) {
        int choice = currentUser->showMenu();  // ★ 多态菜单
        switch (choice) {
            case 1: adminAddBook(); break;
            case 2: adminDeleteBook(); break;
            case 3: adminSearchBooks(); break;
            case 4: adminListAllBooks(); break;
            case 5: adminListAllUsers(); break;
            case 6: adminViewAllRecords(); break;
            case 7: adminAddNewAdmin(); break;
            case 0:
                std::cout << "Goodbye, " << currentUser->getName() << "!\n";
                currentUser = nullptr;
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    }
}

// ==================== 读者功能 ====================

void LibrarySystem::readerSearchBooks() {
    std::cout << "\n--- Search Books ---\n";
    std::cout << "Enter keyword (title/author/ISBN): ";
    std::string keyword;
    std::getline(std::cin, keyword);

    auto results = searchBooks(keyword);
    std::cout << "\nFound " << results.size() << " result(s):\n";
    displayBooks(results);  // ★ 多态显示
}

void LibrarySystem::readerListAllBooks() {
    std::cout << "\n--- All Books (" << books.size() << " total) ---\n";
    displayBooks(books);  // ★ 多态显示
}

void LibrarySystem::readerBorrowBook() {
    Reader* reader = dynamic_cast<Reader*>(currentUser);
    if (!reader) return;

    if (!reader->canBorrow()) {
        std::cout << "\n❌ You have reached the maximum borrow limit ("
                  << Reader::MAX_BORROW << " books).\n";
        std::cout << "   Please return some books before borrowing more.\n";
        return;
    }

    std::cout << "\n--- Borrow a Book ---\n";
    std::cout << "Enter ISBN of the book: ";
    std::string isbn;
    std::getline(std::cin, isbn);

    Book* book = findBookByIsbn(isbn);
    if (!book) {
        std::cout << "❌ Book not found.\n";
        return;
    }

    if (!book->isAvailable()) {
        std::cout << "❌ This book is currently borrowed by someone else.\n";
        return;
    }

    if (reader->hasBorrowed(isbn)) {
        std::cout << "❌ You have already borrowed this book.\n";
        return;
    }

    // 执行借阅
    std::string today = BorrowRecord::getCurrentDate();
    std::string dueDate = BorrowRecord::calcDueDate(today);

    book->setAvailable(false);
    reader->addBorrowedIsbn(isbn);
    records.push_back(new BorrowRecord(nextRecordId++, reader->getId(),
                                       isbn, today, dueDate));

    std::cout << "✅ Book borrowed successfully!\n";
    std::cout << "   Book: \"" << book->getTitle() << "\"\n";
    std::cout << "   Borrow date: " << today << "\n";
    std::cout << "   Due date: " << dueDate << "\n";
    std::cout << "   Remaining quota: "
              << (Reader::MAX_BORROW - reader->getBorrowedCount()) << "/"
              << Reader::MAX_BORROW << "\n";
}

void LibrarySystem::readerReturnBook() {
    Reader* reader = dynamic_cast<Reader*>(currentUser);
    if (!reader) return;

    auto active = getActiveRecordsByUser(reader->getId());
    if (active.empty()) {
        std::cout << "\n📚 You have no books to return.\n";
        return;
    }

    std::cout << "\n--- Return a Book ---\n";
    std::cout << "Your currently borrowed books:\n";
    for (size_t i = 0; i < active.size(); i++) {
        Book* b = findBookByIsbn(active[i]->getBookIsbn());
        std::cout << "  " << (i + 1) << ". ";
        if (b) {
            std::cout << "\"" << b->getTitle() << "\" (ISBN: " << b->getIsbn()
                      << ") Due: " << active[i]->getDueDate();
        } else {
            std::cout << "ISBN: " << active[i]->getBookIsbn()
                      << " Due: " << active[i]->getDueDate();
        }
        if (active[i]->isOverdue(BorrowRecord::getCurrentDate())) {
            std::cout << " ⚠ OVERDUE";
        }
        std::cout << "\n";
    }

    std::cout << "\nEnter ISBN of the book to return (or 0 to cancel): ";
    std::string isbn;
    std::getline(std::cin, isbn);
    if (isbn == "0") return;

    Book* book = findBookByIsbn(isbn);
    if (!book) {
        std::cout << "❌ Book not found.\n";
        return;
    }

    if (!reader->hasBorrowed(isbn)) {
        std::cout << "❌ You haven't borrowed this book.\n";
        return;
    }

    // 执行归还
    std::string today = BorrowRecord::getCurrentDate();
    book->setAvailable(true);
    reader->removeBorrowedIsbn(isbn);

    // 更新借阅记录
    for (auto r : records) {
        if (r->getBookIsbn() == isbn && r->getUserId() == reader->getId()
            && !r->isReturned()) {
            r->markReturned(today);
            if (r->isOverdue(today)) {
                std::cout << "\n⚠ This book was overdue (Due: " << r->getDueDate()
                          << "). Please be more careful next time!\n";
            }
            break;
        }
    }

    std::cout << "✅ Book \"" << book->getTitle() << "\" returned successfully.\n";
}

void LibrarySystem::readerViewMyRecords() {
    Reader* reader = dynamic_cast<Reader*>(currentUser);
    if (!reader) return;

    auto myRecords = getRecordsByUser(reader->getId());
    std::cout << "\n--- My Borrow Records (" << myRecords.size() << " total) ---\n";
    if (myRecords.empty()) {
        std::cout << "  (No records)\n";
        return;
    }
    for (const auto r : myRecords) {
        std::cout << "  ";
        r->display();
    }
}

void LibrarySystem::readerViewProfile() {
    std::cout << "\n--- My Profile ---\n";
    std::cout << "  ";
    currentUser->display();  // ★ 多态调用
    Reader* reader = dynamic_cast<Reader*>(currentUser);
    if (reader) {
        std::cout << "  Currently borrowed: " << reader->getBorrowedCount()
                  << "/" << Reader::MAX_BORROW << "\n";
        const auto& isbns = reader->getBorrowedIsbns();
        if (!isbns.empty()) {
            std::cout << "  Borrowed ISBNs:\n";
            for (const auto& isbn : isbns) {
                Book* b = findBookByIsbn(isbn);
                std::cout << "    - " << (b ? b->getTitle() : "Unknown")
                          << " (" << isbn << ")\n";
            }
        }
    }
}

void LibrarySystem::readerLoop() {
    Reader* reader = dynamic_cast<Reader*>(currentUser);
    if (!reader) return;

    while (running && currentUser) {
        int choice = currentUser->showMenu();  // ★ 多态菜单分发
        switch (choice) {
            case 1: readerSearchBooks(); break;
            case 2: readerListAllBooks(); break;
            case 3: readerBorrowBook(); break;
            case 4: readerReturnBook(); break;
            case 5: readerViewMyRecords(); break;
            case 6: readerViewProfile(); break;
            case 0:
                std::cout << "Goodbye, " << currentUser->getName() << "!\n";
                currentUser = nullptr;
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    }
}

// ==================== 主循环 ====================

void LibrarySystem::run() {
    loadData();

    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════╗\n";
    std::cout << "║   WELCOME TO LIBRARY MANAGEMENT SYSTEM ║\n";
    std::cout << "║         图书借阅管理系统 v2.0          ║\n";
    std::cout << "╚════════════════════════════════════════╝\n";

    while (running) {
        std::cout << "\n";
        std::cout << "+========================================+\n";
        std::cout << "|              MAIN MENU                 |\n";
        std::cout << "+========================================+\n";
        std::cout << "|  1. Login (Admin / Reader)             |\n";
        std::cout << "|  2. Register (New Reader)              |\n";
        std::cout << "|  0. Save & Exit                        |\n";
        std::cout << "+========================================+\n";
        std::cout << "Enter your choice: ";

        int choice;
        std::cin >> choice;
        std::cin.ignore();

        switch (choice) {
            case 1:
                loginScreen();
                if (currentUser) {
                    if (currentUser->getRole() == "Admin") {
                        adminLoop();
                    } else if (currentUser->getRole() == "Reader") {
                        readerLoop();
                    }
                }
                break;
            case 2:
                registerScreen();
                break;
            case 0:
                std::cout << "\nSaving data...\n";
                saveData();
                std::cout << "✅ Data saved. Goodbye!\n";
                running = false;
                break;
            default:
                std::cout << "Invalid choice. Please try again.\n";
                break;
        }
    }
}
