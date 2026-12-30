#include "Publication.h"
#include <stdexcept>
#include <set>

namespace miit::publishing
{
    namespace
    {
        constexpr int monthsInYear = 12;
    }

    std::string publicationTypeName(const PublicationType type)
    {
        switch (type)
        {
            case PublicationType::Book: return "Книга";
            case PublicationType::Journal: return "Журнал";
            case PublicationType::MethodicalGuide: return "Методические указания";
            case PublicationType::Manual: return "Учебное пособие";
            default: throw std::invalid_argument("Неизвестный вид издания");
        }
    }

    Publication::Publication(const std::string& title,
        const std::vector<Author>& authors, const int year, const int month)
        : title(title), authors(authors), year(year), month(month)
    {
        if (title.empty() || authors.empty() || year <= 0 ||
            month <= 0 || month > monthsInYear)
        {
            throw std::invalid_argument("Неверные данные издания");
        }
        std::set<std::size_t> ids;
        for (const auto& author : authors)
        {
            if (!ids.insert(author.getId()).second)
            {
                throw std::invalid_argument("Автор указан дважды");
            }
        }
    }

    Publication::~Publication() = default;
    const std::string& Publication::getTitle() const { return title; }
    const std::vector<Author>& Publication::getAuthors() const { return authors; }
    int Publication::getYear() const { return year; }
    int Publication::getMonth() const { return month; }

    bool Publication::hasAuthor(const std::size_t authorId) const
    {
        for (const auto& author : authors)
        {
            if (author.getId() == authorId)
            {
                return true;
            }
        }
        return false;
    }

    std::string Publication::toString() const
    {
        std::string result = publicationTypeName(getType()) + ": " + title;
        result += "\nАвторы: ";
        for (std::size_t i = 0; i < authors.size(); ++i)
        {
            if (i != 0)
            {
                result += "; ";
            }
            result += authors[i].getFullName();
        }
        result += "\nДата печати: " + std::to_string(month)
            + "." + std::to_string(year);
        result += "\n" + getDetails();
        return result;
    }
}
