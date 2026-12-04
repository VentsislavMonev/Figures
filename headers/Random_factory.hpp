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
                            double min_value,
                            double max_value, 
                            unsigned int max_attempts = 10'000);

    explicit Random_factory(std::shared_ptr<const Figure_registry> registry,
                            double min_value,
                            double max_value, 
                            unsigned int max_attempts, 
                            std::uint64_t seed);

    virtual std::unique_ptr<Figure> create() override;

private:
    double validate_min_value(double min_value);
    double validate_max_value(double max_value, double min_value);
    unsigned int validate_max_attempts(unsigned int max_attempts);
    double random_double();
    
private:
    std::mt19937_64 gen;
    double m_min_value;
    double m_max_value;
    const unsigned int max_attempts;
    std::uniform_real_distribution<double> dist;
};