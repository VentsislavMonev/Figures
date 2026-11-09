#include "Rectangle.hpp"
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>
#include <string>

#include <gtest/gtest.h>

namespace
{
constexpr double infinity = std::numeric_limits<double>::infinity();
constexpr double NaN = std::numeric_limits<double>::quiet_NaN();
}

// Construction

TEST(RectangleConstructionTest, ValidSidesDoNotThrow)
{
    EXPECT_NO_THROW(Rectangle(1.0, 1.0));
    EXPECT_NO_THROW(Rectangle(3.0, 7.5));
    EXPECT_NO_THROW(Rectangle(0.0001, 1e9));
}

TEST(RectangleConstructionTest, ZeroSideThrows)
{
    EXPECT_THROW(Rectangle(0.0, 1.0), std::invalid_argument);
    EXPECT_THROW(Rectangle(1.0, 0.0), std::invalid_argument);
    EXPECT_THROW(Rectangle(0.0, 0.0), std::invalid_argument);
}

TEST(RectangleConstructionTest, NegativeSideThrows)
{
    EXPECT_THROW(Rectangle(-1.0, 2.0), std::invalid_argument);
    EXPECT_THROW(Rectangle(2.0, -1.0), std::invalid_argument);
    EXPECT_THROW(Rectangle(-1.0, -1.0), std::invalid_argument);
}

TEST(RectangleConstructionTest, NaNSideThrows)
{
    EXPECT_THROW(Rectangle(NaN, 1.0), std::invalid_argument);
    EXPECT_THROW(Rectangle(1.0, NaN), std::invalid_argument);
    EXPECT_THROW(Rectangle(NaN, NaN), std::invalid_argument);
}

TEST(RectangleConstructionTest, infinityiniteSideThrows)
{
    EXPECT_THROW(Rectangle(infinity, 1.0), std::invalid_argument);
    EXPECT_THROW(Rectangle(1.0, infinity), std::invalid_argument);
    EXPECT_THROW(Rectangle(-infinity, 1.0), std::invalid_argument);
    EXPECT_THROW(Rectangle(1.0, -infinity), std::invalid_argument);
}

TEST(RectangleConstructionTest, ExceptionMessageIsDescriptive)
{
    try
    {
        Rectangle r(-1.0, 2.0);
        FAIL() << "Expected std::invalid_argument";
    }
    catch (const std::invalid_argument& e)
    {
        EXPECT_STREQ(e.what(), "Invalid rectangle parameters");
    }
}

// perimeter()

TEST(RectanglePerimeterTest, Square)
{
    Rectangle r(4.0, 4.0);
    EXPECT_DOUBLE_EQ(r.perimeter(), 16.0);
}

TEST(RectanglePerimeterTest, GenericRectangle)
{
    Rectangle r(3.0, 5.0);
    EXPECT_DOUBLE_EQ(r.perimeter(), 16.0);
}

TEST(RectanglePerimeterTest, FractionalSides)
{
    Rectangle r(2.5, 1.5);
    EXPECT_DOUBLE_EQ(r.perimeter(), 8.0);
}

TEST(RectanglePerimeterTest, SideOrderDoesNotMatter)
{
    Rectangle a(3.0, 8.0);
    Rectangle b(8.0, 3.0);
    EXPECT_DOUBLE_EQ(a.perimeter(), b.perimeter());
}

TEST(RectanglePerimeterTest, VerySmallSides)
{
    Rectangle r(0.001, 0.002);
    EXPECT_NEAR(r.perimeter(), 0.006, 1e-12);
}

TEST(RectanglePerimeterTest, VeryLargeSides)
{
    Rectangle r(1e9, 2e9);
    EXPECT_DOUBLE_EQ(r.perimeter(), 6e9);
}

// stringify()

TEST(RectangleStringifyTest, StartsWithRectangleName)
{
    Rectangle r(3.0, 4.0);
    EXPECT_EQ(r.stringify().rfind("Rectangle ", 0), 0u);
}

TEST(RectangleStringifyTest, ExactFormat)
{
    Rectangle r(3.0, 4.5);
    EXPECT_EQ(r.stringify(), "Rectangle " + std::to_string(3.0) + " " + std::to_string(4.5));
}

TEST(RectangleStringifyTest, PreservesSideOrder)
{
    Rectangle a(1.0, 2.0);
    Rectangle b(2.0, 1.0);
    EXPECT_NE(a.stringify(), b.stringify());
}

// create_from()

class RectangleCreateFromTest : public ::testing::Test
{
protected:
    Rectangle prototype{1.0, 1.0};
};

TEST_F(RectangleCreateFromTest, ValidRepresentation)
{
    auto figure = prototype.create_from("Rectangle 3 5");
    ASSERT_NE(figure, nullptr);
    EXPECT_DOUBLE_EQ(figure->perimeter(), 16.0);
}

TEST_F(RectangleCreateFromTest, ResultIsARectangle)
{
    auto figure = prototype.create_from("Rectangle 2 3");
    EXPECT_NE(dynamic_cast<Rectangle*>(figure.get()), nullptr);
}

