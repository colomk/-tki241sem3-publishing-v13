#pragma once
#include "Publication.h"

namespace miit::publishing
{
    /** @brief Книга — наследник базового класса Publication. */
    class Book : public Publication
    {
    private:
        std::string isbn;

    public:
        /** @brief Создать издание.
         *  @param title Название.
         *  @param authors Список авторов.
         *  @param year Год печати.
         *  @param month Месяц печати.
         *  @param isbn ISBN.
         */
        Book(const std::string& title, const std::vector<Author>& authors,
            const int year, const int month, const std::string& isbn);

        /** @brief Получить вид издания. */
        PublicationType getType() const override;

        /** @brief Получить дополнительные сведения. */
        std::string getDetails() const override;
    };
}
