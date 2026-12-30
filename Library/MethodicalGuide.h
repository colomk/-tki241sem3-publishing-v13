#pragma once
#include "Publication.h"

namespace miit::publishing
{
    /** @brief Методические указания — наследник базового класса Publication. */
    class MethodicalGuide : public Publication
    {
    private:
        std::string discipline;

    public:
        /** @brief Создать издание.
         *  @param title Название.
         *  @param authors Список авторов.
         *  @param year Год печати.
         *  @param month Месяц печати.
         *  @param discipline Название дисциплины.
         */
        MethodicalGuide(const std::string& title, const std::vector<Author>& authors,
            const int year, const int month, const std::string& discipline);

        /** @brief Получить вид издания. */
        PublicationType getType() const override;

        /** @brief Получить дополнительные сведения. */
        std::string getDetails() const override;
    };
}
