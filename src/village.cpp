#include "c6/village.hpp"
#include "c6/player_events.hpp"
#include "c6/unit_upgrade.hpp"

#include "c6/congress_effects.hpp"
#include "c6/espionage.hpp"
#include "c6/great_people.hpp"
#include "c6/harvest.hpp"
#include "c6/healing.hpp"
#include "c6/heroes.hpp"
#include "c6/plot_yield.hpp"
#include "c6/player_bonuses.hpp"
#include "c6/relations.hpp"
#include "c6/relics.hpp"
#include "c6/research_effects.hpp"
#include "c6/trade.hpp"
#include "c6/training.hpp"
#include "c6/unit_activation.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::village {
namespace {
template<class T>
T& required(T* manager) {
    if (!manager) throw std::logic_error("unbound goody hut manager");
    return *manager;
}

bool available(const GoodyHut& hut, Int player, const plot_yield::Rules& rules, Int id) {
    static const auto strategic = initialization::MakeHash("RESOURCECLASS_STRATEGIC");
    if (rules.defs.resources[id].class_hash != strategic) return false;
    const auto& viewer = required(rules.players.GetValidPlayer(player));
    if (!rules.IsResourceVisible(viewer, id)) return false;
    const auto& stock = required(hut.resources.at(player));
    const Int cap = stock.GetResourceStockpileCap(id);
    return stock.GetResourceAmount(id, ResourceOwnership::Owned, true) < cap;
}
} // namespace

// Linux XP2 RVA 0x2b061d0
GoodyHut::GoodyHut(initialization::StartingGrants& source, initialization::Player* player)
    : parent(player), grants(source), owner(player ? player->GetID() : -1) {}

// Linux XP2 RVA 0x2b062b0
void GoodyHut::Initialize(Int player, std::optional<bool> participant) {
    parent = player == initialization::Initializer::scratch_id ? &grants.game.scratch_player
                                                                 : &grants.game.players.at(player);
    owner = player;
    if (!participant) participant = grants.game.config.slots.at(player).IsParticipant();
    archive_id = *participant
        ? 0x1b0000u | static_cast<std::uint16_t>(player) : initialization::none;
    Reset();
}

// Linux XP2 RVA 0x2b06320
void GoodyHut::Reset() {
    applying = false;
    player_goodies.assign(types.size(), 0);
}

// Linux XP2 RVA 0x2b06380
void GoodyHut::Uninitialize() {
    archive_id = initialization::none;
}

// Linux XP2 RVA 0x2b2be60
bool GoodyHut::GetIgnoreGoodyHutTurn() const {
    const auto& config = grants.game.config;
    Hash era = config.start_era;
    if (era >= config.eras.size()) {
        if (era <= 0x7ff || era == initialization::none) return false;
        const auto it = std::ranges::find(config.eras, era, &initialization::Era::type);
        if (it == config.eras.end()) return false;
        era = static_cast<Hash>(it - config.eras.begin());
    }
    return era < ignore_turn.size() && ignore_turn[era];
}

// Linux XP2 RVA 0x2bf50f0
Int GoodyHut::GetUpgradeUnitTypeForGoodyHut(const Unit* unit) const {
    if (!unit || unit->health.GetCombat(false) <= 0 || unit->health.barbarian ||
        static_cast<Hash>(unit->type) >= grants.types.size()) return -1;
    const auto& game = grants.game;
    for (Int type : grants.types[unit->type].upgrades) {
        if (type == -1) continue;
        const auto& target = grants.types.at(type);
        const auto& eras = game.config.eras;
        Int chronology = 0;
        if (target.tech != -1)
            chronology = eras.at(grants.techs.definitions.at(target.tech).era).chronology;
        // The civic replaces the technology chronology when both are present.
        if (target.civic != -1)
            chronology = eras.at(grants.civics.definitions.at(target.civic).era).chronology;
        const Int current = eras.at(game.players.at(unit->owner).era).chronology;
        if (static_cast<Int>(Hash(chronology) - current) < 2) return type;
    }
    return -1;
}

// Linux XP2 RVA 0x2bf52d0
bool GoodyHut::CanUpgradeUnitWithGoodyHut(const Unit* unit) const {
    return GetUpgradeUnitTypeForGoodyHut(unit) != -1;
}

// Linux XP2 RVA 0x2c18b60
bool Experience::CanEarnExperience() const {
    return xp2_can_earn.value_or(true) && can_earn && !state.at_threshold;
}

Int Experience::GetExperienceModifier(bool attacking) const {
    return state.GetExperienceModifier(attacking, bonuses ? bonuses->GetTotalBonus(0xc819e0a3) : government_bonus);
}

// Linux XP2 RVA 0x2b068e0
bool GoodyHut::IsValid(const SubType& row, const Unit* unit, const Plot* plot) const {
    if (!unit && (!plot || plot->owner == -1)) return false;
    const auto& game = grants.game;
    const Int player = unit ? unit->owner : plot->owner;
    const bool ignore = GetIgnoreGoodyHutTurn();
    if (!unit && row.requires_unit) return false;
    if (!ignore && row.turn > 0 && game.GetCurrentGameTurn() < grants.AdjustForGameSpeed(row.turn))
        return false;
    if (row.min_one_city && game.players.at(player).city_order.empty()) return false;
    if (unit) {
        if (row.upgrade && !CanUpgradeUnitWithGoodyHut(unit)) return false;
        if (row.experience && !experience(*unit).CanEarnExperience()) return false;
        if (row.heal > 0 && unit->health.damage < max_hit_points / row.heal) return false;
    }
    // Religion and trade are queried on the component parent, even for a different actor.
    if (row.relic) {
        const auto location = unit ? unit->operations.location : plot->location;
        Int building = -1, slot = -1;
        if (!required(relics).GetNearestRelicSlot(location, building, slot)) return false;
    }
    if (row.trader) {
        const auto& routes = required(trade);
        if (routes.players.at(owner).capacity <= routes.CountOutgoingRoutes(owner)) return false;
    }
    if (!unit) return true;
    if (row.city_state && !std::ranges::any_of(game.GetAliveMinorIDs(), [&](Int minor) {
        return required(relations).player(player).HasMet(minor, *relations);
    })) return false;
    if (row.strategic_resources) {
        const auto& rules = required(plots);
        bool found = false;
        for (std::size_t i = 0; i < rules.defs.resources.size(); ++i) {
            if (available(*this, player, rules, static_cast<Int>(i))) found = true;
        }
        return found;
    }
    return true;
}

