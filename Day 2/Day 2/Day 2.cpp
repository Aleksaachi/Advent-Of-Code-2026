#include <iostream>
#include <fstream>
#include <cstring>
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
        return 0;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    default:
        return 5;
    }
}

int getDistance(std::vector<char>* input) {
    int cur = 0, 
        dist = 0;
    for (size_t i = 0; i < input->size(); i++) {
        int num = toNumber(input->at(i)), 
            result = num - cur;
        if      (result == 0) result  = 6;
        else if (result  < 0) result += 6;

        dist += result;
        cur = num;
    }
    return dist;
}


int main()
{
    std::vector<char>* input = getInput();
    std::cout << "Distance: " << getDistance(input);

    return 0;
}
