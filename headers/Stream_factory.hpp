#pragma once
#include "Figure_factory.hpp"
#include <istream>
#include <cstddef>
#include <vector>
#include <memory>
#include <string>

class Stream_factory : public Figure_factory
{
public:
    explicit Stream_factory(std::shared_ptr<std::istream> is, std::shared_ptr<const Figure_registry> registry);

    std::unique_ptr<Figure> create() override;

private:
    std::vector<double> read_arguments(std::istream& arguments) const;
private:
    std::shared_ptr<std::istream> m_is;
    std::size_t line_number = 0;
};