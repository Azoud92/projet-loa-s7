#include "../hpp/Piece.hpp"

void Piece::trigger(const Position &position) {
    trigger(position, *this);
}