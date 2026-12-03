#include <iostream>
#include <cstring>

// This solution sadly needs an upper limit to the size of the input. (Not really a problem but I don't like it)
constexpr size_t INPUT_SIZE = 2048;

struct pair {
public:
    int index;
    int count;

    pair(int _index, int _count) : index(_index), count(_count) {}
    pair() : index(0), count(0) {}
};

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

char* getInput() {
    char* input = new char[INPUT_SIZE];
    std::cin.getline(input, INPUT_SIZE);
    return input;
}

void getPairs(char* input, pair* pairs) {
    size_t size = strlen(input);
    for (size_t i = 0; i < size; i++) {
        pairs[toNumber(input[i])].count++;
    }
}

int getDistance(pair* pairs) {
    int dist = 0;
    int cur = 0;
    while (pairs[1].count != 0) {
        if (pairs[cur].count != 0) {
            pairs[cur].count--;
            dist += 6;
        }
        else {
            for (size_t i = 5; i > 0; i--) {
                if (pairs[i].count != 0) {
                    if (cur > i) dist += 6 - (cur - i);
                    else         dist += i - cur;
                    cur = i;
                    pairs[cur].count--;
                    break;
                }
            }
        }
    }
    return dist;
}

pair* getInitPairArray() {
    pair* pairs = new pair[6];
    for (size_t i = 0; i < 6; i++) {
        pairs[i] = pair(i, 0);
    }
    return pairs;
}


int main()
{
    std::cout << "Input less than " << INPUT_SIZE << " symbols (can be edited): ";
    char* input = getInput();

    pair* pairs = getInitPairArray();
    getPairs(input, pairs);

    std::cout << "Distance: " << getDistance(pairs);

    return 0;
}
