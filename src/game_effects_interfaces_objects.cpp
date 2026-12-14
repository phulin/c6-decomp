#include "c6/game_effects_interfaces_objects.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::IAllianceInterface
// XP2 pending 0x242fb80
GameEffects::IAllianceInterface::IAllianceInterface() {
    /* XP2 assembly
    0x242fb80: mov    rax,QWORD PTR [rip+0x16e74b9]        # 3b17040 <vtable for GameEffects::IAllianceInterface+0xa6538>
    0x242fb87: add    rax,0x10
    0x242fb8b: mov    QWORD PTR [rdi],rax
    0x242fb8e: ret
    */
    throw "TODO: reconstruct 0x242fb80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IBeliefInterface
// XP2 pending 0x242fbc0
GameEffects::IBeliefInterface::IBeliefInterface() {
    /* XP2 assembly
    0x242fbc0: mov    rax,QWORD PTR [rip+0x16e0751]        # 3b10318 <vtable for GameEffects::IBeliefInterface+0x9f7f8>
    0x242fbc7: add    rax,0x10
    0x242fbcb: mov    QWORD PTR [rdi],rax
    0x242fbce: ret
    */
    throw "TODO: reconstruct 0x242fbc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ICityInterface
// XP2 pending 0x242fc20
GameEffects::ICityInterface::ICityInterface() {
    /* XP2 assembly
    0x242fc20: mov    rax,QWORD PTR [rip+0x16f0309]        # 3b1ff30 <vtable for GameEffects::ICityInterface+0xaf3e0>
    0x242fc27: add    rax,0x10
    0x242fc2b: mov    QWORD PTR [rdi],rax
    0x242fc2e: ret
    */
    throw "TODO: reconstruct 0x242fc20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ICombatResultsInterface
// XP2 pending 0x2424a70
GameEffects::ICombatResultsInterface::ICombatResultsInterface() {
    /* XP2 assembly
    0x2424a70: mov    rax,QWORD PTR [rip+0x16f4789]        # 3b19200 <vtable for GameEffects::ICombatResultsInterface+0xa8848>
    0x2424a77: add    rax,0x10
    0x2424a7b: mov    QWORD PTR [rdi],rax
    0x2424a7e: ret
    */
    throw "TODO: reconstruct 0x2424a70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IDistrictInterface
// XP2 pending 0x242fcb0
GameEffects::IDistrictInterface::IDistrictInterface() {
    /* XP2 assembly
    0x242fcb0: mov    rax,QWORD PTR [rip+0x16da239]        # 3b09ef0 <vtable for GameEffects::IDistrictInterface+0x99330>
    0x242fcb7: add    rax,0x10
    0x242fcbb: mov    QWORD PTR [rdi],rax
    0x242fcbe: ret
    */
    throw "TODO: reconstruct 0x242fcb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IEmergencyInterface
// XP2 pending 0x242fd10
GameEffects::IEmergencyInterface::IEmergencyInterface() {
    /* XP2 assembly
    0x242fd10: mov    rax,QWORD PTR [rip+0x16ef1a1]        # 3b1eeb8 <vtable for GameEffects::IEmergencyInterface+0xae2d0>
    0x242fd17: add    rax,0x10
    0x242fd1b: mov    QWORD PTR [rdi],rax
    0x242fd1e: ret
    */
    throw "TODO: reconstruct 0x242fd10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IGameInterface
// XP2 pending 0x2424970
GameEffects::IGameInterface::IGameInterface() {
    /* XP2 assembly
    0x2424970: mov    rax,QWORD PTR [rip+0x16f7229]        # 3b1bba0 <vtable for GameEffects::IGameInterface+0xab250>
    0x2424977: add    rax,0x10
    0x242497b: mov    QWORD PTR [rdi],rax
    0x242497e: ret
    */
    throw "TODO: reconstruct 0x2424970";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IGovernorInterface
// XP2 pending 0x242fd80
GameEffects::IGovernorInterface::IGovernorInterface() {
    /* XP2 assembly
    0x242fd80: mov    rax,QWORD PTR [rip+0x16ebb41]        # 3b1b8c8 <vtable for GameEffects::IGovernorInterface+0xaacc8>
    0x242fd87: add    rax,0x10
    0x242fd8b: mov    QWORD PTR [rdi],rax
    0x242fd8e: ret
    */
    throw "TODO: reconstruct 0x242fd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IImprovementInterface
// XP2 pending 0x242fe20
GameEffects::IImprovementInterface::IImprovementInterface() {
    /* XP2 assembly
    0x242fe20: mov    rax,QWORD PTR [rip+0x16e6321]        # 3b16148 <vtable for GameEffects::IImprovementInterface+0xa5518>
    0x242fe27: add    rax,0x10
    0x242fe2b: mov    QWORD PTR [rdi],rax
    0x242fe2e: ret
    */
    throw "TODO: reconstruct 0x242fe20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IPlayerInterface
// XP2 pending 0x242fc30
GameEffects::IPlayerInterface::IPlayerInterface() {
    /* XP2 assembly
    0x242fc30: mov    rax,QWORD PTR [rip+0x16d9be1]        # 3b09818 <vtable for GameEffects::IPlayerInterface+0x98ca0>
    0x242fc37: add    rax,0x10
    0x242fc3b: mov    QWORD PTR [rdi],rax
    0x242fc3e: ret
    */
    throw "TODO: reconstruct 0x242fc30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IPlotInterface
// XP2 pending 0x2424980
GameEffects::IPlotInterface::IPlotInterface() {
    /* XP2 assembly
    0x2424980: mov    rax,QWORD PTR [rip+0x16f42a1]        # 3b18c28 <vtable for GameEffects::IPlotInterface+0xa82b8>
    0x2424987: add    rax,0x10
    0x242498b: mov    QWORD PTR [rdi],rax
    0x242498e: ret
    */
    throw "TODO: reconstruct 0x2424980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IPlotYieldsInterface
// XP2 pending 0x242fed0
GameEffects::IPlotYieldsInterface::IPlotYieldsInterface() {
    /* XP2 assembly
    0x242fed0: mov    rax,QWORD PTR [rip+0x16e94d1]        # 3b193a8 <vtable for GameEffects::IPlotYieldsInterface+0xa8760>
    0x242fed7: add    rax,0x10
    0x242fedb: mov    QWORD PTR [rdi],rax
    0x242fede: ret
    */
    throw "TODO: reconstruct 0x242fed0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IProposedCombatInterface
// XP2 pending 0x242ff50
GameEffects::IProposedCombatInterface::IProposedCombatInterface() {
    /* XP2 assembly
    0x242ff50: mov    rax,QWORD PTR [rip+0x16e19b1]        # 3b11908 <vtable for GameEffects::IProposedCombatInterface+0xa0c70>
    0x242ff57: add    rax,0x10
    0x242ff5b: mov    QWORD PTR [rdi],rax
    0x242ff5e: ret
    */
    throw "TODO: reconstruct 0x242ff50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IRandomInterface
// XP2 pending 0x2424990
GameEffects::IRandomInterface::IRandomInterface() {
    /* XP2 assembly
    0x2424990: mov    rax,QWORD PTR [rip+0x16f3299]        # 3b17c30 <vtable for GameEffects::IRandomInterface+0xa7290>
    0x2424997: add    rax,0x10
    0x242499b: mov    QWORD PTR [rdi],rax
    0x242499e: ret
    */
    throw "TODO: reconstruct 0x2424990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IReligionInterface
// XP2 pending 0x242fbd0
GameEffects::IReligionInterface::IReligionInterface() {
    /* XP2 assembly
    0x242fbd0: mov    rax,QWORD PTR [rip+0x16dc2e1]        # 3b0beb8 <vtable for GameEffects::IReligionInterface+0x9b380>
    0x242fbd7: add    rax,0x10
    0x242fbdb: mov    QWORD PTR [rdi],rax
    0x242fbde: ret
    */
    throw "TODO: reconstruct 0x242fbd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ITeamInterface
// XP2 pending 0x242fc40
GameEffects::ITeamInterface::ITeamInterface() {
    /* XP2 assembly
    0x242fc40: mov    rax,QWORD PTR [rip+0x16eac61]        # 3b1a8a8 <vtable for GameEffects::ITeamInterface+0xa9d08>
    0x242fc47: add    rax,0x10
    0x242fc4b: mov    QWORD PTR [rdi],rax
    0x242fc4e: ret
    */
    throw "TODO: reconstruct 0x242fc40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::ITradeRouteInterface
// XP2 pending 0x242fee0
GameEffects::ITradeRouteInterface::ITradeRouteInterface() {
    /* XP2 assembly
    0x242fee0: mov    rax,QWORD PTR [rip+0x16e0d81]        # 3b10c68 <vtable for GameEffects::ITradeRouteInterface+0xa0000>
    0x242fee7: add    rax,0x10
    0x242feeb: mov    QWORD PTR [rdi],rax
    0x242feee: ret
    */
    throw "TODO: reconstruct 0x242fee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IUnitDeathInterface
// XP2 pending 0x2424a80
GameEffects::IUnitDeathInterface::IUnitDeathInterface() {
    /* XP2 assembly
    0x2424a80: mov    rax,QWORD PTR [rip+0x16f0f09]        # 3b15990 <vtable for GameEffects::IUnitDeathInterface+0xa4fc0>
    0x2424a87: add    rax,0x10
    0x2424a8b: mov    QWORD PTR [rdi],rax
    0x2424a8e: ret
    */
    throw "TODO: reconstruct 0x2424a80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::IUnitInterface
// XP2 pending 0x24300f0
GameEffects::IUnitInterface::IUnitInterface() {
    /* XP2 assembly
    0x24300f0: mov    rax,QWORD PTR [rip+0x16e2859]        # 3b12950 <vtable for GameEffects::IUnitInterface+0xa1c98>
    0x24300f7: add    rax,0x10
    0x24300fb: mov    QWORD PTR [rdi],rax
    0x24300fe: ret
    */
    throw "TODO: reconstruct 0x24300f0";
}
#endif // XP2 scaffold
