#include "PublishingHouse.h"
#include "Book.h"
#include "Journal.h"
#include "MethodicalGuide.h"
#include "Manual.h"
#include <iostream>
#include <stdexcept>
#include <type_traits>

using namespace miit::publishing;

namespace
{
    std::size_t passed = 0;
    std::size_t failed = 0;

    /** @brief Данные для тестов; издания живут дольше каталога. */
    struct TestData
    {
        const Author a{1, "Author A", "Teacher", "CS", "IT", "University"};
        const Author b{2, "Author B", "Student", "CS", "IT", "University"};
        const Author c{3, "Author C", "Teacher", "Math", "Engineering", "University"};

        const Book first{"First", {a, b}, 2026, 1, "A001"};
        const Journal second{"Second", {c}, 2026, 3, 1};
        const MethodicalGuide third{"Third", {b, c}, 2026, 4, "CS"};
        const Manual fourth{"Fourth", {c}, 2026, 8, "Students"};
        const Book fifth{"Fifth", {a}, 2025, 12, "A002"};
        const Manual sixth{"Sixth", {a, b}, 2026, 11, "Students"};

        PublishingHouse house;

        TestData();
        TestData(const TestData&) = delete;
        TestData& operator=(const TestData&) = delete;
    };
}

/** @brief Проверить условие теста. */
void check(const bool condition, const char* const name);
/** @brief Проверить наследование и сведения об изданиях. */
void testPublications();
/** @brief Проверить поиск работ и авторов. */
void testSearch();
/** @brief Проверить отчеты по организациям и периодам. */
void testStatistics();
/** @brief Проверить обработку неверных данных. */
void testErrors();

/** @brief Запустить все модульные тесты. */
int main()
{
    testPublications();
    testSearch();
    testStatistics();
    testErrors();
    std::cout << "Passed: " << passed << " / " << passed + failed << '\n';
    return failed == 0 ? 0 : 1;
}

void check(const bool condition, const char* const name)
{
    if (condition)
    {
        ++passed;
        std::cout << "[OK] " << name << '\n';
    }
    else
    {
        ++failed;
        std::cout << "[FAIL] " << name << '\n';
    }
}

TestData::TestData()
{
    house.addPublication(&first);
    house.addPublication(&second);
    house.addPublication(&third);
    house.addPublication(&fourth);
    house.addPublication(&fifth);
    house.addPublication(&sixth);
}

void testPublications()
{
    TestData data;
    PublishingHouse& house = data.house;
    const auto& publications = house.getPublications();

    check(std::is_abstract<Publication>::value, "Abstract Publication");
    check(std::has_virtual_destructor<Publication>::value, "Virtual destructor");
    check(publications.size() == 6, "Base-type collection");
    check(publications[0]->getTitle() == "First", "Publication title");
    check(publications[0]->getAuthors().size() == 2, "Coauthors stored");
    check(publications[0]->getYear() == 2026 && publications[0]->getMonth() == 1,
        "Publication date");
    check(publications[0]->getType() == PublicationType::Book &&
          publications[1]->getType() == PublicationType::Journal &&
          publications[2]->getType() == PublicationType::MethodicalGuide &&
          publications[3]->getType() == PublicationType::Manual, "Virtual publication types");
    check(publications[0]->getDetails().find("A001") != std::string::npos, "Book details");
    check(publications[1]->getDetails().find("1") != std::string::npos, "Journal details");
    check(publications[2]->getDetails().find("CS") != std::string::npos, "Guide details");
    check(publications[3]->getDetails().find("Students") != std::string::npos, "Manual details");
    const std::string description = publications[0]->toString();
    check(description.find("First") != std::string::npos &&
        description.find("Author A") != std::string::npos &&
        description.find("Author B") != std::string::npos &&
        description.find("A001") != std::string::npos, "Polymorphic text output");
}

