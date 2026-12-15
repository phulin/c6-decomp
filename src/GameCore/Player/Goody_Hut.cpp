#include "GameCore/Player/Goody_Hut.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

#include "GameEffects/Effects/Congress.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/HealthModifiers.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameEffects/Effects/Research.hpp"
#include "GameEffects/Effects/UnitHealing.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Activation.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Village {
namespace {
template<class T>
T& required(T* manager) {
    if (!manager) throw std::logic_error("unbound goody hut manager");
    return *manager;
}

bool available(const GameCore::Player::Goody_Hut& hut, Int player, const GameCore::Map::Improvement::Yields& rules, Int id) {
    static const auto strategic = GameCore::Utilities::MakeHash("RESOURCECLASS_STRATEGIC");
    if (rules.defs.resources[id].class_hash != strategic) return false;
    const auto& viewer = required(rules.players.GetValidPlayer(player));
    if (!rules.IsResourceVisible(viewer, id)) return false;
    const auto& stock = required(hut.resources.at(player));
    const Int cap = stock.GetResourceStockpileCap(id);
    return stock.GetResourceAmount(id, ResourceOwnership::Owned, true) < cap;
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b061d0
Goody_Hut::Goody_Hut(Simulation::Initialization::StartingGrants& source, Instance* player)
    : parent(player), grants(source), owner(player ? player->GetID() : -1) {}

// Linux XP2 RVA 0x2b062b0
void Goody_Hut::Initialize(Simulation::Village::Int player, std::optional<bool> participant) {
    parent = player == Simulation::Initialization::Initializer::scratch_id ? &grants.game.scratch_player
                                                                 : &grants.game.players.at(player);
    owner = player;
    if (!participant) participant = grants.game.config.slots.at(player).IsParticipant();
    archive_id = *participant
        ? 0x1b0000u | static_cast<std::uint16_t>(player) : Simulation::Initialization::none;
    Reset();
}

// Linux XP2 RVA 0x2b06320
void Goody_Hut::Reset() {
    applying = false;
    player_goodies.assign(types.size(), 0);
}

// Linux XP2 RVA 0x2b06380
void Goody_Hut::Uninitialize() {
    archive_id = Simulation::Initialization::none;
}

// Linux XP2 RVA 0x2b2be60
bool Goody_Hut::GetIgnoreGoodyHutTurn() const {
    const auto& config = grants.game.config;
    Simulation::Village::Hash era = config.start_era;
    if (era >= config.eras.size()) {
        if (era <= 0x7ff || era == Simulation::Initialization::none) return false;
        const auto it = std::ranges::find(config.eras, era, &Simulation::Initialization::Era::type);
        if (it == config.eras.end()) return false;
        era = static_cast<Simulation::Village::Hash>(it - config.eras.begin());
    }
    return era < ignore_turn.size() && ignore_turn[era];
}

// Linux XP2 RVA 0x2bf50f0
Simulation::Village::Int Goody_Hut::GetUpgradeUnitTypeForGoodyHut(const Simulation::Village::Unit* unit) const {
    if (!unit || unit->health.GetCombat(false) <= 0 || unit->health.barbarian ||
        static_cast<Simulation::Village::Hash>(unit->type) >= grants.types.size()) return -1;
    const auto& game = grants.game;
    for (Simulation::Village::Int type : grants.types[unit->type].upgrades) {
        if (type == -1) continue;
        const auto& target = grants.types.at(type);
        const auto& eras = game.config.eras;
        Simulation::Village::Int chronology = 0;
        if (target.tech != -1)
            chronology = eras.at(grants.techs.definitions.at(target.tech).era).chronology;
        // The civic replaces the technology chronology when both are present.
        if (target.civic != -1)
            chronology = eras.at(grants.civics.definitions.at(target.civic).era).chronology;
        const Simulation::Village::Int current = eras.at(game.players.at(unit->owner).era).chronology;
        if (static_cast<Simulation::Village::Int>(Simulation::Village::Hash(chronology) - current) < 2) return type;
    }
    return -1;
}

// Linux XP2 RVA 0x2bf52d0
bool Goody_Hut::CanUpgradeUnitWithGoodyHut(const Simulation::Village::Unit* unit) const {
    return GetUpgradeUnitTypeForGoodyHut(unit) != -1;
}

} // namespace GameCore::Player

namespace Simulation::Village {

// Linux XP2 RVA 0x2c18b60
bool Experience::CanEarnExperience() const {
    return xp2_can_earn.value_or(true) && can_earn && !state.at_threshold;
}

Int Experience::GetExperienceModifier(bool attacking) const {
    return state.GetExperienceModifier(attacking, bonuses ? bonuses->GetTotalBonus(0xc819e0a3) : government_bonus);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b068e0
bool Goody_Hut::IsValid(const Simulation::Village::SubType& row, const Simulation::Village::Unit* unit, const Simulation::Village::Plot* plot) const {
    if (!unit && (!plot || plot->owner == -1)) return false;
    const auto& game = grants.game;
    const Simulation::Village::Int player = unit ? unit->owner : plot->owner;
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
        Simulation::Village::Int building = -1, slot = -1;
        if (!Simulation::Village::required(relics).GetNearestRelicSlot(location, building, slot)) return false;
    }
    if (row.trader) {
        const auto& routes = Simulation::Village::required(trade);
        if (routes.players.at(owner).capacity <= routes.CountOutgoingRoutes(owner)) return false;
    }
    if (!unit) return true;
    if (row.city_state && !std::ranges::any_of(game.GetAliveMinorIDs(), [&](Simulation::Village::Int minor) {
        return Simulation::Village::required(relations).player(player).HasMet(minor, *relations);
    })) return false;
    if (row.strategic_resources) {
        const auto& rules = Simulation::Village::required(plots);
        bool found = false;
        for (std::size_t i = 0; i < rules.defs.resources.size(); ++i) {
            if (Simulation::Village::available(*this, player, rules, static_cast<Simulation::Village::Int>(i))) found = true;
        }
        return found;
    }
    return true;
}

// Linux XP2 RVA 0x2b06390
const Simulation::Village::SubType* Goody_Hut::GetNewType(const Simulation::Village::Unit* unit, const Simulation::Village::Plot* plot, Simulation::Village::Int improvement) {
    std::vector<Simulation::Initialization::WeightedChoice> pool;
    const auto eligible = [&](const Simulation::Village::SubType& row) {
        return row.weight > 0 && IsValid(row, unit, plot);
    };
    for (std::size_t i = 0; i < types.size(); ++i) {
        const auto& type = types[i];
        if (type.improvement != -1 && type.improvement != improvement) continue;
        // Multiply in Q8 before counting eligible references, including filtered
        // categories in the multiplier. Only the existence of a match matters.
        auto weight = static_cast<Simulation::Village::Int>(Simulation::Village::Hash(types.size()) * Simulation::Village::Hash(type.weight) << 8);
        const auto count = std::ranges::count_if(type.subtypes, eligible);
        if (count == 0 || weight <= 0) continue;
        for (Simulation::Village::Int n = player_goodies.at(i); n > 0; --n) {
            if (weight < 512) {
                weight = 256;
                break;
            }
            weight /= 2;
        }
        pool.push_back({static_cast<Simulation::Village::Int>(i), (weight >> 8) + ((weight >> 7) & 1)});
    }
    if (pool.empty()) return nullptr;
    // The int/20 specialization uses the same 16-bit draw and signed
    // subtraction loop as StartingGrants. Even singleton pools consume RNG.
    const Simulation::Village::Int group = grants.ChooseByWeight(pool);
    const auto& subtypes = types.at(group).subtypes;
    pool.clear();
    for (std::size_t i = 0; i < subtypes.size(); ++i) {
        if (eligible(subtypes[i])) pool.push_back({static_cast<Simulation::Village::Int>(i), subtypes[i].weight});
    }
    if (pool.empty()) return nullptr;
    const auto& chosen = subtypes.at(grants.ChooseByWeight(pool));
    auto& visits = player_goodies.at(group);
    visits = static_cast<Simulation::Village::Int>(Simulation::Village::Hash(visits) + 1);
    return &chosen;
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ebf0
bool GrantYield::Initialize(Simulation::Village::Int amount_q8, bool scale_amount, Simulation::Village::Int yield_type) {
    amount = amount_q8 >> 8;
    scale = scale_amount;
    yield = yield_type;
    return true;
}

// Linux XP2 RVA 0x236ece0
bool GrantYield::operator()(GameCore::Player::Goody_Hut& hut, const Simulation::Village::Subject& target) {
    if (scale) amount = hut.grants.AdjustForGameSpeed(amount);
    hut.grants.GrantYield(target.player, yield, static_cast<Simulation::Village::Int>(Simulation::Village::Hash(amount) << 8),
                          Simulation::Village::required(hut.plots).defs.types);
    return false;
}

// Linux XP2 RVA 0x236ed40
bool GrantYield::Remove() const { return false; }

// Linux XP2 RVA 0x236ed50
bool GrantYield::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236ed80
bool GrantYieldBasedOnCurrentYieldRate::Initialize(Simulation::Village::Int yield_to_grant, Simulation::Village::Int yield_to_base_on, Simulation::Village::Int multiplier) {
    grant = yield_to_grant;
    base = yield_to_base_on;
    multiplier_q8 = multiplier;
    return true;
}

// Linux XP2 RVA 0x236ee80
bool GrantYieldBasedOnCurrentYieldRate::operator()(GameCore::Player::Goody_Hut& hut, const Simulation::Village::Subject& target) const {
    const auto& defs = Simulation::Village::required(hut.plots).defs;
    const auto& player = hut.grants.game.players.at(target.player);
    const Simulation::Village::Int rate = player.GetYieldRate(Simulation::Village::Hash(base), defs);
    const Simulation::Village::Int product = static_cast<Simulation::Village::Int>((std::int64_t{rate} * multiplier_q8) >> 8);
    // AsInt followed by the whole-number constructor drops the Q8 fraction.
    hut.grants.GrantYield(target.player, grant, product & ~255, defs.types);
    return false;
}

// Linux XP2 RVA 0x236eef0
bool GrantYieldBasedOnCurrentYieldRate::Remove() const { return false; }

// Linux XP2 RVA 0x236ef00
bool GrantYieldBasedOnCurrentYieldRate::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::Village {

// Linux XP2 RVA 0x2358100
bool AdjustUnitHeal::operator()(GameCore::Player::Goody_Hut& hut, const Subject& target) const {
    auto& health = required(target.unit).health;
    if (health.damage <= 0) return false;
    return GameEffects::Effects::AdjustUnitHeal{amount}.Apply(health, required(hut.health_effects));
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2357bd0
bool AdjustUnitGrantExperience::Initialize(Simulation::Village::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2357c50
bool AdjustUnitGrantExperience::operator()(GameCore::Player::Goody_Hut& hut, const Simulation::Village::Subject& target) const {
    auto& xp = hut.experience(Simulation::Village::required(target.unit));
    if (xp.CanEarnExperience()) {
        const Simulation::Village::Int delta = amount >= 0 ? amount :
            static_cast<Simulation::Village::Int>(Simulation::Village::Hash(xp.state.GetExperienceForNextLevel()) - xp.state.GetExperiencePoints());
        xp.state.ChangeExperience(delta);
    }
    return false;
}

// Linux XP2 RVA 0x2357cd0
bool AdjustUnitGrantExperience::Remove() const { return false; }

// Linux XP2 RVA 0x2357ce0
bool AdjustUnitGrantExperience::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236cf60
bool GrantRelic::Initialize(Simulation::Village::Int amount_q8, const char* relic_source) {
    count = amount_q8 >> 8;
    source = *relic_source ? GameCore::Utilities::MakeHash(relic_source) : Simulation::Initialization::none;
    return true;
}

// Linux XP2 RVA 0x236d0b0
bool GrantRelic::Apply(const GameCore::Player::Instance* player, const Simulation::Relics::Player* relics) const {
    if (!player || !player->capital) return false;
    const auto capital = *player->capital;
    for (Simulation::Village::Int n = 0; n < count; ++n) Simulation::Village::required(relics).CreateRelic(capital, source);
    return false;
}

bool GrantRelic::operator()(GameCore::Player::Goody_Hut& hut, const Simulation::Village::Subject& target) const {
    const auto* player = target.player == -1 ? nullptr : &hut.grants.game.players.at(target.player);
    return Apply(player, hut.relics);
}

// Linux XP2 RVA 0x236d150
bool GrantRelic::Remove() const { return false; }

// Linux XP2 RVA 0x236d160
bool GrantRelic::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x234fe10
bool AdjustPlayerRandomTechnologyBoostGoodyHut::Initialize(Simulation::Village::Int amount_q8, std::string_view source_name) {
    count = amount_q8 >> 8;
    source = source_name == "CAPTURED_CITY" ? 7 : 1;
    return true;
}

// Linux XP2 RVA 0x234ff30
bool AdjustPlayerRandomTechnologyBoostGoodyHut::operator()(GameCore::Player::Goody_Hut& hut, const Simulation::Village::Subject& target) const {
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
bool AdjustPlayerRandomCivicBoostGoodyHut::Initialize(Simulation::Village::Int amount_q8, std::string_view source_name) {
    count = amount_q8 >> 8;
    source = source_name == "CAPTURED_CITY" ? 7 : 1;
    return true;
}

// Linux XP2 RVA 0x234fdb0
bool AdjustPlayerRandomCivicBoostGoodyHut::operator()(GameCore::Player::Goody_Hut& hut, const Simulation::Village::Subject& target) const {
    auto& grants = hut.grants;
    grants.State(target.player).culture.GrantRandomBoostGoodyHut(grants.civics, count, grants.game.gameplay, source);
    return false;
}

// Linux XP2 RVA 0x234fdd0
bool AdjustPlayerRandomCivicBoostGoodyHut::Remove() const { return false; }

// Linux XP2 RVA 0x234fde0
bool AdjustPlayerRandomCivicBoostGoodyHut::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace GameCore::Player {

// Linux XP2 RVA 0x23e4b20
void Goody_Hut::OnUnitGoodyHutTriggered_AttachGameEffects(Simulation::Village::Unit* unit, const Simulation::Village::SubType* row) {
    if (!unit || !row || row->index == -1) return;
    const Simulation::Village::Subject target{unit->owner, unit, Simulation::Initialization::none, unit->operations.location};
    for (auto effect : row->modifiers) effect(*this, target);
}

// Linux XP2 RVA 0x23e4dd0
void Goody_Hut::OnPlotGoodyHutTriggered_AttachGameEffects(const Simulation::Village::Plot* plot, const Simulation::Village::SubType* row) {
    if (!plot || !row || row->index == -1 || plot->owner == -1) return;
    const auto* city = Simulation::Village::required(plots).FindCity(plot->owner, plot->city_id);
    if (!city) return;
    const Simulation::Village::Subject target{city->key.owner, nullptr, city->key.id, plots->map.GetPlotXY(city->center)};
    for (auto effect : row->modifiers) effect(*this, target);
}

// The modifier argument pass preceding CompleteMovement feeds visualization only.
// Linux XP2 RVA 0x2b06db0
void Goody_Hut::ApplyGoodyHut(Simulation::Village::Unit* unit, const Simulation::Village::Plot* plot, Simulation::Village::Int improvement) {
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
        grants.game.GetSignals().unit_trigger_goody_hut.Emit(unit, row->index);
        if (unit_triggered) unit_triggered(*unit, *row);
        if (grants.game.IsHuman(unit->owner)) {
            if (recon_types.contains(unit->type)) {
                auto& xp = experience(*unit);
                const auto factor = xp.GetExperienceModifier(false);
                const Simulation::Village::Int delta_q8 = static_cast<Simulation::Village::Int>(Simulation::Village::Hash(factor) * activation_experience);
                xp.state.ChangeExperience(delta_q8 >> 8);
            }
            if (unit_start) unit_start->CheckPromoteNotification(unit->id);
        }
        if (report) report({{unit->owner, unit, Simulation::Initialization::none, unit->operations.location},
                            row->type_hash, row->subtype_hash});
    } else if (plot && plot->owner != -1 && plot->city_id != Simulation::Initialization::none) {
        if (const auto* city = Simulation::Village::required(plots).FindCity(plot->owner, plot->city_id)) {
            const Simulation::Village::Subject target{city->key.owner, nullptr, city->key.id, plots->map.GetPlotXY(city->center)};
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

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x236ba50
bool GrantInfluenceToken::Initialize(Simulation::Village::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x236bad0
bool GrantInfluenceToken::operator()(GameCore::Player::Goody_Hut&, const Simulation::Village::Subject&) const {
    player.ChangeTokensToGive(amount, observer);
    return false;
}

// Linux XP2 RVA 0x236baf0
bool GrantInfluenceToken::Remove() const { return false; }

// Linux XP2 RVA 0x236bb00
bool GrantInfluenceToken::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::Village {

bool AddFavor::operator()(GameCore::Player::Goody_Hut&, const Subject&) const {
    return GameEffects::Effects::AddFavor{amount, [this] { return emergency; }}.Apply(player);
}

}

namespace GameCore::Player {

void Goody_Hut::GrantRandomTechs(Simulation::Village::Int player, Simulation::Village::Int count) {
    auto& state = grants.State(player);
    state.techs.GrantRandomTechs(grants.techs, count, grants.game.gameplay, state.research_effects);
}

} // namespace GameCore::Player

namespace Simulation::Village {

bool GrantPlayerRandomTechnology::operator()(GameCore::Player::Goody_Hut& hut, const Subject& target) const {
    if (target.player == -1) return false;
    auto& grants = hut.grants;
    auto& state = grants.State(target.player);
    ResearchEffects::Player player{grants.techs, grants.civics, state.techs, state.culture,
        state.research_effects, grants.game.gameplay};
    return GameEffects::Effects::GrantPlayerRandomTechnology{count}.Apply(&player);
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d1ed0
bool AdjustMostAdvancedStrategicResourceCount::Initialize(Simulation::Village::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23d1f50
bool AdjustMostAdvancedStrategicResourceCount::operator()(GameCore::Player::Goody_Hut& hut, const Simulation::Village::Subject& target) const {
    const auto& rules = Simulation::Village::required(hut.plots);
    const auto& game = hut.grants.techs;
    Simulation::Village::Int best = -1, era = -1;
    for (std::size_t i = 0; i < rules.defs.resources.size(); ++i) {
        const Simulation::Village::Int id = static_cast<Simulation::Village::Int>(i);
        if (!Simulation::Village::available(hut, target.player, rules, id)) continue;
        const auto tech = Simulation::Village::Hash(rules.defs.resources[i].tech);
        const Simulation::Village::Int candidate = tech < game.definitions.size() && game.definitions[tech].present
            ? game.definitions[tech].era : -1;
        if (best == -1 || Simulation::GreatPeople::GetMaxEra(game.eras, era, candidate) == candidate) {
            best = id;
            era = candidate;
        }
    }
    if (best == -1) return false;
    hut.resources.at(target.player)->ChangeResourceAmount(best, Simulation::ResourceOwnership::Owned, amount, effects);
    return true;
}

// Linux XP2 RVA 0x23d2180
bool AdjustMostAdvancedStrategicResourceCount::Remove() const { return false; }

// Linux XP2 RVA 0x23d2190
bool AdjustMostAdvancedStrategicResourceCount::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::Village {

// Linux XP2 RVA 0x2c49380
Unit* Upgrade::GoodyHutUpgradeUnit(GameCore::Player::Goody_Hut& hut, Unit* old) const {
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
    if (level > 0) UnitUpgrade::SetLevel(xp, level);
    if (points > 0) xp.ChangeExperience(points);
    if (charges > 0) Builder::ChangeBuildCharges(*replacement, charges, required(operations));
    UnitUpgrade::ResetCanPromote(xp, promote);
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

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235be40
bool AdjustUnitUpgradeGoodyHut::Initialize(Simulation::Village::Int amount_q8) {
    count = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x235bec0
bool AdjustUnitUpgradeGoodyHut::operator()(GameCore::Player::Goody_Hut& hut, const Simulation::Village::Subject& target) const {
    auto* unit = target.unit;
    for (Simulation::Village::Int n = 0; n < count; ++n) unit = manager.GoodyHutUpgradeUnit(hut, unit);
    return false;
}

// Linux XP2 RVA 0x235bf10
bool AdjustUnitUpgradeGoodyHut::Remove() const { return false; }

// Linux XP2 RVA 0x235bf20
bool AdjustUnitUpgradeGoodyHut::SupportsRemove() const { return false; }

} // namespace GameEffects::Effects

namespace Simulation::Village {

// Linux XP2 RVA 0x23a06f0
bool UnitNearestOwnerCity::GetItems(const Subject& target, std::vector<CityRecord*>& items) const {
    if (target.player == -1) return true;
    CityRecord* city = nullptr;
    if (target.unit) {
        const auto* p = cities.build.yields.map.GetPlot(target.unit->operations.location);
        if (p) city = cities.FindClosest(target.player, *p, true, target.player);
    } else if (target.city != Initialization::none) {
        city = cities.Find(target.player, target.city);
    }
    if (city) items.push_back(city);
    return true;
}

// Local binding for a modifier whose collection resolves to at most one city.
bool UnitNearestOwnerCity::operator()(GameCore::Player::Goody_Hut&, const Subject& target) const {
    std::vector<CityRecord*> items;
    GetItems(target, items);
    return !items.empty() && apply(*items.front());
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347350
bool AdjustCityPopulation::Initialize(Simulation::Village::Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23473f0
bool AdjustCityPopulation::Remove(Simulation::Village::CityRecord& record) const {
    record.city.ChangePopulation(-amount, effects ? effects(record) : nullptr);
    return true;
}

// Linux XP2 RVA 0x23473d0
bool AdjustCityPopulation::operator()(Simulation::Village::CityRecord& record) const {
    record.city.ChangePopulation(amount, effects ? effects(record) : nullptr);
    return true;
}

// Linux XP2 RVA 0x236b3a0
bool GrantFreeUnitInCity::Initialize(Simulation::Village::Int unit_type, Simulation::Village::Int amount_q8, bool allow_unique_override) {
    count = amount_q8 >> 8;
    type = unit_type;
    use_replacement = allow_unique_override;
    return true;
}

// Linux XP2 RVA 0x236b510
bool GrantFreeUnitInCity::Remove(Simulation::Village::CityRecord&) const { return false; }

// Linux XP2 RVA 0x236b520
bool GrantFreeUnitInCity::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236b490
bool GrantFreeUnitInCity::operator()(Simulation::Village::CityRecord& city) const {
    const auto view = training(city);
    for (Simulation::Village::Int i = 0; i < count; ++i) {
        if (!view.live.CreateUnit(view.units, view.districts, type, city.identity.location, 0,
                                  use_replacement)) return false;
    }
    return true;
}

// Linux XP2 RVA 0x236b010
bool GrantFreeUnitByClass::Initialize(Simulation::Village::Int unit_promotion_class) {
    promotion_class = unit_promotion_class;
    return true;
}

// Linux XP2 RVA 0x236b0e0
bool GrantFreeUnitByClass::Remove(Simulation::Village::CityRecord&) const { return false; }

// Linux XP2 RVA 0x236b0f0
bool GrantFreeUnitByClass::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236b080
bool GrantFreeUnitByClass::operator()(Simulation::Village::CityRecord& city) const {
    const auto view = training(city);
    const Simulation::Village::Int unit = view.live.stats.GetBestUnitOfPromotionClass(promotion_class, rules);
    return unit == -1 || view.live.CreateUnit(view.units, view.districts, unit,
                                              city.identity.location, 0, false);
}

} // namespace GameEffects::Effects

namespace GameCore::Player {

// XP2 pending 0x2b06290
void Goody_Hut::Destruct() {
    /* XP2 assembly
    0x2b06290: push   rbx
    0x2b06291: mov    rbx,rdi
    0x2b06294: lea    rdi,[rbx+0xa8]
    0x2b0629b: call   1f30b40 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Goody_Hut>::~FAutoVariable()@plt>
    0x2b062a0: mov    rdi,rbx
    0x2b062a3: pop    rbx
    0x2b062a4: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2b06290);
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2347330
const char* AdjustCityPopulation::GetTypeName() { return "EFFECT_ADJUST_CITY_POPULATION"; }

// Linux XP2 RVA 0x2347340
void AdjustCityPopulation::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2475d80
void AdjustCityPopulation::Construct() {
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
    ::xp2::unimplemented(0x2475d80);
}

// Linux XP2 RVA 0x23d1eb0
const char* AdjustMostAdvancedStrategicResourceCount::GetTypeName() { return "EFFECT_ADJUST_MOST_ADVANCED_STRATEGIC_RESOURCE_COUNT"; }

// Linux XP2 RVA 0x23d1ec0
void AdjustMostAdvancedStrategicResourceCount::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f8950
void AdjustMostAdvancedStrategicResourceCount::Construct() {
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
    ::xp2::unimplemented(0x25f8950);
}

// Linux XP2 RVA 0x234fc70
const char* AdjustPlayerRandomCivicBoostGoodyHut::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_CIVIC_BOOST_GOODY_HUT"; }

// Linux XP2 RVA 0x234fc80
void AdjustPlayerRandomCivicBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249b4b0
void AdjustPlayerRandomCivicBoostGoodyHut::Construct() {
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
    ::xp2::unimplemented(0x249b4b0);
}

// Linux XP2 RVA 0x234fdf0
const char* AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeName() { return "EFFECT_ADJUST_PLAYER_RANDOM_TECHNOLOGY_BOOST_GOODY_HUT"; }

// Linux XP2 RVA 0x234fe00
void AdjustPlayerRandomTechnologyBoostGoodyHut::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x249ba10
void AdjustPlayerRandomTechnologyBoostGoodyHut::Construct() {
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
    ::xp2::unimplemented(0x249ba10);
}

// Linux XP2 RVA 0x2357bb0
const char* AdjustUnitGrantExperience::GetTypeName() { return "EFFECT_ADJUST_UNIT_GRANT_EXPERIENCE"; }

// Linux XP2 RVA 0x2357bc0
void AdjustUnitGrantExperience::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24bad50
void AdjustUnitGrantExperience::Construct() {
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
    ::xp2::unimplemented(0x24bad50);
}

// Linux XP2 RVA 0x235be20
const char* AdjustUnitUpgradeGoodyHut::GetTypeName() { return "EFFECT_ADJUST_UNIT_UPGRADE_GOODY_HUT"; }

// Linux XP2 RVA 0x235be30
void AdjustUnitUpgradeGoodyHut::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24cb0c0
void AdjustUnitUpgradeGoodyHut::Construct() {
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
    ::xp2::unimplemented(0x24cb0c0);
}

// Linux XP2 RVA 0x236aff0
const char* GrantFreeUnitByClass::GetTypeName() { return "EFFECT_GRANT_UNIT_BY_CLASS"; }

// Linux XP2 RVA 0x236b000
void GrantFreeUnitByClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e75b0
void GrantFreeUnitByClass::Construct() {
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
    ::xp2::unimplemented(0x24e75b0);
}

// Linux XP2 RVA 0x236b380
const char* GrantFreeUnitInCity::GetTypeName() { return "EFFECT_GRANT_UNIT_IN_CITY"; }

// Linux XP2 RVA 0x236b390
void GrantFreeUnitInCity::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e81b0
void GrantFreeUnitInCity::Construct() {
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
    ::xp2::unimplemented(0x24e81b0);
}

// Linux XP2 RVA 0x236ba10
const char* GrantInfluenceToken::GetTypeName() { return "EFFECT_GRANT_INFLUENCE_TOKEN"; }

// Linux XP2 RVA 0x236ba20
void GrantInfluenceToken::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x24e91b0
void GrantInfluenceToken::Construct() {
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
    ::xp2::unimplemented(0x24e91b0);
}

// Linux XP2 RVA 0x236cf20
const char* GrantRelic::GetTypeName() { return "EFFECT_GRANT_RELIC"; }

// Linux XP2 RVA 0x236cf30
void GrantRelic::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x24ee9e0
void GrantRelic::Construct() {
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
    ::xp2::unimplemented(0x24ee9e0);
}

// Linux XP2 RVA 0x236ebd0
const char* GrantYield::GetTypeName() { return "EFFECT_GRANT_YIELD"; }

// Linux XP2 RVA 0x236ebe0
void GrantYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f2550
void GrantYield::Construct() {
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
    ::xp2::unimplemented(0x24f2550);
}

// Linux XP2 RVA 0x236ed60
const char* GrantYieldBasedOnCurrentYieldRate::GetTypeName() { return "EFFECT_GRANT_YIELD_BASED_ON_CURRENT_YIELD_RATE"; }

// Linux XP2 RVA 0x236ed70
void GrantYieldBasedOnCurrentYieldRate::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24f2af0
void GrantYieldBasedOnCurrentYieldRate::Construct() {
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
    ::xp2::unimplemented(0x24f2af0);
}

} // namespace GameEffects::Effects
