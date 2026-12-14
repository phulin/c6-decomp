#include "c6/modifiers/events/interfaces_objects.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x254e760
ObjectTypeId IRandomInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4b78331698880eb5ULL, 0x643948eb8e6a1bbeULL});
}

// Linux XP2 RVA 0x2556550
ObjectTypeId IUnitDeathInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4134b5a78d36ca24ULL, 0xcf59d8cde201efafULL});
}

// Linux XP2 RVA 0x2561e60
ObjectTypeId IAllianceInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4330895d9e5242bbULL, 0xfe69add9e4314994ULL});
}

// Linux XP2 RVA 0x24d1530
ObjectTypeId IBeliefInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x447d2b48dc58ee60ULL, 0x69a17ca623e6dfb9ULL});
}

// Linux XP2 RVA 0x24569c0
ObjectTypeId ICityInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x42451e7fde7bb784ULL, 0x64cbf0027251d595ULL});
}

// Linux XP2 RVA 0x245cd80
ObjectTypeId ICombatResultsInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x486d69656258686fULL, 0x266390b79cb25586ULL});
}

// Linux XP2 RVA 0x24569e0
ObjectTypeId IDistrictInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x461ea2693572089eULL, 0x4b04cdf63e801bbdULL});
}

// Linux XP2 RVA 0x25672b0
ObjectTypeId IEmergencyInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4b20dee84bca2f4dULL, 0xa56d192c67aad9aaULL});
}

// Linux XP2 RVA 0x2459c00
ObjectTypeId IGameInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4ded5cf88c5f89f4ULL, 0x4b512f1cbcdcc4a5ULL});
}

// Linux XP2 RVA 0x2583550
ObjectTypeId IGovernorInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4e08370ac58ed836ULL, 0xb6b431b623035b8aULL});
}

// Linux XP2 RVA 0x2456a00
ObjectTypeId IPlayerInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x44aef4223bca4c49ULL, 0x3afdce3e7b85108aULL});
}

// Linux XP2 RVA 0x24652c0
ObjectTypeId IPlotInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x43af121db653a88bULL, 0x849fd3a2ad2e1789ULL});
}

// Linux XP2 RVA 0x2459c20
ObjectTypeId IPlotYieldsInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x48f6f0750f636a11ULL, 0x9c911081ce54648bULL});
}

// Linux XP2 RVA 0x2462910
ObjectTypeId IProposedCombatInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4a0ee94b270e5f73ULL, 0xb98f3652979c2ebaULL});
}

// Linux XP2 RVA 0x24fee20
ObjectTypeId IReligionInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x45a4e3945fc363c4ULL, 0x98a208353ded3fa4ULL});
}

// Linux XP2 RVA 0x245d690
ObjectTypeId ITeamInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4f447dba211ebd46ULL, 0x69d500c7e42cd883ULL});
}

// Linux XP2 RVA 0x25a3b60
ObjectTypeId ITradeRouteInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4ac89b7f80a83c2aULL, 0x2a3557e3e180aaa7ULL});
}

// Linux XP2 RVA 0x2456a20
ObjectTypeId IUnitInterface::GetInterfaceTypeId() {
    return std::bit_cast<ObjectTypeId>(std::array{0x4fa50054b3df7354ULL, 0x9fda04774c322394ULL});
}

} // namespace c6::modifiers::events
