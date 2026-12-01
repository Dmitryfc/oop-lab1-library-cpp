#pragma once
#include "Book.h"

class PrintedBook: public Book {
    int pages = 1;
    bool hardcover = false;
    bool damaged = false;
public:
    PrintedBook(std::string title, std::string author, int pages, bool hardcover);
    PrintedBook(std::string title, std::string author);
    PrintedBook(); 
    PrintedBook(const PrintedBook& other) = default;


    int getPages() const;
    void setPages(int value);

    bool isHardcover() const;
    bool isLong() const; // собств
    bool isDamaged() const;
    void setHardcover(bool value);
    void setDamaged(bool value);
    void damage() override;
    void repair() override;
   
    std::string bindingName() const; // собств

    std::string type() const override; // перекрытые
    std::string description() const override; // перекрытые
    void changeProperty() override;
    std::string feature() const override; // перекрытые
    void actionsMenu() override;

};


