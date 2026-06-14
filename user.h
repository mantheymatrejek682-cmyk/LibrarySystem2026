#ifndef USER_H
#define USER_H

#include <string>
#include <vector>
#include <iostream>

// ============================================================
// User - 抽象基类，定义所有用户的公共接口
// 包含一个纯虚函数 showMenu()，由派生类实现多态菜单
// ============================================================
class User {
private:
    std::string id;         // 用户唯一标识
    std::string name;       // 用户姓名
    std::string password;   // 登录密码

public:
    User(const std::string& id, const std::string& name, const std::string& password);
    virtual ~User() {}

    // --- 属性访问器 ---
    std::string getId() const;
    std::string getName() const;
    std::string getPassword() const;
    void setName(const std::string& name);
    void setPassword(const std::string& password);

    // --- 虚函数：运行时多态显示用户信息 ---
    virtual void display() const;

    // --- 虚函数：返回用户角色标识字符串 ---
    virtual std::string getRole() const = 0;

    // --- 纯虚函数：显示角色专属菜单，返回用户选择 ---
    virtual int showMenu() = 0;

    // --- 登录验证 ---
    bool checkPassword(const std::string& pwd) const;
};

// ============================================================
// Admin - 管理员类，继承自 User
// 负责图书管理、用户管理等系统级操作
// ============================================================
class Admin : public User {
private:
    std::string department;  // 所属部门

public:
    Admin(const std::string& id, const std::string& name,
          const std::string& password, const std::string& department = "Library");

    // 重写基类虚函数
    void display() const override;
    std::string getRole() const override;
    int showMenu() override;

    std::string getDepartment() const;
};

// ============================================================
// Reader - 读者类，继承自 User
// 负责图书借阅、归还等读者级操作
// ============================================================
class Reader : public User {
public:
    static const int MAX_BORROW = 5;  // 最大借阅数量

private:
    std::vector<std::string> borrowedIsbns;  // 当前借阅的图书ISBN列表

public:
    Reader(const std::string& id, const std::string& name,
           const std::string& password);

    // 重写基类虚函数
    void display() const override;
    std::string getRole() const override;
    int showMenu() override;

    // 读者特有操作
    bool canBorrow() const;                          // 是否还能借书
    int getBorrowedCount() const;                    // 当前借阅数
    const std::vector<std::string>& getBorrowedIsbns() const;
    bool hasBorrowed(const std::string& isbn) const;  // 是否已借某书
    void addBorrowedIsbn(const std::string& isbn);    // 添加借阅记录
    void removeBorrowedIsbn(const std::string& isbn); // 移除借阅记录
};

#endif // USER_H
