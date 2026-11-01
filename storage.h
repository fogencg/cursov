#pragma once
#include <vector>
#include <algorithm>
#include <string>
#include <fstream>
#include <sstream>
#include "order.h"
#include "exceptions.h"

namespace pvz {
    // шаблонное хранилище реализует операции над коллекцией объектов в памяти.
    template <typename T>
    class Storage {
    private:
        std::vector<T> records;

    public:
        void add(const T& value) { records.push_back(value); }
        std::vector<T>& getAll() { return records; }
        const std::vector<T>& getAll() const { return records; }
        bool empty() const { return records.empty(); }
        std::size_t size() const { return records.size(); }

        T* findById(int id) {
            for (T& item : records) if (item.getId() == id) return &item;
            return nullptr;
        }

        bool removeById(int id) {
            for (typename std::vector<T>::iterator it = records.begin(); it != records.end(); ++it) {
                if (it->getId() == id) {
                    records.erase(it);
                    return true;
                }
            }
            return false;
        }

        template <typename Compare>
        void sortBy(Compare comparator) {
            std::sort(records.begin(), records.end(), comparator);
        }
    };

    class OrderFile {
    public:
        static void load(const std::string& fileName, Storage<Order>& storage);
        static void save(const std::string& fileName, const Storage<Order>& storage);
    };
}
