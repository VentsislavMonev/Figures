#include <gtest/gtest.h>
#include <cmath>
#include <limits>
#include <memory>
#include <numbers>
#include <stdexcept>
#include <string>

#include "Circle.hpp"

// construction

TEST(CircleConstructionTest, ValidRadiusDoesNotThrow)
{
    EXPECT_NO_THROW(Circle(1.0));
    EXPECT_NO_THROW(Circle(0.0001));
    EXPECT_NO_THROW(Circle(1e9));
}

TEST(CircleConstructionTest, ZeroRadiusThrows)
{
    EXPECT_THROW(Circle(0.0), std::invalid_argument);
}

TEST(CircleConstructionTest, NegativeRadiusThrows)
{
    EXPECT_THROW(Circle(-1.0), std::invalid_argument);
    EXPECT_THROW(Circle(-0.0001), std::invalid_argument);
}

TEST(CircleConstructionTest, NaNRadiusThrows)
{
    EXPECT_THROW(Circle(std::numeric_limits<double>::quiet_NaN()), std::invalid_argument);
}

TEST(CircleConstructionTest, InfiniteRadiusThrows)
{
    EXPECT_THROW(Circle(std::numeric_limits<double>::infinity()), std::invalid_argument);
    EXPECT_THROW(Circle(-std::numeric_limits<double>::infinity()), std::invalid_argument);
}

TEST(CircleConstructionTest, ExceptionMessageIsDescriptive)
{
    try
    {
        Circle c(-5.0);
        FAIL() << "Expected std::invalid_argument";
    }
    catch (const std::invalid_argument& e)
    {
        EXPECT_STREQ(e.what(), "Invalid circle parameters");
    }
}

// perimeter()

TEST(CirclePerimeterTest, UnitRadius)
{
    Circle c(1.0);
    EXPECT_DOUBLE_EQ(c.perimeter(), 2.0 * std::numbers::pi);
}

TEST(CirclePerimeterTest, ArbitraryRadius)
{
    Circle c(2.5);
    EXPECT_DOUBLE_EQ(c.perimeter(), 2.0 * std::numbers::pi * 2.5);
}

TEST(CirclePerimeterTest, SmallRadius)
{
    Circle c(0.001);
    EXPECT_NEAR(c.perimeter(), 2.0 * std::numbers::pi * 0.001, 1e-12);
}

TEST(CirclePerimeterTest, LargeRadius)
{
    Circle c(1e6);
    EXPECT_NEAR(c.perimeter(), 2.0 * std::numbers::pi * 1e6, 1e-6);
}

// stringify()

TEST(CircleStringifyTest, StartsWithCircleName)
{
    Circle c(3.0);
    EXPECT_EQ(c.stringify().rfind("Circle ", 0), 0u);
}

TEST(CircleStringifyTest, ContainsRadius)
{
    Circle c(3.0);
    EXPECT_EQ(c.stringify(), "Circle " + std::to_string(3.0));
}

TEST(CircleStringifyTest, FractionalRadius)
{
    Circle c(2.5);
    EXPECT_EQ(c.stringify(), "Circle " + std::to_string(2.5));
}

// create_from()

TEST(CircleCreateFromTest, ValidRepresentation)
{
    auto figure = Circle::create_from("Circle 4.5");
    ASSERT_NE(figure, nullptr);
    EXPECT_DOUBLE_EQ(figure->perimeter(), 2.0 * std::numbers::pi * 4.5);
}

TEST(CircleCreateFromTest, ResultIsACircle)
{
    auto figure = Circle::create_from("Circle 2");
    EXPECT_NE(dynamic_cast<Circle*>(figure.get()), nullptr);
}

TEST(CircleCreateFromTest, IntegerRadiusAccepted)
{
    auto figure = Circle::create_from("Circle 7");
    EXPECT_DOUBLE_EQ(figure->perimeter(), 2.0 * std::numbers::pi * 7.0);
}

