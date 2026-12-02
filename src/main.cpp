#include "Stream_factory.hpp"
#include "Random_factory.hpp"
#include "Figures.hpp"
#include <fstream>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <vector>

using Figures = std::vector<std::unique_ptr<Figure>>;

// Stream factory: returns nullptr when the input ends
static Figures read_all(Figure_factory &factory)
{
    Figures result;
    std::unique_ptr<Figure> f = factory.create();
    while (f)
    {
        result.push_back(std::move(f));
        f = factory.create();
    }
    return result;
}

// Random factory: never ends, so ask for a fixed count
static Figures generate(Figure_factory &factory, std::size_t count)
{
    Figures result;
    result.reserve(count);
    for (std::size_t i = 0; i < count; ++i)
        result.push_back(factory.create());
    return result;
}

static Figures clone_all(const Figures &src)
{
    Figures result;
    result.reserve(src.size());
    for (const auto &f : src)
        result.push_back(f->clone());
    return result;
}

static void print_all(const std::string &title, const Figures &figures)
{
    std::cout << "=== " << title << " (" << figures.size() << ") ===\n";
    for (const auto &f : figures)
        std::cout << f->stringify() << " perimeter: " << f->perimeter() << '\n';
    std::cout << '\n';
}

static void print_clones(const Figures &originals, const Figures &clones)
{
    for (std::size_t i = 0; i < originals.size(); ++i)
    {
        std::cout << "Original: " << originals[i]->stringify() << '\n';
        std::cout << "Clone:    " << clones[i]->stringify() << '\n';
        std::cout << "Original address: " << originals[i].get() << '\n';
        std::cout << "Clone address:    " << clones[i].get() << '\n';
        std::cout << "Same address? "
                  << (originals[i].get() == clones[i].get() ? "YES" : "NO")
                  << "\n\n";
    }
}

int main()
{
    try
    {
        // 1) Figures from file
        std::ifstream file("figures.txt");
        if (!file)
        {
            std::cerr << "Cannot open figures.txt\n";
            return 1;
        }

        Stream_factory stream_factory(file);
        Figures from_file = read_all(stream_factory);
        print_all("From file", from_file);

        // 2) Random figures (fixed seed = reproducible; drop the seed for true randomness)
        Random_factory random_factory(100.0, 42);
        Figures random_figures = generate(random_factory, 10);
        print_all("Random", random_figures);

        // 3) Clone both collections and verify they are distinct objects
        Figures file_clones   = clone_all(from_file);
        Figures random_clones = clone_all(random_figures);

        std::cout << "--- File figures vs clones ---\n";
        print_clones(from_file, file_clones);

        std::cout << "--- Random figures vs clones ---\n";
        print_clones(random_figures, random_clones);
    }
    catch (const std::exception &e)
    {
        std::cerr << "Error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}