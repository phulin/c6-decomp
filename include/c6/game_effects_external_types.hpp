#pragma once

#include "c6/congress.hpp"
#include "c6/effect_owners.hpp"

namespace c6::governors { struct Governors; struct Instance; }
namespace c6::map { struct CityManager; }
namespace c6::modifiers::collections { struct TradeRoster; }

namespace c6::modifiers::events {

Object MakeGameObject(Objects&, Id subtype, Id value);
Object MakeCongressObject(Objects&);
Object MakeObject(Objects&, Id team);
Object MakeObject(Objects&, const ImprovementReference&);
Object MakeObject(Objects&, const collections::AllianceReference&);
Object MakeObject(Objects&, governors::Governors&, const governors::Instance*, Id subtype, Id value);
Object MakeObject(Objects&, const congress::EmergencyStore&, map::CityManager, congress::EmergencyStore::Key);
congress::EmergencyStore::Key MakeEmergencyReference(Id target, Id type, Id start);

// Managers and the owner pool must outlive their bound callbacks and owners.
void BindGameObjects(EventRules&);
void BindCongressObjects(EventRules&, congress::Manager&);
void BindAllianceObjects(Objects&, AllianceEffects&);
void BindRouteObjects(Objects&, collections::TradeRoster&, trade::Manager&);

} // namespace c6::modifiers::events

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
