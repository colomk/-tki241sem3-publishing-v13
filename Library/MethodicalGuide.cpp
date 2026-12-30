#include "MethodicalGuide.h"
#include <stdexcept>

namespace miit::publishing
{
    MethodicalGuide::MethodicalGuide(const std::string& title, const std::vector<Author>& authors,
        const int year, const int month, const std::string& discipline)
        : Publication(title, authors, year, month), discipline(discipline)
    {
        if (discipline.empty())
        {
            throw std::invalid_argument("Неверное дополнительное свойство издания");
        }
    }

    PublicationType MethodicalGuide::getType() const
    {
        return PublicationType::MethodicalGuide;
    }

    std::string MethodicalGuide::getDetails() const
    {
        return "Дисциплина: " + discipline;
    }
}