// Linux XP2 RVA 0x2b06390
const SubType* GoodyHut::GetNewType(const Unit* unit, const Plot* plot, Int improvement) {
    std::vector<initialization::WeightedChoice> pool;
    const auto eligible = [&](const SubType& row) {
        return row.weight > 0 && IsValid(row, unit, plot);
    };
    for (std::size_t i = 0; i < types.size(); ++i) {
        const auto& type = types[i];
        if (type.improvement != -1 && type.improvement != improvement) continue;
        // Multiply in Q8 before counting eligible references, including filtered
        // categories in the multiplier. Only the existence of a match matters.
        auto weight = static_cast<Int>(Hash(types.size()) * Hash(type.weight) << 8);
        const auto count = std::ranges::count_if(type.subtypes, eligible);
        if (count == 0 || weight <= 0) continue;
        for (Int n = player_goodies.at(i); n > 0; --n) {
            if (weight < 512) {
                weight = 256;
                break;
            }
            weight /= 2;
        }
        pool.push_back({static_cast<Int>(i), (weight >> 8) + ((weight >> 7) & 1)});
    }
    if (pool.empty()) return nullptr;
    // The int/20 specialization uses the same 16-bit draw and signed
    // subtraction loop as StartingGrants. Even singleton pools consume RNG.
    const Int group = grants.ChooseByWeight(pool);
    const auto& subtypes = types.at(group).subtypes;
    pool.clear();
    for (std::size_t i = 0; i < subtypes.size(); ++i) {
        if (eligible(subtypes[i])) pool.push_back({static_cast<Int>(i), subtypes[i].weight});
    }
    if (pool.empty()) return nullptr;
    const auto& chosen = subtypes.at(grants.ChooseByWeight(pool));
    auto& visits = player_goodies.at(group);
    visits = static_cast<Int>(Hash(visits) + 1);
    return &chosen;
}

// Linux XP2 RVA 0x236ebf0
bool GrantYield::Initialize(Int amount_q8, bool scale_amount, Int yield_type) {
    amount = amount_q8 >> 8;
    scale = scale_amount;
    yield = yield_type;
    return true;
}

// Linux XP2 RVA 0x236ece0
bool GrantYield::operator()(GoodyHut& hut, const Subject& target) {
    if (scale) amount = hut.grants.AdjustForGameSpeed(amount);
    hut.grants.GrantYield(target.player, yield, static_cast<Int>(Hash(amount) << 8),
                          required(hut.plots).defs.types);
    return false;
}

// Linux XP2 RVA 0x236ed40
bool GrantYield::Remove() const { return false; }

// Linux XP2 RVA 0x236ed50
bool GrantYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236ed80
bool GrantYieldBasedOnCurrentYieldRate::Initialize(Int yield_to_grant, Int yield_to_base_on, Int multiplier) {
    grant = yield_to_grant;
    base = yield_to_base_on;
    multiplier_q8 = multiplier;
    return true;
}

// Linux XP2 RVA 0x236ee80
bool GrantYieldBasedOnCurrentYieldRate::operator()(GoodyHut& hut, const Subject& target) const {
    const auto& defs = required(hut.plots).defs;
    const auto& player = hut.grants.game.players.at(target.player);
    const Int rate = player.GetYieldRate(Hash(base), defs);
    const Int product = static_cast<Int>((std::int64_t{rate} * multiplier_q8) >> 8);
    // AsInt followed by the whole-number constructor drops the Q8 fraction.
    hut.grants.GrantYield(target.player, grant, product & ~255, defs.types);
    return false;
}

// Linux XP2 RVA 0x236eef0
bool GrantYieldBasedOnCurrentYieldRate::Remove() const { return false; }

// Linux XP2 RVA 0x236ef00
bool GrantYieldBasedOnCurrentYieldRate::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2358100
bool AdjustUnitHeal::operator()(GoodyHut& hut, const Subject& target) const {
    auto& health = required(target.unit).health;
    if (health.damage <= 0) return false;
    return combat::AdjustUnitHeal{amount}.Apply(health, required(hut.health_effects));
}

// Linux XP2 RVA 0x2357bd0
bool AdjustUnitGrantExperience::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2357c50
bool AdjustUnitGrantExperience::operator()(GoodyHut& hut, const Subject& target) const {
    auto& xp = hut.experience(required(target.unit));
    if (xp.CanEarnExperience()) {
        const Int delta = amount >= 0 ? amount :
            static_cast<Int>(Hash(xp.state.GetExperienceForNextLevel()) - xp.state.GetExperiencePoints());
        xp.state.ChangeExperience(delta);
    }
    return false;
}

// Linux XP2 RVA 0x2357cd0
bool AdjustUnitGrantExperience::Remove() const { return false; }

// Linux XP2 RVA 0x2357ce0
bool AdjustUnitGrantExperience::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236cf60
bool GrantRelic::Initialize(Int amount_q8, const char* relic_source) {
    count = amount_q8 >> 8;
    source = *relic_source ? initialization::MakeHash(relic_source) : initialization::none;
    return true;
}

