#pragma once
#include "Figure.hpp"

#include <cstddef>
#include <functional>
#include <map>
#include <memory>
#include <string>
#include <vector>

class Figure_registry
{
public:
    using Creator = std::function<std::unique_ptr<Figure>(const std::vector<double>&)>;

    struct Figure_info
    {
        Creator creator;
        std::size_t argument_count;
    };

    void register_type(const std::string& name, Creator creator, std::size_t argument_count);
    std::unique_ptr<Figure> create(const std::string& name, const std::vector<double>& args) const;
    const std::map<std::string, Figure_info>& entries() const { return creators; }

private:
    std::map<std::string, Figure_info> creators;
};

Figure_registry make_default_registry();