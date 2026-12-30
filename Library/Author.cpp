#include "Author.h"
#include <stdexcept>

namespace miit::publishing
{
    Author::Author(const std::size_t id, const std::string& fullName,
        const std::string& position, const std::string& department,
        const std::string& institute, const std::string& university)
        : id(id), fullName(fullName), position(position),
          department(department), institute(institute), university(university)
    {
        if (id == 0 || fullName.empty() || position.empty() ||
            department.empty() || institute.empty() || university.empty())
        {
            throw std::invalid_argument("Неполные сведения об авторе");
        }
    }

    std::size_t Author::getId() const { return id; }
    const std::string& Author::getFullName() const { return fullName; }
    const std::string& Author::getPosition() const { return position; }
    const std::string& Author::getDepartment() const { return department; }
    const std::string& Author::getInstitute() const { return institute; }
    const std::string& Author::getUniversity() const { return university; }

    std::string Author::toString() const
    {
        return "Автор: " + fullName + " (ID: " + std::to_string(id) + ")\n"
            + "Статус: " + position + "\n"
            + "Кафедра: " + department + "\n"
            + "Институт: " + institute + "\n"
            + "Университет: " + university;
    }
}
