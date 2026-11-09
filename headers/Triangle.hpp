#pragma once
#include "Figure.hpp"

class Triangle : public Cloneable_figure
{
public:
    Triangle(double a, double b, double c);

    virtual double perimeter() const override;
    virtual std::string stringify() const override;
    virtual std::unique_ptr<Cloneable_figure> clone() const override;
    
    static std::unique_ptr<Figure> create_from(const std::string& representation); 
    
private:
    bool validate(double a, double b, double c) const;
    bool check_overflow_of_sum(double a, double b, double c) const;
    bool check_triangle_rule(double a, double b, double c) const;
    bool check_positive_sides(double a, double b, double c) const;
    
private:
    double m_a, m_b, m_c;
};