TEST(CircleCreateFromTest, ExtraWhitespaceAccepted)
{
    EXPECT_NO_THROW(Circle::create_from("  Circle    3.0   "));
}

TEST(CircleCreateFromTest, WrongNameThrows)
{
    EXPECT_THROW(Circle::create_from("Square 3.0"), std::invalid_argument);
    EXPECT_THROW(Circle::create_from("circle 3.0"), std::invalid_argument);
}

TEST(CircleCreateFromTest, MissingRadiusThrows)
{
    EXPECT_THROW(Circle::create_from("Circle"), std::invalid_argument);
}

TEST(CircleCreateFromTest, EmptyStringThrows)
{
    EXPECT_THROW(Circle::create_from(""), std::invalid_argument);
}

TEST(CircleCreateFromTest, NonNumericRadiusThrows)
{
    EXPECT_THROW(Circle::create_from("Circle abc"), std::invalid_argument);
}

TEST(CircleCreateFromTest, ExtraTokensThrow)
{
    EXPECT_THROW(Circle::create_from("Circle 3.0 4.0"), std::invalid_argument);
    EXPECT_THROW(Circle::create_from("Circle 3.0 extra"), std::invalid_argument);
    EXPECT_THROW(Circle::create_from("Circle 3.0extra"), std::invalid_argument);
}

TEST(CircleCreateFromTest, InvalidRadiusValueThrows)
{
    EXPECT_THROW(Circle::create_from("Circle 0"), std::invalid_argument);
    EXPECT_THROW(Circle::create_from("Circle -2"), std::invalid_argument);
}

TEST(CircleCreateFromTest, ErrorMessageContainsRepresentation)
{
    try
    {
        Circle::create_from("Square 3.0");
        FAIL() << "Expected std::invalid_argument";
    }
    catch (const std::invalid_argument& e)
    {
        EXPECT_NE(std::string(e.what()).find("Square 3.0"), std::string::npos);
    }
}

// clone()

TEST(CircleCloneTest, CloneIsNotNull)
{
    Circle c(2.0);
    EXPECT_NE(c.clone(), nullptr);
}

TEST(CircleCloneTest, CloneIsDistinctObject)
{
    Circle c(2.0);
    auto copy = c.clone();
    EXPECT_NE(copy.get(), &c);
}

TEST(CircleCloneTest, CloneIsACircle)
{
    Circle c(2.0);
    auto copy = c.clone();
    EXPECT_NE(dynamic_cast<Circle*>(copy.get()), nullptr);
}

TEST(CircleCloneTest, ClonePreservesState)
{
    Circle c(2.0);
    auto copy = c.clone();
    EXPECT_DOUBLE_EQ(copy->perimeter(), c.perimeter());
    EXPECT_EQ(copy->stringify(), c.stringify());
}

TEST(CircleCloneTest, CloneOutlivesOriginal)
{
    std::unique_ptr<Cloneable_figure> copy;
    {
        Circle temp(4.0);
        copy = temp.clone();
    }
    EXPECT_DOUBLE_EQ(copy->perimeter(), 2.0 * std::numbers::pi * 4.0);
}

// Polymorphism through the base interfaces

TEST(CirclePolymorphismTest, UsableThroughFigureInterface)
{
    std::unique_ptr<Figure> f = std::make_unique<Circle>(1.0);
    EXPECT_DOUBLE_EQ(f->perimeter(), 2.0 * std::numbers::pi);
    EXPECT_EQ(f->stringify(), "Circle " + std::to_string(1.0));
}

TEST(CirclePolymorphismTest, UsableThroughPrintableInterface)
{
    std::unique_ptr<Printable> p = std::make_unique<Circle>(2.0);
    EXPECT_EQ(p->stringify(), "Circle " + std::to_string(2.0));
}

TEST(CirclePolymorphismTest, CloneThroughCloneableFigureInterface)
{
    std::unique_ptr<Cloneable_figure> f = std::make_unique<Circle>(5.0);
    auto copy = f->clone();
    EXPECT_DOUBLE_EQ(copy->perimeter(), f->perimeter());
}