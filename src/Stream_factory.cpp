#include "Stream_factory.hpp"

#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

Stream_factory::Stream_factory(std::shared_ptr<std::istream> is, std::shared_ptr<const Figure_registry> registry)
    : Figure_factory(std::move(registry)), m_is(std::move(is)) 
{
    if(!m_is || !*m_is)
        throw std::invalid_argument("Stream_factory requires a readable stream");
}


std::unique_ptr<Figure> Stream_factory::create()
{
    std::string line;
    while (std::getline(*m_is, line))
    {
        ++line_number;

        std::istringstream ss(line);
        std::string type;
        if (!(ss >> type))
            continue; // blank line

        try
        {
            return get_registry().create(type, read_arguments(ss));
        }
        catch (const std::invalid_argument& e)
        {
            throw std::invalid_argument("Line " + std::to_string(line_number) + " (" + type + "): " + e.what());
        }      
    }
    
    if (m_is->bad())
        throw std::runtime_error("I/O error while reading from stream");

    return nullptr;
}

std::vector<double> Stream_factory::read_arguments(std::istream &arguments_stream) const
{
    std::vector<double> arguments;
    while (!(arguments_stream >> std::ws).eof())
    {
        double value;
        if (!(arguments_stream >> value))
            throw std::invalid_argument("Invalid numeric argument");
        arguments.push_back(value);
    }
    return arguments;
}
