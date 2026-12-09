#include <iostream>
#include <vector>
#include <queue>
#include <fstream>
#include <unordered_map>
#include <unordered_set>

std::vector<std::vector<int>> getInput() {
    std::fstream file("input.txt");
    std::vector<std::vector<int>> input;
    char c;
    int line = 0, num = 0;
    while (file.get(c)) {
        if (line == input.size()) input.push_back(std::vector<int>());
        if (c == '\n') {
            input.at(line).push_back(num);
            num = 0;
            line++;
        }
        else if (c == ',' || c == '-') {
            input.at(line).push_back(num);
            num = 0;
        }
        else {
            num = num * 10 + c - '0';
        }
    }
    input.at(line).push_back(num);

    return input;
}

std::unordered_map<int, std::vector<int>>& getInputArray(std::vector<std::vector<int>> input) {
    std::unordered_map<int, std::vector<int>>* fInput = new std::unordered_map<int, std::vector<int>>();

    for (auto it = input.begin(); it != input.end(); it++) {
        int source = (*it).front();
        if (fInput->find((*it).front()) == fInput->end()) fInput->insert({ (*it).front(), std::vector<int>() });

        for (auto it2 = (*it).begin() + 1; it2 != (*it).end(); it2++) {
            if (fInput->find(*it2) == fInput->end()) fInput->insert({ *it2, std::vector<int>() });

            fInput->at(source).push_back(*it2);
            fInput->at(*it2).push_back(source);
        }
    }
    return *fInput;
}

int findCorner(std::unordered_map<int, std::vector<int>> input) {
    size_t size = input.size();
    for (int i = 0; i < size; i++) {
        if (input[i].size() == 2) return i;
    }
    return -1;
}

int findUnion(std::vector<int> first, std::vector<int> second, int ignore) {
    for (int x = 0; x < first.size(); x++) {
        if (first[x] == ignore) continue;
        for (int y = 0; y < first.size(); y++) {
            if (second[y] == ignore) continue;
            if (first[x] == second[y]) return first[x];
        }
    }

    return 0;
}

int dumbFindWidth(size_t size) {
    int i = 0;
    while (i * i != size) i++;
    return i;
}

int findCenter(std::unordered_map<int, std::vector<int>> input, int current) {
    size_t size = input.size();
    int leftCheck = input[current][0], rightCheck = input[current][1];

    for (int i = 0; i < std::sqrt(size) / 2 - 1; i++) {
        int next = findUnion(input[leftCheck], input[rightCheck], current), nextL = 0, nextR = 0;

        for (int j = 0; j < input[next].size(); j++) {
            int check = input[next][j];

            if (nextL == 0 && check != leftCheck && check != rightCheck) nextL = check;
            else if (nextL != 0 && check != leftCheck && check != rightCheck) nextR = check;
        }

        leftCheck = nextL;
        rightCheck = nextR;
        current = next;
    }
    return current;
}

std::vector<int> getAllNeightbors(std::unordered_map<int, std::vector<int>> input, int cell) {
    std::vector<int> neighbors = std::vector<int>();
    for (int i = 0; i < input[cell].size(); i++) {
        neighbors.push_back(input[cell][i]);
    }
    return neighbors;
}

std::pair<int, int> resolveSuperPosition(std::vector<std::pair<int, int>> superpositions) {
    if (superpositions.size() == 1) return superpositions[0];
    for (int i = 0; i < superpositions.size()-1; i++) {
        for (int j = i+1; j < superpositions.size(); j++) {
            if (superpositions[i] == superpositions[j]) {
                return superpositions[i];
            }
        }
    }
    return { -1, -1 };
}

void resolveAllCurrentSuperPositions(int** grid, std::unordered_map<int, std::pair<int, int>>& explored, std::vector<std::pair<int, std::vector<std::pair<int, int>>>>& superpositions) {
    while (!superpositions.empty()) {
        std::pair<int, int> pos = resolveSuperPosition(superpositions[0].second);

        for (int i = 0; i < superpositions[0].second.size(); i++) {
            if (grid[superpositions[0].second[i].first][superpositions[0].second[i].second] != -1) {
                superpositions[0].second.erase(superpositions[0].second.begin() + i);
                i--;
            }
        }

        if (pos == std::pair<int, int>(-1, -1)) {
            superpositions.push_back(superpositions[0]);
            superpositions.erase(superpositions.begin());
            continue;
        }

        grid[pos.first][pos.second] = superpositions[0].first;
        explored[superpositions[0].first] = pos;
        superpositions.erase(superpositions.begin());
    }

    superpositions.clear();
}

