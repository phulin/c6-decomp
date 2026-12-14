#include "GameCore/Game/Calendar/TurnDates.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "Simulation/Hotseat.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Random.hpp"

#include <array>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

int main(int argc, char** argv) {
    constexpr std::string_view usage =
        "usage: c6-decomp game|random|geometry|calendar|growth|combat\n"
        "Read one request per line from stdin. See README.md for field definitions.\n";
    const std::string_view mode = argc == 2 ? argv[1] : "";
    if (mode == "--help") {
        std::cout << usage;
        return 0;
    }
    if (mode != "random" && mode != "geometry" && mode != "calendar" &&
        mode != "growth" && mode != "combat" && mode != "game") {
        std::cerr << usage;
        return 2;
    }

    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::array<GameCore::Random, 4> streams;
    Simulation::GameSession game;
    std::string line;
    std::size_t row = 0;
    try {
        while (std::getline(std::cin, line)) {
            ++row;
            std::istringstream input(line);
            if (mode == "random") Simulation::random_command(input, std::cout, streams);
            else if (mode == "geometry") Simulation::geometry_command(input, std::cout);
            else if (mode == "calendar") Simulation::calendar_command(input, std::cout);
            else if (mode == "growth") Simulation::growth_command(input, std::cout);
            else if (mode == "combat") Simulation::combat_command(input, std::cout);
            else {
                Simulation::game_command(input, std::cout, game);
                std::cout.flush();
            }
            if (!std::cout) throw std::runtime_error("output stream failed");
        }
        if (!std::cin.eof() || std::cin.bad()) throw std::runtime_error("input stream failed");
        if (!std::cout.flush()) throw std::runtime_error("output stream failed");
    } catch (const std::exception& error) {
        std::cerr << mode << " line " << row << ": " << error.what() << '\n';
        return 1;
    }
}
