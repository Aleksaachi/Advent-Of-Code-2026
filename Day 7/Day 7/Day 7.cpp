#include <iostream>
#include <vector>
#include <fstream>
#include <unordered_map>
#include <stack>

std::vector<std::vector<char>> getInput() {
    std::fstream file("input.txt");
    std::vector<std::vector<char>> input = std::vector<std::vector<char>>();
    char c;
    int line = 0;
    while (file.get(c)) {
        if (line == input.size()) input.push_back(std::vector<char>());
        if (c == '\n' || c == '\r') line++;
        else input[line].push_back(c);
    }
    return input;
}

std::string getLocationName(const std::vector<char>& vector, std::vector<char>::iterator from) {
    std::string string = "";

    for (; from != vector.end() && *from != ' '; from++) {
        string += *from;
    }

    return string;
}

std::vector<char> getStringAtLocation(std::vector<std::vector<char>> input, std::string string) {
    for (auto it = input.begin(); it != input.end(); it++) {
        if (getLocationName((*it), (*it).begin()) == string) {
            return *it;
        }
    }
}
int getIntAtIterator(const std::vector<char>& vector, std::vector<char>::iterator it) {
    int n = 0;
    for (; it != vector.end() && *it != ',' && *it != ' '; it++) {
        n *= 10;
        n += *it - '0';
    }
    return n;
}

int getIndexOfString(std::vector<std::vector<char>>& input, std::vector<char>& string) {
    for (size_t i = 0; i < input.size(); i++) {
        if (input[i] == string) return i;
    }
}

using map = std::unordered_map<std::string, std::pair<int, int>>;
map getAllPositions(std::vector<std::vector<char>> input) {
    size_t inputSize = input.size();
    map output = map();
    std::stack<std::string> resolveStack = std::stack<std::string>();
    resolveStack.push("SHOVEL");

    while (!resolveStack.empty()) {
        std::string location = resolveStack.top();
        resolveStack.pop();

        std::vector<char> vector = getStringAtLocation(input, location);
        auto it = vector.begin() + location.size() + 4;
                
        if (*it == 'a') { // S is >a<t X,Y 
            it += 3;
            int x = getIntAtIterator(vector, it);
            for (auto it2 = it; *it2 != ','; it2++) {
                it++;
            }
            int y = getIntAtIterator(vector, it + 1);
            output.insert({ location, {x, y} });
            input.erase(input.begin() + getIndexOfString(input, vector));
        }
        else if (*it == 'b') { // S is between A and B 
            for (auto it2 = it; *it2 != 'n'; it2++) {
                it++;
            }
            std::string first = getLocationName(vector, it+2);

            for (auto it2 = it; *it2 != 'd'; it2++) {
                it++;
            }
            std::string second = getLocationName(vector, it+2);

            if (output.find(first) != output.end()) {
                if (output.find(second) != output.end()) {
                    std::pair<int, int> firstPosition = output.at(first);
                    std::pair<int, int> secondPosition = output.at(second);
                    output.insert({ location, {(firstPosition.first + secondPosition.first)/2, (firstPosition.second + secondPosition.second) / 2} });
                    input.erase(input.begin() + getIndexOfString(input, vector));
                }
                else {
                    resolveStack.push(location);
                    resolveStack.push(second);
                }
            }
            else {
                resolveStack.push(location);
                resolveStack.push(first);
                if (output.find(second) == output.end()) resolveStack.push(second);
            }
        }
        else {
            int x = getIntAtIterator(vector, it+1);
            if (*it == '-') x *= -1;
            for (auto it2 = it; *it2 != ','; it2++) {
                it++;
            }

            int y = getIntAtIterator(vector, it + 2);
            if (*(it+1) == '-') y *= -1;

            for (auto it2 = it; *it2 != 'f'; it2++) {
                it++;
            }

            std::string otherLocation = getLocationName(vector, it+5);
            if (output.find(otherLocation) != output.end()) {
                std::pair<int, int> otherPosition = output.at(otherLocation);
                output.insert({ location, {otherPosition.first + x, otherPosition.second + y} });
                input.erase(input.begin() + getIndexOfString(input, vector));
            }
            else {
                resolveStack.push(location);
                resolveStack.push(otherLocation);
            }
        }
    }

    return output;
}



int main() {
    std::vector<std::vector<char>> input = getInput();
    map allPositions = getAllPositions(input);

    auto pair = allPositions["SHOVEL"];
    std::cout << "Shovel: " << pair.first << "," << pair.second;

    return 0;
}

