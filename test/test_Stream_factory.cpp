#include "Stream_factory.hpp"
#include "Figure_registry.hpp"

#include <gtest/gtest.h>

#include <fstream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <streambuf>
#include <string>
#include <vector>

namespace
{
    // ADAPT HERE if your default registry has no "circle" taking one number.
    std::unique_ptr<Figure> make_any_figure()
    {
        return make_default_registry().create("circle", {1.0});
    }

    struct Call
    {
        std::string type;
        std::vector<double> args;
    };

    // A stream buffer that fails on the first read, which sets badbit.
    class Failing_buffer : public std::streambuf
    {
    protected:
        int_type underflow() override { throw std::runtime_error("device error"); }
    };

    class StreamFactoryTest : public ::testing::Test
    {
    protected:
        std::shared_ptr<std::vector<Call>> calls = std::make_shared<std::vector<Call>>();
        std::shared_ptr<Figure_registry> registry = std::make_shared<Figure_registry>();

        void SetUp() override
        {
            add_spy("zero", 0);
            add_spy("one", 1);
            add_spy("two", 2);
            add_spy("three", 3);
        }

        void add_spy(const std::string& name, std::size_t count)
        {
            auto log = calls;
            registry->register_type(
                name,
                [log, name](const std::vector<double>& args) {
                    log->push_back({name, args});
                    return make_any_figure();
                },
                count);
        }

        Stream_factory make_factory(const std::string& text)
        {
            return Stream_factory(std::make_shared<std::istringstream>(text), registry);
        }

        void expect_call(std::size_t index, const std::string& type,
                         const std::vector<double>& args)
        {
            ASSERT_LT(index, calls->size());
            EXPECT_EQ((*calls)[index].type, type);
            EXPECT_EQ((*calls)[index].args, args);
        }

        static std::string error_of(Stream_factory& factory)
        {
            try
            {
                factory.create();
            }
            catch (const std::invalid_argument& e)
            {
                return e.what();
            }
            ADD_FAILURE() << "expected std::invalid_argument";
            return {};
        }
    };
}

// ---------- Construction ----------

TEST_F(StreamFactoryTest, NullStreamThrows)
{
    EXPECT_THROW(Stream_factory(nullptr, registry), std::invalid_argument);
}

TEST_F(StreamFactoryTest, NullRegistryThrows)
{
    EXPECT_THROW(Stream_factory(std::make_shared<std::istringstream>(""), nullptr), std::invalid_argument);
}

TEST_F(StreamFactoryTest, UnopenedFileThrows)
{
    auto file = std::make_shared<std::ifstream>("no_such_dir/no_such_file.txt");
    EXPECT_THROW(Stream_factory(file, registry), std::invalid_argument);
}

TEST_F(StreamFactoryTest, ConstructionConsumesNothing)
{
    auto input = std::make_shared<std::istringstream>("one 1\n");
    Stream_factory factory(input, registry);
    EXPECT_EQ(input->tellg(), std::streampos(0));
    EXPECT_TRUE(calls->empty());
}

// ---------- End of input ----------

class EmptyInputTest : public StreamFactoryTest,
                       public ::testing::WithParamInterface<const char*> {};

TEST_P(EmptyInputTest, ReturnsNullRepeatedly)
{
    auto factory = make_factory(GetParam());
    for (int i = 0; i < 3; ++i)
        EXPECT_EQ(factory.create(), nullptr);
    EXPECT_TRUE(calls->empty());
}

INSTANTIATE_TEST_SUITE_P(Blank, EmptyInputTest,
    ::testing::Values("", "\n", "\n\n\n", "   ", " \t \n\t\n", "\r\n\r\n"));

TEST_F(StreamFactoryTest, LastLineWithoutNewline)
{
    auto factory = make_factory("one 1");
    EXPECT_NE(factory.create(), nullptr);
    EXPECT_EQ(factory.create(), nullptr);
    EXPECT_EQ(factory.create(), nullptr);
}

TEST_F(StreamFactoryTest, LastLineWithNewline)
{
    auto factory = make_factory("one 1\n");
    EXPECT_NE(factory.create(), nullptr);
    EXPECT_EQ(factory.create(), nullptr);
}

TEST_F(StreamFactoryTest, TrailingBlankLines)
{
    auto factory = make_factory("one 1\n\n  \n\t\n");
    EXPECT_NE(factory.create(), nullptr);
    EXPECT_EQ(factory.create(), nullptr);
}

// ---------- Parsing ----------

TEST_F(StreamFactoryTest, TypeWithNoArguments)
{
    auto factory = make_factory("zero");
    EXPECT_NE(factory.create(), nullptr);
    expect_call(0, "zero", {});
}

TEST_F(StreamFactoryTest, ArgumentsKeepTheirOrder)
{
    auto factory = make_factory("three 3 1 2");
    EXPECT_NE(factory.create(), nullptr);
    expect_call(0, "three", {3, 1, 2});
}

TEST_F(StreamFactoryTest, NumberFormats)
{
    auto factory = make_factory("three -2.5 +4 .5\nthree 1e3 2.5E-2 0\n");
    EXPECT_NE(factory.create(), nullptr);
    EXPECT_NE(factory.create(), nullptr);
    expect_call(0, "three", {-2.5, 4.0, 0.5});
    expect_call(1, "three", {1000.0, 0.025, 0.0});
}

