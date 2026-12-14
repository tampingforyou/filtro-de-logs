#include <algorithm>
#include <deque>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

struct Stats {
    std::deque<long long> window;
    std::size_t total{}, peak{};
    long long end{};
    void add(long long now) {
        while (!window.empty() && now - window.front() >= 1000) window.pop_front();
        window.push_back(now);
        ++total;
        if (window.size() > peak) {
            peak = window.size();
            end = now;
        }
    }
};

int main(int argc, char** argv) {
    if (argc != 2) return std::cerr << "uso: filtro-de-logs exemplo.txt\n", 1;
    std::ifstream input(argv[1]);
    if (!input) return std::cerr << "nao consegui abrir o arquivo\n", 1;
    std::map<std::string, Stats> groups;
    long long last = 0;
    std::size_t lineNumber = 0;
    for (std::string line; std::getline(input, line);) {
        ++lineNumber;
        std::istringstream row(line);
        long long now{};
        std::string message;
        if (!(row >> now) || now < last || (row.peek() != ' ' && row.peek() != '\t') ||
            !std::getline(row >> std::ws, message))
            return std::cerr << "evento invalido na linha " << lineNumber << '\n', 1;
        groups[message].add(now);
        last = now;
    }
    if (groups.empty() || input.bad()) return std::cerr << "sem eventos para ler\n", 1;
    std::vector<std::string> keys;
    for (const auto& entry : groups) keys.push_back(entry.first);
    std::ranges::stable_sort(keys, [&](const auto& a, const auto& b) {
        const auto& x = groups.at(a);
        const auto& y = groups.at(b);
        return x.peak == y.peak ? x.total > y.total : x.peak > y.peak;
    });
    std::cout << "PICO/s\tTOTAL\tFIM(ms)\tMENSAGEM\n";
    for (const auto& key : keys) {
        const auto& s = groups.at(key);
        std::cout << s.peak << '\t' << s.total << '\t' << s.end << '\t' << key << '\n';
    }
}
