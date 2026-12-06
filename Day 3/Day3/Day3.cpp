#include <iostream>
#include <vector>
#include <fstream>

std::vector<std::vector<char>*>* getInput() {
    std::ifstream file("input.txt");

    std::vector<std::vector<char>*>* grid = new std::vector<std::vector<char>*>();
    
    int y = 0;
    char s;

    while (file) {
        if (grid->size() == y) grid->push_back(new std::vector<char>);
        s = file.get();
        if (s == '\n') {
            y++;
        }
        else {
            grid->at(y)->push_back(s);
        }
    }
    return grid;
}
int getSquares(std::vector<std::vector<char>*>* grid) {
    int sizeX = grid->at(0)->size(), 
        sizeY = grid->size(),
        squares = 0;
    for (int x = 0; x < sizeX-1; x++) {
        for (int y = 0; y < sizeY-1; y++) {
            if (grid->at(y)->at(x) == '.') continue;

            for (int checkDist = 1; checkDist < std::min(sizeY-y, sizeX-x); checkDist++) {
                int checkY = y + checkDist;
                if (grid->at(checkY)->at(x) == '.') continue;

                int checkX = x + checkDist;
                if (grid->at(y)->at(checkX) == '.') continue;

                if (grid->at(checkY)->at(checkX) != '.') squares++;
                
            }
        }
    }

    return squares;
}

struct point {
public:
    int x;
    int y;
    point() : x(0), y(0){}
    point(int _x, int _y) : x(_x), y(_y){}
    void rotate(int rot, int ind){
        switch (ind) {
        case 2:
            x -= rot;
            y += rot;
            break;
        case 3:
            x -= rot * 2;
            break;
        case 1:
            x -= rot;
            y -= rot;
            break;
        }
    }
    bool valid(int maxX, int maxY) const{
        return (maxX > x && x >= 0 && maxY > y && y >= 0);
    }
};

int getSquaresWithRotation(std::vector<std::vector<char>*>* grid) {
    int sizeX = grid->at(0)->size(),
        sizeY = grid->size(),
        squares = 0;
    for (int x = 0; x < sizeX - 1; x++) {
        for (int y = 0; y < sizeY - 1; y++) {
            if (grid->at(y)->at(x) == '.') continue;

            for (int checkDist = 1; checkDist < std::min(sizeX, sizeY); checkDist++) {

                for (int rot = 0; rot < checkDist; rot++) {
                    int checkY = y + checkDist;

                    point p1 = point(x, checkY);
                    p1.rotate(rot, 1);
                    if (!p1.valid(sizeX, sizeY) || grid->at(p1.y)->at(p1.x) == '.') continue;

                    int checkX = x + checkDist;

                    point p2 = point(checkX, y);
                    p2.rotate(rot, 2);
                    if (!p2.valid(sizeX, sizeY) || grid->at(p2.y)->at(p2.x) == '.') continue;

                    point p3 = point(checkX, checkY);
                    p3.rotate(rot, 3);
                    if (p3.valid(sizeX, sizeY) && grid->at(p3.y)->at(p3.x) != '.') squares++;
                }
            }
        }
    }
    return squares;
}

int main()
{
    std::vector<std::vector<char>*>* grid = getInput();
    std::cout << "Squares: " << getSquares(grid) << std::endl;
    std::cout << "Squares with rotation: " << getSquaresWithRotation(grid) << std::endl;
    return 0;
}

