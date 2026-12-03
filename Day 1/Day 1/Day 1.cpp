#include <iostream>
#include <vector>
#include <algorithm>

struct idPair {
public:
    int number;
    int count;
    idPair(int _number, int _count) : number(_number), count(_count) {}
};

std::vector<int>* getInput() {
    std::vector<int>* ids = new std::vector<int>();
    do {
        int input;
        std::cin >> input;
        if (std::cin.fail()) break;

        ids->push_back(input);
    } while (true);
    return ids;
}

std::vector<idPair>::iterator getIndexOfPair(std::vector<idPair>* pairs, int pairToFind) {
    for (auto it = pairs->begin(); it != pairs->end(); ++it) {
        if ((*it).number == pairToFind) {
            return it;
        }
    }
    return pairs->end();
}

std::vector<idPair>* getPairs(std::vector<int>* input) {
    std::vector<idPair>* pairs = new std::vector<idPair>();

    for (auto it = input->begin(); it != input->end(); ++it) {
        std::vector<idPair>::iterator itOfPair = getIndexOfPair(pairs, *it);
        if (itOfPair != pairs->end()) {
            (*itOfPair).count++;
        }
        else {
            pairs->push_back(idPair(*it, 1));
        }
    }

    return pairs;
}

void sortFirst3(std::vector<idPair>* input, bool (*sortingFunction)(int, int) ) {
    for (auto it = input->begin(); it != input->begin() + 3; ++it) {
        for (auto it2 = it + 1; it2 != input->end(); ++it2) {
            if (sortingFunction((*it).count, (*it2).count)) {
                std::iter_swap(it, it2);
            }
        }
    }
}

bool sortDescending(int a, int b) {
    return a < b;
}
bool sortAscending(int a, int b) {
    return a > b;
}


int getResult(std::vector<idPair>* input) {
    int res = 1;
    for (auto it = input->begin(); it != input->begin() + 3; ++it) {
        res *= (*it).number;
    }
    return res;
}

int main()
{
    std::vector<int>* ids = getInput();

    std::vector<idPair>* pairs = getPairs(ids);

    sortFirst3(pairs, sortDescending);
    std::cout << "H Result: " << getResult(pairs) << std::endl;

    sortFirst3(pairs, sortAscending);
    std::cout << "L Result: " << getResult(pairs) << std::endl;
}