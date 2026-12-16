#include "z1.h"
#include <iostream>
#include <string>

using namespace std;

int main() {
  string skey;
  string text;
  unsigned op;

  cout << "Введите числовой ключ: ";
  cin >> skey;

  GronsfeldCipher *cipher = nullptr;
  try {
    cipher = new GronsfeldCipher(skey);
    cout << "Ключ загружен успешно." << endl;
  } catch (const cipher_error &e) {
    cerr << "Ошибка инициализации шифра: " << e.what() << endl;
    return 1;
  }

  do {
    cout << "\n0-выход, 1-зашифровать, 2-расшифровать: ";
    cin >> op;

    if (cin.fail()) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "Некорректный ввод операции" << endl;
      continue;
    }

    if (op > 2) {
      cout << "Недопустимая операция" << endl;
    } else if (op > 0) {
      cout << "Введите текст: ";
      cin >> text;

      try {
        if (op == 1) {
          cout << "Зашифрованный: " << cipher->encrypt(text) << endl;
        } else {
          cout << "Расшифрованный: " << cipher->decrypt(text) << endl;
        }
      } catch (const cipher_error &e) {
        cerr << "Операция отклонена. Причина: " << e.what() << endl;
      }
    }
  } while (op != 0);

  delete cipher;
  return 0;
}
