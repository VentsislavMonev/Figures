#include <gtest/gtest.h>
#include <memory>
#include <string>
#include "Figure.hpp"

class Stub_figure : public Cloneable_figure
{
public:
    double perimeter() const override { return 42.0; }
    std::string stringify() const override { return "stub"; }

    std::unique_ptr<Figure> create_from(const std::string&) const override
    {
        return std::make_unique<Stub_figure>();
    }

    std::unique_ptr<Cloneable_figure> clone() const override
    {
        return std::make_unique<Stub_figure>(*this);
    }
};

TEST(CloneableFigureContract, WorksThroughBasePointer)
{
    std::unique_ptr<Cloneable_figure> f = std::make_unique<Stub_figure>();
    EXPECT_DOUBLE_EQ(f->perimeter(), 42.0);
    EXPECT_EQ(f->stringify(), "stub");
}

TEST(CloneableFigureContract, CloneReturnsDistinctObject)
{
    Stub_figure original;
    auto copy = original.clone();
    ASSERT_NE(copy, nullptr);
    EXPECT_NE(copy.get(), &original);
    EXPECT_EQ(copy->stringify(), original.stringify());
}

TEST(CloneableFigureContract, CreateFromReturnsFigure)
{
    Stub_figure f;
    auto created = f.create_from("anything");
    ASSERT_NE(created, nullptr);
}