TEST_F(RectangleCreateFromTest, DecimalSidesAccepted)
{
    auto figure = prototype.create_from("Rectangle 2.5 1.5");
    EXPECT_DOUBLE_EQ(figure->perimeter(), 8.0);
}

TEST_F(RectangleCreateFromTest, ExtraWhitespaceAccepted)
{
    EXPECT_NO_THROW(prototype.create_from("   Rectangle    3.0    4.0   "));
}

TEST_F(RectangleCreateFromTest, WrongNameThrows)
{
    EXPECT_THROW(prototype.create_from("Circle 3 4"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("rectangle 3 4"), std::invalid_argument); // case-sensitive
}

TEST_F(RectangleCreateFromTest, MissingSidesThrow)
{
    EXPECT_THROW(prototype.create_from("Rectangle"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("Rectangle 3"), std::invalid_argument);
}

TEST_F(RectangleCreateFromTest, EmptyStringThrows)
{
    EXPECT_THROW(prototype.create_from(""), std::invalid_argument);
}

TEST_F(RectangleCreateFromTest, NonNumericSidesThrow)
{
    EXPECT_THROW(prototype.create_from("Rectangle abc 4"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("Rectangle 3 xyz"), std::invalid_argument);
}

TEST_F(RectangleCreateFromTest, ExtraTokensThrow)
{
    EXPECT_THROW(prototype.create_from("Rectangle 3 4 5"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("Rectangle 3 4 extra"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("Rectangle 3 4extra"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("Rectangle 3extra 4"), std::invalid_argument);
}

TEST_F(RectangleCreateFromTest, InvalidSideValuesThrow)
{
    EXPECT_THROW(prototype.create_from("Rectangle 0 4"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("Rectangle 3 0"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("Rectangle 0 0"), std::invalid_argument);

    EXPECT_THROW(prototype.create_from("Rectangle -3 4"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("Rectangle 3 -4"), std::invalid_argument);
    EXPECT_THROW(prototype.create_from("Rectangle -3 -4"), std::invalid_argument);
}

TEST_F(RectangleCreateFromTest, DoesNotDependOnPrototypeState)
{
    Rectangle other(100.0, 200.0);
    auto a = prototype.create_from("Rectangle 5 6");
    auto b = other.create_from("Rectangle 5 6");
    EXPECT_DOUBLE_EQ(a->perimeter(), b->perimeter());
    EXPECT_EQ(a->stringify(), b->stringify());
}

// clone()

TEST(RectangleCloneTest, CloneIsNotNull)
{
    Rectangle r(2.0, 3.0);
    EXPECT_NE(r.clone(), nullptr);
}

TEST(RectangleCloneTest, CloneIsDistinctObject)
{
    Rectangle r(2.0, 3.0);
    auto copy = r.clone();
    EXPECT_NE(copy.get(), &r);
}

TEST(RectangleCloneTest, CloneIsARectangle)
{
    Rectangle r(2.0, 3.0);
    auto copy = r.clone();
    EXPECT_NE(dynamic_cast<Rectangle*>(copy.get()), nullptr);
}

TEST(RectangleCloneTest, ClonePreservesState)
{
    Rectangle r(2.0, 3.0);
    auto copy = r.clone();
    EXPECT_DOUBLE_EQ(copy->perimeter(), r.perimeter());
    EXPECT_EQ(copy->stringify(), r.stringify());
}

TEST(RectangleCloneTest, CloneOutlivesOriginal)
{
    std::unique_ptr<Cloneable_figure> copy;
    {
        Rectangle temp(4.0, 5.0);
        copy = temp.clone();
    }
    EXPECT_DOUBLE_EQ(copy->perimeter(), 18.0);
}

// ---------------------------------------------------------------------------
// Polymorphism through the base interfaces
// ---------------------------------------------------------------------------

TEST(RectanglePolymorphismTest, UsableThroughFigureInterface)
{
    std::unique_ptr<Figure> f = std::make_unique<Rectangle>(2.0, 3.0);
    EXPECT_DOUBLE_EQ(f->perimeter(), 10.0);
    EXPECT_EQ(f->stringify(),
              "Rectangle " + std::to_string(2.0) + " " + std::to_string(3.0));
}

TEST(RectanglePolymorphismTest, UsableThroughPrintableInterface)
{
    std::unique_ptr<Printable> p = std::make_unique<Rectangle>(1.0, 2.0);
    EXPECT_EQ(p->stringify(),
              "Rectangle " + std::to_string(1.0) + " " + std::to_string(2.0));
}

TEST(RectanglePolymorphismTest, CloneThroughCloneableFigureInterface)
{
    std::unique_ptr<Cloneable_figure> f = std::make_unique<Rectangle>(5.0, 6.0);
    auto copy = f->clone();
    EXPECT_DOUBLE_EQ(copy->perimeter(), f->perimeter());
}