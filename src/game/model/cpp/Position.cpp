#include "../hpp/Position.hpp"

Position::Position(int x, int y): x{x}, y{y} {}

bool Position::operator==(const Position &position) const {
    return x == position.x && y == position.y;
}

bool Position::operator<(const Position &position) const {
    return x < position.x || (x == position.x && y < position.y);
}

std::ostream &operator<<(std::ostream &out, const Position &position) {
    out << "(" << position.getX() << ", " << position.getY() << ")";
    return out;
}

int Position::getX() const {
    return x;
}

int Position::getY() const {
    return y;
}

void Position::setX(int x) {
    this->x = x;
}

void Position::setY(int y) {
    this->y = y;
}