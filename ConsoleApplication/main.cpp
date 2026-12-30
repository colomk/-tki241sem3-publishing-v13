#include "PublishingHouse.h"
#include "Book.h"
#include "Journal.h"
#include "MethodicalGuide.h"
#include "Manual.h"
#include <iostream>
#include <stdexcept>
#ifdef _WIN32
#include <windows.h>
#endif

using namespace miit::publishing;

/** @brief Действия пользователя. */
enum class Menu
{
    ByAuthor = 1,
    ByType = 2,
    AuthorInfo = 3,
    Statistics = 4,
    AllPublications = 5,
    Exit = 0
};

/** @brief Вывести меню команд. */
void printMenu();
/** @brief Прочитать целое число.
 *  @param prompt Текст приглашения.
 *  @return Введенное целое число.
 */
int readNumber(const std::string& prompt);
/** @brief Вывести список авторов и выбрать ID.
 *  @param house Каталог издательства.
 *  @return Номер выбранного автора.
 */
std::size_t chooseAuthor(const PublishingHouse& house);
/** @brief Вывести найденные издания.
 *  @param publications Результат поиска.
 */
void printPublications(const std::vector<const Publication*>& publications);
/** @brief Выбрать вид издания.
 *  @return Выбранный вид издания.
 */
PublicationType chooseType();
/** @brief Запросить отчетный период и показать статистику.
 *  @param house Каталог издательства.
 */
void showStatistics(const PublishingHouse& house);
/** @brief Вывести сведения обо всех изданиях. */
void showAll(const PublishingHouse& house);

/** @brief Точка входа: демонстрация наследования и работы издательства.
 *  @return 0 при успешном завершении, 1 при ошибке ввода.
 */
int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try
    {
        // Условные данные для демонстрации, не реальные сведения об авторах.
        const Author author1(1, "Иванов Иван Иванович", "Преподаватель",
            "Информатика", "ИТ", "Учебный университет");
        const Author author2(2, "Петров Петр Петрович", "Студент",
            "Информатика", "ИТ", "Учебный университет");
        const Author author3(3, "Сидорова Анна Олеговна", "Преподаватель",
            "Математика", "Инженерный", "Учебный университет");

        // Объекты наследников создаются до каталога и живут дольше него.
        const Book book1("Основы C++",
            std::vector<Author>{author1, author2}, 2026, 1, "ISBN-демо-001");
        const Journal journal("Вестник университета",
            std::vector<Author>{author3}, 2026, 3, 1);
        const MethodicalGuide guide("Лабораторные работы",
            std::vector<Author>{author2, author3}, 2026, 4, "Программирование");
        const Manual manual1("Основы алгебры",
            std::vector<Author>{author3}, 2026, 8, "Студенты 2 курса");
        const Book book2("Алгоритмы",
            std::vector<Author>{author1}, 2025, 12, "ISBN-демо-002");
        const Manual manual2("Практикум по C++",
            std::vector<Author>{author1, author2}, 2026, 11, "Студенты 2 курса");

        // Каталог содержит указатели на базовый тип const Publication*.
        PublishingHouse house;
        house.addPublication(&book1);
        house.addPublication(&journal);
        house.addPublication(&guide);
        house.addPublication(&manual1);
        house.addPublication(&book2);
        house.addPublication(&manual2);

        std::cout << "Издательство. Вариант 13\nДемонстрационные данные:\n";
        // Обход коллекции базового типа, вызов виртуального метода.
        for (const auto& publication : house.getPublications())
        {
            std::cout << publication->toString() << "\n\n";
        }

        bool running = true;
        while (running)
        {
            printMenu();
            const auto choice = static_cast<Menu>(readNumber("Выбор: "));

            switch (choice)
            {
                case Menu::ByAuthor:
                {
                    const auto id = chooseAuthor(house);
                    printPublications(house.findByAuthor(id));
                    break;
                }
                case Menu::ByType:
                    printPublications(house.findByType(chooseType()));
                    break;
                case Menu::AuthorInfo:
                {
                    const Author* const author = house.findAuthor(chooseAuthor(house));
                    if (author != nullptr)
                    {
                        std::cout << author->toString() << '\n';
                    }
                    else
                    {
                        std::cout << "Автор не найден.\n";
                    }
                    break;
                }
                case Menu::Statistics:
                    showStatistics(house);
                    break;
                case Menu::AllPublications:
                    showAll(house);
                    break;
                case Menu::Exit:
                    running = false;
                    break;
                default:
                    std::cout << "Такого пункта меню нет.\n";
                    break;
            }
        }
        return 0;
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}

