/**
 * @file z2.cpp
 * @author Созонов Н. С.
 * @version 1.0
 * @date 03.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Файл реализации класса z2
 */

#include "z2.h"

z2::z2(int key) {
    this->columns = getValidKey(key);
}

int z2::getValidKey(int k) {
    if (k < 2) {
        throw cipher_error("невалидный ключ");
    }
    return k;
}

std::string z2::getValidOpenText(const std::string& s) {
    if (s.empty()) {
        throw cipher_error("пустой текст");
    }

    std::string alphabet = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    if (s.size() % 2 != 0) {
        throw cipher_error("некорректные символы");
    }
    for (unsigned i = 0; i < s.size(); i += 2) {
        std::string symbol = s.substr(i, 2);
        if (alphabet.find(symbol) == std::string::npos) {
            throw cipher_error("обнаружен недопустимый символ");
        }
    }
    return s;
}

std::string z2::getValidCipherText(const std::string& s) {
    if (s.empty()) {
        throw cipher_error("пустой текст");
    }

    std::string alphabet = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя";
    if (s.size() % 2 != 0) {
        throw cipher_error("текст поврежден");
    }
    for (unsigned i = 0; i < s.size(); i += 2) {
        std::string symbol = s.substr(i, 2);
        if (alphabet.find(symbol) == std::string::npos) {
            throw cipher_error("недопустимый символ");
        }
    }
    return s;
}

std::string z2::encrypt(const std::string& open_text) {
    std::string validated_text = getValidOpenText(open_text);

    int total_chars = validated_text.size() / 2;
    int rows = (total_chars + columns - 1) / columns;

    std::vector<std::vector<std::string>> table(rows, std::vector<std::string>(columns, ""));

    int char_idx = 0;
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (char_idx < total_chars) {
                table[r][c] = validated_text.substr(char_idx * 2, 2);
                char_idx++;
            }
        }
    }

    std::string cipher_text = "";
    for (int c = columns - 1; c >= 0; --c) {
        for (int r = 0; r < rows; ++r) {
            if (!table[r][c].empty()) {
                cipher_text += table[r][c];
            }
        }
    }
    return cipher_text;
}

std::string z2::decrypt(const std::string& cipher_text) {
    std::string validated_cipher = getValidCipherText(cipher_text);

    int total_chars = validated_cipher.size() / 2;
    int rows = (total_chars + columns - 1) / columns;
    int empty_cells = rows * columns - total_chars;

    std::vector<std::vector<std::string>> table(rows, std::vector<std::string>(columns, ""));

    int char_idx = 0;
    for (int c = columns - 1; c >= 0; --c) {
        bool is_short = (c >= columns - empty_cells);
        int current_rows = is_short ? (rows - 1) : rows;

        for (int r = 0; r < current_rows; ++r) {
            if (char_idx < total_chars) {
                table[r][c] = validated_cipher.substr(char_idx * 2, 2);
                char_idx++;
            }
        }
    }

    std::string open_text = "";
    for (int r = 0; r < rows; ++r) {
        for (int c = 0; c < columns; ++c) {
            if (!table[r][c].empty()) {
                open_text += table[r][c];
            }
        }
    }
    return open_text;
}

