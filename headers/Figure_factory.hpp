#pragma once
#include "Figure.hpp"

class Figure_factory
{
public:
    virtual ~Figure_factory() = default;

    virtual std::unique_ptr<Figure> create() = 0;
private:    
};