// Linux XP2 RVA 0x236d0b0
bool GrantRelic::Apply(const initialization::Player* player, const relics::Player* relics) const {
    if (!player || !player->capital) return false;
    const auto capital = *player->capital;
    for (Int n = 0; n < count; ++n) required(relics).CreateRelic(capital, source);
    return false;
}

bool GrantRelic::operator()(GoodyHut& hut, const Subject& target) const {
    const auto* player = target.player == -1 ? nullptr : &hut.grants.game.players.at(target.player);
    return Apply(player, hut.relics);
}

// Linux XP2 RVA 0x236d150
bool GrantRelic::Remove() const { return false; }

// Linux XP2 RVA 0x236d160
bool GrantRelic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234fe10
bool AdjustPlayerRandomTechnologyBoostGoodyHut::Initialize(Int amount_q8, std::string_view source_name) {
    count = amount_q8 >> 8;
    source = source_name == "CAPTURED_CITY" ? 7 : 1;
    return true;
}

// Linux XP2 RVA 0x234ff30
bool AdjustPlayerRandomTechnologyBoostGoodyHut::operator()(GoodyHut& hut, const Subject& target) const {
    auto& grants = hut.grants;
    auto& state = grants.State(target.player);
    state.techs.GrantRandomBoostGoodyHut(grants.techs, count, grants.game.gameplay, source,
        state.research_effects);
    return false;
}

// Linux XP2 RVA 0x234ff50
bool AdjustPlayerRandomTechnologyBoostGoodyHut::Remove() const { return false; }

// Linux XP2 RVA 0x234ff60
bool AdjustPlayerRandomTechnologyBoostGoodyHut::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234fc90
bool AdjustPlayerRandomCivicBoostGoodyHut::Initialize(Int amount_q8, std::string_view source_name) {
    count = amount_q8 >> 8;
    source = source_name == "CAPTURED_CITY" ? 7 : 1;
    return true;
}

// Linux XP2 RVA 0x234fdb0
bool AdjustPlayerRandomCivicBoostGoodyHut::operator()(GoodyHut& hut, const Subject& target) const {
    auto& grants = hut.grants;
    grants.State(target.player).culture.GrantRandomBoostGoodyHut(grants.civics, count, grants.game.gameplay, source);
    return false;
}

// Linux XP2 RVA 0x234fdd0
bool AdjustPlayerRandomCivicBoostGoodyHut::Remove() const { return false; }

// Linux XP2 RVA 0x234fde0
bool AdjustPlayerRandomCivicBoostGoodyHut::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23e4b20
void GoodyHut::OnUnitGoodyHutTriggered_AttachGameEffects(Unit* unit, const SubType* row) {
    if (!unit || !row || row->index == -1) return;
    const Subject target{unit->owner, unit, initialization::none, unit->operations.location};
    for (auto effect : row->modifiers) effect(*this, target);
}

// Linux XP2 RVA 0x23e4dd0
void GoodyHut::OnPlotGoodyHutTriggered_AttachGameEffects(const Plot* plot, const SubType* row) {
    if (!plot || !row || row->index == -1 || plot->owner == -1) return;
    const auto* city = required(plots).FindCity(plot->owner, plot->city_id);
    if (!city) return;
    const Subject target{city->key.owner, nullptr, city->key.id, plots->map.GetPlotXY(city->center)};
    for (auto effect : row->modifiers) effect(*this, target);
}

// The modifier argument pass preceding CompleteMovement feeds visualization only.
// Linux XP2 RVA 0x2b06db0
void GoodyHut::ApplyGoodyHut(Unit* unit, const Plot* plot, Int improvement) {
    if (applying) return;
    applying = true;
    const auto* row = GetNewType(unit, plot, improvement);
    if (!row) return; // XP2 returns before the store clearing the guard.
    if (unit) {
        if (complete_movement) complete_movement(*unit);
        else unit->operations.SetNeedsMovementCompletion(false);
        auto& effect = grants.game.GetSignals().unit_hut_effect;
        if (effect.Empty()) OnUnitGoodyHutTriggered_AttachGameEffects(unit, row);
        else effect.Emit(*this, unit, row);
        if (auto* heroes = grants.hero_manager; heroes && heroes->IsActive())
            heroes->OnUnitTriggerGoodyHut(unit, row->index, required(plots));
        grants.game.GetSignals().unit_trigger_goody_hut.Emit(unit, row->index);
        if (unit_triggered) unit_triggered(*unit, *row);
        if (grants.game.IsHuman(unit->owner)) {
            if (recon_types.contains(unit->type)) {
                auto& xp = experience(*unit);
                const auto factor = xp.GetExperienceModifier(false);
                const Int delta_q8 = static_cast<Int>(Hash(factor) * activation_experience);
                xp.state.ChangeExperience(delta_q8 >> 8);
            }
            if (unit_start) unit_start->CheckPromoteNotification(unit->id);
        }
        if (report) report({{unit->owner, unit, initialization::none, unit->operations.location},
                            row->type_hash, row->subtype_hash});
    } else if (plot && plot->owner != -1 && plot->city_id != initialization::none) {
        if (const auto* city = required(plots).FindCity(plot->owner, plot->city_id)) {
            const Subject target{city->key.owner, nullptr, city->key.id, plots->map.GetPlotXY(city->center)};
            auto& effect = grants.game.GetSignals().plot_hut_effect;
            if (effect.Empty()) OnPlotGoodyHutTriggered_AttachGameEffects(plot, row);
            else effect.Emit(*this, plot, row);
            grants.game.GetSignals().plot_trigger_goody_hut.Emit(plot, row->index);
            if (plot_triggered) plot_triggered(*plot, *row);
            if (report) report({target, row->type_hash, row->subtype_hash});
        }
    }
    applying = false;
}

