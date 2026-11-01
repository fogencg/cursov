#pragma once
#include <string>
#include <iostream>
#include <memory>

namespace pvz {
    class User {
    protected:
        int id;
        std::string login;
        std::string passwordHash;

    public:
        User(int id, const std::string& login, const std::string& passwordHash);
        virtual ~User();

        int getId() const;
        std::string getLogin() const;
        std::string getPasswordHash() const;
        bool checkPassword(const std::string& password) const;

        virtual std::string getRole() const = 0;
        virtual void showPermissions() const = 0;
        virtual std::unique_ptr<User> clone() const = 0;

        static int getCreatedCount();

    private:
        static int createdCount;
    };

    class Employee : public User {
    protected:
        std::string fullName;

    public:
        Employee(int id, const std::string& login, const std::string& passwordHash,
            const std::string& fullName);
        std::string getFullName() const;
        virtual void performWork() const;
    };

    class Operator : public Employee {
    public:
        Operator(int id, const std::string& login, const std::string& passwordHash,
            const std::string& fullName);
        std::string getRole() const override;
        void showPermissions() const override;
        void performWork() const override;
        std::unique_ptr<User> clone() const override;
    };

    // четвертый уровень цепочки наследования: User -> Employee -> Operator -> SeniorOperator
    class SeniorOperator : public Operator {
    public:
        SeniorOperator(int id, const std::string& login, const std::string& passwordHash,
            const std::string& fullName);
        std::string getRole() const override;
        void showPermissions() const override;
        void performWork() const override;
        std::unique_ptr<User> clone() const override;
    };

    class Administrator : public Employee {
    public:
        Administrator(int id, const std::string& login, const std::string& passwordHash,
            const std::string& fullName);
        std::string getRole() const override;
        void showPermissions() const override;
        void performWork() const override;
        std::unique_ptr<User> clone() const override;
    };

    std::ostream& operator<<(std::ostream& out, const User& user);
}
