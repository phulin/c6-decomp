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



namespace Simulation::Village {

// Linux XP2 RVA 0x2358100
bool AdjustUnitHeal::operator()(GameCore::Player::Goody_Hut& hut, const Subject& target) const {
    auto& health = required(target.unit).health;
    if (health.damage <= 0) return false;
    return GameEffects::Effects::AdjustUnitHeal{amount}.Apply(health, required(hut.health_effects));
}

}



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
