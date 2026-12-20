#pragma once

#include "GameCore/AI/ValueManager.hpp"
#include "Serialization/MapStream.hpp"
#include "Serialization/MessageStream.hpp"

namespace Simulation::Test {

// The archive probe supplies the same ordered rows whether loading a bare
// map or entering through Context. Only bare maps need a supplied roster.
struct MapStreamCatalog {
    std::vector<Map::Hash> sizes, continents, buildings, volcanoes, rivers, events,
                           lowlands, deserts, mountains, terrain_classes;
    std::vector<Map::Id> players;

    Map::Stream Read(std::istream& input, GameCore::Map::Instance& world, GameCore::AI::ValueManager& defs) {
        auto rows = [&](auto& list) {
            Map::Hash count;
            MessageStream::Read(input, count);
            list.resize(count);
            for (auto& row : list) {
                if constexpr (requires { row.hash; }) MessageStream::Read(input, row.hash);
                else MessageStream::Read(input, row);
            }
        };
        rows(sizes);
        rows(continents);
        rows(buildings);
        rows(defs.terrains);
        rows(defs.features);
        rows(defs.resources);
        rows(defs.improvements);
        rows(defs.yields);
        world.build.definitions.resize(defs.improvements.size());
        rows(players);
        rows(volcanoes);
        rows(rivers);
        rows(events);
        rows(lowlands);
        rows(deserts);
        rows(mountains);
        rows(terrain_classes);
        return {world, sizes, continents, {buildings}, volcanoes, rivers, events,
                lowlands, deserts, mountains, terrain_classes};
    }
};

} // namespace Simulation::Test
