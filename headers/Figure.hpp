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


//to check this again in the future it probably needs changes
class String_to_figure
{
public:
    virtual std::unique_ptr<Figure> create_from(const std::string& representation) const = 0;
    virtual ~String_to_figure() = default;
};

class Figure:public Printable, public String_to_figure
{
public:
    virtual double perimeter() const = 0;
    virtual ~Figure() = default;
    
    virtual std::string stringify() const override = 0;
    virtual std::unique_ptr<Figure> create_from(const std::string& representation) const override = 0;
private:
};

class Cloneable_figure : public Figure
{
public:
    virtual std::unique_ptr<Cloneable_figure> clone() const = 0;
    virtual ~Cloneable_figure() = default;

    virtual double perimeter() const override = 0 ;
    virtual std::string stringify() const override = 0;
    virtual std::unique_ptr<Figure> create_from(const std::string& representation) const override = 0;
};


