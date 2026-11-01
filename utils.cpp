#include "utils.h"
#include <limits>
#include <sstream>
#include <ctime>
#include <iomanip>

namespace pvz {
    // fnv-1a используется только как учебный пример хэширования паролей.
    // для реальных систем следует применять argon2id, scrypt или bcrypt.
    std::string hashPassword(const std::string& password) {
        unsigned long long hash = 14695981039346656037ULL;
        for (unsigned char ch : password) {
            hash ^= ch;
            hash *= 1099511628211ULL;
        }
        std::ostringstream out;
        out << std::hex << hash;
        return out.str();
    }

    std::string readLine(const std::string& prompt) {
        std::string value;
        std::cout << prompt;
        std::getline(std::cin, value);
        return value;
    }

    int readInt(const std::string& prompt, int minValue, int maxValue) {
        int value;
        while (true) {
            std::cout << prompt;
            std::cin >> value;
            if (std::cin.good()) {
                std::cin.ignore(10000, '\n');
                if (value >= minValue && value <= maxValue) return value;
                std::cout << "\nзначение должно быть от " << minValue << " до " << maxValue << "\n";
                continue;
            }
            std::cin.clear();
            std::cout << "\nнеправильный ввод данных\n";
            std::cin.ignore(10000, '\n');
        }
    }

    double readDouble(const std::string& prompt, double minValue, double maxValue) {
        double value;
        while (true) {
            std::cout << prompt;
            std::cin >> value;
            if (std::cin.good()) {
                std::cin.ignore(10000, '\n');
                if (value >= minValue && value <= maxValue) return value;
                std::cout << "\nзначение должно быть от " << minValue << " до " << maxValue << "\n";
                continue;
            }
            std::cin.clear();
            std::cout << "\nнеправильный ввод данных\n";
            std::cin.ignore(10000, '\n');
        }
    }

    bool readYesNo(const std::string& prompt) {
        int choice = 0;
        while (true) {
            std::cout << prompt << " (1 - да, 0 - нет): ";
            std::cin >> choice;
            if (std::cin.good()) {
                std::cin.ignore(10000, '\n');
                if (choice == 0 || choice == 1) return choice == 1;
                std::cout << "\nвыберите 1 или 0\n";
                continue;
            }
            std::cin.clear();
            std::cout << "\nнеправильный ввод данных\n";
            std::cin.ignore(10000, '\n');
        }
    }

    std::string currentDateTime() {
        std::time_t now = std::time(nullptr);
        std::tm local;

        // localtime_s принимает указатель на структуру первым, а указатель на время вторым
        if (localtime_s(&local, &now) == 0) {
            std::ostringstream out;
            out << std::put_time(&local, "%d.%m.%Y %H:%M");
            return out.str();
        }
        return "дата не определена";
    }

    std::string cleanField(const std::string& value) {
        std::string result = value;
        for (char& ch : result) {
            if (ch == '|' || ch == '\n' || ch == '\r') ch = ' ';
        }
        return result;
    }

    void pauseConsole() {
        std::cout << "\nнажмите enter для продолжения...";
        std::string temp;
        std::getline(std::cin, temp);
    }
}
