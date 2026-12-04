#include <gtest/gtest.h>

#include "Figures.hpp"
#include "Figure_registry.hpp"
#include "Random_factory.hpp"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <memory>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace
{

constexpr double kMin = 1.0;
constexpr double kMax = 10.0;
constexpr unsigned int kAttempts = 100;
constexpr std::uint64_t kSeed = 42;

// Minimal figure, so most tests do not depend on the real figures.
class Fake_figure : public Figure
{
public:
    Fake_figure(std::string name, std::vector<double> args)
        : m_name(std::move(name)), m_args(std::move(args)) {}

    double perimeter() const override { return 0.0; }

    std::string stringify() const override { return m_name; }

    std::unique_ptr<Figure> clone() const override
    {
        return std::make_unique<Fake_figure>(*this);
    }

    const std::vector<double>& args() const { return m_args; }

private:
    std::string m_name;
    std::vector<double> m_args;
};

Figure_registry::Creator fake_creator(const std::string& name)
{
    return [name](const std::vector<double>& a) -> std::unique_ptr<Figure>
    {
        return std::make_unique<Fake_figure>(name, a);
    };
}

std::shared_ptr<Figure_registry> fake_registry(std::size_t argument_count)
{
    auto registry = std::make_shared<Figure_registry>();
    registry->register_type("fake", fake_creator("fake"), argument_count);
    return registry;
}

std::shared_ptr<Figure_registry> three_type_registry()
{
    auto registry = std::make_shared<Figure_registry>();
    registry->register_type("a", fake_creator("a"), 1);
    registry->register_type("b", fake_creator("b"), 2);
    registry->register_type("c", fake_creator("c"), 3);
    return registry;
}

Random_factory make_factory(std::shared_ptr<const Figure_registry> registry,
                            std::uint64_t seed = kSeed,
                            double min_value = kMin,
                            double max_value = kMax,
                            unsigned int attempts = kAttempts)
{
    return Random_factory(std::move(registry), min_value, max_value, attempts, seed);
}

std::vector<double> args_of(const Figure& figure)
{
    return dynamic_cast<const Fake_figure&>(figure).args();
}

// Records the type and arguments of the next `count` figures.
std::vector<std::pair<std::string, std::vector<double>>> sequence(Random_factory& factory, int count)
{
    std::vector<std::pair<std::string, std::vector<double>>> result;
    for (int i = 0; i < count; ++i)
    {
        auto figure = factory.create();
        result.emplace_back(figure->stringify(), args_of(*figure));
    }
    return result;
}

// ---------- Constructor validation ----------

TEST(RandomFactoryConstructor, AcceptsValidParameters)
{
    EXPECT_NO_THROW(make_factory(fake_registry(1)));
}

TEST(RandomFactoryConstructor, RejectsInvalidMinValue)
{
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    for (double bad : {0.0, -1.0, inf, -inf, nan})
    {
        SCOPED_TRACE(bad);
        EXPECT_THROW(make_factory(fake_registry(1), kSeed, bad, kMax), std::invalid_argument);
    }
}

TEST(RandomFactoryConstructor, RejectsInvalidMaxValue)
{
    const double inf = std::numeric_limits<double>::infinity();
    const double nan = std::numeric_limits<double>::quiet_NaN();

    for (double bad : {0.5, 0.0, -1.0, inf, -inf, nan})
    {
        SCOPED_TRACE(bad);
        EXPECT_THROW(make_factory(fake_registry(1), kSeed, kMin, bad), std::invalid_argument);
    }
}

TEST(RandomFactoryConstructor, RejectsZeroAttempts)
{
    EXPECT_THROW(make_factory(fake_registry(1), kSeed, kMin, kMax, 0), std::invalid_argument);
}

TEST(RandomFactoryConstructor, UnseededConstructorCreatesFigures)
{
    Random_factory factory(fake_registry(1), kMin, kMax);
    EXPECT_NE(factory.create(), nullptr);
}

// ---------- Randomness ----------

TEST(RandomFactoryRandomness, SameSeedGivesSameSequence)
{
    auto first = make_factory(three_type_registry(), 123);
    auto second = make_factory(three_type_registry(), 123);

    EXPECT_EQ(sequence(first, 100), sequence(second, 100));
}

TEST(RandomFactoryRandomness, DifferentSeedsGiveDifferentSequences)
{
    auto first = make_factory(three_type_registry(), 1);
    auto second = make_factory(three_type_registry(), 2);

    EXPECT_NE(sequence(first, 100), sequence(second, 100));
}

TEST(RandomFactoryRandomness, ConsecutiveFiguresDiffer)
{
    auto factory = make_factory(fake_registry(1));
    std::set<double> values;

    for (int i = 0; i < 100; ++i)
        values.insert(args_of(*factory.create()).at(0));

    EXPECT_GT(values.size(), 95u);
}

TEST(RandomFactoryRandomness, ValuesStayInRangeAndCoverIt)
{
    auto factory = make_factory(fake_registry(3));
    double lowest = kMax;
    double highest = kMin;

    for (int i = 0; i < 1000; ++i)
    {
        for (double value : args_of(*factory.create()))
        {
            ASSERT_GE(value, kMin);
            ASSERT_LE(value, kMax);
            lowest = std::min(lowest, value);
            highest = std::max(highest, value);
        }
    }

    EXPECT_LT(lowest, kMin + 0.5);
    EXPECT_GT(highest, kMax - 0.5);
}

TEST(RandomFactoryRandomness, EqualMinAndMaxGivesThatValue)
{
    auto factory = make_factory(fake_registry(3), kSeed, 5.0, 5.0);

    EXPECT_EQ(args_of(*factory.create()), std::vector<double>(3, 5.0));
}

TEST(RandomFactoryRandomness, PicksEveryRegisteredType)
{
    auto factory = make_factory(three_type_registry());
    std::set<std::string> names;

    for (int i = 0; i < 300; ++i)
        names.insert(factory.create()->stringify());

    EXPECT_EQ(names, (std::set<std::string>{"a", "b", "c"}));
}

// ---------- create() ----------

TEST(RandomFactoryCreate, PassesRequestedNumberOfArguments)
{
    for (std::size_t count : {0u, 1u, 2u, 3u, 10u})
    {
        SCOPED_TRACE(count);
        auto factory = make_factory(fake_registry(count));
        EXPECT_EQ(args_of(*factory.create()).size(), count);
    }
}

TEST(RandomFactoryCreate, ThrowsOnEmptyRegistry)
{
    auto factory = make_factory(std::make_shared<Figure_registry>());

    EXPECT_THROW(factory.create(), std::runtime_error);
}

TEST(RandomFactoryCreate, SeesTypesRegisteredAfterConstruction)
{
    auto registry = std::make_shared<Figure_registry>();
    auto factory = make_factory(registry);

    registry->register_type("late", fake_creator("late"), 1);

    EXPECT_EQ(factory.create()->stringify(), "late");
}

TEST(RandomFactoryCreate, RetriesUntilCreatorSucceeds)
{
    auto calls = std::make_shared<int>(0);
    auto registry = std::make_shared<Figure_registry>();
    registry->register_type("flaky",
        [calls](const std::vector<double>& a) -> std::unique_ptr<Figure>
        {
            if (++*calls < 5)
                throw std::invalid_argument("not yet");
            return std::make_unique<Fake_figure>("flaky", a);
        }, 1);
    auto factory = make_factory(registry);

    EXPECT_NE(factory.create(), nullptr);
    EXPECT_EQ(*calls, 5);
}

TEST(RandomFactoryCreate, GivesUpAfterMaxAttemptsAndReportsReason)
{
    auto calls = std::make_shared<int>(0);
    auto registry = std::make_shared<Figure_registry>();
    registry->register_type("broken",
        [calls](const std::vector<double>&) -> std::unique_ptr<Figure>
        {
            ++*calls;
            throw std::invalid_argument("always bad");
        }, 1);
    auto factory = make_factory(registry, kSeed, kMin, kMax, 7);

    try
    {
        factory.create();
        FAIL() << "expected std::runtime_error";
    }
    catch (const std::runtime_error& e)
    {
        const std::string message = e.what();
        EXPECT_NE(message.find("broken"), std::string::npos);
        EXPECT_NE(message.find("always bad"), std::string::npos);
    }
    EXPECT_EQ(*calls, 7);
}

TEST(RandomFactoryCreate, TreatsNullFigureAsFailure)
{
    auto calls = std::make_shared<int>(0);
    auto registry = std::make_shared<Figure_registry>();
    registry->register_type("null",
        [calls](const std::vector<double>&) -> std::unique_ptr<Figure>
        {
            ++*calls;
            return nullptr;
        }, 1);
    auto factory = make_factory(registry, kSeed, kMin, kMax, 3);

    EXPECT_THROW(factory.create(), std::runtime_error);
    EXPECT_EQ(*calls, 3);
}

// ---------- With the real figures ----------

TEST(RandomFactoryIntegration, DefaultRegistryProducesValidFigures)
{
    auto registry = std::make_shared<Figure_registry>(make_default_registry());
    auto factory = make_factory(registry);

    for (int i = 0; i < 500; ++i)
    {
        auto figure = factory.create();
        ASSERT_NE(figure, nullptr);
        EXPECT_GT(figure->perimeter(), 0.0);
    }
}

TEST(RandomFactoryIntegration, SameSeedGivesSameRealFigures)
{
    auto registry = std::make_shared<Figure_registry>(make_default_registry());
    auto first = make_factory(registry);
    auto second = make_factory(registry);

    for (int i = 0; i < 100; ++i)
        EXPECT_EQ(first.create()->stringify(), second.create()->stringify());
}

TEST(RandomFactoryIntegration, ThrowsWhenTriangleCanNeverBeValid)
{
    auto registry = std::make_shared<Figure_registry>();
    registry->register_type("triangle",
        [](const std::vector<double>& a) -> std::unique_ptr<Figure>
        {
            return std::make_unique<Triangle>(a[0], a[1], a[2]);
        }, 3);
    // The sum of three sides this large always overflows.
    const double huge = std::numeric_limits<double>::max();
    auto factory = make_factory(registry, kSeed, huge, huge, 10);

    EXPECT_THROW(factory.create(), std::runtime_error);
}

} // namespace`