#pragma once
#include "Publication.h"
#include <vector>

namespace miit::publishing
{
    /** @brief Уровень организации для статистики. */
    enum class OrganizationLevel
    {
        Department = 1,
        Institute = 2,
        University = 3
    };

    /** @brief Каталог издательства и операции поиска и статистики. */
    class PublishingHouse
    {
    private:
        std::vector<const Publication*> publications; // Невладеющие указатели.

    public:
        /** @brief Добавить издание в каталог.
         *  @param publication Указатель на издание; издание должно существовать до завершения работы с каталогом.
         */
        void addPublication(const Publication* const publication);

        /** @brief Получить коллекцию изданий базового типа.
         *  @return Константная ссылка на коллекцию.
         */
        const std::vector<const Publication*>& getPublications() const;

        /** @brief Найти все работы автора, включая соавторство.
         *  @param authorId Номер автора.
         *  @return Указатели на подходящие издания каталога.
         */
        std::vector<const Publication*> findByAuthor(const std::size_t authorId) const;

        /** @brief Найти работы выбранного вида.
         *  @param type Вид издания.
         *  @return Указатели на подходящие издания каталога.
         */
        std::vector<const Publication*> findByType(const PublicationType type) const;

        /** @brief Получить список авторов без повторений. */
        std::vector<Author> getAuthors() const;

        /** @brief Найти автора по его номеру.
         *  @param authorId Номер автора.
         *  @return Указатель на автора либо nullptr, если автор не найден.
         */
        const Author* findAuthor(const std::size_t authorId) const;

        /** @brief Получить список организаций выбранного уровня.
         *  @param level Кафедра, институт или университет.
         *  @return Список названий без повторений.
         */
        std::vector<std::string> getOrganizations(const OrganizationLevel level) const;

        /** @brief Подсчитать издания по организации и отчетному периоду.
         *  Работа с несколькими авторами из одной организации считается один раз.
         *  @param level Уровень организации.
         *  @param name Название организации.
         *  @param year Отчетный год.
         *  @param quarter Номер квартала (1–4), 0 — весь год.
         *  @return Количество изданий за период.
         */
        std::size_t countPublications(const OrganizationLevel level,
            const std::string& name, const int year, const int quarter = 0) const;
    };
}
