#ifndef LIBRARY_H
#define LIBRARY_H

#include "user.h"
#include "book.h"
#include "record.h"
#include <vector>
#include <string>

// ============================================================
// LibrarySystem - 图书馆核心控制器
// 使用组合模式管理所有用户、图书和借阅记录
// 通过基类指针实现多态统一管理
// ============================================================
class LibrarySystem {
private:
    std::vector<User*> users;            // 用户容器（基类指针，多态管理）
    std::vector<Book*> books;            // 图书容器（基类指针，多态管理）
    std::vector<BorrowRecord*> records;  // 借阅记录容器
    User* currentUser;                   // 当前登录用户
    int nextRecordId;                    // 下一个借阅记录编号
    bool running;                        // 系统运行标志

    // --- 数据持久化 ---
    void loadData();    // 从文件加载数据
    void saveData();    // 保存数据到文件
    void ensureDataDir();

    // --- 管理员功能 ---
    void adminLoop();
    void adminAddBook();
    void adminDeleteBook();
    void adminSearchBooks();
    void adminListAllBooks();
    void adminListAllUsers();
    void adminViewAllRecords();
    void adminAddNewAdmin();

    // --- 读者功能 ---
    void readerLoop();
    void readerSearchBooks();
    void readerListAllBooks();
    void readerBorrowBook();
    void readerReturnBook();
    void readerViewMyRecords();
    void readerViewProfile();

    // --- 通用功能 ---
    void loginScreen();
    void registerScreen();
    void displayBooks(const std::vector<Book*>& bookList);
    void checkOverdueBooks(Reader* reader);

    // --- 查询辅助 ---
    User* findUserById(const std::string& id);
    Book* findBookByIsbn(const std::string& isbn);
    std::vector<Book*> searchBooks(const std::string& keyword);
    std::vector<BorrowRecord*> getRecordsByUser(const std::string& userId);
    std::vector<BorrowRecord*> getActiveRecordsByUser(const std::string& userId);

    // --- 清理资源 ---
    void cleanup();

public:
    LibrarySystem();
    ~LibrarySystem();

    // 启动系统主循环
    void run();
};

#endif // LIBRARY_H
