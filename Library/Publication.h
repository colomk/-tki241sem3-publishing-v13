#pragma once
#include "Author.h"
#include <string>
#include <vector>

namespace miit::publishing
{
    /** @brief Виды печатных работ. */
    enum class PublicationType
    {
        Book = 1,
        Journal = 2,
        MethodicalGuide = 3,
        Manual = 4
    };

    /** @brief Получить название вида издания.
     *  @param type Вид издания.
     *  @return Название вида издания.
     */
    std::string publicationTypeName(const PublicationType type);

    /** @brief Абстрактный базовый класс печатного издания. */
    class Publication
    {
    private:
        std::string title;
        std::vector<Author> authors;
        int year;
        int month;

    public:
        /** @brief Создать издание.
         *  @param title Название работы.
         *  @param authors Список авторов и соавторов.
         *  @param year Год печати.
         *  @param month Месяц печати (1–12).
         */
        Publication(const std::string& title, const std::vector<Author>& authors,
            const int year, const int month);

        /** @brief Виртуальный деструктор базового класса. */
        virtual ~Publication();

        /** @brief Получить название работы. */
        const std::string& getTitle() const;
        /** @brief Получить список авторов. */
        const std::vector<Author>& getAuthors() const;
        /** @brief Получить год печати. */
        int getYear() const;
        /** @brief Получить месяц печати. */
        int getMonth() const;

        /** @brief Определить наличие автора среди соавторов.
         *  @param authorId Номер автора.
         *  @return true, если автор участвовал в работе.
         */
        bool hasAuthor(const std::size_t authorId) const;

        /** @brief Получить вид издания (реализуется наследником). */
        virtual PublicationType getType() const = 0;
        /** @brief Получить информацию, специфичную для вида издания. */
        virtual std::string getDetails() const = 0;

        /** @brief Представить информацию об издании строкой.
         *  @return Название, авторы, дата и свойства конкретного вида издания.
         */
        virtual std::string toString() const;
    };
}
