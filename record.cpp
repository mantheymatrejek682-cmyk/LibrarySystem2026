#include "record.h"
#include <sstream>
#include <ctime>
#include <iomanip>

// ==================== BorrowRecord 实现 ====================

BorrowRecord::BorrowRecord(int recordId, const std::string& userId,
                           const std::string& bookIsbn,
                           const std::string& borrowDate,
                           const std::string& dueDate)
    : recordId(recordId), userId(userId), bookIsbn(bookIsbn),
      borrowDate(borrowDate), dueDate(dueDate), returned(false) {
}

int BorrowRecord::getRecordId() const {
    return recordId;
}

std::string BorrowRecord::getUserId() const {
    return userId;
}

std::string BorrowRecord::getBookIsbn() const {
    return bookIsbn;
}

std::string BorrowRecord::getBorrowDate() const {
    return borrowDate;
}

std::string BorrowRecord::getDueDate() const {
    return dueDate;
}

std::string BorrowRecord::getReturnDate() const {
    return returnDate;
}

bool BorrowRecord::isReturned() const {
    return returned;
}

void BorrowRecord::markReturned(const std::string& returnDate) {
    this->returnDate = returnDate;
    this->returned = true;
}

bool BorrowRecord::isOverdue(const std::string& currentDate) const {
    if (returned) return false;  // 已还的不算逾期
    return dateLess(dueDate, currentDate);
}

void BorrowRecord::display() const {
    std::cout << "Record #" << recordId
              << " | User: " << userId
              << " | ISBN: " << bookIsbn
              << " | Borrowed: " << borrowDate
              << " | Due: " << dueDate;
    if (returned) {
        std::cout << " | Returned: " << returnDate;
    } else {
        std::cout << " | Status: " << (isOverdue(getCurrentDate()) ? "OVERDUE!" : "Active");
    }
    std::cout << std::endl;
}

std::string BorrowRecord::serialize() const {
    std::stringstream ss;
    ss << recordId << "|" << userId << "|" << bookIsbn << "|"
       << borrowDate << "|" << dueDate << "|"
       << (returned ? returnDate : "NULL") << "|"
       << (returned ? "1" : "0");
    return ss.str();
}

// 日期比较：解析 "YYYY-MM-DD" 字符串进行数值比较
bool BorrowRecord::dateLess(const std::string& d1, const std::string& d2) {
    int y1, m1, day1, y2, m2, day2;
    char dash;
    std::stringstream ss1(d1), ss2(d2);
    ss1 >> y1 >> dash >> m1 >> dash >> day1;
    ss2 >> y2 >> dash >> m2 >> dash >> day2;

    if (y1 != y2) return y1 < y2;
    if (m1 != m2) return m1 < m2;
    return day1 < day2;
}

// 计算到期日：借阅日期 + 30天
std::string BorrowRecord::calcDueDate(const std::string& borrowDate) {
    int y, m, d;
    char dash;
    std::stringstream ss(borrowDate);
    ss >> y >> dash >> m >> dash >> d;

    // 每月天数表（平年）
    int daysInMonth[] = {0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    // 闰年二月调整
    if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) {
        daysInMonth[2] = 29;
    }

    d += 30;  // 借阅期限30天
    while (d > daysInMonth[m]) {
        d -= daysInMonth[m];
        m++;
        if (m > 12) {
            m = 1;
            y++;

            // 重新检查闰年
            if ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0) {
                daysInMonth[2] = 29;
            } else {
                daysInMonth[2] = 28;
            }
        }
    }

    std::stringstream result;
    result << y << "-"
           << std::setw(2) << std::setfill('0') << m << "-"
           << std::setw(2) << std::setfill('0') << d;
    return result.str();
}

std::string BorrowRecord::getCurrentDate() {
    time_t now = time(nullptr);
    struct tm* t = localtime(&now);

    std::stringstream ss;
    ss << (t->tm_year + 1900) << "-"
       << std::setw(2) << std::setfill('0') << (t->tm_mon + 1) << "-"
       << std::setw(2) << std::setfill('0') << t->tm_mday;
    return ss.str();
}
