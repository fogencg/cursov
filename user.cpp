#include "user.h"
#include "utils.h"

namespace pvz {
    int User::createdCount = 0;

    User::User(int userId, const std::string& userLogin, const std::string& hash)
        : id(userId), login(userLogin), passwordHash(hash) {
        ++createdCount;
    }

    User::~User() {}
    int User::getId() const { return id; }
    std::string User::getLogin() const { return login; }

    std::string User::getPasswordHash() const { return passwordHash; }

    bool User::checkPassword(const std::string& password) const {
        return passwordHash == hashPassword(password);
    }
    int User::getCreatedCount() { return createdCount; }

    Employee::Employee(int userId, const std::string& userLogin, const std::string& hash,
        const std::string& name)
        : User(userId, userLogin, hash), fullName(name) {}

    std::string Employee::getFullName() const { return fullName; }
    void Employee::performWork() const { std::cout << "сотрудник выполняет рабочие обязанности\n"; }

    Operator::Operator(int userId, const std::string& userLogin, const std::string& hash,
        const std::string& name)
        : Employee(userId, userLogin, hash, name) {}

    std::string Operator::getRole() const { return "operator"; }
    void Operator::showPermissions() const {
        std::cout << "доступ: просмотр, добавление, редактирование, поиск, фильтрация и выдача заказов\n";
    }
    void Operator::performWork() const { std::cout << "оператор обслуживает клиентов и выдает заказы\n"; }
    std::unique_ptr<User> Operator::clone() const {
        return std::unique_ptr<User>(new Operator(id, login, passwordHash, fullName));
    }

    SeniorOperator::SeniorOperator(int userId, const std::string& userLogin, const std::string& hash,
        const std::string& name)
        : Operator(userId, userLogin, hash, name) {}

    std::string SeniorOperator::getRole() const { return "senior_operator"; }
    void SeniorOperator::showPermissions() const {
        std::cout << "доступ: все функции оператора и контроль смены\n";
    }
    void SeniorOperator::performWork() const { std::cout << "старший оператор контролирует работу смены\n"; }
    std::unique_ptr<User> SeniorOperator::clone() const {
        return std::unique_ptr<User>(new SeniorOperator(id, login, passwordHash, fullName));
    }

    Administrator::Administrator(int userId, const std::string& userLogin, const std::string& hash,
        const std::string& name)
        : Employee(userId, userLogin, hash, name) {}

    std::string Administrator::getRole() const { return "administrator"; }
    void Administrator::showPermissions() const {
        std::cout << "доступ: управление пользователями и полный контроль заказов\n";
    }
    void Administrator::performWork() const { std::cout << "администратор управляет пунктом выдачи заказов\n"; }
    std::unique_ptr<User> Administrator::clone() const {
        return std::unique_ptr<User>(new Administrator(id, login, passwordHash, fullName));
    }

    std::ostream& operator<<(std::ostream& out, const User& user) {
        out << "id: " << user.getId() << ", логин: " << user.getLogin()
            << ", роль: " << user.getRole();
        return out;
    }
}