void printMenu()
{
    std::cout << "\nМеню:\n"
        << static_cast<int>(Menu::ByAuthor) << " — Работы выбранного автора\n"
        << static_cast<int>(Menu::ByType) << " — Работы выбранного раздела\n"
        << static_cast<int>(Menu::AuthorInfo) << " — Информация об авторе\n"
        << static_cast<int>(Menu::Statistics) << " — Статистика печати\n"
        << static_cast<int>(Menu::AllPublications) << " — Все издания\n"
        << static_cast<int>(Menu::Exit) << " — Выход\n";
}

int readNumber(const std::string& prompt)
{
    std::cout << prompt;
    int value = 0;
    if (!(std::cin >> value))
    {
        throw std::invalid_argument("Ожидалось целое число");
    }
    return value;
}

std::size_t chooseAuthor(const PublishingHouse& house)
{
    for (const auto& author : house.getAuthors())
    {
        std::cout << author.getId() << " — " << author.getFullName() << '\n';
    }
    const int id = readNumber("Введите ID автора: ");
    if (id <= 0)
    {
        throw std::invalid_argument("ID должен быть положительным");
    }
    return static_cast<std::size_t>(id);
}

void printPublications(const std::vector<const Publication*>& publications)
{
    if (publications.empty())
    {
        std::cout << "Издания не найдены.\n";
        return;
    }
    for (const auto* publication : publications)
    {
        std::cout << publication->toString() << "\n\n";
    }
    std::cout << "Найдено работ: " << publications.size() << '\n';
}

PublicationType chooseType()
{
    const PublicationType types[] = {
        PublicationType::Book, PublicationType::Journal,
        PublicationType::MethodicalGuide, PublicationType::Manual
    };
    for (const auto type : types)
    {
        std::cout << static_cast<int>(type) << " — "
            << publicationTypeName(type) << '\n';
    }
    const auto type = static_cast<PublicationType>(readNumber("Вид издания: "));
    // Проверяем, что выбран существующий вид.
    publicationTypeName(type);
    return type;
}

void showStatistics(const PublishingHouse& house)
{
    constexpr int wholeYear = 0;
    std::cout
        << static_cast<int>(OrganizationLevel::Department) << " — Кафедра\n"
        << static_cast<int>(OrganizationLevel::Institute) << " — Институт\n"
        << static_cast<int>(OrganizationLevel::University) << " — Университет\n";
    const auto level = static_cast<OrganizationLevel>(
        readNumber("Уровень отчета: "));

    if (level != OrganizationLevel::Department &&
        level != OrganizationLevel::Institute &&
        level != OrganizationLevel::University)
    {
        throw std::invalid_argument("Неверный уровень организации");
    }

    const auto organizations = house.getOrganizations(level);
    for (std::size_t i = 0; i < organizations.size(); ++i)
    {
        std::cout << i + 1 << " — " << organizations[i] << '\n';
    }
    const int number = readNumber("Номер организации: ");
    if (number <= 0 || static_cast<std::size_t>(number) > organizations.size())
    {
        throw std::invalid_argument("Неверный номер организации");
    }

    const int year = readNumber("Год: ");
    const int quarter = readNumber("Квартал (1–4, 0 — весь год): ");
    const auto& name = organizations[static_cast<std::size_t>(number - 1)];
    const std::size_t count = house.countPublications(level, name, year, quarter);
    std::cout << "Организация: " << name << "\nПериод: " << year;
    if (quarter != wholeYear)
    {
        std::cout << ", квартал " << quarter;
    }
    std::cout << "\nНапечатано работ: " << count << '\n';
}

void showAll(const PublishingHouse& house)
{
    for (const auto& publication : house.getPublications())
    {
        std::cout << publication->toString() << "\n\n";
    }
}
