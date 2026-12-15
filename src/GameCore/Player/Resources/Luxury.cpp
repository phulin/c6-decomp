#include "GameCore/City/Growth.hpp"
#include "ASL/StdLib/Sort.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Player/Resources/Luxury.hpp"

#include <algorithm>
#include <utility>

namespace Simulation {

// Linux XP2 RVA 0x2b723a0 (initial sort), 0x2b73800 (after each resource)
bool Luxury::LowerSurplus(CityScore a, CityScore b) noexcept {
    return a.surplus < b.surplus;
}

// Linux XP2 RVA 0x2b72f00
bool Luxury::MorePoints(Supply a, Supply b) noexcept {
    return a.points > b.points;
}

namespace {

using i32 = std::int32_t;
using i64 = std::int64_t;

}  // namespace

// Linux XP2 RVA 0x2b71e70 (initial sort), 0x2b732d0 (after each resource)
void Luxury::SortCities(std::span<CityScore> rows, std::size_t budget) {
    Detail::AslSort(rows, budget, LowerSurplus);
}

// Linux XP2 RVA 0x2b729d0
void Luxury::SortSupply(std::span<Supply> rows, std::size_t budget) {
    Detail::AslSort(rows, budget, MorePoints);
}

namespace {

int eraHappiness(int base, int chronology, int peak, int minimum, int loss) {
    const auto delta = static_cast<i32>(i64{chronology} - peak);
    const auto distance = delta < 0 ? -i64{delta} : i64{delta};
    return std::max(minimum, static_cast<i32>(base - loss * distance));
}

} // namespace
} // namespace Simulation

namespace GameCore::Rules::Economic {

// Linux XP2 RVA 0x2be30c0
int Instance::GetHappinessInEra(ResourceTypes resource, EraTypes era) {
    const auto& resources = Definitions::GetResourceDefinitions();
    const auto& eras = Definitions::GetEraDefinitions();
    const auto* row = resources.At(static_cast<unsigned>(resource));
    if (!row || row->GetHappiness() <= 0) return 0;
    const auto* current = eras.At(static_cast<unsigned>(era));
    if (!current) return row->GetHappiness();
    const auto* peak = eras.Find(row->GetPeakEra());
    if (!peak || peak->GetCollectionIndex() == UINT32_MAX) return row->GetHappiness();
    const auto* parameters = Context::Globals::GetParameters();
    return Simulation::eraHappiness(row->GetHappiness(), current->GetChronologyIndex(), peak->GetChronologyIndex(),
        parameters ? parameters->LUXURY_HAPPINESS_MINIMUM() : 2,
        parameters ? parameters->LUXURY_HAPPINESS_LOSS_PER_ERA() : 2);
}

} // namespace GameCore::Rules::Economic

namespace GameCore::Definition {

// Standalone luxury allocation already has the chronology indices and uses stock parameters.
Simulation::i32 Resource::GetHappinessInEra(std::optional<Simulation::i32> chronology) const noexcept {
    if (happiness <= 0) return 0;
    if (!chronology || !peak_chronology) return happiness;
    return Simulation::eraHappiness(happiness, *chronology, *peak_chronology, 2, 2);
}

} // namespace GameCore::Definition

