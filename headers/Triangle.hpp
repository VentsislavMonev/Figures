#pragma once
#include "Figure.hpp"

class Triangle : public Cloneable_figure
{
public:
    Triangle(double a, double b, double c);

    double perimeter() const override;
    std::string stringify() const override;
    
    // could need a change here
    std::unique_ptr<Figure> create_from(const std::string& representation) const override; 
    std::unique_ptr<Cloneable_figure> clone() const override;
    
private:
    bool validate(double a, double b, double c) const;
    bool check_overflow_of_sum(double a, double b, double c) const;
    bool check_triangle_rule(double a, double b, double c) const;
    bool check_positive_sides(double a, double b, double c) const;
    
private:
    double m_a, m_b, m_c;
};