#include <iostream>
#include <cstring>

// This solution sadly needs an upper limit to the size of the input. (Not really a problem but I don't like it)
constexpr size_t INPUT_SIZE = 2048;

char* getInput() {   
    char* input = new char[INPUT_SIZE];
    std::cin.getline(input, INPUT_SIZE);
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

int getDistance(char* input) {
    size_t size = strlen(input);
    int cur = 0, dist = 0;
    for (size_t i = 0; i < size; i++) {
        int num = toNumber(input[i]);
        int result = num - cur;
        if (result == 0) result = 6;
        else if (result < 0) result += 6;

        dist += result;
        cur = num;
    }
    return dist;
}


int main()
{
    std::cout << "Input less than " << INPUT_SIZE << " symbols (can be edited): ";
    char* input = getInput();
    std::cout << "Distance: " << getDistance(input);

    return 0;
}
