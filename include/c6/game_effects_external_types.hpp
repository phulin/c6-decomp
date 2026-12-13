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