int** getGrid(std::unordered_map<int, std::vector<int>> input, int corner, std::unordered_map<int, std::pair<int, int>>& explored) {
    size_t size = input.size();
    size_t width = std::sqrt(size);
    int** grid = new int*[size];
    for (int i = 0; i < size; i++) {
        grid[i] = new int[size];
        for (int j = 0; j < size; j++) {
            grid[i][j] = -1;
        }
    }

    std::queue<int> explorationQueue = std::queue<int>();
    std::vector<std::pair<int, std::vector<std::pair<int, int>>>> superpositions = std::vector<std::pair<int, std::vector<std::pair<int, int>>>>();
    std::unordered_set<int> found = std::unordered_set<int>();
    explored = std::unordered_map<int, std::pair<int, int>>();
    
    explored.insert({ corner, {0, 0} });
    grid[0][0] = corner;
    found.insert({ corner });

    std::vector<int> neighborsOfCorner = getAllNeightbors(input, corner);
    for (int i = 0; i < neighborsOfCorner.size(); i++) {
        explored.insert({ neighborsOfCorner[i], {1 - i, i} });
        grid[1 - i][i] = neighborsOfCorner[i];
        found.insert({ neighborsOfCorner[i]});
        std::vector<int> neighbors = getAllNeightbors(input, neighborsOfCorner[i]);
        for (int j = 0; j < neighbors.size(); j++) {
            std::vector<std::pair<int, int>> possiblePositions;
            if (explored[neighborsOfCorner[i]].first + 1 < width) possiblePositions.push_back({ explored[neighborsOfCorner[i]].first + 1, explored[neighborsOfCorner[i]].second });
            if (explored[neighborsOfCorner[i]].second + 1 < width) possiblePositions.push_back({ explored[neighborsOfCorner[i]].first, explored[neighborsOfCorner[i]].second + 1 });
            
            if (found.find(neighbors[j]) != found.end()) {
                for (int k = 0; k < superpositions.size(); k++) {
                    if (superpositions[k].first == neighbors[j]) {
                        superpositions[k].second.insert(superpositions[k].second.end(), possiblePositions.cbegin(), possiblePositions.cend());
                        break;
                    }
                }
            }
            else {
                explorationQueue.push(neighbors[j]);
                found.insert({ neighbors[j]});
                superpositions.push_back({ neighbors[j] , possiblePositions });
            }
        }
    }

    resolveAllCurrentSuperPositions(grid, explored, superpositions);

    int supCounter = 0, sup = 3, dir = 1;
    while (explorationQueue.size() != 0) {
        supCounter++;
        int next = explorationQueue.front();
        explorationQueue.pop();

        std::vector<int> neighbors = getAllNeightbors(input, next);
        std::vector<std::pair<int, int>> possiblePositions;
        if (explored[next].first  + 1 < width) possiblePositions.push_back({ explored[next].first + 1, explored[next].second});
        if (explored[next].second + 1 < width) possiblePositions.push_back({ explored[next].first, explored[next].second + 1 });

        for (int i = 0; i < neighbors.size(); i++) {
            if (found.find(neighbors[i]) == found.end()) {
                superpositions.push_back({ neighbors[i] , possiblePositions });
                explorationQueue.push(neighbors[i]);
                found.insert({ neighbors[i]});
            }
            else{
                for (int j = 0; j < superpositions.size(); j++) {
                    if (superpositions[j].first == neighbors[i]) {
                        superpositions[j].second.insert(superpositions[j].second.end(), possiblePositions.cbegin(), possiblePositions.cend());
                        break;
                    }
                }
            }
        }
        explored.insert({ next, std::pair<int, int>()});

        if (sup == supCounter) {
            sup += dir;
            supCounter = 0;
            if (sup == width) dir = -1;

            resolveAllCurrentSuperPositions(grid, explored, superpositions);
        }
    }
    
    return grid;
}

void rotateGrid(std::pair<int, int>** grid, size_t width) {
    for (int i = 0; i < width / 2; i++) {
        for (int j = i; j < width - i - 1; j++) {
            auto temp = grid[i][j];
            grid[i][j] = grid[width - 1 - j][i];
            grid[width - 1 - j][i] = grid[width - 1 - i][width - 1 - j];
            grid[width - 1 - i][width - 1 - j] = grid[j][width - 1 - i];
            grid[j][width - 1 - i] = temp;
        }
    }   
}

std::pair<int, int> getPointInCorrectOrientation(std::unordered_map<int, std::pair<int, int>> explored, std::pair<int, int> point) {
    size_t width = std::sqrt(explored.size());
    std::pair<int, int>** rotGrid = new std::pair<int, int>*[width];
    
    for (int x = 0; x < width; x++) {
        rotGrid[x] = new std::pair<int, int>[width];
        for (int y = 0; y < width; y++) {
            rotGrid[x][y] = std::pair<int, int>(x, y);
        }
    }
    for (int i = 0; i < 4; i++) {
        for (int x = 1; x > -2; x -= 2) {
            for (int y = 1; y > -2; y -= 2) {
                std::pair<int, int> pointOne = explored[1];
                pointOne = std::pair<int, int>(rotGrid[pointOne.first][pointOne.second].first, rotGrid[pointOne.first][pointOne.second].second);
                if (x == -1) pointOne.first = width - pointOne.first;
                if (y == -1) pointOne.second = width - pointOne.second;

                int xo = 47 - pointOne.first, yo = 30 - pointOne.second;

                std::pair<int, int> pointTwo = explored[2];

                if (pointTwo.first + xo == 29 && pointTwo.second + xo == 59) {
                    return std::pair<int, int>(point.first + xo, point.second + yo);
                }
            }
        }
        if (i != 3) rotateGrid(rotGrid, width);
    }
    std::cout << "not found" << std::endl;
    return point;
}

int main()
{
    std::vector<std::vector<int>> input = getInput();
    std::unordered_map<int, std::vector<int>> inputArray = getInputArray(input);
    int corner = findCorner(inputArray);
    std::cout << "Corner: " << corner << std::endl;
    int center = findCenter(inputArray, corner);
    std::cout << "Center: " << center << std::endl;
    int width = std::sqrt(inputArray.size());

    std::cout << "Width: " << width << std::endl;

    std::unordered_map<int, std::pair<int, int>> explored;

    int** grid = getGrid(inputArray, corner, explored);

    std::cout << "Corner: " << explored[corner].first << ", " << explored[corner].second << std::endl;
    std::cout << "Center: " << explored[center].first << ", " << explored[center].second << std::endl;
    std::cout << "2026: " << explored[2026].first << ", " << explored[2026].second << std::endl;

    std::pair<int, int> point = getPointInCorrectOrientation(explored, explored[2026]);
    std::cout << "2026: " << point.first << ", " << point.second << std::endl;

    return 0;
}
