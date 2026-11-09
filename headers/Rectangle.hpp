#pragma once
#include "Figure.hpp"

class Rectangle: public Cloneable_figure
{
public:
    Rectangle(double a, double b);

    virtual double perimeter() const override;
    virtual std::string stringify() const override;

    // this will need a change so check it
    virtual std::unique_ptr<Figure> create_from(const std::string& representation) const override;
    virtual std::unique_ptr<Cloneable_figure> clone() const;
    
    bool check_positive_sides(double a, double b) const;
private:
    bool validate(double a, double b)const;
private:
    double m_a;
    double m_b;
};