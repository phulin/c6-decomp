#pragma once

#include "GameCore/Map/IInstance.hpp"

namespace GameCore::City { struct BuildQueue; }
namespace GameCore::Player { class Resources; }

namespace Simulation {
struct ProductionDiagnostics;
}

namespace GameCore::Map::Improvement { struct Builder; }
namespace Simulation::FoundCity { struct Player; }
namespace Simulation::Harvest { struct World; }
namespace Simulation::PlotYield { struct Player; }
namespace GameCore::Map::Improvement { struct Yields; }
namespace Simulation::Wonders { struct World; }
namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Game { class GlobalParameters; }

namespace GameCore::Map::Resource {

class Manager {
public:
    [[nodiscard]] static bool IsResourceVisible(const GameCore::Map::Improvement::Yields&, int player, int resource);
    [[nodiscard]] static bool IsResourceVisible(const GameCore::Map::Improvement::Yields&,
        const Simulation::PlotYield::Player&, int resource);
    static bool MoveHiddenResource(Simulation::Harvest::World&, const Simulation::Wonders::World&,
        const GameCore::Map::IInstance::Plot& origin);
    [[nodiscard]] static int ScorePlotForResourceMove(const Simulation::Harvest::World&,
        const Simulation::Wonders::World&, const GameCore::Map::IInstance::Plot& origin, const GameCore::Map::IInstance::Plot& target,
        unsigned int index);
    [[nodiscard]] static bool CanAccessResourceForUnitProduction(const GameCore::City::BuildQueue&,
        const Definition::CivilizationLevel* ownerLevel, const Game::GlobalParameters&,
        int domain, int resource, Simulation::ProductionDiagnostics* results = nullptr);
    [[nodiscard]] static bool HasResourceInTerritory(const GameCore::Map::Improvement::Builder&,
        const Simulation::FoundCity::Player&, int resource);

    static bool CanAccessResourceForUnitUpgrade(bool ignoresRequirements, const GameCore::Player::Resources* resources,
        const Game::GlobalParameters& parameters, DomainTypes domain, ResourceTypes resource);
};

} // namespace GameCore::Map::Resource
