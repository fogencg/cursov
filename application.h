#pragma once
#include <vector>
#include <memory>
#include <string>
#include "user.h"
#include "storage.h"

namespace pvz {
    class Application {
    private:
        Storage<Order> orders;
        std::vector<std::shared_ptr<User> > users;
        std::shared_ptr<User> currentUser;
        const std::string usersFile;
        const std::string ordersFile;
        const std::string reportsFile;

        void loadUsers();
        void saveUsers() const;
        void createDefaultAdmin();
        int nextOrderId() const;
        int nextUserId() const;

        void showOrders() const;
        void addOrder();
        void editOrder();
        void deleteOrder();
        void searchOrders() const;
        void sortOrders();
        void filterOrders() const;
        void issueOrder();
        void makeReport() const;

        void adminMenu();
        void operatorMenu();
        void seniorOperatorMenu();
        void registerUser();
        void showUsers() const;
        void deleteUser();

    public:
        Application();
        void run();
        bool authorize();
    };
}
