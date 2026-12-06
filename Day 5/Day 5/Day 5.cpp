#include <iostream>
#include <vector>
#include <stack>
#include <fstream>
#include <functional>
#include <algorithm>

std::vector<std::vector<char>> getInput() {
    std::fstream file("input.txt");
    std::vector<std::vector<char>> input;;
    char c;
    int line = 0;
    while (file.get(c)) {
        if (line == input.size()) input.push_back(std::vector<char>());
        if (c == ' ') line++;
        else if (c != '[' && c!= ']') input.at(line).push_back(c);
    }
    return input;
}
std::function<int(int)> getFuncAppend(int num) {
    return [num](int a) {
        return  a * 10 + num;
    };
}
std::function<int(int)> getFuncMult(int num) {
    return [num](int a) {
        return  a * num;
    };
}
std::function<int(int)> getFuncDiv(int num) {
    return [num](int a) {
        return  a / num;
    };
}
std::function<int(int)> getFuncOct() {
    return [](int a) {
            int oct = 0;
            std::stack<int> digits;
            while (a > 0) {
                int digit = a % 8;
                digits.push(digit);
                a /= 8;
            }
            while (!digits.empty()) {
                oct = oct * 10 + digits.top();
                digits.pop();
            }
            return oct;
        };
}
std::function<int(int)> getFuncBksp() {
    return [](int a) {
        return a/10;
    };
}
std::function<int(int)> getFuncRep(int num1, int num2) {
    return [num1, num2](int a) {
        int conv = 0, pow = 0;
        std::stack<int> digits;
        if (a == 0 && num1 == 0) return num2;

        while (a != 0) {
            int digit = a % 10;
            a /= 10;

            if (digit == num1) digits.push(num2);
            else               digits.push(digit);

            pow++;
        }
        while (!digits.empty()) {
            conv = conv * 10 + digits.top();
            digits.pop();
        }
        return conv;
    };
}


std::vector<std::function<int(int)>> getLambdas(std::vector<std::vector<char>> input) {
    std::vector<std::function<int(int)>> lambdas;
    for (auto it = input.cbegin(); it != input.cend(); ++it) {
        int inpSize = (*it).size();
        if (inpSize == 1) {
            int num = (*it).at(0) - '0';
            lambdas.push_back(getFuncAppend(num));
        }
        else if (inpSize == 2) {
            int num = (*it).at(1) - '0';
            if ((*it).at(0) == '*') {
                lambdas.push_back(getFuncMult(num));
            }
            else {
                lambdas.push_back(getFuncDiv(num));
            }
        }
        else if (inpSize == 3) {
            lambdas.push_back(getFuncOct());
        }
        else {
            if ((*it).at(0) == 'b') {
                lambdas.push_back(getFuncBksp());
            }
            else {
                int num1 = (*it).at(0) - '0', num2 = (*it).at(3) - '0';
                lambdas.push_back(getFuncRep(num1, num2));
            }
        }
    }
    return lambdas;
}

void tryToInsert(std::vector<int>& vector, int num) {
    if (std::find(vector.begin(), vector.end(), num) == vector.end()) {
        vector.push_back(num);
    }
}

std::vector<int> getResultsOfPermutations(std::vector<std::function<int(int)>> lambdas) {
    std::vector<int> results;
    size_t lambdasSize = lambdas.size();
    for (size_t x = 0; x < lambdasSize; x++) {
        int res1 = lambdas.at(x)(0);
        tryToInsert(results, res1);
        for (size_t y = 0; y < lambdasSize; y++) {
            int res2 = lambdas.at(y)(res1);
            tryToInsert(results, res2);
            for (size_t z = 0; z < lambdasSize; z++) {
                int res3 = lambdas.at(z)(res2);
                tryToInsert(results, res3);
            }
        }
    }
    return results;
}

std::vector<int> getResultsOfAllPermutations(std::vector<std::function<int(int)>> lambdas) {
    std::vector<int> results;
    results.push_back(0);
    int index = 0;
    size_t lambdasSize = lambdas.size();
    while (index != results.size()) {
        for (size_t x = 0; x < lambdasSize; x++) {
            int res = lambdas.at(x)(results.at(index));
            if (res >= 10000) continue;
            tryToInsert(results, res);
        }
        index++;
    }
    return results;
}

int getSum(std::vector<int> input) {
    int sum = 0;
    for (auto it = input.begin(); it != input.end(); ++it) {
        sum += *it;
    }
    return sum;
}

int main()
{
    std::vector<std::vector<char>> input = getInput();

    std::vector<std::function<int(int)>> lambdas = getLambdas(input);

    std::vector<int> results = getResultsOfPermutations(lambdas);

    std::cout << "Result: " << getSum(results) << std::endl;

    std::vector<int> allResults = getResultsOfAllPermutations(lambdas);

    std::cout << "All result: " << getSum(allResults) << std::endl;

    return 0;
}



