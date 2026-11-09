#include "Circle.hpp"
#include <sstream>
#include <numbers>
#include <stdexcept>
#include <cmath>

Circle::Circle(double radius)
{
    if(!validate(radius)) throw std::invalid_argument("Invalid circle parameters");

    m_radius = radius;
}

double Circle::perimeter() const
{
    return std::numbers::pi * m_radius * 2;
}

std::string Circle::stringify() const
{
    return "Circle " + std::to_string(m_radius);
}

std::unique_ptr<Figure> Circle::create_from(const std::string &representation) const
{
    std::istringstream in(representation);
    std::string name;
    double radius;
    std::string extra;

    if (!(in >> name >> radius) || (in>>extra) || name != "Circle")
        throw std::invalid_argument("Invalid circle representation: " + representation);

    return std::make_unique<Circle>(radius);
}

std::unique_ptr<Cloneable_figure> Circle::clone() const
{
    return std::make_unique<Circle>(*this);
}

bool Circle::validate(double radius) const
{
    return std::isfinite(radius) && radius > 0.0;
}
