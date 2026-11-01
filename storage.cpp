#include "storage.h"
#include <iomanip>

namespace pvz {
    void OrderFile::load(const std::string& fileName, Storage<Order>& storage) {
        std::ifstream file(fileName.c_str());
        if (!file.is_open()) return; // новый файл будет создан при первом сохранении

        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string idText, customer, phone, product, priceText, status, date;
            if (!std::getline(ss, idText, '|')) continue;
            if (!std::getline(ss, customer, '|')) continue;
            if (!std::getline(ss, phone, '|')) continue;
            if (!std::getline(ss, product, '|')) continue;
            if (!std::getline(ss, priceText, '|')) continue;
            if (!std::getline(ss, status, '|')) continue;
            if (!std::getline(ss, date)) continue;

            try {
                int id = std::stoi(idText);
                double price = std::stod(priceText);
                storage.add(Order(id, customer, phone, product, price, status, date));
            }
            catch (...) {
                continue; // пропускаем поврежденную строку
            }
        }
        if (file.bad()) throw FileException("ошибка чтения файла заказов");
    }

    void OrderFile::save(const std::string& fileName, const Storage<Order>& storage) {
        std::ofstream file(fileName.c_str());
        if (!file.is_open()) throw FileException("не удалось открыть файл заказов для записи");

        for (const Order& order : storage.getAll()) {
            file << order << '\n';
        }
        if (!file.good()) throw FileException("ошибка записи файла заказов");
    }
}
