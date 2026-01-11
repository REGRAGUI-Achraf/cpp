#include "Fixed.hpp"
#include <cmath>

Fixed::Fixed() : number(0) 
{
}

Fixed::Fixed(const int value) 
{
	number = value << fracbits;
}

Fixed::Fixed(const float value) 
{
	number = roundf(value * (1 << fracbits));
}

Fixed::Fixed(const Fixed& other) 
{
	*this = other;
}

Fixed& Fixed::operator=(const Fixed& other) 
{
	if (this != &other) 
		this->number = other.getRawBits();
	return *this;
}

Fixed::~Fixed() 
{
}










int Fixed::getRawBits() const 
{
	return this->number;
}

void Fixed::setRawBits(int const raw) 
{
	this->number = raw;
}

float Fixed::toFloat() const 
{
	return (float)number / (1 << fracbits);
}

int Fixed::toInt() const 
{
	return number >> fracbits;
}













// Comparison operators
bool Fixed::operator>(const Fixed& other) const 
{
	return this->number > other.number;
}

bool Fixed::operator<(const Fixed& other) const 
{
	return this->number < other.number;
}

bool Fixed::operator>=(const Fixed& other) const 
{
	return this->number >= other.number;
}

bool Fixed::operator<=(const Fixed& other) const 
{
	return this->number <= other.number;
}

bool Fixed::operator==(const Fixed& other) const 
{
	return this->number == other.number;
}

bool Fixed::operator!=(const Fixed& other) const 
{
	return this->number != other.number;
}













// Arithmetic operators
Fixed Fixed::operator+(const Fixed& other) const 
{
	Fixed result;
	result.setRawBits(this->number + other.number);
	return result;
}

Fixed Fixed::operator-(const Fixed& other) const 
{
	Fixed result;
	result.setRawBits(this->number - other.number);
	return result;
}

Fixed Fixed::operator*(const Fixed& other) const 
{
	Fixed result;
	result.setRawBits((this->number * other.number) >> fracbits);
	return result;
}

Fixed Fixed::operator/(const Fixed& other) const 
{
	Fixed result;
	result.setRawBits((this->number << fracbits) / other.number);
	return result;
}













// Increment/Decrement operators
Fixed& Fixed::operator++() 
{
	++this->number;
	return *this;
}

Fixed Fixed::operator++(int) 
{
	Fixed temp(*this);
	++this->number;
	return temp;
}

Fixed& Fixed::operator--() 
{
	--this->number;
	return *this;
}

Fixed Fixed::operator--(int) 
{
	Fixed temp(*this);
	--this->number;
	return temp;
}



















// Static min/max functions

Fixed& Fixed::min(Fixed& a, Fixed& b) 
{
	if (a < b)
		return a;
	return b;
}

const Fixed& Fixed::min(const Fixed& a, const Fixed& b) 
{
	if (a < b)
		return a;
	return b;
}

Fixed& Fixed::max(Fixed& a, Fixed& b) 
{
	if (a > b)
		return a;
	return b;
}

const Fixed& Fixed::max(const Fixed& a, const Fixed& b) 
{
	if (a > b)
		return a;
	return b;
}

std::ostream& operator<<(std::ostream& out, const Fixed& fixed) 
{
	out << fixed.toFloat();
	return out;
}
