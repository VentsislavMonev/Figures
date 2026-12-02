#include "Random_factory.hpp"
#include "Figures.hpp"

#include <cmath>
#include <cstddef>
#include <iterator>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

Random_factory::Random_factory(std::shared_ptr<const Figure_registry> registry, double max_value, double min_value, unsigned int max_attempts)
    : Figure_factory(std::move(registry)),
      gen(std::random_device{}()),
      m_min_value(validate_min_value(min_value)),
      m_max_value(validate_max_value(max_value, min_value)),
      max_attempts(validate_max_attempts(max_attempts))
    {
        // not in initializer list because dist needs m_min_value and m_max_value to be initialized first
        dist = std::uniform_real_distribution<double>(m_min_value, m_max_value);
    }

Random_factory::Random_factory(std::shared_ptr<const Figure_registry> registry, double max_value, double min_value, unsigned int max_attempts, std::uint64_t seed)
    : Figure_factory(std::move(registry)),
      gen(seed),
      m_min_value(validate_min_value(min_value)),
      m_max_value(validate_max_value(max_value, min_value)),
      max_attempts(validate_max_attempts(max_attempts))
    {
        // not in initializer list because dist needs m_min_value and m_max_value to be initialized first
        dist = std::uniform_real_distribution<double>(m_min_value, m_max_value);
    }

std::unique_ptr<Figure> Random_factory::create()
{
    const std::map<std::string, Figure_registry::Figure_info>& creators = get_registry().entries();

    if (creators.empty())
        throw std::runtime_error("Random factory has no figure types registered");

    std::uniform_int_distribution<std::size_t> pick(0, creators.size() - 1);        
    std::map<std::string, Figure_registry::Figure_info>::const_iterator it = creators.begin();
    // moves the iterator this many steps
    std::advance(it, pick(gen));

    const std::string &name = it->first;
    const Figure_registry::Figure_info &info = it->second;

    std::vector<double> args(info.argument_count);
    std::string last_error = "No attempts made";
    
    for(unsigned int attempt=0; attempt < max_attempts; ++attempt)
    {
        for( std::size_t i=0; i<args.size(); ++i)
            args[i] = random_double();

        try
        {
            std::unique_ptr<Figure> figure = info.creator(args);
            if(figure != nullptr)
                return figure;
            last_error = "creator for '" + name + "' returned null";
        }
        catch(const std::exception& e)
        {
            last_error = e.what();
        }   
    }
    throw std::runtime_error("Random Factory could not create a valid '" + name + "': " + last_error);    
}

unsigned int Random_factory::validate_max_attempts(unsigned int max_attempts)
{
    if(max_attempts == 0)
        throw std::invalid_argument("max_attempts must be greater than 0");
    return max_attempts;
}

double Random_factory::validate_min_value(double min_value)
{
    if (!(min_value > 0.0) || !std::isfinite(min_value))
        throw std::invalid_argument("Invalid min_value for Random Factory");
    return min_value;
}

double Random_factory::validate_max_value(double max_value, double min_value)
{
    if (!(max_value >= min_value) || !std::isfinite(max_value))
        throw std::invalid_argument("Invalid max_value for Random Factory");
    return max_value;
}

double Random_factory::random_double()
{
    std::uniform_real_distribution<double> dist(m_min_value, m_max_value);
    return dist(gen);
}
