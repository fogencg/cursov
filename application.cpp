#include "application.h"
#include "utils.h"
#include "exceptions.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <algorithm>



namespace pvz {

    const std::vector<int> ORDER_WIDTHS = { 4, 30, 17, 30, 9, 14, 16 };
    const std::vector<int> USER_WIDTHS = { 4, 16, 28, 15 };

    std::string fitCell(const std::string& text, int width) {
        if (static_cast<int>(text.size()) <= width) return text;
        return text.substr(0, width - 3) + "...";
    }

    void printRow(const std::vector<std::string>& cells, const std::vector<int>& widths) {
        for (std::size_t i = 0; i < widths.size(); ++i) {
            std::cout << ' ' << std::left << std::setw(widths[i]) << fitCell(cells[i], widths[i]) << ' ';
            if (i + 1 < widths.size()) std::cout << '|';
        }
        std::cout << '\n';
    }

    void printLine(const std::vector<int>& widths) {
        for (std::size_t i = 0; i < widths.size(); ++i) {
            std::cout << std::string(widths[i] + 2, '-');
            if (i + 1 < widths.size()) std::cout << '+';
        }
        std::cout << '\n';
    }

    std::string priceText(double value) {
        std::ostringstream out;
        out << std::fixed << std::setprecision(2) << value;
        return out.str();
    }

    void printOrdersHeader() {
        printRow({ "id", "клиент", "телефон", "товар", "стоимость", "статус", "дата" }, ORDER_WIDTHS);
        printLine(ORDER_WIDTHS);
    }

    void printOrderRow(const Order& order) {
        printRow({ std::to_string(order.getId()), order.getCustomer(), order.getPhone(),
                   order.getProduct(), priceText(order.getPrice()), order.getStatus(),
                   order.getDateAdded() }, ORDER_WIDTHS);
    }


    Application::Application()
        : usersFile("data/users.txt"), ordersFile("data/orders.txt"),
          reportsFile("data/reports.txt") {
        OrderFile::load(ordersFile, orders);
        loadUsers();
        if (users.empty()) createDefaultAdmin();
    }

