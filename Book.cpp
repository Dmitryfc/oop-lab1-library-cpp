#include "Book.h"
#include <iostream>

Book::Book(std::string title, std::string author){
    setTitle(title);
    setAuthor(author);
}


std::string Book::getTitle() const {
    return title;
}

void Book::setTitle(const std::string& value) {
    if (!value.empty())
    {
        title = value;
    }
    else {
        std::cout << "Название не должно быть пустым\n";
    }
}

std::string Book::getAuthor() const {
    return author;
}

void Book::setAuthor(const std::string& value) {
    if (!value.empty())
    {
        author = value;
    }
    else {
        std::cout << "Автор не должен быть пустым\n";
    }
}

std::string Book::shortInfo() const {
    return getTitle() + " / " + getAuthor();
}

bool Book::isSameAuthor(const Book& other) const {
    return getAuthor() == other.getAuthor();
}
