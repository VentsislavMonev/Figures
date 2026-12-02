#pragma once
#include "Figure_factory.hpp"
#include "Figure_registry.hpp"

#include <cstdint>
#include <memory>
#include <random>

class Random_factory : public Figure_factory
{
public:
    explicit Random_factory(std::shared_ptr<const Figure_registry> registry,
                            double max_value, 
                            double min_value,
                            unsigned int max_attempts = 10'000);

    explicit Random_factory(std::shared_ptr<const Figure_registry> registry,
                            double max_value, 
                            double min_value,
                            unsigned int max_attempts = 10'000, 
                            std::uint64_t seed = 0);

    virtual std::unique_ptr<Figure> create() override;

private:
    unsigned int validate_max_attempts(unsigned int max_attempts);
    double validate_min_value(double min_value);
    double validate_max_value(double max_value, double min_value);
    double random_double();
    
private:
    std::mt19937_64 gen;
    double m_max_value;
    double m_min_value;
    const unsigned int max_attempts;
    std::uniform_real_distribution<double> dist;
};


//TODO make min value if the user want to have minimum value and not just be 0 all the time
//
// probably expose some functions in figure.hpp thah validates a side 
// maybe move the map of creators out in another class and have it here 
//
// to make some documentation in obsidian
//
// to make tests
