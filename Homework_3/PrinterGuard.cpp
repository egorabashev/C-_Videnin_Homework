// Моделируем общий принтер. Его состояние хранится в Printer и доступно
// после уничтожения стража.
// Расширение: printTestPage() печатает тестовую страницу под захватом.
// В аварийном сценарии released появляется перед error, а после catch
// программа проверяет состояние принтера и выводит free.
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
class Printer {
public:
    explicit Printer(std::string name) : name_(std::move(name)) {}

    bool isFree() const noexcept {
        return !busy_;
    }
private:
    friend class PrinterGuard;

    std::string name_;
    bool busy_ = false;
};
class PrinterGuard {
public:
    explicit PrinterGuard(Printer& printer) : printer_(printer) {
        if (!printer_.isFree()) {
            throw std::logic_error("printer is already busy");
        }
        printer_.busy_ = true;
        std::cout << "acquired " << printer_.name_ << '\n';
    }
    ~PrinterGuard() {
        printer_.busy_ = false;
        std::cout << "released " << printer_.name_ << '\n';
    }
    PrinterGuard(const PrinterGuard&) = delete;
    PrinterGuard& operator=(const PrinterGuard&) = delete;

    void use() const {
        if (!printer_.isFree()) {
            std::cout << "using " << printer_.name_ << '\n';
        }
    }
    void printTestPage() const {
        if (!printer_.isFree()) {
            std::cout << "test page printed on " << printer_.name_ << '\n';
        }
    }
private:
    Printer& printer_;
};
int main() {
    Printer printer("lab-printer");
    {
        PrinterGuard guard(printer);
        guard.use();
        guard.printTestPage();
    }
    const bool freeAfterNormal = printer.isFree();
    std::cout << (freeAfterNormal ? "free" : "busy") << '\n';
    try {
        {
            PrinterGuard guard(printer);
            throw std::runtime_error("simulated failure");
        }
    } catch (const std::exception& error) {
        std::cout << "error: " << error.what() << '\n';
    }
    const bool freeAfterFailure = printer.isFree();
    std::cout << (freeAfterFailure ? "free" : "busy") << '\n';

    return freeAfterNormal && freeAfterFailure ? 0 : 1;
}
