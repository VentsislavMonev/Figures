#pragma once
#include "Figure.hpp"
#include "Figure_registry.hpp"

#include <memory>
#include <stdexcept>
#include <utility>

class Figure_factory
{
public:
    virtual ~Figure_factory() = default;

    virtual std::unique_ptr<Figure> create() = 0;
protected:
    explicit Figure_factory(std::shared_ptr<const Figure_registry> registry)
        : m_registry(std::move(registry))
    {
        if(m_registry == nullptr)
            throw std::invalid_argument("Figure_factory requires a non null Figure_registry");
    }

    const Figure_registry& get_registry() const
    {
        return *m_registry;
    }

private:
    std::shared_ptr<const Figure_registry> m_registry;
};