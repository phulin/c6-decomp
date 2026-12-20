#include "GameEffects/Effects/BuildingOverrides.hpp"
#include "GameCore/City/BuildingProduction.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::CityTransfer {

BuildingOverrides::BuildingOverrides(World& world, Int owner, std::span<const BuildingDefinition> definitions,
                                     const BuildingTraits& source)
    : world(world), owner(owner), definitions(definitions), traits(source),
      replacements(source.overrides.begin(), source.overrides.end()) {
    traits.overrides = {};
}

// Linux XP2 RVA 0x26ac040
bool BuildingOverrides::AreSameOrReplacement(std::span<const BuildingDefinition> defs, Int first, Int second) {
    if (first == second) return true;
    if (first < 0 || second < 0 || first >= std::ssize(defs) || second >= std::ssize(defs)) return false;
    // Definitions store the inverse of the native ReplacedBy collection.
    const auto a = defs[first].replaces, b = defs[second].replaces;
    return std::ranges::find(b, first) != b.end() || std::ranges::find(a, second) != a.end();
}

// Linux XP2 RVA 0x2a5b820
bool BuildingOverrides::Conflicts(Pair requested, Pair existing) {
    // The predicate rejects a match on only one side. Multiple instances of
    // the very same override can coexist and expire independently.
    return (requested.first == existing.first) != (requested.second == existing.second);
}

// Linux XP2 RVA 0x2a5a9c0
void BuildingOverrides::AddBuildingReplacementOverride(Int base, Int replacement) {
    if (base == -1 || replacement == -1) return;
    const Pair entry{base, replacement};
    if (std::ranges::any_of(replacements, [&](Pair row) { return Conflicts(entry, row); })) return;
    replacements.push_back(entry);
    refresh(base, true);
}

// Linux XP2 RVA 0x2a5ac80
void BuildingOverrides::RemoveBuildingReplacementOverride(Int base, Int replacement) {
    const auto it = std::ranges::find(replacements, Pair{base, replacement});
    if (it != replacements.end()) replacements.erase(it);
    refresh(base, false);
}

void BuildingOverrides::refresh(Int base, bool adding) {
    auto* production = world.city_rules.at(owner).buildings;
    if (!production) throw std::logic_error("missing player building rules");
    const Int previous = production->GetBuildBuilding(base);
    auto active = traits;
    active.overrides = replacements;
    production->SetCanEverConstruct(definitions, active);
    const Int current = production->GetBuildBuilding(base);
    if (previous != current) {
        auto& cities = world.cities.players.at(owner);
        for (auto it = cities.Begin(); it != cities.End(); ++it) {
            auto& city = it->second;
            if (!city.buildings.HasBuilding(previous)) {
                city.queue.RemoveBuilding(previous);
                continue;
            }
            const auto& storage = world.GreatWorks(city);
            std::vector<Int> works;
            for (Int i = 0; i < storage.GetNumGreatWorkSlots(previous); ++i) {
                const auto work = storage.GetGreatWorkInSlot(previous, i);
                if (work != -1) works.push_back(work);
            }
            ReplaceBuilding(city, previous, current);
            if (adding) OnCityBuildingOverrideAdded(city, previous, current);
            else OnCityBuildingOverrideRemoved(city, previous, current);
            RelocateBuildingGreatWorks(city, works);
        }
    }
    if (report) report(0xa8dbf775, owner);
}

// Linux XP2 RVA 0x2864920
void BuildingOverrides::ReplaceBuilding(GameCore::City::Instance& city, Int old_type, Int new_type) {
    const auto* player = world.city_rules.at(city.GetOwner()).buildings;
    if (!player) throw std::logic_error("missing player building rules");
    if (player->GetBuildBuilding(old_type) != new_type || !city.buildings.HasBuilding(old_type) ||
        !player->CanEverConstruct(new_type)) return;
    auto& slots = world.GreatWorks(city);
    const auto* production = city.queue.effects.buildings;
    if (!production || production->player != player || production->great_works != &slots ||
        !production->slot_rules) throw std::logic_error("missing live building replacement bindings");
    std::vector<Relics::Extra> extra;
    for (const auto& row : slots.extra)
        if (row.building == old_type) extra.push_back(row);
    city.buildings.RemoveBuilding(old_type, {}, &city.queue);
    city.queue.CreateBuilding(new_type, -1, 100, true, false);
    for (const auto& row : extra)
        slots.ChangeExtraGreatWorkSlots(new_type, row.slot, row.count, *production->slot_rules);
}

