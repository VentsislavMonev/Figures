#include "Random_factory.hpp"
#include "Figures.hpp"

Random_factory::Random_factory(double max_value) 
    : gen(std::random_device{}()), m_max_value(validate_max_value(max_value))
{
    register_defaults();
}

Random_factory::Random_factory(double max_value, std::uint64_t seed) 
    : gen(seed), m_max_value(validate_max_value(max_value))
{
    register_defaults();
}

void Random_factory::register_type(const std::string &name, Creator creator, size_t argument_count)
{
    creators[name] = {std::move(creator), argument_count};
}
std::unique_ptr<Figure> Random_factory::create()
{
    if (creators.empty())
        throw std::runtime_error("Random Factory has no figure types registered");

    std::uniform_int_distribution<std::size_t> pick(0, creators.size() - 1);

    std::map<std::string, Figure_info>::const_iterator it = creators.begin();
    // moves the iterator this many steps
    std::advance(it, pick(gen));

    const std::string &name = it->first;
    const Figure_info &info = it->second;

    std::vector<double> args(info.argument_count);
    std::string last_error;

    constexpr int max_attempts = 10000;
    for (int attempt = 0; attempt < max_attempts; ++attempt)
    {
        for (std::size_t i = 0; i < args.size(); ++i)
            args[i] = random_double();

        try
        {
            std::unique_ptr<Figure> figure = info.creator(args);
            if (figure) return figure;
            last_error = "creator for '" + name + "' returned null";
        }
        catch (const std::invalid_argument &e)
        {
            last_error = e.what();
        }
    }
    throw std::runtime_error("Random Factory could not create a valid '" + name + "': " + last_error);
}

bool Random_factory::validate_max_value(double max_value)
{
    // !(x > 0) also rejects NaN
    if (!(max_value > 0.0) || !std::isfinite(max_value))
        throw std::invalid_argument("Invalid max_value for Random Factory");
    return max_value;
}

void Random_factory::register_defaults()
{
    register_type(  "Circle", 
                    [](const std::vector<double> &a) {return std::make_unique<Circle>(a[0]);},
                    1
                );

    register_type(  "Rectangle",
                    [](const std::vector<double> &a) {return std::make_unique<Rectangle>(a[0], a[1]);},
                    2
                );

    register_type(  "Triangle",
                    [](const std::vector<double> &a) {return std::make_unique<Triangle>(a[0], a[1], a[2]);},
                    3
                );
}

double Random_factory::random_double()
{
    std::uniform_real_distribution<double> dist(0.0, m_max_value);
    return m_max_value - dist(gen);
}
