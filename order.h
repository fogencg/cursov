#pragma once
#include <string>
#include <iostream>

namespace pvz {
    class Order {
    private:
        int id;
        std::string customer;
        std::string phone;
        std::string product;
        double price;
        std::string status;
        std::string dateAdded;

    public:
        Order();
        Order(int id, const std::string& customer, const std::string& phone,
            const std::string& product, double price,
            const std::string& status, const std::string& dateAdded);

        int getId() const;
        std::string getCustomer() const;
        std::string getPhone() const;
        std::string getProduct() const;
        double getPrice() const;
        std::string getStatus() const;
        std::string getDateAdded() const;

        void setCustomer(const std::string& value);
        void setPhone(const std::string& value);
        void setProduct(const std::string& value);
        void setPrice(double value);
        void setStatus(const std::string& value);

        bool operator==(const Order& other) const;
        friend std::ostream& operator<<(std::ostream& out, const Order& order);
        friend std::istream& operator>>(std::istream& in, Order& order);
    };
}
