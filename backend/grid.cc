#include "grid.h"

Grid::~Grid(){
    delete td;
}



// produce the colour that won the game
Colour Grid::whoWon(size_t r, size_t c) const {
    Colour col = (theGrid[r][c]).getInfo().colour;
    if (col == Colour::NoColour) {
        return Colour::NoColour;
    }

    // row check
    bool won = true;
    for (size_t i = 0; i < size; i++){
        if ((theGrid[r][i]).getInfo().colour != col) {
            won = false;
            break;
        }
    }
    if (won){
        return col;
    }

    // column check
    won = true;
    for (size_t i = 0; i < size; i++){
        if ((theGrid[i][c]).getInfo().colour != col) {
            won = false;
            break;
        }
    }
    if (won){
        return col;
    }

    // main diagonal check
    if (r == c){
        won = true;
        for (size_t i = 0; i < size; i++){
            if ((theGrid[i][i]).getInfo().colour != col) {
                won = false;
                break;
            }
        }
        if (won){
            return col;
        }
    }

    // anti-diagonal check
    if (r + c == size - 1){
        won = true;
        for (size_t i = 0; i < size; i++){
            if ((theGrid[size - i - 1][i]).getInfo().colour != col) {
                won = false;
                break;
            }
        }
        if (won){
            return col;
        }
    }
   
    if ( numPiece == size * size) {
        return Colour::Tie;
    } else {
        return Colour::NoColour;
    }
}

void Grid::init(size_t n)  {
    theGrid.clear();
    delete td;
    size = n;
    numPiece = 0;
    td = new TextDisplay{size};
    for (size_t i = 0; i < n; i++){
        std::vector<Cell> pushed;
        // initialize each row
        for (size_t j = 0; j < n; j++){
            pushed.emplace_back(Cell{i, j});
            (pushed[j]).attach(td);
        }
        theGrid.emplace_back(std::move(pushed));
    }
    
}


void Grid::setPiece(size_t r, size_t c, Colour colour) {
    if (0 <= r && r < size && 0 <= c && c < size && (theGrid[r][c]).getInfo().colour == Colour::NoColour) {
        // if the positon is empty, increase the count
        numPiece++;
        (theGrid[r][c]).setPiece(colour);
        // notify the cell and surrouning cell
        Colour winner = this->whoWon(r,c);
        if (winner != Colour::NoColour){
            throw winner;
        }
        

    } else {
        throw InvalidMove{};
    }
}

std::vector<std::vector<char>> Grid::showDisplay(){
    return td->showDisplay();
}
