#pragma once
#include "Book.h"

class EBook: public Book {
    double sizeMb = 0;
    std::string format;
public:
    EBook(std::string title, std::string author, double sizeMb, std::string format);
    EBook(std::string title, std::string author);
    EBook();
    EBook(const EBook& other) = default;
    
    double getSizeMb() const;
    void setSizeMb(const double value);
    void compress(double reductionMb) override;
    void changeFormat() override;

    std::string getFormat() const;
    void setFormat(const std::string value);

    bool isCompact() const; // собств
    bool isPdf() const; // собств
    

    std::string type() const override; // перекрытые
    std::string description() const override; // перекрытые
    void changeProperty() override;
    std::string feature() const override; // перекрытые
    void actionsMenu() override;
    
};
