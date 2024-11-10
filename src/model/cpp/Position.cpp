#include "../hpp/Position.hpp"

Position::Position(int x, int y):
    x{x}, y{y} {
        if (x < 0 || y < 0) {
            throw std::invalid_argument("x et y doivent être positifs");
        }
    }

std::ostream &operator<<(std::ostream &out, const Position &position) {
    out << "(" << position.x << ", " << position.y << ")";
    return out;
}

bool Position::operator==(const Position &position) const {
    return x == position.x && y == position.y;
}

bool Position::operator<(const Position &position) const {
    return x < position.x || (x == position.x && y < position.y);
}

int Position::getX() const {
    return x;
}

int Position::getY() const {
    return y;
}

void Position::setX(int x) {
    if (x < 0) {
        throw std::invalid_argument("x doit être positif");
    }
    this->x = x;
}

void Position::setY(int y) {
    if (y < 0) {
        throw std::invalid_argument("y doit être positif");
    }
    this->y = y;
}