    void Application::loadUsers() {
        std::ifstream file(usersFile.c_str());
        if (!file.is_open()) return;

        std::string line;
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string idText, login, hash, name, role;
            if (!std::getline(ss, idText, '|')) continue;
            if (!std::getline(ss, login, '|')) continue;
            if (!std::getline(ss, hash, '|')) continue;
            if (!std::getline(ss, name, '|')) continue;
            if (!std::getline(ss, role)) continue;

            try {
                int id = std::stoi(idText);
                if (role == "administrator")
                    users.push_back(std::shared_ptr<User>(new Administrator(id, login, hash, name)));
                else if (role == "senior_operator")
                    users.push_back(std::shared_ptr<User>(new SeniorOperator(id, login, hash, name)));
                else
                    users.push_back(std::shared_ptr<User>(new Operator(id, login, hash, name)));
            } catch (...) {
                continue;
            }
        }
        if (file.bad()) throw FileException("ошибка чтения файла пользователей");
    }

    void Application::saveUsers() const {
        std::ofstream file(usersFile.c_str());
        if (!file.is_open()) throw FileException("не удалось сохранить пользователей");

        for (const std::shared_ptr<User>& user : users) {
            const Employee* employee = dynamic_cast<const Employee*>(user.get());
            std::string name = employee ? cleanField(employee->getFullName()) : "";
            file << user->getId() << '|' << cleanField(user->getLogin()) << '|'
                 << user->getPasswordHash() << '|' << name << '|' << user->getRole() << '\n';
        }
        if (!file.good()) throw FileException("ошибка записи пользователей");
    }

    void Application::createDefaultAdmin() {
        users.push_back(std::shared_ptr<User>(
            new Administrator(1, "admin", hashPassword("admin123"), "главный администратор")));
        saveUsers();
    }

    int Application::nextOrderId() const {
        int maxId = 0;
        for (const Order& order : orders.getAll()) if (order.getId() > maxId) maxId = order.getId();
        return maxId + 1;
    }

    int Application::nextUserId() const {
        int maxId = 0;
        for (const std::shared_ptr<User>& user : users) if (user->getId() > maxId) maxId = user->getId();
        return maxId + 1;
    }

    bool Application::authorize() {
        std::cout << "\nвход в систему\n";
        std::string login = readLine("логин: ");
        std::transform(login.begin(), login.end(), login.begin(),
            [](unsigned char c) { return std::tolower(c); });
        std::string password = readLine("пароль: ");
        for (const std::shared_ptr<User>& user : users) {
            if (user->getLogin() == login && user->checkPassword(password)) {
                currentUser = user;
                std::cout << "\nавторизация выполнена. роль: " << user->getRole() << "\n";
                user->showPermissions();
                return true;
            }
        }
        throw AuthorizationException("неверный логин или пароль");
    }

    void Application::showOrders() const {
        std::cout << "\nсписок заказов\n";
        if (orders.empty()) { std::cout << "заказов пока нет\n"; return; }
        printOrdersHeader();
        for (const Order& order : orders.getAll()) printOrderRow(order);
    }

    void Application::addOrder() {
        std::cout << "\nдобавление заказа\n";
        std::string customer = cleanField(readLine("фио клиента: "));
        std::string phone = cleanField(readLine("номер телефона: "));
        std::string product = cleanField(readLine("наименование товара: "));
        double price = readDouble("стоимость заказа: ", 0.0, 999999.9);
        orders.add(Order(nextOrderId(), customer, phone, product, price, "ожидает выдачи", currentDateTime()));
        OrderFile::save(ordersFile, orders);
        std::cout << "\nзаказ успешно добавлен\n";
    }

    void Application::editOrder() {
        int id = readInt("введите id заказа: ", 1, 1000000000);
        Order* order = orders.findById(id);
        if (!order) { std::cout << "\nзаказ не найден\n"; return; }

        while (true) {
            std::cout << "\nредактирование заказа №" << id << "\n"
                      << "1. изменить фио клиента\n"
                      << "2. изменить телефон\n"
                      << "3. изменить товар\n"
                      << "4. изменить стоимость\n"
                      << "5. изменить статус\n"
                      << "0. завершить редактирование\n";
            int choice = readInt("выберите поле: ", 0, 5);
            if (choice == 0) break;
            if (choice == 1) order->setCustomer(cleanField(readLine("новое фио: ")));
            else if (choice == 2) order->setPhone(cleanField(readLine("новый телефон: ")));
            else if (choice == 3) order->setProduct(cleanField(readLine("новое наименование товара: ")));
            else if (choice == 4) order->setPrice(readDouble("новая стоимость: ", 0.0, 999999.9));
            else if (choice == 5) {
                std::cout << "1. ожидает выдачи\n2. выдан\n3. возвращен\n";
                int status = readInt("выберите статус: ", 1, 3);
                if (status == 1) order->setStatus("ожидает выдачи");
                else if (status == 2) order->setStatus("выдан");
                else order->setStatus("возвращен");
            }
        }
        OrderFile::save(ordersFile, orders);
        std::cout << "\nизменения сохранены\n";
    }

    void Application::deleteOrder() {
        int id = readInt("введите id заказа для удаления: ", 1, 1000000000);
        Order* order = orders.findById(id);

        if (!order) { std::cout << "\nзаказ не найден\n"; return; }
        if (readYesNo("удалить выбранный заказ?")) {
            orders.removeById(id);
            OrderFile::save(ordersFile, orders);
            std::cout << "\nзаказ удален\n";
        }
    }

    void Application::searchOrders() const {
        std::string query = readLine("введите id, фио, телефон или товар для поиска: ");
        bool found = false;
        for (const Order& order : orders.getAll()) {
            std::ostringstream idText;
            idText << order.getId();
            if (idText.str() == query || order.getCustomer().find(query) != std::string::npos ||
                order.getPhone().find(query) != std::string::npos ||
                order.getProduct().find(query) != std::string::npos) {
                std::string query = readLine("введите id, фио, телефон или товар для поиска: ");
                if (query.empty()) { std::cout << "\nзапрос не может быть пустым\n"; return; }
                found = true;
                if (!found) printOrdersHeader();
                printOrderRow(order);
                found = true;
            }
        }
        if (!found) std::cout << "\nсовпадений не найдено\n";
    }

    void Application::sortOrders() {
        std::cout << "\nсортировка заказов\n"
            << "1. по id\n"
            << "2. по фио клиента\n"
            << "3. по стоимости\n";

        int choice = readInt("выберите сортировку: ", 1, 3);

        // создаем временную копию основного хранилища
        Storage<Order> sortedOrders = orders;

        if (choice == 1) {
            sortedOrders.sortBy([](const Order& a, const Order& b) {
                return a.getId() < b.getId();
                });
        }
        else if (choice == 2) {
            sortedOrders.sortBy([](const Order& a, const Order& b) {
                return a.getCustomer() < b.getCustomer();
                });
        }
        else {
            sortedOrders.sortBy([](const Order& a, const Order& b) {
                return a.getPrice() < b.getPrice();
                });
        }

        std::cout << "\nотсортированный список заказов\n";

        if (sortedOrders.empty()) {
            std::cout << "заказов пока нет\n";
            return;
        }

        printOrdersHeader();

        for (const Order& order : sortedOrders.getAll()) {
            printOrderRow(order);
        }
    }

    void Application::filterOrders() const {
        std::cout << "\nфильтрация заказов\n"
            << "1. ожидают выдачи\n"
            << "2. выданы\n"
            << "3. возвращены\n";

        int choice = readInt("выберите статус: ", 1, 3);

        std::string status = choice == 1 ? "ожидает выдачи" :
            (choice == 2 ? "выдан" : "возвращен");

        bool found = false;

        for (const Order& order : orders.getAll()) {

            if (order.getStatus() == status) {

                if (!found) {
                    printOrdersHeader();
                }

                printOrderRow(order);
                found = true;
            }
        }

        if (!found) {
            std::cout << "\nзаказы с таким статусом отсутствуют\n";
        }
    }

    void Application::issueOrder() {
        int id = readInt("введите id заказа: ", 1, 1000000000);

        Order* order = orders.findById(id);

        if (!order) {
            std::cout << "\nзаказ не найден\n";
            return;
        }

        printOrdersHeader();
        printOrderRow(*order);

        std::cout << "\nвыберите действие:\n"
            << "1. выдать заказ\n"
            << "2. оформить возврат\n"
            << "0. отменить\n";

        int choice = readInt("ваш выбор: ", 0, 2);

        if (choice == 0) {
            std::cout << "\nоперация отменена\n";
            return;
        }

        if (choice == 1) {
            if (order->getStatus() != "ожидает выдачи") {
                std::cout << "\nнельзя выдать заказ: текущий статус - "
                    << order->getStatus() << "\n";
                return;
            }

            if (readYesNo("подтвердить выдачу заказа?")) {
                order->setStatus("выдан");
                OrderFile::save(ordersFile, orders);
                std::cout << "\nзаказ успешно выдан\n";
            }
        }
        else if (choice == 2) {
            if (order->getStatus() != "выдан") {
                std::cout << "\nнельзя оформить возврат: заказ еще не выдан\n";
                return;
            }

            if (readYesNo("подтвердить возврат заказа?")) {
                order->setStatus("возвращен");
                OrderFile::save(ordersFile, orders);
                std::cout << "\nвозврат заказа успешно оформлен\n";
            }
        }
    }

    void Application::makeReport() const {
        int total = static_cast<int>(orders.size());
        int issued = 0;
        int waiting = 0;
        int returned = 0;
        double sum = 0.0;

        for (const Order& order : orders.getAll()) {
            sum += order.getPrice();

            if (order.getStatus() == "выдан") {
                ++issued;
            }
            else if (order.getStatus() == "ожидает выдачи") {
                ++waiting;
            }
            else if (order.getStatus() == "возвращен") {
                ++returned;
            }
        }

        std::string reportDate = currentDateTime();
        std::ostringstream out;

        out << "\n";
        out << "============================================================\n";
        out << "                  отчет по деятельности пвз\n";
        out << "============================================================\n";

        out << " дата формирования: " << reportDate << "\n";
        out << "------------------------------------------------------------\n";

        out << " показатель                    | значение\n";
        out << "------------------------------------------------------------\n";

        out << " всего заказов                 | " << total << "\n";
        out << " ожидают выдачи                | " << waiting << "\n";
        out << " выдано                        | " << issued << "\n";
        out << " возвращено                    | " << returned << "\n";

        out << "------------------------------------------------------------\n";

        out << " суммарная стоимость заказов   | "
            << std::fixed << std::setprecision(2) << sum << "\n";

        out << "============================================================\n";

        std::string reportText = out.str();

  
        std::cout << reportText;


        std::ofstream report(reportsFile.c_str(), std::ios::app);

        if (!report.is_open()) {
            throw FileException("не удалось открыть файл отчетов");
        }

        // записываем отчет в файл
        report << reportText << "\n";

        if (!report.good()) {
            throw FileException("ошибка записи отчета");
        }
    }

    void Application::registerUser() {
        std::cout << "\nрегистрация сотрудника\n";
        std::string login = readLine("новый логин: ");
        if (login.empty() || login.find('|') != std::string::npos) {
            std::cout << "\nлогин не может быть пустым или содержать символ |\n"; return;
        }
        for (const std::shared_ptr<User>& user : users) {
            if (user->getLogin() == login) { std::cout << "\nтакой логин уже существует\n"; return; }
        }
        std::string password = readLine("пароль: ");
        if (password.size() < 4) { std::cout << "\nпароль должен содержать не менее 4 символов\n"; return; }
        std::string name = cleanField(readLine("фио сотрудника: "));
        std::cout << "1. оператор\n2. старший оператор\n";
        int role = readInt("выберите роль: ", 1, 2);
        if (role == 1)
            users.push_back(std::shared_ptr<User>(new Operator(nextUserId(), login, hashPassword(password), name)));
        else
            users.push_back(std::shared_ptr<User>(new SeniorOperator(nextUserId(), login, hashPassword(password), name)));
        saveUsers();
        std::cout << "\nучетная запись создана\n";
    }

    void Application::showUsers() const {
        std::cout << "\nсписок пользователей\n";
        printRow({ "id", "логин", "фио", "роль" }, USER_WIDTHS);
        printLine(USER_WIDTHS);
        for (const std::shared_ptr<User>& user : users) {
            const Employee* employee = dynamic_cast<const Employee*>(user.get());
            printRow({ std::to_string(user->getId()), user->getLogin(),
                       employee ? employee->getFullName() : std::string(), user->getRole() }, USER_WIDTHS);
        }
    }

    void Application::deleteUser() {
        int id = readInt("введите id пользователя: ", 1, 1000000000);
        for (std::vector<std::shared_ptr<User> >::iterator it = users.begin(); it != users.end(); ++it) {
            if ((*it)->getId() == id) {
                if ((*it)->getRole() == "administrator") {
                    std::cout << "\nнельзя удалить учетную запись администратора\n"; return;
                }
                if (readYesNo("удалить пользователя?")) {
                    users.erase(it);
                    saveUsers();
                    std::cout << "\nпользователь удален\n";
                }
                return;
            }
        }
        std::cout << "\nпользователь не найден\n";
    }

    void Application::operatorMenu() {
        bool exit = false;
        while (!exit) {
            std::cout << "\nменю оператора\n"
                      << "1. просмотр заказов\n"
                      << "2. добавление заказа\n"
                      << "3. редактирование заказа\n"
                      << "4. поиск заказа\n"
                      << "5. сортировка заказов\n"
                      << "6. фильтрация заказов\n"
                      << "7. выдача заказа\n"
                      << "0. выход из учетной записи\n";
            int choice = readInt("выберите действие: ", 0, 8);
            try {
                switch (choice) {
                case 1: showOrders(); break;
                case 2: addOrder(); break;
                case 3: editOrder(); break;
                case 4: searchOrders(); break;
                case 5: sortOrders(); break;
                case 6: filterOrders(); break;
                case 7: issueOrder(); break;
                case 0: exit = true; break;
                }
            } catch (const pvzException& error) { std::cout << "\nошибка: " << error.what() << '\n'; }
          
        }
    }

    void Application::adminMenu() {
        bool exit = false;
        while (!exit) {
            std::cout << "\nменю администратора\n"
                      << "1. просмотр заказов\n"
                      << "2. добавление заказа\n"
                      << "3. редактирование заказа\n"
                      << "4. удаление заказа\n"
                      << "5. поиск заказа\n"
                      << "6. сортировка заказов\n"
                      << "7. фильтрация заказов\n"
                      << "8. выдача заказа\n"
                      << "9. отчет\n"
                      << "10. регистрация сотрудника\n"
                      << "11. просмотр пользователей\n"
                      << "12. удаление пользователя\n"
                      << "0. выход из учетной записи\n";
            int choice = readInt("выберите действие: ", 0, 12);
            try {
                switch (choice) {
                case 1: showOrders(); break;
                case 2: addOrder(); break;
                case 3: editOrder(); break;
                case 4: deleteOrder(); break;
                case 5: searchOrders(); break;
                case 6: sortOrders(); break;
                case 7: filterOrders(); break;
                case 8: issueOrder(); break;
                case 9: makeReport(); break;
                case 10: registerUser(); break;
                case 11: showUsers(); break;
                case 12: deleteUser(); break;
                case 0: exit = true; break;
                }
            } catch (const pvzException& error) { std::cout << "\nошибка: " << error.what() << '\n'; }
            
        }
    }

    void Application::seniorOperatorMenu() {

        bool exit = false;

        while (!exit) {

            std::cout << "\nменю старшего оператора\n"
                << "1. просмотр заказов\n"
                << "2. добавление заказа\n"
                << "3. редактирование заказа\n"
                << "4. удаление заказа\n"
                << "5. поиск заказа\n"
                << "6. сортировка заказов\n"
                << "7. фильтрация заказов\n"
                << "8. выдача заказа\n"
                << "9. формирование отчета\n"
                << "0. выход из учетной записи\n";

            int choice = readInt("выберите действие: ", 0, 9);

            try {

                switch (choice) {

                case 1:
                    showOrders();
                    break;

                case 2:
                    addOrder();
                    break;

                case 3:
                    editOrder();
                    break;

                case 4:
                    deleteOrder();
                    break;

                case 5:
                    searchOrders();
                    break;

                case 6:
                    sortOrders();
                    break;

                case 7:
                    filterOrders();
                    break;

                case 8:
                    issueOrder();
                    break;

                case 9:
                    makeReport();
                    break;

                case 0:
                    exit = true;
                    break;

                }

            }
            catch (const pvzException& error) {

                std::cout << "\nошибка: " << error.what() << '\n';

            }

        }
    }

    void Application::run() {
        bool running = true;
        while (running) {
            std::cout << "\nсистема учета деятельности пункта выдачи заказов\n"
                      << "1. авторизация\n"
                      << "0. завершение работы\n";
            int choice = readInt("выберите действие: ", 0, 1);
            if (choice == 0) { running = false; continue; }

            try {
                if (authorize()) {

                    clearConsole();

                    if (currentUser->getRole() == "administrator")
                        adminMenu();

                    else if (currentUser->getRole() == "senior_operator")
                        seniorOperatorMenu();

                    else
                        operatorMenu();

                }
            } catch (const AuthorizationException& error) {
                std::cout << "\n" << error.what() << "\n";
                
            } catch (const pvzException& error) {
                std::cout << "\nошибка: " << error.what() << "\n";
               
            }
            currentUser.reset();
        }
        std::cout << "\nработа программы завершена\n";
    }
}
