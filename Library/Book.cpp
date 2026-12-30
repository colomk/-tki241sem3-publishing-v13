#include "Book.h"
#include <stdexcept>

namespace miit::publishing
{
    Book::Book(const std::string& title, const std::vector<Author>& authors,
        const int year, const int month, const std::string& isbn)
        : Publication(title, authors, year, month), isbn(isbn)
    {
        if (isbn.empty())
        {
            throw std::invalid_argument("Неверное дополнительное свойство издания");
        }
    }

    PublicationType Book::getType() const
    {
        return PublicationType::Book;
    }

    std::string Book::getDetails() const
    {
        return "ISBN: " + isbn;
    }
}
