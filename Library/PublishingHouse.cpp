#include "PublishingHouse.h"
#include <set>
#include <stdexcept>

namespace
{
    using namespace miit::publishing;

    constexpr int monthsInQuarter = 3;
    constexpr int quartersInYear = 4;
    constexpr int wholeYear = 0;

    /** @brief Получить организацию автора на выбранном уровне. */
    const std::string& organizationName(const Author& author, const OrganizationLevel level)
    {
        switch (level)
        {
            case OrganizationLevel::Department: return author.getDepartment();
            case OrganizationLevel::Institute: return author.getInstitute();
            case OrganizationLevel::University: return author.getUniversity();
            default: throw std::invalid_argument("Неизвестный уровень организации");
        }
    }
}

namespace miit::publishing
{
    void PublishingHouse::addPublication(const Publication* const publication)
    {
        if (publication == nullptr)
        {
            throw std::invalid_argument("Пустой указатель на издание");
        }
        // Один и тот же ID должен обозначать одного автора во всех работах.
        for (const auto& author : publication->getAuthors())
        {
            const Author* const existing = findAuthor(author.getId());
            if (existing != nullptr && existing->toString() != author.toString())
            {
                throw std::invalid_argument("ID автора уже используется с другими данными");
            }
        }
        publications.push_back(publication);
    }

    const std::vector<const Publication*>& PublishingHouse::getPublications() const
    {
        return publications;
    }

    std::vector<const Publication*> PublishingHouse::findByAuthor(const std::size_t authorId) const
    {
        std::vector<const Publication*> result;
        for (const auto& publication : publications)
        {
            if (publication->hasAuthor(authorId))
            {
                result.push_back(publication);
            }
        }
        return result;
    }

    std::vector<const Publication*> PublishingHouse::findByType(const PublicationType type) const
    {
        std::vector<const Publication*> result;
        for (const auto& publication : publications)
        {
            if (publication->getType() == type)
            {
                result.push_back(publication);
            }
        }
        return result;
    }

    std::vector<Author> PublishingHouse::getAuthors() const
    {
        std::vector<Author> result;
        std::set<std::size_t> ids;
        for (const auto& publication : publications)
        {
            for (const auto& author : publication->getAuthors())
            {
                if (ids.insert(author.getId()).second)
                {
                    result.push_back(author);
                }
            }
        }
        return result;
    }

    const Author* PublishingHouse::findAuthor(const std::size_t authorId) const
    {
        for (const auto& publication : publications)
        {
            for (const auto& author : publication->getAuthors())
            {
                if (author.getId() == authorId)
                {
                    return &author;
                }
            }
        }
        return nullptr;
    }

    std::vector<std::string> PublishingHouse::getOrganizations(const OrganizationLevel level) const
    {
        std::set<std::string> names;
        for (const auto& author : getAuthors())
        {
            names.insert(organizationName(author, level));
        }
        return std::vector<std::string>(names.begin(), names.end());
    }

    std::size_t PublishingHouse::countPublications(const OrganizationLevel level,
        const std::string& name, const int year, const int quarter) const
    {
        if (year <= 0 || quarter < wholeYear || quarter > quartersInYear)
        {
            throw std::invalid_argument("Неверный отчетный период");
        }
        if (level != OrganizationLevel::Department &&
            level != OrganizationLevel::Institute &&
            level != OrganizationLevel::University)
        {
            throw std::invalid_argument("Неизвестный уровень организации");
        }

        std::size_t count = 0;
        for (const auto& publication : publications)
        {
            const int publicationQuarter =
                (publication->getMonth() - 1) / monthsInQuarter + 1;
            if (publication->getYear() != year ||
                (quarter != wholeYear && publicationQuarter != quarter))
            {
                continue;
            }

            for (const auto& author : publication->getAuthors())
            {
                if (organizationName(author, level) == name)
                {
                    ++count;
                    break; // Не считать одну работу дважды из-за соавторства.
                }
            }
        }
        return count;
    }
}
