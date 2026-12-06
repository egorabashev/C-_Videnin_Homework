// Команда avg выводит средний балл всех записей.
// Если журнал пуст, avg выбрасывает StateError.
//
// Пример ввода для avg:
// add 1 8
// add 2 9
// avg
// stop
// Вывод: Average score: 8.5
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>
struct Record {
    int id;
    int score;
};
struct LabError : std::runtime_error {
    using std::runtime_error::runtime_error;
}; 
struct ParseError : LabError {
    using LabError::LabError;
};
struct RangeError : LabError {
    using LabError::LabError;
};
struct StateError : LabError {
    using LabError::LabError;
};
void add(int id, int score, std::vector<Record>& records) {
    if (score < 0 || score > 10) {
        throw RangeError("score out of range");
    }
    records.push_back({id, score});
}
void undo(std::vector<Record>& records) {
    if (records.empty()) {
        throw StateError("nothing to undo");
    }
    records.pop_back();
}
void list(const std::vector<Record>& records) {
    if (records.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    bool first = true;
    for (const Record& record : records) {
        if (!first) {
            std::cout << ' ';
        }
        std::cout << record.id << ':' << record.score;
        first = false;
    }
    std::cout << '\n';
}
void avg(const std::vector<Record>& records) {
    if (records.empty()) {
        throw StateError("no records to calculate average");
    }
    double totalScore = 0;
    for (const Record& record : records) {
        totalScore += record.score;
    }
    std::cout << "Average score: " << totalScore / records.size() << '\n';
}
int main() {
    std::vector<Record> records;
    std::string line;
    while (std::getline(std::cin, line)) {
        try {
            std::istringstream input(line);
            std::string command;
            input >> command;
            if (command == "add") {
                int id, score;
                if (!(input >> id >> score)) {
                    throw ParseError("expected two integers after add");
                }
                std::string extra;
                if (input >> extra) {
                    throw ParseError("unexpected argument after score");
                }
                add(id, score, records);
            } else if (command == "undo" || command == "list" ||
                       command == "avg" || command == "stop") {
                std::string extra;
                if (input >> extra) {
                    throw ParseError(command + " takes no arguments");
                }
                if (command == "undo") {
                    undo(records);
                } else if (command == "list") {
                    list(records);
                } else if (command == "avg") {
                    avg(records);
                } else {
                    break;
                }
            } else {
                throw ParseError("unknown command");
            }
        } catch (const LabError& error) {
            std::cout << "error: " << error.what() << '\n';
        }
    }
    return 0;
}
