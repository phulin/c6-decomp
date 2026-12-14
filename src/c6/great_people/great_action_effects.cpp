#include "c6/great_people/great_action_effects.hpp"

#include "c6/district_placement.hpp"
#include "c6/elimination/elimination.hpp"
#include "c6/player_effects/player_effects.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/teleport_operations/teleport_operations.hpp"
#include "c6/training.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::great_people {
namespace {
using Id = std::int32_t;

const plot_yield::Plot* city_state(CityStateAction action, const ActionUnit* unit) {
    const auto& rules = action.objects.plots;
    const auto* plot = unit ? unit->GetPlot(rules.map) : nullptr;
    if (!plot) return nullptr;
    const auto& tile = rules.plots.at(plot->index);
    const auto& players = action.orders.players;
    const auto from = players.find(unit->GetOwner());
    const auto to = players.find(tile.GetOwner());
    if (to == players.end() || from == players.end() || to->second.kind != influence::Kind::minor ||
        from->second.kind != influence::Kind::major) return nullptr;
    return &tile;
}
} // namespace

// Linux XP2 RVA 0x235e740
bool BecomeCitySuzerain::Initialize(bool remove) {
    remove_others = remove;
    return true;
}

// Linux XP2 RVA 0x235e7a0
bool BecomeCitySuzerain::Apply(CityStateAction action, const ActionUnit* unit) const {
    const auto* tile = city_state(action, unit);
    if (!tile) return false;
    const auto target = tile->GetOwner();
    action.orders.GrantPlayerSuzerainship(target, unit->GetOwner());
    if (remove_others) action.orders.RemoveNonSuzerainTokens(target);
    return true;
}

// Linux XP2 RVA 0x235e890
bool BecomeCitySuzerain::Remove() const { return false; }

