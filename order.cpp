#include "order.h"
#include <sstream>
#include <iomanip>

namespace pvz {
    Order::Order() : id(0), price(0.0), status("ожидает выдачи") {}

    Order::Order(int orderId, const std::string& customerName, const std::string& customerPhone,
        const std::string& productName, double orderPrice,
        const std::string& orderStatus, const std::string& date)
        : id(orderId), customer(customerName), phone(customerPhone), product(productName),
        price(orderPrice), status(orderStatus), dateAdded(date) {}

    int Order::getId() const { return id; }
    std::string Order::getCustomer() const { return customer; }
    std::string Order::getPhone() const { return phone; }
    std::string Order::getProduct() const { return product; }
    double Order::getPrice() const { return price; }
    std::string Order::getStatus() const { return status; }
    std::string Order::getDateAdded() const { return dateAdded; }

    void Order::setCustomer(const std::string& value) { customer = value; }
    void Order::setPhone(const std::string& value) { phone = value; }
    void Order::setProduct(const std::string& value) { product = value; }
    void Order::setPrice(double value) { price = value; }
    void Order::setStatus(const std::string& value) { status = value; }

    bool Order::operator==(const Order& other) const { return id == other.id; }

    std::ostream& operator<<(std::ostream& out, const Order& order) {
        std::ostringstream price;
        price << std::fixed << std::setprecision(2) << order.price;
        out << order.id << '|' << order.customer << '|' << order.phone << '|'
            << order.product << '|' << price.str() << '|' << order.status << '|'
            << order.dateAdded;
        return out;
    }

    std::istream& operator>>(std::istream& in, Order& order) {
        in >> order.id;
        return in;
    }
}
