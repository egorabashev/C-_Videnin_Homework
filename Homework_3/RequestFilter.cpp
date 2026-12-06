// Дополнительная команда filter_priority k оставляет заявки с priority >= k.
// Порог k захватывается лямбдой по значению.
#include <algorithm>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
struct Request {
    int id;
    int course;
    int priority;
};
struct IsCourse {
    int course;

    bool operator()(const Request& request) const {
        return request.course == course;
    }
};
void filterRequests(std::vector<Request>& requests,
                    const std::function<bool(const Request&)>& keep) {
    auto firstRemoved = std::remove_if(requests.begin(), requests.end(), std::not_fn(keep));
    requests.erase(firstRemoved, requests.end());
}
void printRequests(const std::vector<Request>& requests) {
    if (requests.empty()) {
        std::cout << "(empty)\n";
        return;
    }
    bool first = true;
    for (const Request& request : requests) {
        if (!first) {
            std::cout << ' ';
        }
        std::cout << request.id << ':' << request.course << ':' << request.priority;
        first = false;
    }
    std::cout << '\n';
}
int main() {
    std::vector<Request> requests;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::istringstream input(line);
        std::string command, extra;
        input >> command;
        if (command == "add") {
            Request request{};
            if (input >> request.id >> request.course >> request.priority && !(input >> extra)) {
                requests.push_back(request);
                continue;
            }
        } else if (command == "print" && !(input >> extra)) {
            printRequests(requests);
            continue;
        } else if (command == "filter_course") {
            int course;
            if (input >> course && !(input >> extra)) {
                filterRequests(requests, IsCourse{course});
                continue;
            }
        } else if (command == "filter_priority") {
            int threshold;
            if (input >> threshold && !(input >> extra)) {
                filterRequests(requests, [threshold](const Request& request) {
                    return request.priority >= threshold;
                });
                continue;
            }
        } else if (command == "sort_priority" && !(input >> extra)) {
            std::stable_sort(requests.begin(), requests.end(),
                             [](const Request& left, const Request& right) {
                                 return left.priority > right.priority;
                             });
            continue;
        } else if (command == "quit" && !(input >> extra)) {
            break;
        }
        std::cout << "error\n";
    }
}
