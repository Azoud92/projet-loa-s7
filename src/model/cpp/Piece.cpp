#include "../hpp/Piece.hpp"
#include "../hpp/Plateau.hpp"

void Piece::trigger(const Position &position, bool reverse) {
    trigger(position, *this, reverse);
}
