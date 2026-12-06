// Concept PairElement требует, чтобы const-значения можно было вывести в
// std::ostream и сравнить через == с результатом, приводимым к bool.
// Например, Pair<std::vector<int>, int> не компилируется: vector нельзя
// вывести в std::ostream через operator<<.
//
// Дополнение: метод swapped() возвращает Pair со значениями и типами
// в обратном порядке. Например, (Ivanov, 239) превращается в (239, Ivanov).
#include <concepts>
#include <cstddef>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>
template <typename T>
concept PairElement = requires(std::ostream& out, const T& a, const T& b) {
    { out << a } -> std::same_as<std::ostream&>;
    { a == b } -> std::convertible_to<bool>;
};
template <PairElement First, PairElement Second>
class Pair {
public:
    First first;
    Second second;
    Pair(First first, Second second)
        : first(std::move(first)), second(std::move(second)) {}

    bool operator==(const Pair& other) const {
        return static_cast<bool>(first == other.first) &&
               static_cast<bool>(second == other.second);
    }
    friend std::ostream& operator<<(std::ostream& out, const Pair& pair) {
        return out << '(' << pair.first << ", " << pair.second << ')';
    }
    Pair<Second, First> swapped() const
        requires std::copy_constructible<First> && std::copy_constructible<Second>
    {
        return {second, first};
    }
};
template <typename Entry>
void printJournal(const std::vector<Entry>& journal) {
    for (std::size_t i = 0; i < journal.size(); ++i) {
        if (i > 0) {
            std::cout << ' ';
        }
        std::cout << journal[i];
    }
    std::cout << '\n';
}
template <typename Entry>
void compareEntries(const std::vector<Entry>& journal, std::size_t i, std::size_t j) {
    if (i >= journal.size() || j >= journal.size()) {
        std::cout << "error\n";
        return;
    }
    std::cout << (journal[i] == journal[j] ? "equal" : "not equal") << '\n';
}
void findRoom(const std::vector<Pair<std::string, int>>& rooms, const std::string& name) {
    for (const auto& entry : rooms) {
        if (entry.first == name) {
            std::cout << entry << '\n';
            return;
        }
    }
    std::cout << "error\n";
}
int main() {
    std::vector<Pair<std::string, int>> rooms;
    std::vector<Pair<int, std::string>> courses;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command;
        std::string journal;
        std::string extra;
        input >> command;
        if (command == "quit") {
            if (!(input >> extra)) {
                break;
            }
        } else if (command == "put" && input >> journal) {
            if (journal == "room") {
                std::string name;
                int audience;
                if (input >> name >> audience && !(input >> extra)) {
                    rooms.emplace_back(name, audience);
                    continue;
                }
            } else if (journal == "course") {
                int slot;
                std::string title;
                if (input >> slot && (input.peek() == ' ' || input.peek() == '\t') &&
                    std::getline(input >> std::ws, title)) {
                    title.erase(title.find_last_not_of(" \t\r") + 1);
                    courses.emplace_back(slot, title);
                    continue;
                }
            }
        } else if (command == "print" && input >> journal && !(input >> extra)) {
            if (journal == "room") {
                printJournal(rooms);
                continue;
            }
            if (journal == "course") {
                printJournal(courses);
                continue;
            }
        } else if (command == "find") {
            std::string name;
            if (input >> journal >> name && journal == "room" && !(input >> extra)) {
                findRoom(rooms, name);
                continue;
            }
        } else if (command == "eq") {
            int i, j;
            if (input >> journal >> i >> j && i >= 0 && j >= 0 && !(input >> extra)) {
                if (journal == "room") {
                    compareEntries(rooms, i, j);
                    continue;
                }
                if (journal == "course") {
                    compareEntries(courses, i, j);
                    continue;
                }
            }
        }
        std::cout << "error\n";
    }
}
