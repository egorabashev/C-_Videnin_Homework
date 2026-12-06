// Copy-and-swap: копирующий operator= создаёт копию и обменивает с ней буфер.
// Move-and-swap: перемещающий operator= забирает буфер в локальный объект
// и обменивается с ним. В обоих случаях локальный объект удаляет старый буфер.
// При copy a a и move a a содержимое a сохраняется. При обычном move b a
// источник a становится пустым, и в него можно снова писать.
#include <cstddef>
#include <cstring>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unordered_map>
#include <utility>
class Draft {
public:
    Draft() = default;
    ~Draft() {
        delete[] data_;
    }
    Draft(const Draft& other) {
        if (other.size_ != 0) {
            data_ = new char[other.size_];
            std::memcpy(data_, other.data_, other.size_);
            size_ = capacity_ = other.size_;
        }
    } 
    Draft& operator=(const Draft& other) {
        Draft copy(other);
        swap(copy);
        return *this;
    }
    Draft(Draft&& other) noexcept {
        swap(other);
    }
    Draft& operator=(Draft&& other) noexcept {
        Draft moved(std::move(other));
        swap(moved);
        return *this;
    }
    void append(const std::string& text) {
        if (text.empty()) {
            return;
        }
        constexpr auto maxSize = std::numeric_limits<std::size_t>::max();
        if (text.size() > maxSize - size_) {
            throw std::length_error("draft is too long");
        }
        const std::size_t newSize = size_ + text.size();
        if (newSize > capacity_) {
            std::size_t newCapacity = newSize;
            if (capacity_ <= maxSize / 2 && capacity_ * 2 > newSize) {
                newCapacity = capacity_ * 2;
            }
            char* newData = new char[newCapacity];
            if (size_ != 0) {
                std::memcpy(newData, data_, size_);
            }
            delete[] data_;
            data_ = newData;
            capacity_ = newCapacity;
        }
        std::memcpy(data_ + size_, text.data(), text.size());
        size_ = newSize;
    }
    void clear() noexcept {
        size_ = 0;
    }
    friend std::ostream& operator<<(std::ostream& out, const Draft& draft) {
        if (draft.size_ == 0) {
            return out << "(empty)";
        }
        return out << std::string_view(draft.data_, draft.size_);
    }
private:
    void swap(Draft& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }
    char* data_ = nullptr;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;
};
int main() {
    std::unordered_map<std::string, Draft> drafts;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command, name, argument, extra;
        input >> command;
        if (command == "quit" && !(input >> extra)) {
            break;
        }
        if (!(input >> name)) {
            std::cout << "error\n";
            continue;
        }
        if (command == "new" && !(input >> extra)) {
            drafts[name].clear();
            continue;
        }
        auto destination = drafts.find(name);
        if (destination == drafts.end()) {
            std::cout << "error\n";
            continue;
        }
        if (command == "show" && !(input >> extra)) {
            std::cout << destination->second << '\n';
            continue;
        }
        if (input >> argument && !(input >> extra)) {
            if (command == "append") {
                destination->second.append(argument);
                continue;
            }
            auto source = drafts.find(argument);
            if (source != drafts.end()) {
                if (command == "copy") {
                    destination->second = source->second;
                    continue;
                }
                if (command == "move") {
                    destination->second = std::move(source->second);
                    continue;
                }
            }
        }
        std::cout << "error\n";
    }
}
