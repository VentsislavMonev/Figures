#pragma once
#include "Figure.hpp"

class Circle: public Figure
{
public:
    Circle(double radius);

    virtual double perimeter() const override;
    virtual std::string stringify() const override;
    virtual std::unique_ptr<Figure> clone() const override;
    
    static std::unique_ptr<Figure> create_from(const std::string& representation);
    
private:
    bool validate(double radius)const;
private:
    double m_radius;
};