// Linux XP2 RVA 0x236ba50
bool GrantInfluenceToken::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236bad0
bool GrantInfluenceToken::operator()(GoodyHut&, const Subject&) const {
    player.ChangeTokensToGive(amount, observer);
    return false;
}

// Linux XP2 RVA 0x236baf0
bool GrantInfluenceToken::Remove() const { return false; }

// Linux XP2 RVA 0x236bb00
bool GrantInfluenceToken::SupportsRemove() const { return false; }

bool AddFavor::operator()(GoodyHut&, const Subject&) const {
    return congress::AddFavor{amount, [this] { return emergency; }}.Apply(player);
}

void GoodyHut::GrantRandomTechs(Int player, Int count) {
    auto& state = grants.State(player);
    state.techs.GrantRandomTechs(grants.techs, count, grants.game.gameplay, state.research_effects);
}

bool GrantPlayerRandomTechnology::operator()(GoodyHut& hut, const Subject& target) const {
    if (target.player == -1) return false;
    auto& grants = hut.grants;
    auto& state = grants.State(target.player);
    research_effects::Player player{grants.techs, grants.civics, state.techs, state.culture,
        state.research_effects, grants.game.gameplay};
    return research_effects::GrantPlayerRandomTechnology{count}.Apply(&player);
}

// Linux XP2 RVA 0x23d1ed0
bool AdjustMostAdvancedStrategicResourceCount::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d1f50
bool AdjustMostAdvancedStrategicResourceCount::operator()(GoodyHut& hut, const Subject& target) const {
    const auto& rules = required(hut.plots);
    const auto& game = hut.grants.techs;
    Int best = -1, era = -1;
    for (std::size_t i = 0; i < rules.defs.resources.size(); ++i) {
        const Int id = static_cast<Int>(i);
        if (!available(hut, target.player, rules, id)) continue;
        const auto tech = Hash(rules.defs.resources[i].tech);
        const Int candidate = tech < game.definitions.size() && game.definitions[tech].present
            ? game.definitions[tech].era : -1;
        if (best == -1 || great_people::GetMaxEra(game.eras, era, candidate) == candidate) {
            best = id;
            era = candidate;
        }
    }
    if (best == -1) return false;
    hut.resources.at(target.player)->ChangeResourceAmount(best, ResourceOwnership::Owned, amount, effects);
    return true;
}

// Linux XP2 RVA 0x23d2180
bool AdjustMostAdvancedStrategicResourceCount::Remove() const { return false; }

// Linux XP2 RVA 0x23d2190
bool AdjustMostAdvancedStrategicResourceCount::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2c49380
Unit* Upgrade::GoodyHutUpgradeUnit(GoodyHut& hut, Unit* old) const {
    if (!hut.CanUpgradeUnitWithGoodyHut(old)) return old;
    auto& grants = hut.grants;
    const Int owner = old->owner;
    const Int type = hut.GetUpgradeUnitTypeForGoodyHut(old);
    const Int damage = old->health.damage;
    auto& prior = hut.experience(*old).state;
    const Int points = prior.GetExperiencePoints(), level = prior.GetLevel();
    const bool promote = prior.can_promote;
    const Int charges = old->build_charges;
    if (const auto* plot = required(grants.game.map).GetPlot(old->operations.location))
        build.SetImprovementType(plot, -1, -1, -1, false);
    auto* replacement = grants.InitUnit(owner, type, old->operations.location);
    if (!replacement) return old;
    lifetime.Kill(old, true, -1);
    auto& roster = grants.players.at(owner).movement.units;
    const bool embarked = roster.at(old->id).embarked;
    if (set_embarked) set_embarked(*replacement, embarked);
    else roster.at(replacement->id).embarked = replacement->health.embarked = embarked;
    if (damage > 0) replacement->health.SetDamage(damage, required(hut.health_effects));
    auto& xp = hut.experience(*replacement).state;
    if (level > 0) unit_upgrade::SetLevel(xp, level);
    if (points > 0) xp.ChangeExperience(points);
    if (charges > 0) builder::ChangeBuildCharges(*replacement, charges, required(operations));
    unit_upgrade::ResetCanPromote(xp, promote);
    std::vector<Int> promotions;
    for (std::size_t i = 0; i < prior.player.definitions.size(); ++i) {
        const auto id = static_cast<Int>(i);
        if (prior.HasPromotion(id)) promotions.push_back(id);
    }
    for (Int id : promotions) xp.SetPromotion(id);
    if (processed) processed(*replacement);
    else replacement->processed_turn = true;
    return replacement;
}

