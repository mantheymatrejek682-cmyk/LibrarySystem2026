#include "user.h"

// ==================== User 基类实现 ====================

User::User(const std::string& id, const std::string& name, const std::string& password)
    : id(id), name(name), password(password) {
}

std::string User::getId() const {
    return id;
}

std::string User::getName() const {
    return name;
}

std::string User::getPassword() const {
    return password;
}

void User::setName(const std::string& name) {
    this->name = name;
}

void User::setPassword(const std::string& password) {
    this->password = password;
}

void User::display() const {
    std::cout << "ID: " << id << " | Name: " << name << " | Role: " << getRole();
}

bool User::checkPassword(const std::string& pwd) const {
    return password == pwd;
}

// ==================== Admin 类实现 ====================

Admin::Admin(const std::string& id, const std::string& name,
             const std::string& password, const std::string& department)
    : User(id, name, password), department(department) {
}

void Admin::display() const {
    User::display();
    std::cout << " | Department: " << department << std::endl;
}

std::string Admin::getRole() const {
    return "Admin";
}

int Admin::showMenu() {
    std::cout << "\n";
    std::cout << "+========================================+\n";
    std::cout << "|         ADMIN MANAGEMENT MENU          |\n";
    std::cout << "+========================================+\n";
    std::cout << "|  1. Add a new book                     |\n";
    std::cout << "|  2. Delete a book                      |\n";
    std::cout << "|  3. Search books                       |\n";
    std::cout << "|  4. List all books                     |\n";
    std::cout << "|  5. List all users                     |\n";
    std::cout << "|  6. View all borrow records            |\n";
    std::cout << "|  7. Add a new admin account            |\n";
    std::cout << "|  0. Logout                             |\n";
    std::cout << "+========================================+\n";
    std::cout << "Enter your choice: ";

    int choice;
    std::cin >> choice;
    std::cin.ignore();  // 清除缓冲区中的换行符
    return choice;
}

std::string Admin::getDepartment() const {
    return department;
}

// ==================== Reader 类实现 ====================

Reader::Reader(const std::string& id, const std::string& name,
               const std::string& password)
    : User(id, name, password) {
}

void Reader::display() const {
    User::display();
    std::cout << " | Borrowed: " << borrowedIsbns.size() << "/" << MAX_BORROW << std::endl;
}

std::string Reader::getRole() const {
    return "Reader";
}

int Reader::showMenu() {
    std::cout << "\n";
    std::cout << "+========================================+\n";
    std::cout << "|         READER MAIN MENU               |\n";
    std::cout << "+========================================+\n";
    std::cout << "|  1. Search books                       |\n";
    std::cout << "|  2. List all books                     |\n";
    std::cout << "|  3. Borrow a book                      |\n";
    std::cout << "|  4. Return a book                      |\n";
    std::cout << "|  5. View my borrow records             |\n";
    std::cout << "|  6. View my profile                    |\n";
    std::cout << "|  0. Logout                             |\n";
    std::cout << "+========================================+\n";
    std::cout << "Enter your choice: ";

    int choice;
    std::cin >> choice;
    std::cin.ignore();  // 清除缓冲区中的换行符
    return choice;
}

bool Reader::canBorrow() const {
    return static_cast<int>(borrowedIsbns.size()) < MAX_BORROW;
}

int Reader::getBorrowedCount() const {
    return static_cast<int>(borrowedIsbns.size());
}

const std::vector<std::string>& Reader::getBorrowedIsbns() const {
    return borrowedIsbns;
}

bool Reader::hasBorrowed(const std::string& isbn) const {
    for (const auto& bIsbn : borrowedIsbns) {
        if (bIsbn == isbn) return true;
    }
    return false;
}

void Reader::addBorrowedIsbn(const std::string& isbn) {
    borrowedIsbns.push_back(isbn);
}

void Reader::removeBorrowedIsbn(const std::string& isbn) {
    for (auto it = borrowedIsbns.begin(); it != borrowedIsbns.end(); ++it) {
        if (*it == isbn) {
            borrowedIsbns.erase(it);
            return;
        }
    }
}
