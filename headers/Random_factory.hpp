#pragma once
#include "Figure_factory.hpp"

#include <map>
#include <random>
#include <functional>
#include <stdexcept>
#include <vector>


class Random_factory : public Figure_factory
{
public:
    using Creator = std::function<std::unique_ptr<Figure>(const std::vector<double> &)>;

    explicit Random_factory(double max_value);
    explicit Random_factory(double max_value, std::uint64_t seed);

    void register_type(const std::string &name, Creator creator, size_t argument_count);

    std::unique_ptr<Figure> create() override;

private:
    bool validate_max_value(double max_value);
    void register_defaults();
    double random_double();
    
private:
    std::mt19937_64 gen;
    double m_max_value;

    struct Figure_info
    {
        Creator creator;
        std::size_t argument_count;
    };
    std::map<std::string, Figure_info> creators; 
};

//TODO make min value if the user want to have minimum value and not just be 0 all the time
//
// probably expose some functions in figure.hpp thah validates a side 
// maybe move the map of creators out in another class and have it here 
//
// to make some documentation in obsidian
//
// to make tests