// Linux XP2 RVA 0x235e8a0
bool BecomeCitySuzerain::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236a9b0
bool GrantFreeEnvoysHere::Initialize(Id amount_q8) {
    amount = player_effects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x236aa30
bool GrantFreeEnvoysHere::Apply(CityStateAction action, const ActionUnit* unit) const {
    const auto* tile = city_state(action, unit);
    if (!tile) return false;
    const auto sender = unit->GetOwner(), recipient = tile->GetOwner();
    auto& orders = action.orders;
    auto& influence = orders.players.at(sender).influence;
    for (Id i = 0; i < amount; ++i)
        (void)influence.GiveFreeTokenToPlayer(orders.Owner(sender), orders.Target(recipient, sender), orders);
    return true;
}

// Linux XP2 RVA 0x236ab20
bool GrantFreeEnvoysHere::Remove() const { return false; }

// Linux XP2 RVA 0x236ab30
bool GrantFreeEnvoysHere::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236d900
bool GrantUnitByClassAndApplyAbility::Initialize(modifiers::ModifierSystem& effects,
                                               modifiers::Object context, Id type, std::string modifier) {
    promotion_class = type;
    system = &effects;
    owner = std::move(context);
    modifier_id = std::move(modifier);
    return true;
}

// Linux XP2 RVA 0x236da80
bool GrantUnitByClassAndApplyAbility::Apply(ActionObjects& objects, const modifiers::Object& target) const {
    const auto* city_view = dynamic_cast<const modifiers::events::CityInterface*>(target.get());
    const auto* unit_view = dynamic_cast<const modifiers::events::UnitInterface*>(target.get());
    const auto* city = city_view ? city_view->GetCity() : nullptr;
    auto location = found_city::World::GetLocation(city);
    Id player = city ? city->GetOwner() : -1;
    if (const auto* unit = unit_view ? unit_view->GetUnit() : nullptr) {
        location = unit->GetLocation();
        player = unit->GetOwner();
        const auto& game = objects.world.grants.game;
        city = player == -1 ? nullptr :
            elimination::World::GetCapitalCity(game.players.at(player), objects.world, player);
    }
    if (!city || !location.IsValid() || player == -1) return false;

    const auto& effects = city->queue.effects;
    const auto* source = effects.units;
    if (!source || !source->creation) throw std::logic_error("missing Great Person city training");
    const auto& live = *source->creation;
    const stats::Training training{live.grants.techs, live.grants.civics,
                                   [source](Id type) { return source->CanEverTrain(type); }};
    Id selected = live.stats.GetBestUnitOfPromotionClass(promotion_class, training);
    const auto definitions = live.stats.definitions;
    if (static_cast<std::size_t>(selected) >= definitions.size()) {
        // The fallback picks the first weakest trainable definition, without prerequisite checks.
        Id lowest = INT32_MAX;
        for (std::size_t i = 0; i < definitions.size(); ++i) {
            const auto& row = definitions[i];
            if (!source->CanEverTrain(Id(i)) || row.promotion_class == -1 ||
                row.promotion_class != promotion_class) continue;
            const Id strength = std::max(row.combat, row.ranged);
            if (strength >= lowest) continue;
            lowest = strength;
            selected = Id(i);
        }
    }
    if (selected == -1) return true;
    const auto* created = live.CreateUnit(source, effects.districts, selected, location, 0, false);
    if (!created) return false;
    const auto object = objects.MakeObject(created);
    if (!object) return false;
    system->AttachModifier(object, modifier_id, true);
    return true;
}

// Linux XP2 RVA 0x236dd60
bool GrantUnitByClassAndApplyAbility::Remove() const { return false; }

// Linux XP2 RVA 0x236dd70
bool GrantUnitByClassAndApplyAbility::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236e060
bool GrantUnitInEachDistrict::Initialize(Id type, bool ignore, bool unique) {
    ignore_defensible = ignore;
    unit_type = type;
    unique_override = unique;
    return true;
}

// Linux XP2 RVA 0x236e130
bool GrantUnitInEachDistrict::Apply(const DistrictGrant& data, const ActionUnit& unit) const {
    auto& grants = data.objects.world.grants;
    const auto owner = unit.GetOwner();
    const auto type = owner != -1 && unique_override ? grants.State(owner).GetBuildUnit(unit_type) : unit_type;
    const auto& rules = data.objects.plots;
    const auto* plot = unit.GetPlot(rules.map);
    if (!plot) return true;
    const auto key = teleport_operations::GetOwningCity(rules.plots.at(plot->index));
    if (!key.IsValid()) return true;
    const auto* city = data.objects.FindCity(key);
    if (!city) return true;
    for (auto id : city->districts) {
        const auto* district = city->districts.GetDistrictByID(id);
        const bool own = city->GetOwner() == unit.GetOwner();
        if (!district || !district->IsComplete()) continue;
        const bool defensible = district->combat ? district_placement::IsDefensible(*district)
                                                  : district->state.defensible;
        if (defensible && ignore_defensible) continue;
        if (data.garrisoned(*district) || own) continue;
        const auto* site = district->GetPlot(rules.map);
        if (!site || !site->location.IsValid() || rules.plots.at(site->index).GetWonderType() != -1) continue;
        auto* created = grants.InitUnit(owner, type, site->location);
        grants.game.GetSignals().unit_initialized.Emit(created, nullptr);
        data.unit_constructed(owner, created);
    }
    return true;
}

// Linux XP2 RVA 0x236e370
bool GrantUnitInEachDistrict::Remove() const { return false; }

// Linux XP2 RVA 0x236e380
bool GrantUnitInEachDistrict::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2372120
bool UnitTransferCityAsGiftAndApplyModifier::Initialize(modifiers::ModifierSystem* effects, std::string modifier) {
    system = effects;
    modifier_id = std::move(modifier);
    return true;
}

// Linux XP2 RVA 0x2372220
bool UnitTransferCityAsGiftAndApplyModifier::Apply(CityStateAction action, const ActionUnit* unit,
                                                   const Transfer& transfer) const {
    const auto* tile = city_state(action, unit);
    if (!tile) return false;
    auto* city = action.objects.FindCity(teleport_operations::GetOwningCity(*tile));
    if (!city) return false;
    auto* manager = action.objects.world.transfers;
    if (!transfer && !manager) throw std::logic_error("missing city transfer manager");
    auto* result = transfer ? transfer(*city, unit->GetOwner(), city_transfer::rejected)
                            : manager->Transfer(*city, unit->GetOwner(), city_transfer::rejected);
    if (!result) return false;
    if (!modifier_id.empty() && system)
        system->AttachModifier(action.objects.MakeObject(result), modifier_id, true);
    return true;
}

// Linux XP2 RVA 0x23723b0
bool UnitTransferCityAsGiftAndApplyModifier::Remove() const { return false; }

// Linux XP2 RVA 0x23723c0
bool UnitTransferCityAsGiftAndApplyModifier::SupportsRemove() const { return false; }

} // namespace c6::great_people
