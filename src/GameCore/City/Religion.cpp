#include "GameCore/Game/ReligionData.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Game/Instance/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/City/CityReligiousPressure.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "Simulation/Components/Game.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/City/Religion.hpp"
#include "Simulation/Religion/City.hpp"
#include "Simulation/Religion/Faith.hpp"
#include "Simulation/Religion/Statistics.hpp"
#include "Simulation/Religion/Types.hpp"
#include "Simulation/Religion/Signals.hpp"
#include "Simulation/Religion/Store.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/BeliefClass.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Combat/Ranged.hpp"
#include "GameCore/Unit/Operations/ReligiousActions.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"

#include <algorithm>
#include <limits>
#include <map>
#include <stdexcept>


namespace Simulation::Religion {
namespace {
using I32 = std::int32_t;
using I64 = std::int64_t;

I32 add(I32 a, I32 b) { return I32(I64{a} + b); }

I32 subtract(I32 a, I32 b) { return I32(I64{a} - b); }

Q8 whole(I32 n) { return Q8(I64{n} * 256); }

Q8 multiply(Q8 a, Q8 b) { return Q8((I64{a} * b) >> 8); }

Q8 divide(Q8 a, Q8 b) {
    if (!b) throw std::domain_error("zero Q8 divisor in religion");
    return Q8((I64{a} * 256) / b);
}

GameCore::FixedPoint total_pressure(const GameCore::City::ReligionInCityList& list) {
    GameCore::FixedPoint total;
    for (const auto& row : list) total = total + row.m_xPressure;
    return total;
}

void allocate(GameCore::City::ReligionInCityList& list, I32 population, GameCore::FixedPoint total) {
    const GameCore::FixedPoint divisor(population);
    if (divisor.IsZero()) throw std::domain_error("zero Q8 divisor in religion");
    const auto quota = total / divisor;
    if (quota.IsZero()) throw std::domain_error("zero Q8 divisor in religion");
    auto remaining = population;
    for (auto& row : list) {
        row.m_iFollowers = (row.m_xPressure / quota).AsInt();
        remaining = subtract(remaining, row.m_iFollowers);
        row.m_xRemainder = row.m_xPressure - GameCore::FixedPoint(row.m_iFollowers) * quota;
    }
    for (; remaining > 0; --remaining) {
        GameCore::City::ReligionInCity* best = nullptr;
        GameCore::FixedPoint largest;
        for (auto& row : list) {
            if (row.m_xRemainder >= largest) {
                largest = row.m_xRemainder;
                best = &row;
            }
        }
        if (largest <= 0) break;
        best->m_iFollowers = add(best->m_iFollowers, 1);
        best->m_xRemainder = 0;
    }
}

const GameCore::Game::ReligionData* adopted_religion(const GameCore::Player::Religion& owner, const GameCore::Game::Religion& game) {
    if (!owner.AdoptsAllyFoundedReligions() || owner.suzerain == none) return nullptr;
    const auto* founded = game.GetReligionCreatedByPlayer(owner.suzerain);
    return founded && founded->type > 0 ? founded : nullptr;
}
}
}

