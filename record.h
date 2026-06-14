#ifndef RECORD_H
#define RECORD_H

#include <string>
#include <iostream>

// ============================================================
// BorrowRecord - 借阅记录类
// 记录每次借书操作的完整信息，支持逾期检测
// ============================================================
class BorrowRecord {
private:
    int recordId;        // 记录唯一编号
    std::string userId;  // 借阅者ID
    std::string bookIsbn;// 图书ISBN
    std::string borrowDate; // 借阅日期 (YYYY-MM-DD)
    std::string dueDate;    // 应还日期 (YYYY-MM-DD)
    std::string returnDate; // 实际归还日期，空字符串表示未还
    bool returned;       // 是否已归还

public:
    BorrowRecord(int recordId, const std::string& userId,
                 const std::string& bookIsbn, const std::string& borrowDate,
                 const std::string& dueDate);

    // --- 属性访问器 ---
    int getRecordId() const;
    std::string getUserId() const;
    std::string getBookIsbn() const;
    std::string getBorrowDate() const;
    std::string getDueDate() const;
    std::string getReturnDate() const;
    bool isReturned() const;

    // --- 归还操作 ---
    void markReturned(const std::string& returnDate);

    // --- 逾期检测：比较当前日期与应还日期 ---
    bool isOverdue(const std::string& currentDate) const;

    // --- 显示借阅记录 ---
    void display() const;

    // --- 序列化为文件存储格式 ---
    std::string serialize() const;

    // --- 静态工具函数：日期比较（date1 < date2 返回true） ---
    static bool dateLess(const std::string& d1, const std::string& d2);

    // --- 静态工具函数：计算到期日（借阅日期 + 30天） ---
    static std::string calcDueDate(const std::string& borrowDate);

    // --- 静态工具函数：获取当前日期字符串 ---
    static std::string getCurrentDate();
};

#endif // RECORD_H
