/**
 * @file z1.h
 * @author Созонов Н. С.
 * @version 1.0
 * @date 03.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Заголовочный файл для модуля шифрования русскоязычных сообщений методом Гронсфельда
 */

#pragma once
#include <string>
#include <vector>
#include <stdexcept>

/**
 * @brief Класс-исключение для обработки ошибок шифрования
 * @details Наследуется от std::invalid_argument и возбуждается при передаче
 * некорректных ключей, открытого или зашифрованного текста.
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
 * @brief Шифрование русскоязычных сообщений методом Гронсфельда
 * @details Ключ задаётся в конструкторе в виде строки из цифр.
 * Для зашифровывания и расшифровывания предназначены методы encrypt и decrypt.
 * @warning Реализация предназначена для русского алфавита в кодировке UTF-8
 */
class GronsfeldCipher {
private:
    std::string alphabet;     ///< Строка, содержащая прописные и строчные буквы русского алфавита
    std::vector<int> key;     ///< Ключ в числовом виде

    /**
     * @brief Валидация ключа шифрования
     * @details Проверяет строку ключа на пустоту, наличие символов, отличных от цифр,
     * а также на вырожденность (более половины нулей).
     * @param [in] s Исходный ключ
     * @return Проверенная строка-ключ
     * @throw cipher_error, если ключ пустой, содержит не цифры или является вырожденным
     */
    std::string getValidKey(const std::string& s);

    /**
     * @brief Валидация открытого текста
     * @details Проверяет строку на пустоту, корректность длины UTF-8 (кратность 2)
     * и принадлежность каждого символа русскому алфавиту.
     * @param [in] s Открытый текст
     * @return Проверенный открытый текст
     * @throw cipher_error, если текст пустой, нарушена кодировка или есть недопустимые символы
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
    GronsfeldCipher() = delete; ///< Конструктор без параметров запрещён

    /**
     * @brief Конструктор для установки ключа
     * @param [in] skey Строка, состоящая из цифр
     * @throw cipher_error, если ключ пустой, содержит нецифровые символы или вырожден
     */
    GronsfeldCipher(const std::string& skey);

    /**
     * @brief Зашифровывание
     * @param [in] open_text Открытый текст. Не должен быть пустой строкой.
     * Должен состоять только из букв русского алфавита.
     * @return Зашифрованная строка
     * @throw cipher_error, если текст пустой или содержит недопустимые символы
     */
    std::string encrypt(const std::string& open_text);

    /**
     * @brief Расшифровывание
     * @param [in] cipher_text Зашифрованный текст. Не должен быть пустой строкой.
     * Должен состоять только из букв русского алфавита.
     * @return Расшифрованная строка
     * @throw cipher_error, если текст пустой, повреждён или содержит недопустимые символы
     */
    std::string decrypt(const std::string& cipher_text);
};

