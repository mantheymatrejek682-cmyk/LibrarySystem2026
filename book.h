#ifndef BOOK_H
#define BOOK_H

#include <string>
#include <iostream>

// ============================================================
// Book - 抽象基类，定义所有图书的公共接口
// 派生类有 PaperBook（纸质书）、EBook（电子书）、Journal（期刊）
// 核心多态：通过 getType() 和 getExtraInfo() 实现多类型统一管理
// ============================================================
class Book {
protected:
    std::string isbn;       // ISBN编号（唯一标识）
    std::string title;      // 书名
    std::string author;     // 作者
    std::string publisher;  // 出版社
    int year;               // 出版年份
    bool available;         // 是否可借（true=在馆，false=已借出）

public:
    Book(const std::string& isbn, const std::string& title,
         const std::string& author, const std::string& publisher,
         int year, bool available = true);
    virtual ~Book() {}

    // --- 属性访问器 ---
    std::string getIsbn() const;
    std::string getTitle() const;
    std::string getAuthor() const;
    std::string getPublisher() const;
    int getYear() const;
    bool isAvailable() const;

    void setAvailable(bool status);
    void setPublisher(const std::string& publisher);
    void setYear(int year);

    // --- 虚函数：多态显示图书信息 ---
    virtual void display() const;

    // --- 虚函数：返回图书类型字符串（核心多态接口） ---
    virtual std::string getType() const = 0;

    // --- 纯虚函数：返回图书额外属性描述 ---
    virtual std::string getExtraInfo() const = 0;

    // --- 虚函数：序列化为文件存储格式 ---
    virtual std::string serialize() const;
};

// ============================================================
// PaperBook - 纸质书类，继承自 Book
// 额外属性：页数、装帧类型
// ============================================================
class PaperBook : public Book {
private:
    int pages;              // 页数
    std::string coverType;  // 装帧类型（Hardcover / Paperback）

public:
    PaperBook(const std::string& isbn, const std::string& title,
              const std::string& author, const std::string& publisher,
              int year, int pages, const std::string& coverType = "Paperback",
              bool available = true);

    void display() const override;
    std::string getType() const override;
    std::string getExtraInfo() const override;
    std::string serialize() const override;

    int getPages() const;
    std::string getCoverType() const;
};

// ============================================================
// EBook - 电子书类，继承自 Book
// 额外属性：文件大小、文件格式
// ============================================================
class EBook : public Book {
private:
    double fileSizeMB;  // 文件大小（MB）
    std::string format; // 文件格式（PDF / EPUB / MOBI）

public:
    EBook(const std::string& isbn, const std::string& title,
          const std::string& author, const std::string& publisher,
          int year, double fileSizeMB, const std::string& format = "PDF",
          bool available = true);

    void display() const override;
    std::string getType() const override;
    std::string getExtraInfo() const override;
    std::string serialize() const override;

    double getFileSizeMB() const;
    std::string getFormat() const;
};

// ============================================================
// Journal - 期刊类，继承自 Book
// 额外属性：卷号、期号、学科领域
// ============================================================
class Journal : public Book {
private:
    int volume;          // 卷号
    int issue;           // 期号
    std::string field;   // 学科领域

public:
    Journal(const std::string& isbn, const std::string& title,
            const std::string& author, const std::string& publisher,
            int year, int volume, int issue, const std::string& field = "General",
            bool available = true);

    void display() const override;
    std::string getType() const override;
    std::string getExtraInfo() const override;
    std::string serialize() const override;

    int getVolume() const;
    int getIssue() const;
    std::string getField() const;
};

#endif // BOOK_H
