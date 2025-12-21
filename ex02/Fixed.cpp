#include "Fixed.hpp"

Fixed::Fixed() : value(0) {}

Fixed::Fixed(const int intValue) {
    value = intValue << fractionalBits;
}
Fixed::Fixed(const float floatValue) {
    value = roundf(floatValue * (1 << fractionalBits));
}
Fixed::Fixed(const Fixed& other) {
    *this = other;
}
Fixed& Fixed::operator=(const Fixed& other) {
    if (this != &other)
        this->value = other.value;
    return *this;
}
Fixed::~Fixed() {}



float Fixed::toFloat(void) const {
    return (float)value / (1 << fractionalBits);
}
int Fixed::toInt(void) const {
    return value >> fractionalBits;
}



bool Fixed::operator>(const Fixed& other) const {
    return value > other.value;
}
bool Fixed::operator<(const Fixed& other) const {
    return value < other.value;
}
bool Fixed::operator>=(const Fixed& other) const {
    return value >= other.value;
}
bool Fixed::operator<=(const Fixed& other) const {
    return value <= other.value;
}
bool Fixed::operator==(const Fixed& other) const {
    return value == other.value;
}
bool Fixed::operator!=(const Fixed& other) const {
    return value != other.value;
}



Fixed Fixed::operator+(const Fixed& other) const {
    return Fixed::fromRaw(value + other.value);
}
Fixed Fixed::operator-(const Fixed& other) const {
    return Fixed::fromRaw(value - other.value);
}
Fixed Fixed::operator*(const Fixed& other) const {
    Fixed result;
    long tmp = (long)value * (long)other.value;
    result.value = tmp >> fractionalBits;
    return result;
}
Fixed Fixed::operator/(const Fixed& other) const {
    Fixed result;
    long tmp = ((long)value << fractionalBits) / other.value;
    result.value = tmp;
    return result;
}



Fixed& Fixed::operator++() {
    ++value;
    return *this;
}
Fixed Fixed::operator++(int) {
    Fixed tmp(*this);
    ++value;
    return tmp;
}
Fixed& Fixed::operator--() {
    --value;
    return *this;
}
Fixed Fixed::operator--(int) {
    Fixed tmp(*this);
    --value;
    return tmp;
}



Fixed& Fixed::min(Fixed& a, Fixed& b) {
    if (a < b) {
        return a;
    } else {
        return b;
    }
}
const Fixed& Fixed::min(const Fixed& a, const Fixed& b) {
    if (a < b) {
        return a;
    } else {
        return b;
    }
}
Fixed& Fixed::max(Fixed& a, Fixed& b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}
const Fixed& Fixed::max(const Fixed& a, const Fixed& b) {
    if (a > b) {
        return a;
    } else {
        return b;
    }
}



Fixed Fixed::fromRaw(int raw) {
    Fixed f;
    f.value = raw;
    return f;
}
std::ostream& operator<<(std::ostream& os, const Fixed& obj) {
    os << obj.toFloat();
    return os;
}
