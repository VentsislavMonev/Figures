#include <gtest/gtest.h>
#include <memory>
#include <string>
#include "Figure.hpp"

class Stub_figure : public Figure
{
public:
    double perimeter() const override { return 42.0; }
    std::string stringify() const override { return "stub"; }
    std::unique_ptr<Figure> clone() const override
    {
        return std::make_unique<Stub_figure>(*this);
    }
};

TEST(FigureContract, WorksThroughBasePointer)
{
    std::unique_ptr<Figure> f = std::make_unique<Stub_figure>();
    EXPECT_DOUBLE_EQ(f->perimeter(), 42.0);
    EXPECT_EQ(f->stringify(), "stub");
}

TEST(FigureContract, CloneReturnsDistinctObject)
{
    Stub_figure original;
    auto copy = original.clone();
    ASSERT_NE(copy, nullptr);
    EXPECT_NE(copy.get(), &original);
    EXPECT_EQ(copy->stringify(), original.stringify());
}