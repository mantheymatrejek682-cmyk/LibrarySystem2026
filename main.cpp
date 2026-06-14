// ============================================================
// 图书借阅管理系统 (Library Management System)
// 版本: 2.0
// 编译: g++ -std=c++11 -o LibrarySystem.exe main.cpp user.cpp book.cpp record.cpp library.cpp
//
// 系统概述:
//   本系统模拟图书馆的图书管理和借阅业务流程。
//   采用双重继承树设计:
//     - User 继承树: User(抽象基类) → Admin / Reader
//     - Book 继承树:  Book(抽象基类) → PaperBook / EBook / Journal
//   通过基类指针容器实现多态统一管理。
// ============================================================

#include "library.h"

int main() {
    LibrarySystem system;
    system.run();
    return 0;
}
