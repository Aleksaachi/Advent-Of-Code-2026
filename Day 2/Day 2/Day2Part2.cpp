#include <iostream>
#include <cstring>
#include <fstream>
#include <vector>

std::vector<char>* getInput() {
    std::ifstream file("input.txt");
    std::vector<char>* input = new std::vector<char>();
    char c;
    while (file >> c) input->push_back(c);
    return input;
}

int toNumber(char in) {
    switch (in) {
    case 'r':
        return 5;
    case 'o':
        return 0;
    case 'y':
        return 1;
    case 'g':
        return 2;
    case 'b':
        return 3;
    default:
        return 4;
    }
}

void getPairs(std::vector<char>* input, std::pair<int, int>* pairs) {
    for (size_t i = 0; i < input->size(); i++) {
        pairs[toNumber(input->at(i))].second++;
    }
}

int getDistance(std::pair<int, int>* pairs) {
    int dist = 0;
    int cur = 5;
    while (pairs[0].second != 0) {
        if (pairs[cur].second != 0) {
            pairs[cur].second--;
            dist += 6;
        }
        else {
            for (size_t i = cur-1; i >= 0; i--) {
                if (pairs[i].second != 0) {
                    dist += 6 - (cur - i);
                    cur = i;
                    pairs[cur].second--;
                    break;
                }
            }
        }
    }
    return dist;
}

std::pair<int, int>* getInitPairArray() {
    std::pair<int, int>* pairs = new std::pair<int, int>[6];
    for (size_t i = 0; i < 6; i++) {
        pairs[i] = std::pair<int, int>(i, 0);
    }
    return pairs;
}


int main()
{
    std::vector<char>* input = getInput();

    std::pair<int, int>* pairs = getInitPairArray();
    getPairs(input, pairs);

    std::cout << "Distance: " << getDistance(pairs);

    return 0;
}
