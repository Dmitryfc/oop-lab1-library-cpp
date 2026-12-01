#include "EBook.h"
#include <iostream>
#include <limits>
#include <cmath>
#include <algorithm>
#include <cctype>

EBook::EBook()
    : EBook("Без названия", "Неизвестен", 1.0, "PDF") {
    }
EBook::EBook(std::string title, std::string author)
    : EBook(title, author, 1.0, "PDF") {
    }
EBook::EBook(std::string title, std::string author, double sizeMb, std::string format)
    : Book(title, author) {
    setSizeMb(sizeMb);
    setFormat(format);
}

double EBook::getSizeMb() const {
    return sizeMb;
}

std::string EBook::getFormat() const {
    return format;
}

void EBook::setSizeMb(const double value){
    if (value > 0){
        sizeMb = value;
    }
    else {
        std::cout << "Размер должен быть положительным\n";
    }
}

void EBook::setFormat(const std::string value) {
    if (!value.empty()) {
        format = value;
    } else {
        std::cout << "Формат не должен быть пустым\n";
    }
}

bool EBook::isCompact() const {
    return sizeMb < 10;
}
bool EBook::isPdf() const{
    return format == "PDF";
}

std::string EBook::type() const {
    return "Электронная книга";
}

std::string EBook::description() const {
    return getTitle() + " / " + getAuthor() + ", размер: " + std::to_string(getSizeMb()) + " МБ" + ", формат: " + getFormat();
}

void EBook::changeProperty() {
    if (isPdf()){
        setFormat("EPUB");
    } else {
        setFormat("PDF");
    }
}
std::string EBook::feature() const {
    if (isCompact()) {
        return "Компактная электронная книга";
    }
    return "Большая электронная книга";
}
void EBook::changeFormat() {
    changeProperty();
}
void EBook::compress(double reductionMb){
    if (reductionMb > 0 && reductionMb < getSizeMb()) {
        setSizeMb(getSizeMb() - reductionMb);
    } else {
        std::cout << "Недопустимый размер сжатия\n";
    }
}
void EBook::actionsMenu() {
    int action = -1;

    do {
        std::cout << "\nФункции электронной книги\n";
        std::cout << "1. Изменить формат\n";
        std::cout << "2. Сжать файл\n";
        std::cout << "0. Назад\n";
        std::cout << "Выберите действие: ";

        if (!(std::cin >> action)) {
            if (std::cin.eof()) {
                return;
            }

            std::cout << "Введите число\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );
            action = -1;
            continue;
        }

        if (action == 1) {
            changeProperty();
            std::cout << "Формат изменён\n";
            std::cout << description() << "\n";
        } else if (action == 2) {
            double reductionMb;

            std::cout << "На сколько МБ уменьшить размер: ";

            if (!(std::cin >> reductionMb)) {
                if (std::cin.eof()) {
                    return;
                }

                std::cout << "Введите число\n";
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );
                continue;
            }

            compress(reductionMb);
            std::cout << description() << "\n";
        } else if (action != 0) {
            std::cout << "Неверный пункт меню\n";
        }

    } while (action != 0);
}
