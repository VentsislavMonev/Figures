#include <gtest/gtest.h>
#include "Triangle.hpp"
#include <cmath>
#include <limits>
#include <memory>
#include <stdexcept>

// constructor tests

TEST(TriangleTest, ConstructsValidTriangle)
{
    EXPECT_NO_THROW(Triangle(3, 4, 5));
}

TEST(TriangleTest, ThrowsForZeroSide)
{
    EXPECT_THROW(Triangle(0, 4, 5), std::invalid_argument);
    EXPECT_THROW(Triangle(4, 0, 5), std::invalid_argument);
    EXPECT_THROW(Triangle(4, 5, 0), std::invalid_argument);
}

TEST(TriangleTest, ThrowsForNegativeSide)
{
    EXPECT_THROW(Triangle(-3, 4, 5), std::invalid_argument);
    EXPECT_THROW(Triangle(3, -4, 5), std::invalid_argument);
    EXPECT_THROW(Triangle(3, 4, -5), std::invalid_argument);
}

TEST(TriangleTest, ThrowsForInvalidTriangleInequality)
{
    EXPECT_THROW(Triangle(1, 2, 4), std::invalid_argument);
    EXPECT_THROW(Triangle(1, 4, 2), std::invalid_argument);
    EXPECT_THROW(Triangle(4, 1, 2), std::invalid_argument);
}

TEST(TriangleTest, ThrowsForInfiniteSide)
{
    EXPECT_THROW(Triangle(std::numeric_limits<double>::infinity(), 4, 5),std::invalid_argument);
    EXPECT_THROW(Triangle(4, std::numeric_limits<double>::infinity(), 5),std::invalid_argument);
    EXPECT_THROW(Triangle(4, 5, std::numeric_limits<double>::infinity()),std::invalid_argument);
}

TEST(TriangleTest, ThrowsForNaNSide)
{
    EXPECT_THROW(Triangle(std::numeric_limits<double>::quiet_NaN(), 4, 5),std::invalid_argument);
    EXPECT_THROW(Triangle(4, std::numeric_limits<double>::quiet_NaN(), 5),std::invalid_argument);
    EXPECT_THROW(Triangle(4, 5, std::numeric_limits<double>::quiet_NaN()),std::invalid_argument);
}

TEST(TriangleTest, ThrowsWhenSumOverflows)
{
    double large = std::numeric_limits<double>::max();
    double huge = 1.0e308;

    EXPECT_THROW(Triangle(huge, huge, huge), std::invalid_argument);
    EXPECT_THROW(Triangle(large, large, large), std::invalid_argument);
}

// perimeter tests

TEST(TriangleTest, CalculatesPerimeterCorrectly)
{
    Triangle triangle(3, 4, 5);

    EXPECT_DOUBLE_EQ(triangle.perimeter(), 12.0);
}

TEST(TriangleTest, CalculatesPerimeterForEquilateralTriangle)
{
    Triangle triangle(5, 5, 5);

    EXPECT_DOUBLE_EQ(triangle.perimeter(), 15.0);
}

TEST(TriangleTest, CalculatesPerimeterForDecimalSides)
{
    Triangle triangle(2.5, 3.5, 4.0);

    EXPECT_DOUBLE_EQ(triangle.perimeter(), 10.0);
}

// stringify tests

TEST(TriangleTest, StringifiesCorrectly)
{
    Triangle triangle(3, 4, 5);

    EXPECT_EQ(triangle.stringify(),"Triangle 3.000000 4.000000 5.000000");
}

TEST(TriangleTest, Stringifies_decimal_correctly)
{
    Triangle triangle(3.3, 4.5, 5.6);

    EXPECT_EQ(triangle.stringify(),"Triangle 3.300000 4.500000 5.600000");
}

// create_from tests

TEST(TriangleTest, CreatesTriangleFromValidRepresentation)
{
    Triangle prototype(3, 4, 5);

    std::unique_ptr<Figure> figure = prototype.create_from("Triangle 6 8 10");

    ASSERT_NE(figure, nullptr);

    EXPECT_DOUBLE_EQ(figure->perimeter(), 24.0);
    EXPECT_EQ(figure->stringify(),"Triangle 6.000000 8.000000 10.000000");
}

TEST(TriangleTest, ExtraWhitespaceAccepted)
{
    Triangle prototype(3, 4, 5);

    EXPECT_NO_THROW(prototype.create_from("  Triangle    3.0   4        5.1"));
}

TEST(TriangleTest, ThrowsForIncorrectName)
{
    Triangle prototype(3, 4, 5);

    EXPECT_THROW(prototype.create_from("Square 3 4 5"),std::invalid_argument);
    EXPECT_THROW(prototype.create_from("triangle 3 4 5"),std::invalid_argument);
}

TEST(TriangleTest, ThrowsForMissingParameters)
{
    Triangle prototype(3, 4, 5);

    EXPECT_THROW(prototype.create_from("Triangle 3 4"),std::invalid_argument);
}

TEST(TriangleTest, ThrowsForExtraParameters)
{
    Triangle prototype(3, 4, 5);

    EXPECT_THROW(prototype.create_from("Triangle 3 4 5 6"),std::invalid_argument);
}

TEST(TriangleTest, ThrowsForNonNumericParameters)
{
    Triangle prototype(3, 4, 5);

    EXPECT_THROW(prototype.create_from("Triangle a b c"),std::invalid_argument);
}

TEST(TriangleTest, ThrowsForInvalidTriangleRepresentation)
{
    Triangle prototype(3, 4, 5);

    EXPECT_THROW(prototype.create_from("Triangle 1 2 3"),std::invalid_argument);
}

TEST(TriangleTest, ThrowsForAlmostValidRepresentation)
{
    Triangle prototype(3, 4, 5);

    EXPECT_THROW(prototype.create_from("Triangle 4 5b 6"),std::invalid_argument);
}

TEST(TriangleTest, ThrowsForEmptyRepresentation)
{
    Triangle prototype(3, 4, 5);

    EXPECT_THROW(prototype.create_from(""),std::invalid_argument);
}

// Clone tests

TEST(TriangleTest, ClonesTriangleCorrectly)
{
    Triangle triangle(3, 4, 5);

    std::unique_ptr<Cloneable_figure> cloned = triangle.clone();

    ASSERT_NE(cloned, nullptr);

    EXPECT_DOUBLE_EQ(cloned->perimeter(), triangle.perimeter());
    EXPECT_EQ(cloned->stringify(), triangle.stringify());
}

TEST(TriangleTest, CloneCreatesIndependentObject)
{
    Triangle triangle(3, 4, 5);

    auto cloned = triangle.clone();

    ASSERT_NE(cloned.get(), &triangle);
    EXPECT_DOUBLE_EQ(cloned->perimeter(), 12.0);
}
