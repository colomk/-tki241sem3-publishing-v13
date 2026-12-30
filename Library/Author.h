#pragma once
#include <cstddef>
#include <string>

namespace miit::publishing
{
    /** @brief Информация об авторе издания. */
    class Author
    {
    private:
        std::size_t id;
        std::string fullName;
        std::string position;
        std::string department;
        std::string institute;
        std::string university;

    public:
        /** @brief Создать автора.
         *  @param id Уникальный номер автора.
         *  @param fullName Фамилия, имя и отчество.
         *  @param position Студент или преподаватель.
         *  @param department Кафедра.
         *  @param institute Институт.
         *  @param university Университет.
         */
        Author(const std::size_t id, const std::string& fullName,
            const std::string& position, const std::string& department,
            const std::string& institute, const std::string& university);

        /** @brief Получить номер автора. */
        std::size_t getId() const;
        /** @brief Получить ФИО. */
        const std::string& getFullName() const;
        /** @brief Получить должность или статус. */
        const std::string& getPosition() const;
        /** @brief Получить кафедру. */
        const std::string& getDepartment() const;
        /** @brief Получить институт. */
        const std::string& getInstitute() const;
        /** @brief Получить университет. */
        const std::string& getUniversity() const;
        /** @brief Представить сведения об авторе строкой. */
        std::string toString() const;
    };
}
