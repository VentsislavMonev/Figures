#pragma once
#include "Figure_factory.hpp"
#include <functional>
#include <istream>
#include <map>
#include <memory>
#include <string>

class Stream_factory : public Figure_factory
{
public:
    using Creator = std::function<std::unique_ptr<Figure>(const std::string &)>;

    explicit Stream_factory(std::istream &is);

    void register_type(const std::string &name, Creator creator, size_t argument_count);

    std::unique_ptr<Figure> create() override;

private:
    std::istream &in;
    
    struct Figure_info
    {
        Creator creator;
        std::size_t argument_count;
    };
    std::map<std::string, Figure_info> creators;

};