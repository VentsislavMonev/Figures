#include "Triangle.hpp"
#include <sstream>
#include <cmath>
#include <stdexcept>

Triangle::Triangle(double a, double b, double c)
{
    if(!validate(a,b,c)) throw std::invalid_argument("Invalid triangle parameters");

    m_a = a;
    m_b = b;
    m_c = c;
}

double Triangle::perimeter() const
{
    return m_a + m_b + m_c;
}

std::string Triangle::stringify() const
{
    return "Triangle "  + std::to_string(m_a) + " " + std::to_string(m_b) + " " + std::to_string(m_c);
}

// could need a change here
std::unique_ptr<Figure> Triangle::create_from(const std::string &representation) const
{
    std::istringstream in(representation);
    std::string name;
    double x, y, z;
    std::string extra;

    if (!(in >> name >> x >> y >> z) || (in>>extra) || name != "Triangle")
        throw std::invalid_argument("Invalid triangle representation: " + representation);

    return std::make_unique<Triangle>(x, y, z);
}

std::unique_ptr<Cloneable_figure> Triangle::clone() const
{
    return std::make_unique<Triangle>(*this);
}

bool Triangle::validate(double a, double b, double c) const
{

    return (std::isfinite(a) && std::isfinite(b) && std::isfinite(c)
        && check_positive_sides(a,b,c)
        && !check_overflow_of_sum(a,b,c)
        && check_triangle_rule(a,b,c));
}

bool Triangle::check_overflow_of_sum(double a, double b, double c) const
{
    return !std::isfinite(a+b+c);
}

bool Triangle::check_triangle_rule(double a, double b, double c) const
{
    return a + b > c && a + c > b && b + c > a;
}

bool Triangle::check_positive_sides(double a, double b, double c) const
{
    return a>0.0 && b>0.0 && c>0.0;
}
