#include "Manual.h"
#include <stdexcept>

namespace miit::publishing
{
    Manual::Manual(const std::string& title, const std::vector<Author>& authors,
        const int year, const int month, const std::string& audience)
        : Publication(title, authors, year, month), audience(audience)
    {
        if (audience.empty())
        {
            throw std::invalid_argument("Неверное дополнительное свойство издания");
        }
    }

    PublicationType Manual::getType() const
    {
        return PublicationType::Manual;
    }

    std::string Manual::getDetails() const
    {
        return "Назначение: " + audience;
    }
}
