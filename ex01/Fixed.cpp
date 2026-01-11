#include "Fixed.hpp"
#include <cmath>

Fixed::Fixed() : number(0) 
{
	std::cout << "Default constructor called" << std::endl;
}

Fixed::Fixed(const int value) 
{
	std::cout << "Int constructor called" << std::endl;
	number = value << fracbits;
}

Fixed::Fixed(const float value) 
{
	std::cout << "Float constructor called" << std::endl;
	number = roundf(value * (1 << fracbits));
}

Fixed::Fixed(const Fixed& other) 
{
	std::cout << "Copy constructor called" << std::endl;
	*this = other;
}

Fixed& Fixed::operator=(const Fixed& other) 
{
	std::cout << "Copy assignment operator called" << std::endl;
	
	if (this != &other) 
		this->number = other.getRawBits();
	return *this;
}

Fixed::~Fixed() 
{
	std::cout << "Destructor called" << std::endl;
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

std::ostream& operator<<(std::ostream& out, const Fixed& fixed) 
{
	out << fixed.toFloat();
	return out;
}
