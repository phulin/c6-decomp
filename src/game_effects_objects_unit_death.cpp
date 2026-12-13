#include "c6/game_effects_objects_unit_death.hpp"
#include "c6/ranged_operations.hpp"

#include <stdexcept>

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x2373150
UnitDeathObject::UnitDeathObject(Objects& objects, const ranged_operations::Results* results, Id unique_id)
    : ModifierObject(0), objects(objects), unique_id(unique_id) {
    using ranged_operations::Slot;
    if (!results) return;
    for (auto& value : rolls) value = objects.world.grants.game.GetRandNum(100);

    auto victim = Slot::attacker;
    auto killer = Slot::defender;
    const auto delayed = [&](Slot slot) {
        const auto* actor = results->GetUnit(slot);
        return actor && actor->orders.operations.IsDelayedDeath();
    };
    if (!delayed(victim)) {
        std::swap(victim, killer);
        if (!delayed(victim)) return;
    }

    if (auto* actor = results->GetUnit(killer)) {
        const auto& unit = actor->xp.state.unit;
        killer_unit = unit.GetType();
        killer_player = unit.GetOwner();
    } else if (auto* site = results->GetDistrict(killer)) {
        const Component key{std::int16_t(site->site.owner), 3, site->damage.id};
        const auto* district = objects.district ? objects.district(key) : nullptr;
        if (!district) throw std::logic_error("unit death requires the killer district");
        killer_district = district->GetType();
        killer_player = district->GetOwner(objects.plots);
    }
    const auto& unit = results->GetUnit(victim)->xp.state.unit;
    victim_unit = unit.GetType();
    victim_player = unit.GetOwner();
    turn = GetGame()->GetCurrentGameTurn();
    location = results->GetLocation();
}

// Linux XP2 RVA 0x2373490
ObjectTypeId UnitDeathObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x4dc038f94692ad40ULL, 0x43d82fc6fcbda890ULL});
}

// Linux XP2 RVA 0x2373530
ObjectInterface* UnitDeathObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == IGameInterface::GetInterfaceTypeId()) return static_cast<GameInterface*>(this);
    if (type == IUnitDeathInterface::GetInterfaceTypeId()) return static_cast<UnitDeathInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId()) return static_cast<RandomInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x2373880
bool UnitDeathObject::IsTemporary() const { return false; }

// Linux XP2 RVA 0x2373790
bool UnitDeathObject::Less(const ModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return other.GetTypeId() < GetTypeId();
    const auto& rhs = static_cast<const UnitDeathObject&>(other);
    return unique_id < rhs.unique_id;
}

// Linux XP2 RVA 0x2373820
bool UnitDeathObject::Equal(const ModifierObject& other) const {
    const auto* rhs = dynamic_cast<const UnitDeathObject*>(&other);
    return rhs && unique_id == rhs->unique_id;
}

// Linux XP2 RVA 0x2373890
Game* UnitDeathObject::EditGame() { return &objects.world.grants.game; }

// Linux XP2 RVA 0x2373460
const Game* UnitDeathObject::GetGame() const { return &objects.world.grants.game; }

// Linux XP2 RVA 0x23738c0
const Map::Plot* UnitDeathObject::GetPlot() const {
    return objects.plots.map.GetPlot(location);
}

// Linux XP2 RVA 0x23738f0
Id UnitDeathObject::GetPlotIndex() const {
    const auto* plot = GetPlot();
    return plot ? plot->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x2373920
PlotCoord UnitDeathObject::GetPlotLocation() const { return location; }

// Linux XP2 RVA 0x2373960
bool UnitDeathObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x2434ed0
Id UnitDeathObject::GetVictimUnitType() const { return victim_unit; }

// Linux XP2 RVA 0x2434ee0
Id UnitDeathObject::GetVictimPlayerType() const { return victim_player; }

// Linux XP2 RVA 0x2434ef0
Id UnitDeathObject::GetKillerUnitType() const { return killer_unit; }

// Linux XP2 RVA 0x2434f00
Id UnitDeathObject::GetKillerDistrictType() const { return killer_district; }

// Linux XP2 RVA 0x2434f10
Id UnitDeathObject::GetKillerPlayerType() const { return killer_player; }

// Linux XP2 RVA 0x2434f20
Id UnitDeathObject::GetTurnOfDeath() const { return turn; }

// Linux XP2 RVA 0x2373980
Id UnitDeathObject::GetRandomValue(Id index) const {
    return std::uint32_t(index) < rolls.size() ? rolls[index] : 100;
}

// Linux XP2 RVA 0x233f260
Object MakeObject(Objects& objects, const ranged_operations::Results* results, Id unique_id) {
    return objects.pool.Share(std::make_shared<UnitDeathObject>(objects, results, unique_id));
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::UnitDeath
// XP2 pending 0x2373470
GameEffects::Objects::UnitDeath::~UnitDeath() {
    throw "TODO: reconstruct 0x2373470";
}
// XP2 pending 0x2373650
std::__1::string GameEffects::Objects::UnitDeath::ToString() const {
    throw "TODO: reconstruct 0x2373650";
}
// XP2 pending 0x23734b0
std::__1::string GameEffects::Objects::UnitDeath::GetTypeName() const {
    throw "TODO: reconstruct 0x23734b0";
}
// XP2 pending 0x23734f0
std::__1::string GameEffects::Objects::UnitDeath::GetName() const {
    throw "TODO: reconstruct 0x23734f0";
}
#endif // XP2 scaffold
