#pragma once
#include "Publication.h"

namespace miit::publishing
{
    /** @brief Журнал — наследник базового класса Publication. */
    class Journal : public Publication
    {
    private:
        int issue;

    public:
        /** @brief Создать издание.
         *  @param title Название.
         *  @param authors Список авторов.
         *  @param year Год печати.
         *  @param month Месяц печати.
         *  @param issue Номер выпуска.
         */
        Journal(const std::string& title, const std::vector<Author>& authors,
            const int year, const int month, const int issue);

        /** @brief Получить вид издания. */
        PublicationType getType() const override;

        /** @brief Получить дополнительные сведения. */
        std::string getDetails() const override;
    };
}
