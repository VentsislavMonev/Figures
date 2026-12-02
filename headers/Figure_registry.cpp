#include "Figure_registry.hpp"
#include "Figures.hpp"

#include <stdexcept>
#include <utility>

void Figure_registry::register_type(const std::string& name, Creator creator, std::size_t argument_count)
{
    creators[name] = {std::move(creator), argument_count};
}

std::unique_ptr<Figure> Figure_registry::create(const std::string& name, const std::vector<double>& args) const
{
    std::map<std::string, Figure_info>::const_iterator it = creators.find(name);

    if (it == creators.end())
        throw std::invalid_argument("Unknown figure '" + name + "'");

    if (args.size() != it->second.argument_count)
        throw std::invalid_argument("Wrong number of arguments for '" + name + "'");

    return it->second.creator(args);
}

Figure_registry make_default_registry()
{
    Figure_registry registry;

    registry.register_type("circle",
                    [](const std::vector<double>& a) { return std::make_unique<Circle>(a[0]); },
                    1);

    registry.register_type("rectangle",
                    [](const std::vector<double>& a) { return std::make_unique<Rectangle>(a[0], a[1]); },
                    2);

    registry.register_type("triangle",
                    [](const std::vector<double>& a) { return std::make_unique<Triangle>(a[0], a[1], a[2]); },
                    3);
                    
    return registry;
}