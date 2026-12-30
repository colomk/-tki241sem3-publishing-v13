#include "Journal.h"
#include <stdexcept>

namespace miit::publishing
{
    Journal::Journal(const std::string& title, const std::vector<Author>& authors,
        const int year, const int month, const int issue)
        : Publication(title, authors, year, month), issue(issue)
    {
        if (issue <= 0)
        {
            throw std::invalid_argument("Неверное дополнительное свойство издания");
        }
    }

    PublicationType Journal::getType() const
    {
        return PublicationType::Journal;
    }

    std::string Journal::getDetails() const
    {
        return "Номер выпуска: " + std::to_string(issue);
    }
}