void testSearch()
{
    const TestData data;
    const PublishingHouse& house = data.house;
    const auto byAuthor = house.findByAuthor(2);
    check(byAuthor.size() == 3 && byAuthor[0]->getTitle() == "First" &&
        byAuthor[1]->getTitle() == "Third" && byAuthor[2]->getTitle() == "Sixth",
        "Find author including coauthorship");
    check(house.findByAuthor(99).empty(), "Unknown author gives empty list");
    check(house.findByType(PublicationType::Book).size() == 2, "Book filter");
    check(house.findByType(PublicationType::Journal).size() == 1, "Journal filter");
    check(house.findByType(PublicationType::MethodicalGuide).size() == 1, "Guide filter");
    check(house.findByType(PublicationType::Manual).size() == 2, "Manual filter");
    check(house.getAuthors().size() == 3, "Authors without duplicates");

    const Author* const author = house.findAuthor(2);
    check(author != nullptr && author->getFullName() == "Author B" &&
        author->getPosition() == "Student" && author->getDepartment() == "CS" &&
        author->getInstitute() == "IT" && author->getUniversity() == "University",
        "Author details");
    check(house.findAuthor(99) == nullptr, "Unknown author details");
    const PublishingHouse empty;
    check(empty.findByType(PublicationType::Book).empty(), "Empty catalog");
}

void testStatistics()
{
    const TestData data;
    const PublishingHouse& house = data.house;
    check(house.getOrganizations(OrganizationLevel::Department) ==
        std::vector<std::string>{"CS", "Math"}, "Departments without duplicates");
    check(house.getOrganizations(OrganizationLevel::Institute) ==
        std::vector<std::string>{"Engineering", "IT"}, "Institutes without duplicates");
    check(house.getOrganizations(OrganizationLevel::University) ==
        std::vector<std::string>{"University"}, "Universities without duplicates");

    check(house.countPublications(OrganizationLevel::Department, "CS", 2026, 1) == 1,
        "Department quarter: coauthors do not double count");
    check(house.countPublications(OrganizationLevel::Department, "CS", 2026) == 3,
        "Department annual report");
    check(house.countPublications(OrganizationLevel::Department, "Math", 2026, 2) == 1,
        "Coauthor from a different department");
    check(house.countPublications(OrganizationLevel::Institute, "IT", 2026) == 3,
        "Institute annual report");
    check(house.countPublications(OrganizationLevel::University, "University", 2026) == 5,
        "University annual report");
    check(house.countPublications(OrganizationLevel::University, "University", 2026, 1) == 2,
        "University first quarter");
    check(house.countPublications(OrganizationLevel::University, "University", 2026, 2) == 1,
        "University second quarter: April belongs to Q2");
    check(house.countPublications(OrganizationLevel::University, "University", 2025, 4) == 1,
        "Year and fourth quarter boundary");
    check(house.countPublications(OrganizationLevel::Department, "Unknown", 2026) == 0,
        "Unknown organization");
    check(house.countPublications(OrganizationLevel::University, "University", 2024) == 0,
        "No publications in the selected year");
}

void testErrors()
{
    const Author a(1, "Author A", "Teacher", "CS", "IT", "University");
    bool thrown = false;
    try
    {
        const Book book("Invalid", {a}, 2026, 13, "A001");
    }
    catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "Invalid month");

    thrown = false;
    try
    {
        const Book book("Invalid", {a, a}, 2026, 1, "A001");
    }
    catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "Repeated coauthor ID");

    thrown = false;
    try
    {
        const Manual manual("Invalid", {}, 2026, 1, "Students");
    }
    catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "Publication without authors");

    TestData data;
    PublishingHouse& house = data.house;
    thrown = false;
    try
    {
        house.countPublications(OrganizationLevel::University, "University", 2026, 5);
    }
    catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "Invalid quarter");

    thrown = false;
    try
    {
        house.addPublication(nullptr);
    }
    catch (const std::invalid_argument&) { thrown = true; }
    check(thrown, "Null publication");
}
