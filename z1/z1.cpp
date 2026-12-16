/**
 * @file z1.cpp
 * @author Созонов Н. С.
 * @version 1.0
 * @date 03.12.2026
 * @copyright ИБСТ ПГУ
 * @brief Файл реализации класса GronsfeldCipher
 */

#include "z1.h"

GronsfeldCipher::GronsfeldCipher(const std::string& skey) {
    this->alphabet = "АБВГДЕЁЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯабвгдеёжзийклмнопрстуфхцчшщъыьэюя";

    std::string valid_key = getValidKey(skey);
    for (char c : valid_key) {
        this->key.push_back(c - '0');
    }
}

std::string GronsfeldCipher::getValidKey(const std::string& s) {
    if (s.empty()) {
        throw cipher_error("пустой ключ");
    }
    int n = 0;
    for (char c : s) {
        if (c < '0' || c > '9') {
            throw cipher_error("ключ должен состоять только из цифр");
        }
        if (c == '0') {
            n++;
        }
    }
    if (2 * n > static_cast<int>(s.size())) {
        throw cipher_error("вырожденный ключ");
    }
    return s;
}

std::string GronsfeldCipher::getValidOpenText(const std::string& s) {
    if (s.empty()) {
        throw cipher_error("пустой текст");
    }
    if (s.size() % 2 != 0) {
        throw cipher_error("недопустимые символы");
    }
    for (unsigned i = 0; i < s.size(); i += 2) {
        std::string symbol = s.substr(i, 2);
        if (alphabet.find(symbol) == std::string::npos) {
            throw cipher_error("недопустимый символ в открытом тексте");
        }
    }
    return s;
}

std::string GronsfeldCipher::getValidCipherText(const std::string& s) {
    if (s.empty()) {
        throw cipher_error("пустой текст");
    }
    if (s.size() % 2 != 0) {
        throw cipher_error("зашифрованный текст поврежден");
    }
    for (unsigned i = 0; i < s.size(); i += 2) {
        std::string symbol = s.substr(i, 2);
        if (alphabet.find(symbol) == std::string::npos) {
            throw cipher_error("Обнаружен недопустимый символ");
        }
    }
    return s;
}

std::string GronsfeldCipher::encrypt(const std::string& open_text) {
    std::string validated = getValidOpenText(open_text);
    std::string result = "";
    int alphabet_size = alphabet.size() / 2;

    int key_idx = 0;
    for (unsigned i = 0; i < validated.size(); i += 2) {
        std::string symbol = validated.substr(i, 2);
        int pos = alphabet.find(symbol) / 2;

        int new_pos = (pos + key[key_idx]) % alphabet_size;
        result += alphabet.substr(new_pos * 2, 2);

        key_idx = (key_idx + 1) % key.size();
    }
    return result;
}

std::string GronsfeldCipher::decrypt(const std::string& cipher_text) {
    std::string validated = getValidCipherText(cipher_text);
    std::string result = "";
    int alphabet_size = alphabet.size() / 2;

    int key_idx = 0;
    for (unsigned i = 0; i < validated.size(); i += 2) {
        std::string symbol = validated.substr(i, 2);
        int pos = alphabet.find(symbol) / 2;

        int new_pos = (pos - key[key_idx] + alphabet_size) % alphabet_size;
        result += alphabet.substr(new_pos * 2, 2);

        key_idx = (key_idx + 1) % key.size();
    }
    return result;
}

