#pragma once

#if 0 // XP2 scaffold
// GameEffects::PlotGoodyHutReference
namespace GameEffects {
struct PlotGoodyHutReference {
public:
    GameEffects::PlotReference Plot;  // offset 0x0
    GameCore::GoodyHutTypes eGoodyHut;  // offset 0x8
    // XP2 declaration 0x23de1d0
    PlotGoodyHutReference();
    // XP2 declaration 0x23de1e0
    PlotGoodyHutReference(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes goody);
    // XP2 declaration 0x242f410
    static GameEffects::PlotGoodyHutReference Create(const GameCore::Map::Plot::Instance * plot, GameCore::GoodyHutTypes eAbility);
    // XP2 declaration 0x23de1f0
    bool operator==(const GameEffects::PlotGoodyHutReference & other) const;
    // XP2 declaration 0x23de210
    bool operator<(const GameEffects::PlotGoodyHutReference & other) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::UnitGoodyHutReference
namespace GameEffects {
struct UnitGoodyHutReference {
public:
    GameEffects::UnitReference Unit;  // offset 0x0
    GameCore::GoodyHutTypes eGoodyHut;  // offset 0x8
    // XP2 declaration 0x23de160
    UnitGoodyHutReference();
    // XP2 declaration 0x23de170
    UnitGoodyHutReference(GameEffects::UnitReference unit, GameCore::GoodyHutTypes goody);
    // XP2 declaration 0x242f330
    static GameEffects::UnitGoodyHutReference Create(GameCore::Unit::Instance * unit, GameCore::GoodyHutTypes eAbility);
    // XP2 declaration 0x23de180
    bool operator==(const GameEffects::UnitGoodyHutReference & other) const;
    // XP2 declaration 0x23de1a0
    bool operator<(const GameEffects::UnitGoodyHutReference & other) const;
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Free functions and template instantiations
    // XP2 declaration 0x233ef40  stock effect-adapter
    // DWARF GameEffects_ExternalTypes.cpp:261
    GameEffects::ModifierObjectReference GameEffects::MakeObject(GameCore::TeamTypes);
    // XP2 declaration 0x2341a20  stock effect-adapter
    // DWARF GameEffects_ExternalTypes.cpp:325
    GameEffects::ModifierObjectReference GameEffects::MakeObject(GameEffects::ImprovementReference const&);
    // XP2 declaration 0x239e330  stock effect-adapter
    // DWARF GameEffects_ExternalTypes.cpp:330
    GameEffects::ModifierObjectReference GameEffects::MakeObject(std::tuple<GameCore::PlayerTypes, GameCore::PlayerTypes, GameCore::AllianceTypes> const&);
    // XP2 declaration 0x239f940  stock effect-adapter
    // DWARF GameEffects_ExternalTypes.cpp:165
    GameEffects::ModifierObjectReference GameEffects::MakeObject(GameCore::Governor::Instance const*, GameEffects::GovernorSubType, int);
    // XP2 declaration 0x23ddae0  stock effect-adapter
    // DWARF GameEffects_ExternalTypes.cpp:96
    GameEffects::ModifierObjectReference GameEffects::MakeGameObject(GameEffects::GameSubType, int);
    // XP2 declaration 0x23dde90  stock effect-adapter
    // DWARF GameEffects_ExternalTypes.cpp:335
    GameEffects::ModifierObjectReference GameEffects::MakeObject(std::tuple<GameCore::PlayerTypes, GameCore::EmergencyTypes, int> const&);
    // XP2 declaration 0x23ddea0  stock effect-adapter
    // DWARF GameEffects_ExternalTypes.cpp:355
    GameEffects::ModifierObjectReference GameEffects::MakeCongressObject();
    // XP2 declaration 0x2938ea0  stock effect-adapter
    // DWARF GameEffects_ExternalTypes.h:60
    GameEffects::EmergencyReference GameEffects::MakeEmergencyReference(GameCore::PlayerTypes, GameCore::EmergencyTypes, int);
#endif // XP2 scaffold
