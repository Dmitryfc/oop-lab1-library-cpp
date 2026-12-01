#pragma once

#include <string>

class Book {
    std::string title;
    std::string author;

public:
    virtual std::string type() const = 0;
    virtual std::string description() const = 0;
    virtual ~Book() = default;
    virtual void changeProperty() = 0;
    virtual std::string feature() const = 0;
    virtual void actionsMenu() = 0;


    virtual void damage() {}
    virtual void repair() {}
    virtual void compress(double) {}
    virtual void changeFormat() {}
   
    Book(std::string title, std::string author);


    std::string getTitle() const;
    void setTitle(const std::string& value);

    std::string getAuthor() const;
    void setAuthor(const std::string& value);

    std::string shortInfo() const;
    bool isSameAuthor(const Book& other) const;
};

 