namespace GameCore::City {

// Linux XP2 RVA 0x28c3420
Simulation::Religion::Id Religion::GetActivePantheon(const Simulation::World::Religion& world) const {
    return world.players.at(GetPlayer().id).GetPantheon();
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28c2bf0
Religion Religion::Default() { return {}; }

// Linux XP2 RVA 0x28bce40
Religion Religion::Copy(const Religion& source) { return source; }

// Linux XP2 RVA 0x28c2d00
GameCore::Player::Instance& Religion::EditPlayer(Simulation::Initialization::Initializer& game) {
    return *game.ManagerEditPlayer(GetCity().owner.id);
}

// Linux XP2 RVA 0x2939160
Simulation::Religion::Id Religion::GetLastRealReligion() const { return previous_majority; }

// Linux XP2 RVA 0x28c2c70
void Religion::Initialize(const Simulation::Religion::CityView& city) {
    parent = &city;
    entries.clear();
}

// Linux XP2 RVA 0x28c2cb0
void Religion::Uninitialize() {}

// Linux XP2 RVA 0x28c52a0
const Simulation::Religion::CityView& Religion::GetCity() const { return *parent; }

// Linux XP2 RVA 0x28c2cc0
const GameCore::Player::Religion& Religion::GetPlayer() const { return GetCity().owner; }

// Linux XP2 RVA 0x2420440
void Religion::ChangeNumExtraPromotions(Simulation::Religion::Id delta) {
    extra_promotions = Simulation::Religion::add(extra_promotions, delta);
}

// Linux XP2 RVA 0x28bcd40
Simulation::Religion::Id Religion::GetNumExtraPromotions() const { return extra_promotions; }

// Linux XP2 RVA 0x28c2d50
void Religion::DoConquest(Simulation::Religion::Id previous, Simulation::Religion::Id responsible, const Simulation::Religion::CityView& city,
                             const GameCore::Game::Religion& game) {
    parent = &city;
    RecomputeFollowers(previous, responsible, game);
}

// Linux XP2 RVA 0x2002a80
Simulation::Religion::Id Religion::GetMajorityReligion() const {
    return majority;
}

// Linux XP2 RVA 0x28c4e10
void Religion::SetMajorityReligion(Simulation::Religion::Id type) {
    if (majority != Simulation::Religion::none) previous_majority = majority;
    majority = type;
}

// Linux XP2 RVA 0x28c3530
Simulation::Religion::I32 Religion::GetNumFollowers(Simulation::Religion::Id type) const {
    for (const auto& row : entries) if (row.m_eReligion == ReligionTypes(type)) return row.m_iFollowers;
    return 0;
}

// Linux XP2 RVA 0x28c5170
bool Religion::MatchesInitiationQuery(Simulation::Religion::Id type, const ReligionInCity& row) {
    return row.m_eReligion == ReligionTypes(type);
}

// Linux XP2 RVA 0x28c5180
bool Religion::MatchesInitiationUpdate(Simulation::Religion::Id type, const ReligionInCity& row) {
    return row.m_eReligion == ReligionTypes(type);
}

// Linux XP2 RVA 0x28c4200
bool Religion::HasBeenInitiated(Simulation::Religion::Id type) const {
    const auto it = std::ranges::find_if(entries, [type](const auto& row) {
        return MatchesInitiationQuery(type, row);
    });
    return it != entries.end() && it->m_bInitiationBonusPaid;
}

// Linux XP2 RVA 0x28c42b0
void Religion::SetInitiated(Simulation::Religion::Id type, bool initiated) {
    const auto it = std::ranges::find_if(entries, [type](const auto& row) {
        return MatchesInitiationUpdate(type, row);
    });
    if (it != entries.end()) it->m_bInitiationBonusPaid = initiated;
}

// Linux XP2 RVA 0x28c4360
bool Religion::CanConvert(const GameCore::Game::Religion& game) const {
    return !Simulation::Religion::adopted_religion(GetPlayer(), game);
}

// Linux XP2 RVA 0x28c32f0
Simulation::Religion::Id Religion::ComputeReligiousMajority(const GameCore::Game::Religion& game, const ReligionInCityList* list) const {
    if (const auto* adopted = Simulation::Religion::adopted_religion(GetPlayer(), game)) return adopted->type;
    Simulation::Religion::I32 total = 0;
    Simulation::Religion::I32 followers = -1;
    FixedPoint pressure;
    Simulation::Religion::Id result = Simulation::Religion::none;
    for (const auto& row : list ? *list : entries) {
        if (row.m_iFollowers >= followers && row.m_xPressure >= pressure) {
            followers = row.m_iFollowers;
            pressure = row.m_xPressure;
            result = static_cast<int>(row.m_eReligion);
        }
        total = Simulation::Religion::add(total, row.m_iFollowers);
    }
    return Simulation::Religion::add(followers, followers) >= total ? result : Simulation::Religion::none;
}

// Linux XP2 RVA 0x28c2da0
void Religion::RecomputeFollowers(Simulation::Religion::Id previous, Simulation::Religion::Id responsible, const GameCore::Game::Religion& game) {
    const auto old_count = GetNumFollowers(previous);
    const auto population = parent->city.population;
    if (population <= 0) return;

    auto total = Simulation::Religion::total_pressure(entries);
    if (total <= 0) {
        entries.clear();
        ReligionInCity row;
        row.m_eReligion = ReligionTypes(-1);
        row.m_iFollowers = 1;
        row.m_xPressure = game.rules.atheism_per_pop;
        entries.push_back(row);
        total = row.m_xPressure;
    }
    Simulation::Religion::allocate(entries, population, total);

    const auto current = ComputeReligiousMajority(game);
    SetMajorityReligion(current);
    const auto count = GetNumFollowers(current);
    if (previous == current && old_count == count) return;

    const auto& owner = parent->owner;
    const bool initiated = HasBeenInitiated(current);
    if (!initiated && owner.level == Simulation::Religion::minor_level) {
        const auto* data = game.GetReligion(current);
        if (data && data->IsAwardsEnvoy()) game.effects.GiveFreeTokenToPlayer(data->founder, owner.id);
    }
    // XP2 game signal +0x438 precedes initiation and the religion report.
    // Standalone views and hypothetical pressure lists have no live city.
    if (auto* city = parent->city.growth.parent; city && &city->faith == this && city->districts.world)
        city->districts.world->grants.game.GetSignals().city_changes_religion.Emit(city, previous, current);
    game.city_changed_religion.Emit(this, previous, current);
    game.effects.CityChangedReligion(*this, previous, current);
    if (!initiated) SetInitiated(current, true);
    game.effects.ReportReligion(*this, current);
    game.effects.PlayerSignal(responsible, parent->owner.id, current);
    if (responsible != Simulation::Religion::none && responsible != parent->owner.id &&
        owner.HasCreatedReligion(game) && owner.GetReligionTypeCreated(game) != current) {
        game.effects.SetHasCityConvertedBy(owner.id, responsible, *this);
    }
    game.MarkNearbyCitiesDirty(parent->location);
    game.effects.ReportFollowers(*this);
}

// Linux XP2 RVA 0x28c3590
void Religion::DoPopulationChange(Simulation::Religion::I32 delta, const GameCore::Game::Religion& game) {
    const auto current = GetMajorityReligion();
    if (delta > 0) {
        const auto pressure = Simulation::Religion::whole(Simulation::Religion::I32(Simulation::Religion::I64{delta} * game.rules.atheism_per_pop));
        AddReligiousPressure(current, pressure, Simulation::Religion::none, game);
    } else if (delta < 0) {
        RecomputeFollowers(current, Simulation::Religion::none, game);
    }
}

// Linux XP2 RVA 0x28c4d70
void Religion::OnPlayerGaveInfluenceToken(const GameCore::Game::Religion& game) {
    if (!parent->owner.is_major && parent->owner.AdoptsAllyFoundedReligions()) {
        RecomputeFollowers(majority, Simulation::Religion::none, game);
    }
}

// Linux XP2 RVA 0x28c46d0
void Religion::AddReligiousPressureToList(Simulation::Religion::Id type, Simulation::Religion::Q8 amount, ReligionInCityList& list) {
    for (auto& row : list) {
        if (row.m_eReligion == ReligionTypes(type)) {
            row.m_xPressure += FixedPoint::FromRaw(amount);
            return;
        }
    }
    list.push_back({ReligionTypes(type), 0, FixedPoint::FromRaw(amount), false});
}

// Linux XP2 RVA 0x28c3620
void Religion::AddReligiousPressure(Simulation::Religion::Id type, Simulation::Religion::Q8 amount, Simulation::Religion::Id responsible, const GameCore::Game::Religion& game) {
    // Reason 8 also gates a localized floating text report, outside simulation.
    const auto previous = GetMajorityReligion();
    AddReligiousPressureToList(type, amount, entries);
    RecomputeFollowers(previous, responsible, game);
}

// Linux XP2 RVA 0x28c4770
void Religion::RemoveOtherReligionsFromList(Simulation::Religion::Id keep, Simulation::Religion::I32 percent, ReligionInCityList& list) {
    auto old = list;
    list.clear();
    for (auto& row : old) {
        const auto retained = row.m_eReligion == ReligionTypes(keep) || row.m_eReligion == ReligionTypes(-1) ? 100 : Simulation::Religion::subtract(100, percent);
        if (retained <= 0) continue;
        row.m_xPressure = row.m_xPressure * FixedPoint(retained) / FixedPoint(100);
        list.push_back(row);
    }
}

// Linux XP2 RVA 0x28c38a0
void Religion::RemoveOtherReligions(Simulation::Religion::Id keep, Simulation::Religion::I32 percent) {
    RemoveOtherReligionsFromList(keep, percent, entries);
}

// Linux XP2 RVA 0x28c48a0
void Religion::RemovePressureOneReligion(Simulation::Religion::Id type, Simulation::Religion::Q8 amount, Simulation::Religion::Id responsible,
                                            const GameCore::Game::Religion& game) {
    const auto previous = GetMajorityReligion();
    ReligionInCityList old;
    for (const auto& row : entries) old.push_back(row);
    entries.clear();
    for (auto& row : old) {
        auto pressure = row.m_xPressure;
        if (row.m_eReligion == ReligionTypes(type)) pressure = pressure - FixedPoint::FromRaw(amount);
        if (pressure > 0) {
            row.m_xPressure = pressure;
            entries.push_back(row);
        }
    }
    RecomputeFollowers(previous, responsible, game);
}

// Linux XP2 RVA 0x28c38d0
Simulation::Religion::Q8 Religion::PressureNeededForMajority(Simulation::Religion::Id type) const {
    const auto population = parent->city.population;
    if (population <= 0) return 0;
    Simulation::Religion::Q8 own = 0;
    for (const auto& row : entries) if (row.m_eReligion == ReligionTypes(type)) own = row.m_xPressure.raw;
    const auto rounded = Simulation::Religion::whole((Simulation::Religion::add(population, 1) / 2) * 2);
    const auto scaled = Simulation::Religion::divide(Simulation::Religion::multiply(Simulation::Religion::total_pressure(entries).raw, rounded), Simulation::Religion::whole(population));
    return Simulation::Religion::subtract(Simulation::Religion::add(scaled, Simulation::Religion::whole(1)), own);
}

// Linux XP2 RVA 0x28c37f0
void Religion::DoReligionFounded(Simulation::Religion::Id type, const GameCore::Game::Religion& game) {
    RemoveOtherReligions(type, 100);
    const auto pressure = Simulation::Religion::whole(Simulation::Religion::I32(Simulation::Religion::I64{game.rules.holy_city_per_pop} * parent->city.population));
    AddReligiousPressure(type, std::max(pressure, PressureNeededForMajority(type)), Simulation::Religion::none, game);
}

// Linux XP2 RVA 0x28c43e0
void Religion::AddOneFollower(Simulation::Religion::Id type, const GameCore::Game::Religion& game) {
    const auto previous = GetMajorityReligion();
    const auto population = parent->city.population;
    if (population <= 0) return;
    const auto total = Simulation::Religion::total_pressure(entries).raw;
    Simulation::Religion::Q8 others = 0;
    for (const auto& row : entries) if (row.m_eReligion != ReligionTypes(type)) others = Simulation::Religion::add(others, row.m_xPressure.raw);
    if (others <= 0) return;
    if (!total) {
        AddReligiousPressure(previous, Simulation::Religion::whole(game.rules.atheism_per_pop), Simulation::Religion::none, game);
        return;
    }
    const auto quota = Simulation::Religion::divide(total, Simulation::Religion::whole(population));
    for (auto& row : entries) {
        if (row.m_eReligion == ReligionTypes(type)) {
            row.m_xPressure = row.m_xPressure + FixedPoint::FromRaw(quota);
        } else {
            const auto reduction = Simulation::Religion::multiply(Simulation::Religion::divide(row.m_xPressure.raw, quota), Simulation::Religion::divide(total, others));
            row.m_xPressure = row.m_xPressure - FixedPoint::FromRaw(reduction);
        }
    }
    RecomputeFollowers(previous, Simulation::Religion::none, game);
}

// Linux XP2 RVA 0x28c4620
void Religion::SetAllCityToReligion(Simulation::Religion::Id type, const GameCore::Game::Religion& game) {
    const auto previous = GetMajorityReligion();
    entries.clear();
    const FixedPoint amount(static_cast<int>(std::int64_t{game.rules.atheism_per_pop} * parent->city.population));
    entries.push_back({ReligionTypes(type), 0, amount, false});
    RecomputeFollowers(previous, Simulation::Religion::none, game);
}

// Linux XP2 RVA 0x28c4b20
void Religion::RecomputeFollowersForList(ReligionInCityList& list) const {
    const auto population = parent->city.population;
    if (population <= 0) return;
    const auto total = Simulation::Religion::total_pressure(list);
    if (total > 0) Simulation::Religion::allocate(list, population, total);
}

// Linux XP2 RVA 0x28c4a20
void Religion::SimulateSpreadReligion(Simulation::Religion::Id type, Simulation::Religion::I32 remove_percent, Simulation::Religion::Q8 amount,
                                         Simulation::Religion::Id& projected_majority, Simulation::Religion::I32& followers,
                                         const GameCore::Game::Religion& game) const {
    auto list = entries;
    RemoveOtherReligionsFromList(type, remove_percent, list);
    AddReligiousPressureToList(type, amount, list);
    RecomputeFollowersForList(list);
    projected_majority = ComputeReligiousMajority(game, &list);
    const auto it = std::ranges::find(list, ReligionTypes(type), &ReligionInCity::m_eReligion);
    if (it != list.end()) followers = it->m_iFollowers;
}

// Linux XP2 RVA 0x2428660
void Religion::ChangePressureModifier(Simulation::Religion::I32 delta) {
    pressure_modifier = Simulation::Religion::add(pressure_modifier, delta);
}

// Linux XP2 RVA 0x2428640
void Religion::SetReligionIgnorePressure(bool value) {
    ignore_pressure = value;
}

// Linux XP2 RVA 0x2b625c0
bool Religion::IsReligionIgnorePressure() const {
    return ignore_pressure;
}

// Linux XP2 RVA 0x28c3440
bool Religion::HasHolySite() const {
    for (const auto& site : parent->districts) if (site.allows_holy_city && site.present) return true;
    for (const auto& site : parent->buildings) if (site.allows_holy_city && site.present) return true;
    return false;
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28c3a40
Simulation::Religion::Q8 Religion::GetPressureFromCity(const GameCore::Game::Religion& game) const {
    const auto type = GetMajorityReligion();
    if (type == Simulation::Religion::none) return 0;
    const auto* data = game.GetReligion(type);
    if (!data) return 0;
    const auto& owner = parent->owner;
    const auto& rules = game.rules;
    auto pressure = Simulation::Religion::whole(rules.adjacent_per_turn);
    bool holy = parent->location == data->holy_city;
    if (!holy) {
        if (owner.suzerain != Simulation::Religion::none && owner.TreatAllyCapitalAsHolyCity()) {
            const auto* founded = game.GetReligionCreatedByPlayer(owner.suzerain);
            holy = founded && founded->type == type;
        }
        if (owner.TreatHolySitesAsHolyCities() && HasHolySite()) holy = true;
    }
    if (holy) pressure = Simulation::Religion::multiply(pressure, Simulation::Religion::whole(rules.holy_city_multiplier));
    else if (HasHolySite()) pressure = Simulation::Religion::multiply(pressure, Simulation::Religion::whole(rules.holy_site_multiplier));

    auto modifier = Simulation::Religion::add(owner.GetSpreadModifier(), pressure_modifier);
    modifier = Simulation::Religion::add(modifier, parent->project_modifier);
    pressure = Simulation::Religion::divide(Simulation::Religion::multiply(pressure, Simulation::Religion::whole(Simulation::Religion::add(100, modifier))), Simulation::Religion::whole(100));
    return rules.AdjustForGameSpeedInverted(pressure);
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28c3d20
Simulation::Religion::Q8 Religion::GetTotalPressureOnCity(Simulation::Religion::Id type, const GameCore::Game::Religion& game) const {
    Simulation::Religion::Q8 total = 0;
    for (const auto* source : game.ever_alive_cities) {
        if (source->parent->location == parent->location) continue;
        const auto pressure = source->parent->owner.GetAdjacentCityReligiousPressure(
            type, *source, *this, game);
        if (pressure > 0) total = Simulation::Religion::add(total, pressure);
    }
    return total;
}

// Linux XP2 RVA 0x28c4e30
void Religion::SetNextReligionDirty() {
    next = Simulation::Religion::none;
    turns = -1;
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28c4e40
void Religion::RecomputeNextReligion(const GameCore::Game::Religion& game) {
    if (next != Simulation::Religion::none || turns != -1) return;
    turns = 0;
    Simulation::Religion::Id strongest = Simulation::Religion::none;
    Simulation::Religion::Q8 best = 0;
    Simulation::Religion::Q8 incoming = 0;
    for (const auto& religion : game.GetReligions()) {
        const auto pressure = GetTotalPressureOnCity(religion.type, game);
        if (pressure > best) {
            best = pressure;
            strongest = religion.type;
        }
        incoming = Simulation::Religion::add(incoming, pressure);
    }
    if (strongest == Simulation::Religion::none || strongest == majority) return;
    const auto gain = Simulation::Religion::subtract(best, Simulation::Religion::divide(incoming, Simulation::Religion::whole(2)));
    if (gain <= 0) return;

    // The native temporary array indexes each religion by type + 1.
    // Only the final value for the strongest incoming religion is read.
    Simulation::Religion::Q8 current = 0;
    for (const auto& row : entries) if (row.m_eReligion == ReligionTypes(strongest)) current = row.m_xPressure.raw;
    const auto deficit = Simulation::Religion::subtract(Simulation::Religion::divide(Simulation::Religion::total_pressure(entries).raw, Simulation::Religion::whole(2)), current);
    next = strongest;
    turns = Simulation::Religion::add(Simulation::Religion::divide(deficit, gain) >> 8, 1);
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x271fac0
GameCore::ReligionTypes Religion::GetNextReligion() const {
    return static_cast<GameCore::ReligionTypes>(next);
}

// Linux XP2 RVA 0x271fad0
int Religion::GetTurnsToNextReligion() const {
    return turns;
}

// Linux XP2 RVA 0x28c2d40
void Religion::DoFoundCity() {}

// Linux XP2 RVA 0x28c3ef0
Simulation::Religion::Q8 Religion::GetAdjacentCityReligiousPressure(Simulation::Religion::Id type, const Religion& source, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) const {
    const auto& owner = source.GetPlayer();
    const Simulation::Religion::Q8 base = owner.GetAdjacentCityReligiousPressure(type, source, *this, game);
    if (treaties) {
        for (const auto& player : players) {
            if (player.player == owner.id) {
                const Simulation::Religion::Q8 bonus = player.GetReligiousPressureIncreaseFromAlliances(*this, *treaties, game);
                return Simulation::Religion::multiply(base, Simulation::Religion::add(256, bonus));
            }
        }
        throw std::logic_error("Missing diplomacy for pressure source");
    }
    return base;
}

// Linux XP2 RVA 0x28c3fe0
void Religion::GetReligiousPressureBreakdown(eastl::vector<GameCore::City::CityReligiousPressure>& sources, const GameCore::Game::Religion& game,
        std::span<const GameCore::Player::Diplomacy> players, const Simulation::Deals::Treaties* treaties) const {
    sources.clear();
    for (const auto* source : game.ever_alive_cities) {
        if (source->GetCity().location == GetCity().location) continue;
        const Simulation::Religion::Id type = source->GetMajorityReligion();
        const Simulation::Religion::Q8 pressure = GetAdjacentCityReligiousPressure(type, *source, game, players, treaties);
        if (pressure == 0) continue;
        const auto id = source->GetCity().city.growth.GetCity().GetComponentID();
        GameCore::City::CityReligiousPressure row;
        row.kCityID = GameCore::Player::CityID(GameCore::PlayerTypes(id.GetOwner()), id.GetID());
        row.eReligionType = GameCore::ReligionTypes(source->GetMajorityReligion());
        row.xReligiousPressureFromCity.raw = pressure;
        row.xReligiousPressureFromTrade.raw = 0;
        sources.push_back(row);
    }
}

// XP2 pending 0x28c4dc0
AutoVariableString Religion::toString() const {
    /* XP2 assembly
    0x28c4dc0: push   r14
    0x28c4dc2: push   rbx
    0x28c4dc3: push   rax
    0x28c4dc4: mov    r14,rsi
    0x28c4dc7: mov    rbx,rdi
    0x28c4dca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c4dcf: mov    esi,0x20
    0x28c4dd4: mov    rdi,rbx
    0x28c4dd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c4ddc: mov    edx,DWORD PTR [r14+0x8]
    0x28c4de0: lea    rsi,[rip+0x65fbc5]        # 2f249ac <Serialization::CurrentVersion+0x18>
    0x28c4de7: xor    eax,eax
    0x28c4de9: mov    rdi,rbx
    0x28c4dec: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c4df1: mov    rax,rbx
    0x28c4df4: add    rsp,0x8
    0x28c4df8: pop    rbx
    0x28c4df9: pop    r14
    0x28c4dfb: ret
    0x28c4dfc: mov    r14,rax
    0x28c4dff: mov    rdi,rbx
    0x28c4e02: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c4e07: mov    rdi,r14
    0x28c4e0a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x28c4dc0);
}

} // namespace GameCore::City
