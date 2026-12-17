#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameEffects/GameEventHandler.hpp"
#include "GameEffects/PlotGoodyHutReference.hpp"
#include "GameEffects/UnitGoodyHutReference.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23289e0
ObjectPool* GetObjectPool(Instance& game) {
    return &game.pool();
}

// Linux XP2 RVA 0x23292e0
const char * SubRequirementStateIcon(GameEffects::SubRequirementState curState) {
    switch (static_cast<unsigned>(curState)) {
        case 0: return "[ICON_Bolt]";
        case 1: return "[ICON_Checkmark]";
        case 2: return "[ICON_CheckSuccess]";
        case 3: return "[ICON_CheckFail]";
        default: return nullptr;
    }
}

// Linux XP2 RVA 0x23ddac0
std::shared_ptr<Objects::ModifierObject> GetModifierObject(Instance& game, int instanceId) {
    return GetObjectPool(game)->FindObject(instanceId);
}

// Linux XP2 RVA 0x242e740
template<> bool Index_LessThan(const GameCore::Map::Plot::Instance* a, const GameCore::Map::Plot::Instance* b) {
    if (!a || !b) return !a && b;
    return a->plot.GetIndex(a->GetMap()) < b->plot.GetIndex(b->GetMap());
}

// Linux XP2 RVA 0x242e7d0
GameEffects::BeliefReference MakeBeliefReference(GameCore::PlayerTypes p, GameCore::ReligionTypes r, GameCore::BeliefTypes b) {
    return {b, {p, r}};
}

// Linux XP2 RVA 0x242eb00
CityReference MakeCityReference(GameCore::City::Instance* city) { return city; }

// Linux XP2 RVA 0x242ec10
DistrictReference MakeDistrictReference(GameCore::District::Instance* district) { return district; }

// Linux XP2 RVA 0x242f2e0
template<> std::function<void(GameCore::Unit::Instance*, GameCore::GoodyHutTypes)>
Slot(GameEventHandler* object, void (GameEventHandler::*method)(const UnitGoodyHutReference&),
     UnitGoodyHutReference (*convert)(GameCore::Unit::Instance*, GameCore::GoodyHutTypes), const char*) {
    // Linux XP2 RVA 0x2628e70
    return [object, method, convert](GameCore::Unit::Instance* unit, GameCore::GoodyHutTypes type) {
        (object->*method)(convert(unit, type));
    };
}

// Linux XP2 RVA 0x242f3c0
template<> std::function<void(const GameCore::Map::Plot::Instance*, GameCore::GoodyHutTypes)>
Slot(GameEventHandler* object, void (GameEventHandler::*method)(const PlotGoodyHutReference&),
     PlotGoodyHutReference (*convert)(const GameCore::Map::Plot::Instance*, GameCore::GoodyHutTypes), const char*) {
    // Linux XP2 RVA 0x2629210
    return [object, method, convert](const GameCore::Map::Plot::Instance* plot, GameCore::GoodyHutTypes type) {
        (object->*method)(convert(plot, type));
    };
}

} // namespace GameEffects
