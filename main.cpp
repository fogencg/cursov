#include "application.h"
#include "exceptions.h"
#include <iostream>
#include <windows.h>

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    try {
        pvz::Application application;
        application.run();
    }
    catch (const pvz::pvzException& error) {
        std::cout << "\nкритическая ошибка: " << error.what() << '\n';
        return 1;
    }
    catch (...) {
        std::cout << "\nнепредвиденная ошибка программы\n";
        return 1;
    }

    return 0;
}