TEST_F(StreamFactoryTest, IrregularWhitespace)
{
    auto factory = make_factory(" \t two \t\t 1    2 \t ");
    EXPECT_NE(factory.create(), nullptr);
    expect_call(0, "two", {1, 2});
}

TEST_F(StreamFactoryTest, ReadsOneLinePerCall)
{
    auto input = std::make_shared<std::istringstream>("one 1\none 2\n");
    Stream_factory factory(input, registry);
    EXPECT_NE(factory.create(), nullptr);
    EXPECT_EQ(calls->size(), 1u);

    std::string rest;
    std::getline(*input, rest);
    EXPECT_EQ(rest, "one 2");
}

TEST_F(StreamFactoryTest, SkipsBlankLinesBetweenFigures)
{
    auto factory = make_factory("\n\none 1\n\n \t\ntwo 2 3\n");
    EXPECT_NE(factory.create(), nullptr);
    EXPECT_NE(factory.create(), nullptr);
    EXPECT_EQ(factory.create(), nullptr);
    expect_call(0, "one", {1});
    expect_call(1, "two", {2, 3});
}

TEST_F(StreamFactoryTest, ArgumentsDoNotContinueOnNextLine)
{
    auto factory = make_factory("two 1\n2\n");
    EXPECT_THROW(factory.create(), std::invalid_argument);
    EXPECT_TRUE(calls->empty());
}

TEST_F(StreamFactoryTest, ManyLines)
{
    std::string text;
    for (int i = 0; i < 1000; ++i)
        text += "one " + std::to_string(i) + "\n";

    auto factory = make_factory(text);
    int count = 0;
    while (factory.create())
        ++count;

    ASSERT_EQ(count, 1000);
    expect_call(999, "one", {999});
}

// ---------- Bad input ----------

class BadArgumentTest : public StreamFactoryTest,
                        public ::testing::WithParamInterface<const char*> {};

TEST_P(BadArgumentTest, ThrowsAndCreatesNothing)
{
    auto factory = make_factory(GetParam());
    EXPECT_THROW(factory.create(), std::invalid_argument);
    EXPECT_TRUE(calls->empty());
}

INSTANTIATE_TEST_SUITE_P(Malformed, BadArgumentTest,
    ::testing::Values("one abc", "one 1.5x", "one x1", "two 1,5", "two 1 two",
                      "one --1", "one 1.2.x", "one 1e999", "one #", "two 1 2 // note"));

// These rely on Figure_registry::create throwing std::invalid_argument.
INSTANTIATE_TEST_SUITE_P(RejectedByRegistry, BadArgumentTest,
    ::testing::Values("hexagon 1", "ONE 1", "1 2 3", "one", "one 1 2", "zero 1", "three 1 2"));

TEST_F(StreamFactoryTest, ErrorNamesLineAndType)
{
    auto factory = make_factory("one 1\n\n\ntwo 1 bad\n");
    EXPECT_NE(factory.create(), nullptr);
    const std::string message = error_of(factory);
    EXPECT_NE(message.find("Line 4"), std::string::npos) << message;
    EXPECT_NE(message.find("two"), std::string::npos) << message;
}

TEST_F(StreamFactoryTest, ContinuesAfterBadLine)
{
    auto factory = make_factory("one bad\nunknown 1\none 7\n");
    EXPECT_THROW(factory.create(), std::invalid_argument);
    EXPECT_THROW(factory.create(), std::invalid_argument);
    EXPECT_NE(factory.create(), nullptr);
    EXPECT_EQ(factory.create(), nullptr);
    expect_call(0, "one", {7});
}

// ---------- Stream and creator failures ----------

TEST_F(StreamFactoryTest, IoErrorThrowsRuntimeError)
{
    Failing_buffer buffer;
    auto input = std::make_shared<std::istream>(&buffer);
    Stream_factory factory(input, registry);
    EXPECT_THROW(factory.create(), std::runtime_error);
}

TEST_F(StreamFactoryTest, OtherCreatorExceptionsPropagate)
{
    registry->register_type(
        "broken",
        [](const std::vector<double>&) -> std::unique_ptr<Figure> {
            throw std::logic_error("boom");
        },
        0);
    auto factory = make_factory("broken");
    EXPECT_THROW(factory.create(), std::logic_error);
}

// ---------- Ownership and polymorphism ----------

TEST_F(StreamFactoryTest, KeepsDependenciesAlive)
{
    auto input = std::make_shared<std::istringstream>("one 1");
    std::weak_ptr<std::istringstream> watch = input;
    {
        Stream_factory factory(std::move(input), registry);
        registry.reset();
        EXPECT_FALSE(watch.expired());
        EXPECT_NE(factory.create(), nullptr);
    }
    EXPECT_TRUE(watch.expired());
}

TEST_F(StreamFactoryTest, WorksThroughBaseClass)
{
    std::unique_ptr<Figure_factory> factory = std::make_unique<Stream_factory>(
        std::make_shared<std::istringstream>("one 1"), registry);
    EXPECT_NE(factory->create(), nullptr);
    EXPECT_EQ(factory->create(), nullptr);
}