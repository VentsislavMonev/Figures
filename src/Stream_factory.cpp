#include "Stream_factory.hpp"
#include "Figures.hpp"
#include <sstream>
#include <stdexcept>
#include <utility>

Stream_factory::Stream_factory(std::istream &is)
    : in(is)
{
    register_type("Circle",    &Circle::create_from,    1);
    register_type("Rectangle", &Rectangle::create_from, 2);
    register_type("Triangle",  &Triangle::create_from,  3);
}

void Stream_factory::register_type(const std::string &name, Creator creator, size_t argument_count)
{
    creators[name] = {std::move(creator), argument_count};
}

std::unique_ptr<Figure> Stream_factory::create()
{
    std::string line;
    while (std::getline(in, line))
    {
        std::istringstream ss(line);
        std::string type;
        if (!(ss >> type))
            continue;

        if (creators.count(type) == 0)
        throw std::runtime_error("Unknown figure '" + type + "'");

        return creators.at(type).creator(line);
    }
    return nullptr;
}