// Linux XP2 RVA 0x235be40
bool AdjustUnitUpgradeGoodyHut::Initialize(Int amount_q8) {
    count = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235bec0
bool AdjustUnitUpgradeGoodyHut::operator()(GoodyHut& hut, const Subject& target) const {
    auto* unit = target.unit;
    for (Int n = 0; n < count; ++n) unit = manager.GoodyHutUpgradeUnit(hut, unit);
    return false;
}

// Linux XP2 RVA 0x235bf10
bool AdjustUnitUpgradeGoodyHut::Remove() const { return false; }

// Linux XP2 RVA 0x235bf20
bool AdjustUnitUpgradeGoodyHut::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a06f0
bool UnitNearestOwnerCity::GetItems(const Subject& target, std::vector<CityRecord*>& items) const {
    if (target.player == -1) return true;
    CityRecord* city = nullptr;
    if (target.unit) {
        const auto* p = cities.build.yields.map.GetPlot(target.unit->operations.location);
        if (p) city = cities.FindClosest(target.player, *p, true, target.player);
    } else if (target.city != initialization::none) {
        city = cities.Find(target.player, target.city);
    }
    if (city) items.push_back(city);
    return true;
}

// Local binding for a modifier whose collection resolves to at most one city.
bool UnitNearestOwnerCity::operator()(GoodyHut&, const Subject& target) const {
    std::vector<CityRecord*> items;
    GetItems(target, items);
    return !items.empty() && apply(*items.front());
}

// Linux XP2 RVA 0x2347350
bool AdjustCityPopulation::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23473f0
bool AdjustCityPopulation::Remove(CityRecord& record) const {
    record.city.ChangePopulation(-amount, effects ? effects(record) : nullptr);
    return true;
}

// Linux XP2 RVA 0x23473d0
bool AdjustCityPopulation::operator()(CityRecord& record) const {
    record.city.ChangePopulation(amount, effects ? effects(record) : nullptr);
    return true;
}

// Linux XP2 RVA 0x236b3a0
bool GrantFreeUnitInCity::Initialize(Int unit_type, Int amount_q8, bool allow_unique_override) {
    count = amount_q8 >> 8;
    type = unit_type;
    use_replacement = allow_unique_override;
    return true;
}

// Linux XP2 RVA 0x236b510
bool GrantFreeUnitInCity::Remove(CityRecord&) const { return false; }

// Linux XP2 RVA 0x236b520
bool GrantFreeUnitInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236b490
bool GrantFreeUnitInCity::operator()(CityRecord& city) const {
    const auto view = training(city);
    for (Int i = 0; i < count; ++i) {
        if (!view.live.CreateUnit(view.units, view.districts, type, city.identity.location, 0,
                                  use_replacement)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x236b010
bool GrantFreeUnitByClass::Initialize(Int unit_promotion_class) {
    promotion_class = unit_promotion_class;
    return true;
}

// Linux XP2 RVA 0x236b0e0
bool GrantFreeUnitByClass::Remove(CityRecord&) const { return false; }

// Linux XP2 RVA 0x236b0f0
bool GrantFreeUnitByClass::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236b080
bool GrantFreeUnitByClass::operator()(CityRecord& city) const {
    const auto view = training(city);
    const Int unit = view.live.stats.GetBestUnitOfPromotionClass(promotion_class, rules);
    return unit == -1 || view.live.CreateUnit(view.units, view.districts, unit,
                                              city.identity.location, 0, false);
}

} // namespace c6::village

#if 0 // XP2 scaffold
// GameCore::Player::Goody_Hut
// XP2 pending 0x2b06290
c6::village::GoodyHut::~GoodyHut() {
    /* XP2 assembly
    0x2b06290: push   rbx
    0x2b06291: mov    rbx,rdi
    0x2b06294: lea    rdi,[rbx+0xa8]
    0x2b0629b: call   1f30b40 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Goody_Hut>::~FAutoVariable()@plt>
    0x2b062a0: mov    rdi,rbx
    0x2b062a3: pop    rbx
    0x2b062a4: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2b06290";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityPopulation
// XP2 pending 0x24313a0
c6::village::AdjustCityPopulation::~AdjustCityPopulation() {
    /* XP2 assembly
    0x24313a0: push   rbx
    0x24313a1: mov    rbx,rdi
    0x24313a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24313a9: mov    rdi,rbx
    0x24313ac: pop    rbx
    0x24313ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24313a0";
}
// XP2 pending 0x2475d80
c6::village::AdjustCityPopulation::AdjustCityPopulation() {
    /* XP2 assembly
    0x2475d80: push   rbx
    0x2475d81: mov    rbx,rdi
    0x2475d84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2475d89: mov    rax,QWORD PTR [rip+0x169f318]        # 3b150a8 <vtable for GameEffects::Effects::AdjustCityPopulation+0xd9f10>
    0x2475d90: add    rax,0x10
    0x2475d94: mov    QWORD PTR [rbx],rax
    0x2475d97: pop    rbx
    0x2475d98: ret
    */
    throw "TODO: reconstruct 0x2475d80";
}
// XP2 pending 0x2347330
const char * c6::village::AdjustCityPopulation::GetTypeName() {
    /* XP2 assembly
    0x2347330: lea    rax,[rip+0xacac89]        # 2e11fc0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x510>
    0x2347337: ret
    */
    throw "TODO: reconstruct 0x2347330";
}
// XP2 pending 0x2347340
void c6::village::AdjustCityPopulation::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2347340: ret
    */
    throw "TODO: reconstruct 0x2347340";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount
// XP2 pending 0x2437b80
c6::village::AdjustMostAdvancedStrategicResourceCount::~AdjustMostAdvancedStrategicResourceCount() {
    /* XP2 assembly
    0x2437b80: push   rbx
    0x2437b81: mov    rbx,rdi
    0x2437b84: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437b89: mov    rdi,rbx
    0x2437b8c: pop    rbx
    0x2437b8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437b80";
}
// XP2 pending 0x25f8950
c6::village::AdjustMostAdvancedStrategicResourceCount::AdjustMostAdvancedStrategicResourceCount() {
    /* XP2 assembly
    0x25f8950: push   rbx
    0x25f8951: mov    rbx,rdi
    0x25f8954: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f8959: mov    rax,QWORD PTR [rip+0x151e398]        # 3b16cf8 <vtable for GameEffects::Effects::AdjustMostAdvancedStrategicResourceCount+0xbc850>
    0x25f8960: add    rax,0x10
    0x25f8964: mov    QWORD PTR [rbx],rax
    0x25f8967: pop    rbx
    0x25f8968: ret
    */
    throw "TODO: reconstruct 0x25f8950";
}
// XP2 pending 0x23d1eb0
const char * c6::village::AdjustMostAdvancedStrategicResourceCount::GetTypeName() {
    /* XP2 assembly
    0x23d1eb0: lea    rax,[rip+0xad0e6c]        # 2ea2d23 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xd5f3>
    0x23d1eb7: ret
    */
    throw "TODO: reconstruct 0x23d1eb0";
}
// XP2 pending 0x23d1ec0
void c6::village::AdjustMostAdvancedStrategicResourceCount::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d1ec0: ret
    */
    throw "TODO: reconstruct 0x23d1ec0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut
// XP2 pending 0x24322f0
c6::village::AdjustPlayerRandomCivicBoostGoodyHut::~AdjustPlayerRandomCivicBoostGoodyHut() {
    /* XP2 assembly
    0x24322f0: push   rbx
    0x24322f1: mov    rbx,rdi
    0x24322f4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24322f9: mov    rdi,rbx
    0x24322fc: pop    rbx
    0x24322fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24322f0";
}
// XP2 pending 0x249b4b0
c6::village::AdjustPlayerRandomCivicBoostGoodyHut::AdjustPlayerRandomCivicBoostGoodyHut() {
    /* XP2 assembly
    0x249b4b0: push   rbx
    0x249b4b1: mov    rbx,rdi
    0x249b4b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249b4b9: mov    rax,QWORD PTR [rip+0x167d540]        # 3b18a00 <vtable for GameEffects::Effects::AdjustPlayerRandomCivicBoostGoodyHut+0xd93a8>
    0x249b4c0: add    rax,0x10
    0x249b4c4: mov    QWORD PTR [rbx],rax
    0x249b4c7: pop    rbx
    0x249b4c8: ret
    */
    throw "TODO: reconstruct 0x249b4b0";
}
// XP2 pending 0x234fc70
const char * c6::village::AdjustPlayerRandomCivicBoostGoodyHut::GetTypeName() {
    /* XP2 assembly
    0x234fc70: lea    rax,[rip+0xb4862f]        # 2e982a6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2b76>
    0x234fc77: ret
    */
    throw "TODO: reconstruct 0x234fc70";
}
// XP2 pending 0x234fc80
void c6::village::AdjustPlayerRandomCivicBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234fc80: ret
    */
    throw "TODO: reconstruct 0x234fc80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut
// XP2 pending 0x2432310
c6::village::AdjustPlayerRandomTechnologyBoostGoodyHut::~AdjustPlayerRandomTechnologyBoostGoodyHut() {
    /* XP2 assembly
    0x2432310: push   rbx
    0x2432311: mov    rbx,rdi
    0x2432314: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432319: mov    rdi,rbx
    0x243231c: pop    rbx
    0x243231d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432310";
}
// XP2 pending 0x249ba10
c6::village::AdjustPlayerRandomTechnologyBoostGoodyHut::AdjustPlayerRandomTechnologyBoostGoodyHut() {
    /* XP2 assembly
    0x249ba10: push   rbx
    0x249ba11: mov    rbx,rdi
    0x249ba14: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x249ba19: mov    rax,QWORD PTR [rip+0x166beb0]        # 3b078d0 <vtable for GameEffects::Effects::AdjustPlayerRandomTechnologyBoostGoodyHut+0xc81d8>
    0x249ba20: add    rax,0x10
    0x249ba24: mov    QWORD PTR [rbx],rax
    0x249ba27: pop    rbx
    0x249ba28: ret
    */
    throw "TODO: reconstruct 0x249ba10";
}
// XP2 pending 0x234fdf0
const char * c6::village::AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeName() {
    /* XP2 assembly
    0x234fdf0: lea    rax,[rip+0xb484ef]        # 2e982e6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2bb6>
    0x234fdf7: ret
    */
    throw "TODO: reconstruct 0x234fdf0";
}
// XP2 pending 0x234fe00
void c6::village::AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234fe00: ret
    */
    throw "TODO: reconstruct 0x234fe00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitGrantExperience
// XP2 pending 0x2433060
c6::village::AdjustUnitGrantExperience::~AdjustUnitGrantExperience() {
    /* XP2 assembly
    0x2433060: push   rbx
    0x2433061: mov    rbx,rdi
    0x2433064: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2433069: mov    rdi,rbx
    0x243306c: pop    rbx
    0x243306d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2433060";
}
// XP2 pending 0x24bad50
c6::village::AdjustUnitGrantExperience::AdjustUnitGrantExperience() {
    /* XP2 assembly
    0x24bad50: push   rbx
    0x24bad51: mov    rbx,rdi
    0x24bad54: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24bad59: mov    rax,QWORD PTR [rip+0x164c708]        # 3b07468 <vtable for GameEffects::Effects::AdjustUnitGrantExperience+0xc44d0>
    0x24bad60: add    rax,0x10
    0x24bad64: mov    QWORD PTR [rbx],rax
    0x24bad67: pop    rbx
    0x24bad68: ret
    */
    throw "TODO: reconstruct 0x24bad50";
}
// XP2 pending 0x2357bb0
const char * c6::village::AdjustUnitGrantExperience::GetTypeName() {
    /* XP2 assembly
    0x2357bb0: lea    rax,[rip+0xabb6b4]        # 2e1326b <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x17bb>
    0x2357bb7: ret
    */
    throw "TODO: reconstruct 0x2357bb0";
}
// XP2 pending 0x2357bc0
void c6::village::AdjustUnitGrantExperience::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2357bc0: ret
    */
    throw "TODO: reconstruct 0x2357bc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitUpgradeGoodyHut
// XP2 pending 0x24337e0
c6::village::AdjustUnitUpgradeGoodyHut::~AdjustUnitUpgradeGoodyHut() {
    /* XP2 assembly
    0x24337e0: push   rbx
    0x24337e1: mov    rbx,rdi
    0x24337e4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24337e9: mov    rdi,rbx
    0x24337ec: pop    rbx
    0x24337ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24337e0";
}
// XP2 pending 0x24cb0c0
c6::village::AdjustUnitUpgradeGoodyHut::AdjustUnitUpgradeGoodyHut() {
    /* XP2 assembly
    0x24cb0c0: push   rbx
    0x24cb0c1: mov    rbx,rdi
    0x24cb0c4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24cb0c9: mov    rax,QWORD PTR [rip+0x1647888]        # 3b12958 <vtable for GameEffects::Effects::AdjustUnitUpgradeGoodyHut+0xcdbd0>
    0x24cb0d0: add    rax,0x10
    0x24cb0d4: mov    QWORD PTR [rbx],rax
    0x24cb0d7: pop    rbx
    0x24cb0d8: ret
    */
    throw "TODO: reconstruct 0x24cb0c0";
}
// XP2 pending 0x235be20
const char * c6::village::AdjustUnitUpgradeGoodyHut::GetTypeName() {
    /* XP2 assembly
    0x235be20: lea    rax,[rip+0xb3d68e]        # 2e994b5 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3d85>
    0x235be27: ret
    */
    throw "TODO: reconstruct 0x235be20";
}
// XP2 pending 0x235be30
void c6::village::AdjustUnitUpgradeGoodyHut::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235be30: ret
    */
    throw "TODO: reconstruct 0x235be30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeUnitByClass
// XP2 pending 0x2434550
c6::village::GrantFreeUnitByClass::~GrantFreeUnitByClass() {
    /* XP2 assembly
    0x2434550: push   rbx
    0x2434551: mov    rbx,rdi
    0x2434554: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434559: mov    rdi,rbx
    0x243455c: pop    rbx
    0x243455d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434550";
}
// XP2 pending 0x24e75b0
c6::village::GrantFreeUnitByClass::GrantFreeUnitByClass() {
    /* XP2 assembly
    0x24e75b0: push   rbx
    0x24e75b1: mov    rbx,rdi
    0x24e75b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e75b9: mov    rax,QWORD PTR [rip+0x162bc40]        # 3b13200 <vtable for GameEffects::Effects::GrantFreeUnitByClass+0xcac68>
    0x24e75c0: add    rax,0x10
    0x24e75c4: mov    QWORD PTR [rbx],rax
    0x24e75c7: pop    rbx
    0x24e75c8: ret
    */
    throw "TODO: reconstruct 0x24e75b0";
}
// XP2 pending 0x236aff0
const char * c6::village::GrantFreeUnitByClass::GetTypeName() {
    /* XP2 assembly
    0x236aff0: lea    rax,[rip+0xb2ff55]        # 2e9af4c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x581c>
    0x236aff7: ret
    */
    throw "TODO: reconstruct 0x236aff0";
}
// XP2 pending 0x236b000
void c6::village::GrantFreeUnitByClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236b000: ret
    */
    throw "TODO: reconstruct 0x236b000";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantFreeUnitInCity
// XP2 pending 0x24345c0
c6::village::GrantFreeUnitInCity::~GrantFreeUnitInCity() {
    /* XP2 assembly
    0x24345c0: push   rbx
    0x24345c1: mov    rbx,rdi
    0x24345c4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24345c9: mov    rdi,rbx
    0x24345cc: pop    rbx
    0x24345cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24345c0";
}
// XP2 pending 0x24e81b0
c6::village::GrantFreeUnitInCity::GrantFreeUnitInCity() {
    /* XP2 assembly
    0x24e81b0: push   rbx
    0x24e81b1: mov    rbx,rdi
    0x24e81b4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e81b9: mov    rax,QWORD PTR [rip+0x16332b0]        # 3b1b470 <vtable for GameEffects::Effects::GrantFreeUnitInCity+0xd2d98>
    0x24e81c0: add    rax,0x10
    0x24e81c4: mov    QWORD PTR [rbx],rax
    0x24e81c7: pop    rbx
    0x24e81c8: ret
    */
    throw "TODO: reconstruct 0x24e81b0";
}
// XP2 pending 0x236b380
const char * c6::village::GrantFreeUnitInCity::GetTypeName() {
    /* XP2 assembly
    0x236b380: lea    rax,[rip+0xaa8769]        # 2e13af0 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x2040>
    0x236b387: ret
    */
    throw "TODO: reconstruct 0x236b380";
}
// XP2 pending 0x236b390
void c6::village::GrantFreeUnitInCity::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236b390: ret
    */
    throw "TODO: reconstruct 0x236b390";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantInfluenceToken
// XP2 pending 0x2434650
c6::village::GrantInfluenceToken::~GrantInfluenceToken() {
    /* XP2 assembly
    0x2434650: push   rbx
    0x2434651: mov    rbx,rdi
    0x2434654: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434659: mov    rdi,rbx
    0x243465c: pop    rbx
    0x243465d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434650";
}
// XP2 pending 0x24e91b0
c6::village::GrantInfluenceToken::GrantInfluenceToken() {
    /* XP2 assembly
    0x24e91b0: push   rbx
    0x24e91b1: mov    rbx,rdi
    0x24e91b4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e91b9: mov    rax,QWORD PTR [rip+0x1628378]        # 3b11538 <vtable for GameEffects::Effects::GrantInfluenceToken+0xc8c90>
    0x24e91c0: add    rax,0x10
    0x24e91c4: mov    QWORD PTR [rbx],rax
    0x24e91c7: pop    rbx
    0x24e91c8: ret
    */
    throw "TODO: reconstruct 0x24e91b0";
}
// XP2 pending 0x236ba10
const char * c6::village::GrantInfluenceToken::GetTypeName() {
    /* XP2 assembly
    0x236ba10: lea    rax,[rip+0xaa8003]        # 2e13a1a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1f6a>
    0x236ba17: ret
    */
    throw "TODO: reconstruct 0x236ba10";
}
// XP2 pending 0x236ba20
void c6::village::GrantInfluenceToken::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ba20: push   rax
    0x236ba21: lea    rsi,[rip+0xb2d18e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236ba28: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236ba2d: lea    rsi,[rip+0xc14ab8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236ba34: mov    rdi,rax
    0x236ba37: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236ba3c: mov    rdi,rax
    0x236ba3f: pop    rax
    0x236ba40: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x236ba20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantRelic
// XP2 pending 0x2434860
c6::village::GrantRelic::~GrantRelic() {
    /* XP2 assembly
    0x2434860: push   rbx
    0x2434861: mov    rbx,rdi
    0x2434864: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434869: mov    rdi,rbx
    0x243486c: pop    rbx
    0x243486d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434860";
}
// XP2 pending 0x24ee9e0
c6::village::GrantRelic::GrantRelic() {
    /* XP2 assembly
    0x24ee9e0: push   rbx
    0x24ee9e1: mov    rbx,rdi
    0x24ee9e4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24ee9e9: mov    rax,QWORD PTR [rip+0x1622858]        # 3b11248 <vtable for GameEffects::Effects::GrantRelic+0xc7fe0>
    0x24ee9f0: add    rax,0x10
    0x24ee9f4: mov    QWORD PTR [rbx],rax
    0x24ee9f7: pop    rbx
    0x24ee9f8: ret
    */
    throw "TODO: reconstruct 0x24ee9e0";
}
// XP2 pending 0x236cf20
const char * c6::village::GrantRelic::GetTypeName() {
    /* XP2 assembly
    0x236cf20: lea    rax,[rip+0xb2e2ed]        # 2e9b214 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5ae4>
    0x236cf27: ret
    */
    throw "TODO: reconstruct 0x236cf20";
}
// XP2 pending 0x236cf30
void c6::village::GrantRelic::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236cf30: push   rax
    0x236cf31: lea    rsi,[rip+0xb2bc7e]        # 2e98bb6 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3486>
    0x236cf38: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x236cf3d: lea    rsi,[rip+0xc135a8]        # 2f804ec <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Lua::IGameReligion, GameCore::Game::Religion>+0x14c>
    0x236cf44: mov    rdi,rax
    0x236cf47: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x236cf4c: mov    rdi,rax
    0x236cf4f: pop    rax
    0x236cf50: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x236cf30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYield
// XP2 pending 0x2434a30
c6::village::GrantYield::~GrantYield() {
    /* XP2 assembly
    0x2434a30: push   rbx
    0x2434a31: mov    rbx,rdi
    0x2434a34: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a39: mov    rdi,rbx
    0x2434a3c: pop    rbx
    0x2434a3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434a30";
}
// XP2 pending 0x24f2550
c6::village::GrantYield::GrantYield() {
    /* XP2 assembly
    0x24f2550: push   rbx
    0x24f2551: mov    rbx,rdi
    0x24f2554: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f2559: mov    rax,QWORD PTR [rip+0x1625a80]        # 3b17fe0 <vtable for GameEffects::Effects::GrantYield+0xce6b8>
    0x24f2560: add    rax,0x10
    0x24f2564: mov    QWORD PTR [rbx],rax
    0x24f2567: pop    rbx
    0x24f2568: ret
    */
    throw "TODO: reconstruct 0x24f2550";
}
// XP2 pending 0x236ebd0
const char * c6::village::GrantYield::GetTypeName() {
    /* XP2 assembly
    0x236ebd0: lea    rax,[rip+0xaa4f33]        # 2e13b0a <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x205a>
    0x236ebd7: ret
    */
    throw "TODO: reconstruct 0x236ebd0";
}
// XP2 pending 0x236ebe0
void c6::village::GrantYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ebe0: ret
    */
    throw "TODO: reconstruct 0x236ebe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate
// XP2 pending 0x2434a50
c6::village::GrantYieldBasedOnCurrentYieldRate::~GrantYieldBasedOnCurrentYieldRate() {
    /* XP2 assembly
    0x2434a50: push   rbx
    0x2434a51: mov    rbx,rdi
    0x2434a54: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434a59: mov    rdi,rbx
    0x2434a5c: pop    rbx
    0x2434a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434a50";
}
// XP2 pending 0x24f2af0
c6::village::GrantYieldBasedOnCurrentYieldRate::GrantYieldBasedOnCurrentYieldRate() {
    /* XP2 assembly
    0x24f2af0: push   rbx
    0x24f2af1: mov    rbx,rdi
    0x24f2af4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24f2af9: mov    rax,QWORD PTR [rip+0x161b480]        # 3b0df80 <vtable for GameEffects::Effects::GrantYieldBasedOnCurrentYieldRate+0xc45b8>
    0x24f2b00: add    rax,0x10
    0x24f2b04: mov    QWORD PTR [rbx],rax
    0x24f2b07: add    rbx,0x10
    0x24f2b0b: mov    rdi,rbx
    0x24f2b0e: pop    rbx
    0x24f2b0f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    throw "TODO: reconstruct 0x24f2af0";
}
// XP2 pending 0x236ed60
const char * c6::village::GrantYieldBasedOnCurrentYieldRate::GetTypeName() {
    /* XP2 assembly
    0x236ed60: lea    rax,[rip+0xaa4db6]        # 2e13b1d <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x206d>
    0x236ed67: ret
    */
    throw "TODO: reconstruct 0x236ed60";
}
// XP2 pending 0x236ed70
void c6::village::GrantYieldBasedOnCurrentYieldRate::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x236ed70: ret
    */
    throw "TODO: reconstruct 0x236ed70";
}
#endif // XP2 scaffold
