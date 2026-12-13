#include "c6/game_effects_objects_combat_results.hpp"
#include "c6/combat_requirements.hpp"

#include <bit>

namespace c6::modifiers::events {

// Linux XP2 RVA 0x2372b80
CombatResultsObject::CombatResultsObject(Objects& objects, const ranged_operations::Results* results)
    : ModifierObject(0), objects(objects), results(results) {
    temporary = IsTemporary();
    for (auto& value : rolls) value = objects.world.grants.game.GetRandNum(100);
}

// Linux XP2 RVA 0x2372c60
ObjectTypeId CombatResultsObject::GetTypeId() const {
    return std::bit_cast<ObjectTypeId>(std::array{0x459982db00a1ee72ULL, 0xde2e959e0b491889ULL});
}

// Linux XP2 RVA 0x2372d00
ObjectInterface* CombatResultsObject::QueryInterface(const ObjectTypeId& type, bool report) {
    if (type == ICombatResultsInterface::GetInterfaceTypeId()) return static_cast<CombatResultsInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId()) return static_cast<PlotInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId()) return static_cast<RandomInterface*>(this);
    if (report && objects.unsupported_interface) objects.unsupported_interface(*this, type);
    return nullptr;
}

// Linux XP2 RVA 0x2373020
bool CombatResultsObject::IsTemporary() const { return true; }

// Linux XP2 RVA 0x2372f30
bool CombatResultsObject::Less(const ModifierObject& other) const {
    if (other.GetTypeId() != GetTypeId()) return other.GetTypeId() < GetTypeId();
    return GetInstanceId() < other.GetInstanceId();
}

// Linux XP2 RVA 0x2372fc0
bool CombatResultsObject::Equal(const ModifierObject& other) const {
    return other.GetTypeId() == GetTypeId() && GetInstanceId() == other.GetInstanceId();
}

// Linux XP2 RVA 0x2373030
const ranged_operations::Results* CombatResultsObject::GetCombatResults() const { return results; }

// Linux XP2 RVA 0x2373050
const Map::Plot* CombatResultsObject::GetPlot() const {
    return objects.plots.map.GetPlot(results->GetLocation());
}

// Linux XP2 RVA 0x23730a0
Id CombatResultsObject::GetPlotIndex() const {
    return GetPlot() ? GetPlot()->GetIndex(objects.plots.map) : -1;
}

// Linux XP2 RVA 0x23730e0
PlotCoord CombatResultsObject::GetPlotLocation() const { return results->GetLocation(); }

// Linux XP2 RVA 0x2434eb0
bool CombatResultsObject::IsFixedLocation() const { return true; }

// Linux XP2 RVA 0x2373120
Id CombatResultsObject::GetRandomValue(Id index) const {
    return std::uint32_t(index) < rolls.size() ? rolls[index] : 100;
}

// Linux XP2 RVA 0x233fc30
Object MakeObject(Objects& objects, const ranged_operations::Results* results) {
    return objects.pool.Share(std::make_shared<CombatResultsObject>(objects, results));
}

void BindCombatResults(Objects& objects, requirements::CombatConditions& conditions) {
    conditions.results = [&objects](const requirements::Object& subject) -> const ranged_operations::Results* {
        if (!subject) return nullptr;
        auto owner = objects.pool.FindObject(subject->instance_id);
        if (owner.get() != subject.get()) return nullptr;
        const auto* view = dynamic_cast<const CombatResultsInterface*>(owner.get());
        return view ? view->GetCombatResults() : nullptr;
    };
}

} // namespace c6::modifiers::events

#if 0 // XP2 scaffold
// GameEffects::Objects::CombatResults
// XP2 pending 0x2372c40
GameEffects::Objects::CombatResults::~CombatResults() {
    throw "TODO: reconstruct 0x2372c40";
}
// XP2 pending 0x2372df0
std::__1::string GameEffects::Objects::CombatResults::ToString() const {
    throw "TODO: reconstruct 0x2372df0";
}
// XP2 pending 0x2372c80
std::__1::string GameEffects::Objects::CombatResults::GetTypeName() const {
    throw "TODO: reconstruct 0x2372c80";
}
// XP2 pending 0x2372cc0
std::__1::string GameEffects::Objects::CombatResults::GetName() const {
    throw "TODO: reconstruct 0x2372cc0";
}
#endif // XP2 scaffold
