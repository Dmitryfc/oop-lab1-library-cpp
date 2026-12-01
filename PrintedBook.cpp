#include "PrintedBook.h"
#include <iostream>
#include <limits>





PrintedBook::PrintedBook()
    :  PrintedBook("Без названия", "Неизвестен", 100, false){

    }

PrintedBook::PrintedBook(std::string title, std::string author)
    : PrintedBook(title, author, 100, false) {
        
    }

PrintedBook::PrintedBook(std::string title, std::string author, int pages, bool hardcover)
    : Book(title,author){
        setPages(pages);
        setHardcover(hardcover);
    }

int PrintedBook::getPages() const{
    return pages;
}
void PrintedBook::setPages(int value) {
    if (value > 0){
        pages = value;
    } else {
        std::cout << "Количество страниц должно быть положительным\n";
    }
}
void PrintedBook::setHardcover(bool value){
    hardcover = value;
    }
bool PrintedBook::isHardcover() const {
    return hardcover;
    }
bool PrintedBook::isLong() const {
    return pages > 300;
}
std::string PrintedBook::bindingName() const {
    if (hardcover) {
        return "Твёрдый";
    } else {
        return "Мягкий";
    }
}

std::string PrintedBook::type() const {
    return "Печатная книга";
}

std::string PrintedBook::description() const {
    std::string condition;
    if (isDamaged()){
        condition = "повреждена";
    } else {
        condition = "в хорошем состоянии";
    }
    return getTitle() + " / " + getAuthor() + ", страниц: " + std::to_string(getPages()) + ", переплёт: " + bindingName() + ", состояние: " + condition;
}

void PrintedBook::changeProperty() {
    setHardcover(!isHardcover());
}
std::string PrintedBook::feature() const{
    if (isLong()) {
        return "Объёмная печатная книга";
    }
    return "Небольшая печатная книга";
}
bool PrintedBook::isDamaged() const{
    return damaged;
}
void PrintedBook::setDamaged(bool value){
    damaged = value;
}
void PrintedBook::damage() {
    setDamaged(true);
}
void PrintedBook::repair() {
    setDamaged(false);
}
void PrintedBook::actionsMenu() {
    int action = -1;

    do {
        std::cout << "\nФункции печатной книги\n";
        std::cout << "1. Изменить переплёт\n";
        std::cout << "2. Отметить повреждение\n";
        std::cout << "3. Отремонтировать книгу\n";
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
            std::cout << "Переплёт изменён\n";
        } else if (action == 2) {
            setDamaged(true);
            std::cout << "Книга отмечена как повреждённая\n";
        } else if (action == 3) {
            repair();
            std::cout << "Книга отремонтирована\n";
        } else if (action != 0) {
            std::cout << "Неверный пункт меню\n";
        }

        if (action >= 1 && action <= 3) {
            std::cout << description() << "\n";
        }

    } while (action != 0);
}
