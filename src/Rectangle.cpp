#include "Rectangle.hpp"
#include <sstream>
#include <cmath>
#include <stdexcept>

Rectangle::Rectangle(double a, double b)
{
    if(!validate(a,b)) throw std::invalid_argument("Invalid rectangle parameters");

    m_a = a;
    m_b = b;
}

double Rectangle::perimeter() const
{
    return 2 * m_a + 2 * m_b;
}

std::string Rectangle::stringify() const
{
    return "Rectangle " + std::to_string(m_a) + " " + std::to_string(m_b);
}

std::unique_ptr<Figure> Rectangle::create_from(const std::string &representation) const
{
    std::istringstream in(representation);
    std::string name;
    double a, b;
    std::string extra;

    if (!(in >> name >> a >> b) || (in>>extra) || name != "Rectangle")
        throw std::invalid_argument("Invalid rectangle representation: " + representation);

    return std::make_unique<Rectangle>(a, b);
}

std::unique_ptr<Cloneable_figure> Rectangle::clone() const
{
    return std::make_unique<Rectangle>(*this);
}

bool Rectangle::check_positive_sides(double a, double b) const
{
    return a>0.0 && b>0.0;
}

bool Rectangle::validate(double a, double b) const
{
    return std::isfinite(a) && std::isfinite(b) && check_positive_sides(a,b);
}