namespace GameCore::Player {

Resources::Resources(std::span<const GameCore::Definition::Resource> definitions)
    : Resources(Simulation::Economic{100}, std::vector<std::optional<GameCore::Definition::Resource_Consumption>>(definitions.size()), definitions) {}

// Linux XP2 RVA 0x2b71100
bool Resources::IsBannedResource(Simulation::i32 type) const noexcept {
    return type >= 0 && std::cmp_less(type, stock_.size()) && stock_[type].bans > 0;
}

// Linux XP2 RVA 0x2b6ffc0
bool Resources::IsNoCapResource(Simulation::i32 type) const noexcept {
    return type >= 0 && std::cmp_less(type, stock_.size()) && stock_[type].no_cap > 0;
}

// Linux XP2 RVA 0x2b71140
void Resources::ChangeBannedResource(Simulation::i32 type, Simulation::i32 delta) noexcept {
    if (Valid(type)) stock_[type].bans = static_cast<Simulation::i32>(Simulation::i64{stock_[type].bans} + delta);
}

// Linux XP2 RVA 0x2b71190
void Resources::ChangeNoCapResource(Simulation::i32 type, Simulation::i32 delta) noexcept {
    if (Valid(type)) stock_[type].no_cap = static_cast<Simulation::i32>(Simulation::i64{stock_[type].no_cap} + delta);
}

void Resources::RefreshLuxuries(const Simulation::ResourceEffects& effects) {
    if (effects.luxury_cities)
        AllocateLuxuries(*effects.luxury_cities, economic_, effects.chronology, effects);
    else if (effects.allocate_luxuries)
        effects.allocate_luxuries();
}

// Linux XP2 RVA 0x2b74cb0
Simulation::i32 Resources::GetExtraAmenitiesPerOwnedLuxuryResource() const noexcept {
    return extra_per_owned_luxury;
}

// Linux XP2 RVA 0x2b74cc0
Simulation::i32 Resources::GetExtraAmenitiesPerOwnedBonusResource() const noexcept {
    return extra_per_owned_bonus;
}

// Linux XP2 RVA 0x2b70470
void Resources::ChangeExtraAmenitiesPerOwnedLuxuryResource(Simulation::i32 delta) {
    extra_per_owned_luxury = static_cast<Simulation::i32>(Simulation::i64{extra_per_owned_luxury} + delta);
    RefreshLuxuries(GetPlayer().active_upkeep()->resource_effects);
}

// Linux XP2 RVA 0x2b704b0
void Resources::ChangeExtraAmenitiesPerOwnedBonusResource(Simulation::i32 delta) {
    extra_per_owned_bonus = static_cast<Simulation::i32>(Simulation::i64{extra_per_owned_bonus} + delta);
    RefreshLuxuries(GetPlayer().active_upkeep()->resource_effects);
}

// Linux XP2 RVA 0x2bcc800
bool Resources::CanAccessResourceForAmenities(Simulation::i32 type) const noexcept {
    return (HasResource(type, Simulation::ResourceOwnership::Owned) ||
            HasResource(type, Simulation::ResourceOwnership::Imported)) && !IsBannedResource(type);
}

// Linux XP2 RVA 0x2b703c0
Simulation::i32 Resources::GetNumOwnedLuxuries() const noexcept {
    Simulation::i32 total = 0;
    for (Simulation::i32 type = 0; std::cmp_less(type, definitions_.size()); ++type)
        if (definitions_[type].present && definitions_[type].class_name == "RESOURCECLASS_LUXURY" &&
            HasResource(type, Simulation::ResourceOwnership::Owned)) ++total;
    return total;
}

// Linux XP2 RVA 0x2b70350
Simulation::i32 Resources::GetLuxuries(std::uint32_t city) const noexcept {
    return static_cast<Simulation::i32>(std::ranges::count(assignments_, city, &Simulation::CityResource::city));
}

// Linux XP2 RVA 0x2b6ea90
void Resources::AllocateLuxuries(std::span<const Simulation::LuxuryCity> cities,
    const Simulation::Economic& economic, std::optional<Simulation::i32> chronology, const Simulation::ResourceEffects& effects) {
    assignments_.clear();
    std::vector<Simulation::Luxury::CityScore> scores;
    scores.reserve(cities.size());
    for (const auto& city : cities) {
        auto sources = city.sources;
        sources.amenities.assigned_luxuries = 0;
        const auto amenities = GameCore::City::Growth::GetAmenities(sources, economic);
        const auto luxury = GameCore::City::Growth::GetAmenitiesFromLuxuries(sources.amenities);
        const auto need = economic.GetAmenitiesNeeded(city.population);
        scores.push_back({city.id, static_cast<Simulation::i32>(Simulation::i64{amenities} - luxury - need)});
    }

    Simulation::Luxury::SortCities(scores, scores.size());

    std::vector<Simulation::Luxury::Supply> supply;
    for (Simulation::i32 type = 0; std::cmp_less(type, definitions_.size()); ++type) {
        if (!definitions_[type].present || !CanAccessResourceForAmenities(type)) continue;
        const auto& definition = definitions_[type];
        const Simulation::i32 copies = IsNoCapResource(type) ? GetAvailableResourceAmount(type) : 1;
        const auto happiness = definition.GetHappinessInEra(chronology);
        Simulation::i64 points = Simulation::i64{happiness} * copies;
        if (HasResource(type, Simulation::ResourceOwnership::Owned)) {
            if (definition.class_name == "RESOURCECLASS_LUXURY") points += GetExtraAmenitiesPerOwnedLuxuryResource();
            if (definition.class_name == "RESOURCECLASS_BONUS") points += GetExtraAmenitiesPerOwnedBonusResource();
        }
        const auto amount = static_cast<Simulation::i32>(points);
        if (amount > 0) supply.push_back({type, amount, copies > 1});
    }
    Simulation::Luxury::SortSupply(supply, supply.size());

    for (const auto& resource : supply) {
        std::size_t index = 0;
        for (Simulation::i32 remaining = resource.points; remaining > 0 && index < scores.size(); --remaining) {
            auto& city = scores[index++];
            assignments_.push_back({city.id, resource.type});
            city.surplus = static_cast<Simulation::i32>(Simulation::i64{city.surplus} + 1);
            if (resource.repeat && index == scores.size()) index = 0;
        }
        Simulation::Luxury::SortCities(scores, scores.size());
    }
    if (effects.report_luxuries) effects.report_luxuries();
}

} // namespace GameCore::Player
