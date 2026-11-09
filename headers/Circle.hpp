#pragma once
#include "Figure.hpp"

class Circle: public Cloneable_figure
{
public:
    Circle(double radius);

    virtual double perimeter() const override;
    virtual std::string stringify() const override;

    // this will need a change so check it
    virtual std::unique_ptr<Figure> create_from(const std::string& representation) const override;
    virtual std::unique_ptr<Cloneable_figure> clone() const;
    
    
private:
    bool validate(double radius)const;
private:
    double m_radius;
};