// Linux XP2 RVA 0x28685f0
bool GetBuildingNameOverride(const GameCore::City::Buildings& buildings, Int type, std::string& result) {
    if (type == -1) return false;
    for (const auto& [building, name] : buildings.names) {
        if (building != type) continue;
        result = name.key;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28686b0
void SetBuildingNameOverride(GameCore::City::Buildings& buildings, Int type, const std::string& name) {
    if (type == -1) return;
    auto& names = buildings.names;
    for (auto it = names.rbegin(); it != names.rend(); ++it) {
        if (it->building != type) continue;
        if (name.empty()) names.erase(std::prev(it.base()));
        else it->text = {name};
        return;
    }
    names.push_back({type, {name}});
}

// Linux XP2 RVA 0x26ac3c0
void BuildingOverrides::OnCityBuildingOverrideAdded(GameCore::City::Instance& city, Int old_type, Int new_type) const {
    const auto* manager = heroes ? heroes : world.cities.grants.hero_manager;
    if (manager && manager->IsActive()) manager->OnCityBuildingOverrideAdded(city, old_type, new_type);
}

// Linux XP2 RVA 0x26ac410
void BuildingOverrides::OnCityBuildingOverrideRemoved(GameCore::City::Instance&, Int, Int) const {}

// Linux XP2 RVA 0x26ac420
void BuildingOverrides::RelocateBuildingGreatWorks(GameCore::City::Instance& city, std::span<const Int> works) const {
    if (works.empty()) return;
    if (!world.culture) throw std::logic_error("missing Great Work culture for replacement");
    auto& local = world.GreatWorks(city);
    for (Int work : works) {
        if (local.CanAddGreatWork(work, *world.culture)) {
            local.AddGreatWork(work, *world.culture);
            continue;
        }
        auto& cities = world.cities.players.at(city.GetOwner());
        // XP2 keeps iterating after a successful placement in a different city.
        for (auto it = cities.Begin(); it != cities.End(); ++it) {
            auto& target = it->second;
            if (target.GetID() == city.GetID()) continue;
            auto& other = world.GreatWorks(target);
            if (other.CanAddGreatWork(work, *world.culture)) other.AddGreatWork(work, *world.culture);
        }
    }
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x24a3240
AdjustPlayerValidBuilding::AdjustPlayerValidBuilding(std::span<const std::string> types, Lookup lookup)
    : types(types), lookup(std::move(lookup)) {}

// Linux XP2 RVA 0x2352040
std::string_view AdjustPlayerValidBuilding::GetTypeName() {
    return "EFFECT_ADJUST_PLAYER_VALID_BUILDING";
}

// Linux XP2 RVA 0x20dd430
Simulation::CityTransfer::Int AdjustPlayerValidBuilding::GetDefinitionIndex(const GameEffects::ArgumentProcessor& args,
                                                   std::string_view key, Simulation::CityTransfer::Int fallback) const {
    std::string type;
    if (!args.TryGetValue(key, type)) return fallback;
    for (Simulation::CityTransfer::Int i = 0; i < std::ssize(types); ++i)
        if (types[i] == type) return i;
    return fallback;
}

// Linux XP2 RVA 0x2352060
bool AdjustPlayerValidBuilding::Initialize(const Simulation::Modifiers::Definition& definition) {
    const GameEffects::ArgumentProcessor args(definition, context);
    building = GetDefinitionIndex(args, "BuildingType", -1);
    base = GetDefinitionIndex(args, "BuildingTypeToReplace", -1);
    return true;
}

bool AdjustPlayerValidBuilding::Apply(const Simulation::Modifiers::Object& object) {
    const auto* subject = dynamic_cast<const GameEffects::Objects::Player*>(object.get());
    return subject && subject->GetPlayer() && Apply(lookup(int(subject->GetPlayerId())));
}

bool AdjustPlayerValidBuilding::Remove(const Simulation::Modifiers::Object& object) {
    const auto* subject = dynamic_cast<const GameEffects::Objects::Player*>(object.get());
    return subject && subject->GetPlayer() && Remove(lookup(int(subject->GetPlayerId())));
}

// Linux XP2 RVA 0x2352110
bool AdjustPlayerValidBuilding::Apply(Simulation::CityTransfer::BuildingOverrides& player) const {
    player.AddBuildingReplacementOverride(base, building);
    return true;
}

// Linux XP2 RVA 0x2352130
bool AdjustPlayerValidBuilding::Remove(Simulation::CityTransfer::BuildingOverrides& player) const {
    player.RemoveBuildingReplacementOverride(base, building);
    return true;
}

// Linux XP2 RVA 0x2352050
void AdjustPlayerValidBuilding::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
