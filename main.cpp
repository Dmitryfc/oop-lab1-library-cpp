#include "Book.h"
#include "EBook.h"
#include "PrintedBook.h"

#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
    std::vector<std::unique_ptr<Book>> books;

    // 4 
    books.push_back(std::make_unique<EBook>("Собачье сердце", "Михаил Булгаков", 2.5, "PDF"));
    // 2
    books.push_back(std::make_unique<PrintedBook>("Мастер и Маргарита", "Михаил Булгаков"));
    // 0
    books.push_back(std::make_unique<EBook>(EBook()));
    // 4
    books.push_back(std::make_unique<PrintedBook>( "Дюна", "Фрэнк Герберт", 400, true));
    // 2
    books.push_back(std::make_unique<PrintedBook>("Преступление и Наказание", "Фёдор Достоевский"));
    // 0 
    books.push_back(std::make_unique<PrintedBook>(dynamic_cast<const PrintedBook&>(*books[3])));

    

    
    std::cout << books[1]->shortInfo() << '\n';
    std::cout << "Один автор с первой книгой: "<< (books[1]->isSameAuthor(*books[0]) ? "да" : "нет")<< '\n';

    
    std::cout << books[1]->type() << '\n';
    std::cout << books[1]->description() << '\n';

    
    std::cout << "Компактная: " << (dynamic_cast<const EBook&>(*books[1]).isCompact()? "да" : "нет")<< '\n';
    std::cout << "Формат PDF: "<< (dynamic_cast<const EBook&>(*books[1]).isPdf()? "да" : "нет")<< '\n';

    books[1]->changeProperty();
    




    /**
    for (const auto& book : books) {
    std::cout << "\nТип: " << book->type() << "\n";
    std::cout << "Описание: " << book->description() << "\n";
    std::cout << "Особенность: " << book->feature() << "\n";
    std::cout << "Кратко: " << book->shortInfo() << "\n";
    }
    std::cout << "\nСравнение авторов:\n";

    std::cout << books[0]->getTitle()
            << " и "
            << books[1]->getTitle()
            << ": ";

    if (books[0]->isSameAuthor(*books[4])) {
        std::cout << "один автор\n";
    } else {
        std::cout << "разные авторы\n";
    }
   for (const auto& book : books) {
    if (book->type() == "Печатная книга") 
    {
        book->damage();
        std::cout << "\nПовреждена: "
                  << book->description() << '\n';

        book->repair();
        std::cout << "Починена: "
                  << book->description() << '\n';
    }
    else if (book->type() == "Электронная книга") 
    {
        book->compress(0.5);
        std::cout << "\nТекущий размер: "
                  << book->description() << '\n';

        book->changeFormat();
        std::cout << "Текущий формат: "
                  << book->description() << '\n';
    }
    }

/*
    int choice = -1;
    do {
        std::cout << "\n===== БИБЛИОТЕКА =====\n";
        std::cout << "1. Показать книги\n";
        std::cout << "2. Добавить электронную книгу\n";
        std::cout << "3. Добавить печатную книгу\n";
        std::cout << "4. Функции печатной книги\n";
        std::cout << "5. Функции электронной книги\n";
        std::cout << "6. Удалить книгу\n";
        std::cout << "0. Выход\n";

        std::cout << "Выберите действие: ";

        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }

            std::cout << "Введите число\n";
            std::cin.clear();
            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            choice = -1;
            continue;
        }
    
        if (choice == 1) {
            if (books.empty()) {
                std::cout << "Список книг пуст\n";
            } else {
                int number = 1;

                for (const auto& book : books) {
                    std::cout << number << ". "
                              << book->type() << ": "
                              << book->description() << "\n";

                    number++;
                }
            }
        }

        
        else if (choice == 2) {
            std::string title;
            std::string author;
            std::string format;
            double sizeMb;

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Введите название: ";
            std::getline(std::cin, title);

            std::cout << "Введите автора: ";
            std::getline(std::cin, author);

            if (title.empty() || author.empty()) {
                std::cout << "Название и автор не должны быть пустыми\n";
                continue;
            }

            std::cout << "Введите размер в МБ: ";

            if (!(std::cin >> sizeMb)) {
                if (std::cin.eof()) {
                    break;
                }

                std::cout << "Введите число\n";
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );
                continue;
            }

            if (sizeMb <= 0) {
                std::cout << "Размер должен быть положительным\n";
                continue;
            }

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Введите формат (PDF/EPUB): ";
            std::getline(std::cin, format);

            if (format.empty()) {
                std::cout << "Формат не должен быть пустым\n";
                continue;
            }

            books.push_back(
                std::make_unique<EBook>(
                    title, author, sizeMb, format
                )
            );

            std::cout << "Электронная книга добавлена\n";
        }

        
        else if (choice == 3) {
            std::string title;
            std::string author;
            int pages;
            int hardcover;

            std::cin.ignore(
                std::numeric_limits<std::streamsize>::max(), '\n'
            );

            std::cout << "Введите название: ";
            std::getline(std::cin, title);

            std::cout << "Введите автора: ";
            std::getline(std::cin, author);

            if (title.empty() || author.empty()) {
                std::cout << "Название и автор не должны быть пустыми\n";
                continue;
            }

            std::cout << "Введите количество страниц: ";

            if (!(std::cin >> pages)) {
                if (std::cin.eof()) {
                    break;
                }

                std::cout << "Введите число\n";
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );
                continue;
            }

            if (pages <= 0) {
                std::cout << "Количество страниц должно быть положительным\n";
                continue;
            }

            std::cout << "Твёрдый переплёт? 1 — да, 0 — нет: ";

            if (!(std::cin >> hardcover)) {
                if (std::cin.eof()) {
                    break;
                }

                std::cout << "Введите 1 или 0\n";
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );
                continue;
            }

            if (hardcover != 0 && hardcover != 1) {
                std::cout << "Введите 1 или 0\n";
                continue;
            }

            books.push_back(
                std::make_unique<PrintedBook>(
                    title, author, pages, hardcover == 1
                )
            );

            std::cout << "Печатная книга добавлена\n";
        }

        
        else if (choice == 4 || choice == 5) {
            if (books.empty()) {
                std::cout << "Список книг пуст\n";
                continue;
            }

            std::string neededType;

            if (choice == 4) {
                neededType = "Печатная книга";
            } else {
                neededType = "Электронная книга";
            }

            bool found = false;
            int bookNumber = 1;

            for (const auto& book : books) {
                if (book->type() == neededType) {
                    std::cout << bookNumber << ". "
                              << book->description() << "\n";

                    found = true;
                }

                bookNumber++;
            }

            if (!found) {
                std::cout << "Книг этого типа нет\n";
                continue;
            }

            int number;

            std::cout << "Введите номер книги: ";

            if (!(std::cin >> number)) {
                if (std::cin.eof()) {
                    break;
                }

                std::cout << "Введите число\n";
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );
                continue;
            }

            if (number < 1 ||
                static_cast<std::size_t>(number) > books.size()) {
                std::cout << "Неверный номер книги\n";
                continue;
            }

            if (books[number - 1]->type() != neededType) {
                std::cout << "Книга имеет другой тип\n";
                continue;
            }

            books[number - 1]->actionsMenu(); }

        
        else if (choice == 6) {
            if (books.empty()) {
                std::cout << "Нет книг для удаления\n";
                continue;
            }

            int bookNumber = 1;

            for (const auto& book : books) {
                std::cout << bookNumber << ". "
                          << book->type() << ": "
                          << book->description() << "\n";

                bookNumber++;
            }

            int number;

            std::cout << "Введите номер книги для удаления: ";

            if (!(std::cin >> number)) {
                if (std::cin.eof()) {
                    break;
                }

                std::cout << "Введите число\n";
                std::cin.clear();
                std::cin.ignore(
                    std::numeric_limits<std::streamsize>::max(), '\n'
                );
                continue;
            }

            if (number >= 1 &&
                static_cast<std::size_t>(number) <= books.size()) {
                books.erase(books.begin() + number - 1);
                std::cout << "Книга удалена\n";
            } else {
                std::cout << "Неверный номер книги\n";
            }
        }

        else if (choice != 0) {
            std::cout << "Неверный пункт меню\n";
        }

    } while (choice != 0);

    std::cout << "Работа программы завершена\n";
    return 0;
}

*/
    return 0;
}
