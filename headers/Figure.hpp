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
    virtual std::unique_ptr<Figure> clone() const = 0;
    virtual ~Figure() = default;
    
    virtual std::string stringify() const override = 0;
private:
};

