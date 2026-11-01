#pragma once
#include <stdexcept>
#include <string>

namespace pvz {
    class pvzException : public std::runtime_error {
    public:
        explicit pvzException(const std::string& message) : std::runtime_error(message) {}
    };

    class FileException : public pvzException {
    public:
        explicit FileException(const std::string& message) : pvzException(message) {}
    };

    class DataException : public pvzException {
    public:
        explicit DataException(const std::string& message) : pvzException(message) {}
    };

    class AuthorizationException : public pvzException {
    public:
        explicit AuthorizationException(const std::string& message) : pvzException(message) {}
    };
}
