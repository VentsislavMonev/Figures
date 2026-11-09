#pragma once
#include "Figure.hpp"

class Rectangle: public Cloneable_figure
{
public:
    Rectangle(double a, double b);

    virtual double perimeter() const override;
    virtual std::string stringify() const override;
    virtual std::unique_ptr<Cloneable_figure> clone() const;

    static std::unique_ptr<Figure> create_from(const std::string& representation);
    
private:
    bool validate(double a, double b)const;
    bool check_positive_sides(double a, double b) const;
private:
    double m_a;
    double m_b;
};