#pragma once
#include <string>
#include <memory>

class Figure;

class Printable
{
public:
    virtual std::string stringify() const = 0;
    virtual ~Printable() = default;
};

class Figure:public Printable
{
public:
    virtual double perimeter() const = 0;
    virtual ~Figure() = default;
    
    virtual std::string stringify() const override = 0;
private:
};

class Cloneable_figure : public Figure
{
public:
    virtual std::unique_ptr<Cloneable_figure> clone() const = 0;
    virtual ~Cloneable_figure() = default;

    virtual double perimeter() const override = 0 ;
    virtual std::string stringify() const override = 0;
};


