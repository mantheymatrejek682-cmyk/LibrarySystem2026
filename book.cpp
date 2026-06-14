#include "book.h"
#include <sstream>
#include <iomanip>

// ==================== Book 基类实现 ====================

Book::Book(const std::string& isbn, const std::string& title,
           const std::string& author, const std::string& publisher,
           int year, bool available)
    : isbn(isbn), title(title), author(author), publisher(publisher),
      year(year), available(available) {
}

std::string Book::getIsbn() const {
    return isbn;
}

std::string Book::getTitle() const {
    return title;
}

std::string Book::getAuthor() const {
    return author;
}

std::string Book::getPublisher() const {
    return publisher;
}

int Book::getYear() const {
    return year;
}

bool Book::isAvailable() const {
    return available;
}

void Book::setAvailable(bool status) {
    available = status;
}

void Book::setPublisher(const std::string& publisher) {
    this->publisher = publisher;
}

void Book::setYear(int year) {
    this->year = year;
}

void Book::display() const {
    std::cout << "[" << getType() << "] "
              << "ISBN: " << isbn
              << " | " << title
              << " | by " << author
              << " | " << publisher << ", " << year
              << " | " << (available ? "AVAILABLE" : "BORROWED")
              << " | " << getExtraInfo();
}

std::string Book::serialize() const {
    std::stringstream ss;
    ss << isbn << "|" << title << "|" << author << "|" << publisher << "|"
       << year << "|" << (available ? "1" : "0");
    return ss.str();
}

// ==================== PaperBook 实现 ====================

PaperBook::PaperBook(const std::string& isbn, const std::string& title,
                     const std::string& author, const std::string& publisher,
                     int year, int pages, const std::string& coverType,
                     bool available)
    : Book(isbn, title, author, publisher, year, available),
      pages(pages), coverType(coverType) {
}

void PaperBook::display() const {
    Book::display();
    std::cout << std::endl;
}

std::string PaperBook::getType() const {
    return "PaperBook";
}

std::string PaperBook::getExtraInfo() const {
    std::stringstream ss;
    ss << pages << " pages, " << coverType;
    return ss.str();
}

std::string PaperBook::serialize() const {
    std::stringstream ss;
    ss << "PAPER|" << Book::serialize() << "|" << pages << "|" << coverType;
    return ss.str();
}

int PaperBook::getPages() const {
    return pages;
}

std::string PaperBook::getCoverType() const {
    return coverType;
}

// ==================== EBook 实现 ====================

EBook::EBook(const std::string& isbn, const std::string& title,
             const std::string& author, const std::string& publisher,
             int year, double fileSizeMB, const std::string& format,
             bool available)
    : Book(isbn, title, author, publisher, year, available),
      fileSizeMB(fileSizeMB), format(format) {
}

void EBook::display() const {
    Book::display();
    std::cout << std::endl;
}

std::string EBook::getType() const {
    return "EBook";
}

std::string EBook::getExtraInfo() const {
    std::stringstream ss;
    ss << std::fixed << std::setprecision(1) << fileSizeMB << "MB, " << format;
    return ss.str();
}

std::string EBook::serialize() const {
    std::stringstream ss;
    ss << "EBOOK|" << Book::serialize() << "|"
       << std::fixed << std::setprecision(1) << fileSizeMB << "|" << format;
    return ss.str();
}

double EBook::getFileSizeMB() const {
    return fileSizeMB;
}

std::string EBook::getFormat() const {
    return format;
}

// ==================== Journal 实现 ====================

Journal::Journal(const std::string& isbn, const std::string& title,
                 const std::string& author, const std::string& publisher,
                 int year, int volume, int issue, const std::string& field,
                 bool available)
    : Book(isbn, title, author, publisher, year, available),
      volume(volume), issue(issue), field(field) {
}

void Journal::display() const {
    Book::display();
    std::cout << std::endl;
}

std::string Journal::getType() const {
    return "Journal";
}

std::string Journal::getExtraInfo() const {
    std::stringstream ss;
    ss << "Vol." << volume << " No." << issue << ", " << field;
    return ss.str();
}

std::string Journal::serialize() const {
    std::stringstream ss;
    ss << "JOURNAL|" << Book::serialize() << "|"
       << volume << "|" << issue << "|" << field;
    return ss.str();
}

int Journal::getVolume() const {
    return volume;
}

int Journal::getIssue() const {
    return issue;
}

std::string Journal::getField() const {
    return field;
}
