#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/EventInterfaces.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include "GameCore/Map/Instance.hpp"
#include "GameCore/Context/Globals.hpp"

#include <bit>

namespace GameEffects {

// Linux XP2 RVA 0x254e760
Simulation::Modifiers::ObjectTypeId IRandomInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4b78331698880eb5ULL, 0x643948eb8e6a1bbeULL});
}

// Linux XP2 RVA 0x2556550
Simulation::Modifiers::ObjectTypeId IUnitDeathInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4134b5a78d36ca24ULL, 0xcf59d8cde201efafULL});
}

// Linux XP2 RVA 0x2561e60
Simulation::Modifiers::ObjectTypeId IAllianceInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4330895d9e5242bbULL, 0xfe69add9e4314994ULL});
}

// Linux XP2 RVA 0x24d1530
Simulation::Modifiers::ObjectTypeId IBeliefInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x447d2b48dc58ee60ULL, 0x69a17ca623e6dfb9ULL});
}

// Linux XP2 RVA 0x24569c0
Simulation::Modifiers::ObjectTypeId ICityInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x42451e7fde7bb784ULL, 0x64cbf0027251d595ULL});
}

// Linux XP2 RVA 0x245cd80
Simulation::Modifiers::ObjectTypeId ICombatResultsInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x486d69656258686fULL, 0x266390b79cb25586ULL});
}

// Linux XP2 RVA 0x24569e0
ModifierObjectInterfaceTypeId IDistrictInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x461ea2693572089eULL, 0x4b04cdf63e801bbdULL});
}

// Linux XP2 RVA 0x25672b0
Simulation::Modifiers::ObjectTypeId IEmergencyInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4b20dee84bca2f4dULL, 0xa56d192c67aad9aaULL});
}

// Linux XP2 RVA 0x2459c00
Simulation::Modifiers::ObjectTypeId IGameInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4ded5cf88c5f89f4ULL, 0x4b512f1cbcdcc4a5ULL});
}

// Linux XP2 RVA 0x2583550
Simulation::Modifiers::ObjectTypeId IGovernorInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4e08370ac58ed836ULL, 0xb6b431b623035b8aULL});
}

// Linux XP2 RVA 0x2456a00
Simulation::Modifiers::ObjectTypeId IPlayerInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x44aef4223bca4c49ULL, 0x3afdce3e7b85108aULL});
}

// Linux XP2 RVA 0x24652c0
Simulation::Modifiers::ObjectTypeId IPlotInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x43af121db653a88bULL, 0x849fd3a2ad2e1789ULL});
}

// Linux XP2 RVA 0x2459c20
Simulation::Modifiers::ObjectTypeId IPlotYieldsInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x48f6f0750f636a11ULL, 0x9c911081ce54648bULL});
}

// Linux XP2 RVA 0x2462910
Simulation::Modifiers::ObjectTypeId IProposedCombatInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4a0ee94b270e5f73ULL, 0xb98f3652979c2ebaULL});
}

// Linux XP2 RVA 0x24fee20
Simulation::Modifiers::ObjectTypeId IReligionInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x45a4e3945fc363c4ULL, 0x98a208353ded3fa4ULL});
}

// Linux XP2 RVA 0x245d690
Simulation::Modifiers::ObjectTypeId ITeamInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4f447dba211ebd46ULL, 0x69d500c7e42cd883ULL});
}

// Linux XP2 RVA 0x25a3b60
Simulation::Modifiers::ObjectTypeId ITradeRouteInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4ac89b7f80a83c2aULL, 0x2a3557e3e180aaa7ULL});
}

// Linux XP2 RVA 0x2456a20
Simulation::Modifiers::ObjectTypeId IUnitInterface::GetInterfaceTypeId() {
    return std::bit_cast<Simulation::Modifiers::ObjectTypeId>(std::array{0x4fa50054b3df7354ULL, 0x9fda04774c322394ULL});
}

// Linux XP2 RVA 0x242fb80
IAllianceInterface::IAllianceInterface() = default;

// Linux XP2 RVA 0x242fbc0
IBeliefInterface::IBeliefInterface() = default;

// Linux XP2 RVA 0x242fc20
ICityInterface::ICityInterface() = default;

// Linux XP2 RVA 0x2424a70
ICombatResultsInterface::ICombatResultsInterface() = default;

// Linux XP2 RVA 0x242fcb0
IDistrictInterface::IDistrictInterface() = default;

// Linux XP2 RVA 0x242fd10
IEmergencyInterface::IEmergencyInterface() = default;

// Linux XP2 RVA 0x2424970
IGameInterface::IGameInterface() = default;

// Linux XP2 RVA 0x242fd80
IGovernorInterface::IGovernorInterface() = default;

// Linux XP2 RVA 0x242fc30
IPlayerInterface::IPlayerInterface() = default;

// Linux XP2 RVA 0x2424980
IPlotInterface::IPlotInterface() = default;

// Linux XP2 RVA 0x242fed0
IPlotYieldsInterface::IPlotYieldsInterface() = default;

// Linux XP2 RVA 0x242ff50
IProposedCombatInterface::IProposedCombatInterface() = default;

// Linux XP2 RVA 0x2424990
IRandomInterface::IRandomInterface() = default;

// Linux XP2 RVA 0x242fbd0
IReligionInterface::IReligionInterface() = default;

// Linux XP2 RVA 0x242fc40
ITeamInterface::ITeamInterface() = default;

// Linux XP2 RVA 0x242fee0
ITradeRouteInterface::ITradeRouteInterface() = default;

// Linux XP2 RVA 0x2424a80
IUnitDeathInterface::IUnitDeathInterface() = default;

// Linux XP2 RVA 0x24300f0
IUnitInterface::IUnitInterface() = default;

} // namespace GameEffects

namespace Simulation::Modifiers::Events {

GameEffects::PlotReference BorrowPlot(const Game* game, const GameCore::Map::IInstance::Plot* plot) {
    if (!plot) return nullptr;
    const auto* map = game && game->map_instance ? game->map_instance : GameCore::Context::Globals::GetMap();
    if (!map || map->grid.GetPlot(plot->index) != plot) return nullptr;
    return const_cast<GameEffects::PlotReference>(map->BorrowPlot(plot->index));
}

} // namespace Simulation::Modifiers::Events
