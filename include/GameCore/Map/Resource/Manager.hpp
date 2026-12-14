#pragma once

#include "GameCore/Map/IInstance.hpp"

namespace c6 {
struct CityBuildQueue;
struct ProductionDiagnostics;
namespace builder { struct World; }
namespace found_city { struct Player; }
namespace harvest { struct World; }
namespace plot_yield { struct Player; struct Rules; }
namespace wonders { struct World; }
}
namespace GameCore::Definition { class CivilizationLevel; }
namespace GameCore::Game { class GlobalParameters; }

namespace GameCore::Map::Resource {

class Manager {
public:
    [[nodiscard]] static bool IsResourceVisible(const c6::plot_yield::Rules&, int player, int resource);
    [[nodiscard]] static bool IsResourceVisible(const c6::plot_yield::Rules&,
        const c6::plot_yield::Player&, int resource);
    static bool MoveHiddenResource(c6::harvest::World&, const c6::wonders::World&,
        const c6::Map::Plot& origin);
    [[nodiscard]] static int ScorePlotForResourceMove(const c6::harvest::World&,
        const c6::wonders::World&, const c6::Map::Plot& origin, const c6::Map::Plot& target,
        unsigned int index);
    [[nodiscard]] static bool CanAccessResourceForUnitProduction(const c6::CityBuildQueue&,
        const Definition::CivilizationLevel* ownerLevel, const Game::GlobalParameters&,
        int domain, int resource, c6::ProductionDiagnostics* results = nullptr);
    [[nodiscard]] static bool HasResourceInTerritory(const c6::builder::World&,
        const c6::found_city::Player&, int resource);

    // XP2 declaration 0x2bcc6d0
    static bool CanAccessResourceForUnitUpgrade(const GameCore::PlayerTypes eUnitOwner, GameCore::DomainTypes eUpgradeDomain, GameCore::ResourceTypes eResource);
};

} // namespace GameCore::Map::Resource
