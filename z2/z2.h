/**
 * @file z2.h
 * @author Созонов Н. С.
 * @version 1.0
 * @date 03.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл для модуля шифрования методом табличной маршрутной перестановки
 */

#pragma once
#include <string>
#include <vector>
#include <stdexcept>

/**
 * @brief Класс-исключение для обработки ошибок шифрования
 * @details Наследуется от std::invalid_argument и возбуждается при некорректном ключе
 * или недопустимых входных текстах.
 */
class cipher_error : public std::invalid_argument {
public:
    /**
     * @brief Конструктор исключения с параметром типа std::string
     * @param [in] what_arg Сообщение об ошибке
     */
    explicit cipher_error(const std::string& what_arg) : std::invalid_argument(what_arg) {}

    /**
     * @brief Конструктор исключения с параметром типа const char*
     * @param [in] what_arg Сообщение об ошибке
     */
    explicit cipher_error(const char* what_arg) : std::invalid_argument(what_arg) {}
};

/**
 * @brief Шифрование методом табличной маршрутной перестановки
 * @details В качестве ключа используется количество столбцов таблицы (не менее 2).
 * Маршрут записи: по горизонтали слева направо, сверху вниз.
 * Маршрут считывания: сверху вниз, справа налево.
 * @warning Реализация предназначена для русского алфавита в кодировке UTF-8
 */
class z2 {
private:
    int columns; ///< Количество столбцов таблицы

    /**
     * @brief Валидация ключа (количества столбцов)
     * @param [in] k Исходное значение ключа
     * @return Проверенный ключ (k >= 2)
     * @throw cipher_error, если ключ меньше 2
     */
    int getValidKey(int k);

    /**
     * @brief Валидация открытого текста
     * @details Проверяет строку на пустоту, кратность длины 2 (UTF-8) и наличие только русских букв.
     * @param [in] s Открытый текст
     * @return Проверенный открытый текст
     * @throw cipher_error, если текст пустой или содержит недопустимые символы
     */
    std::string getValidOpenText(const std::string& s);

    /**
     * @brief Валидация зашифрованного текста
     * @details Проверяет шифротекст на пустоту, целостность UTF-8 и допустимость символов.
     * @param [in] s Зашифрованный текст
     * @return Проверенный зашифрованный текст
     * @throw cipher_error, если текст пустой, повреждён или содержит недопустимые символы
     */
    std::string getValidCipherText(const std::string& s);

public:
    z2() = delete; ///< Конструктор без параметров запрещён

    /**
     * @brief Конструктор для установки ключа
     * @param [in] key Количество столбцов таблицы
     * @throw cipher_error, если ключ меньше 2
     */
    z2(int key);

    /**
     * @brief Зашифровывание
     * @param [in] open_text Открытый текст. Не должен быть пустой строкой.
     * Должен состоять только из букв русского алфавита.
     * @return Зашифрованная строка
     * @throw cipher_error, если открытый текст пустой или содержит недопустимые символы
     */
    std::string encrypt(const std::string& open_text);

    /**
     * @brief Расшифровывание
     * @param [in] cipher_text Зашифрованный текст. Не должен быть пустой строкой.
     * Должен состоять только из букв русского алфавита.
     * @return Расшифрованная строка
     * @throw cipher_error, если зашифрованный текст пустой, повреждён или содержит недопустимые символы
     */
    std::string decrypt(const std::string& cipher_text);
};

