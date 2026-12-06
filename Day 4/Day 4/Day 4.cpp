#include <iostream>
#include <vector>
#include <fstream>

std::vector<std::vector<char>*>* getInput() {
    std::fstream file("input.txt");
    std::vector<std::vector<char>*>* input = new std::vector<std::vector<char>*>();
    char c;
    int line = 0;
    while (file.get(c)) {
        if (line == input->size()) input->push_back(new std::vector<char>());
        if (c == '\n' || c == '\r') line++;
        else           input->at(line)->push_back(c);
    }
    return input;
}

std::vector<std::vector<char>*>* getInputWithoutNewlines() {
    std::fstream file("input.txt");
    std::vector<std::vector<char>*>* input = new std::vector<std::vector<char>*>();
    char c;
    int line = 0;
    while (file >> c) {
        if (line == input->size()) input->push_back(new std::vector<char>());
        if (c == '\n' || c == '\r') line++;
        else           input->at(line)->push_back(c);
    }
    return input;
}

int solveBarcode(std::vector<char>* barcode) {
    for (size_t blockSize = 1; blockSize < barcode->size(); blockSize++){
        std::vector<char>* checkBlock = new std::vector<char>();
        checkBlock->assign(barcode->begin(), barcode->begin() + blockSize);
        int blockCount = std::ceil(barcode->size() / (double)blockSize);
        for (size_t bI = 1; bI < blockCount; bI++) {
            size_t blockEndIndex = std::min(blockSize + bI * blockSize, barcode->size());
            std::vector<char>* currentBlock = new std::vector<char>();
            currentBlock->assign(barcode->begin() + bI * blockSize, barcode->begin() + blockEndIndex);
            bool compatableBlocks = true;
            for (size_t i = 0; i < currentBlock->size(); i++) {
                if (checkBlock->at(i) == '?' && currentBlock->at(i) != '?') {
                    checkBlock->at(i) = currentBlock->at(i);
                }
                else if (checkBlock->at(i) != currentBlock->at(i) && currentBlock->at(i) != '?') {
                    compatableBlocks = false;
                    break;
                }

            }
            if (!compatableBlocks) break;
            if (compatableBlocks && blockCount - 1 == bI) {
                return blockSize;
            }
        }
    }
    return barcode->size();
}

int getResult(std::vector<std::vector<char>*>* input) {
    int instructionCount = 0;
    for (size_t i = 0; i < input->size(); ++i) {
        instructionCount += solveBarcode(input->at(i));
    }
    return instructionCount;
}

int main()
{
    std::vector<std::vector<char>*>* input = getInput();
    std::cout << "Result: " << getResult(input) << std::endl;

    input = getInputWithoutNewlines();
    std::cout << "Result w/o newlines: " << getResult(input) << std::endl;

    return 0;
}
