#include "GameCore/City/UnitTraining.hpp"
#include "GameEffects/Effects/GreatPersonActions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/City/Districts.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/City/Training.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::GreatPeople {
namespace {
using Id = std::int32_t;

const PlotYield::Plot* city_state(CityStateAction action, const ActionUnit* unit) {
    const auto& rules = action.objects.plots;
    const auto* plot = unit ? unit->GetPlot(rules.map) : nullptr;
    if (!plot) return nullptr;
    const auto& tile = rules.plots.at(plot->index);
    const auto& players = action.orders.players;
    const auto from = players.find(unit->GetOwner());
    const auto to = players.find(tile.GetOwner());
    if (to == players.end() || from == players.end() || to->second.kind != Influence::Kind::minor ||
        from->second.kind != Influence::Kind::major) return nullptr;
    return &tile;
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235e740
bool BecomeCitySuzerain::Initialize(bool remove) {
    remove_others = remove;
    return true;
}

// Linux XP2 RVA 0x235e7a0
bool BecomeCitySuzerain::Apply(Simulation::GreatPeople::CityStateAction action, const Simulation::GreatPeople::ActionUnit* unit) const {
    const auto* tile = Simulation::GreatPeople::city_state(action, unit);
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
bool GrantFreeEnvoysHere::Initialize(Simulation::GreatPeople::Id amount_q8) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x236aa30
bool GrantFreeEnvoysHere::Apply(Simulation::GreatPeople::CityStateAction action, const Simulation::GreatPeople::ActionUnit* unit) const {
    const auto* tile = Simulation::GreatPeople::city_state(action, unit);
    if (!tile) return false;
    const auto sender = unit->GetOwner(), recipient = tile->GetOwner();
    auto& orders = action.orders;
    auto& influence = orders.players.at(sender).influence;
    for (Simulation::GreatPeople::Id i = 0; i < amount; ++i)
        (void)influence.GiveFreeTokenToPlayer(orders.Owner(sender), orders.Target(recipient, sender), orders);
    return true;
}

// Linux XP2 RVA 0x236ab20
bool GrantFreeEnvoysHere::Remove() const { return false; }

// Linux XP2 RVA 0x236ab30
bool GrantFreeEnvoysHere::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236d900
bool GrantUnitByClassAndApplyAbility::Initialize(GameEffects::ModifierSystem& effects,
                                               Simulation::Modifiers::Object context, Simulation::GreatPeople::Id type, std::string modifier) {
    promotion_class = type;
    system = &effects;
    owner = std::move(context);
    modifier_id = std::move(modifier);
    return true;
}

// Linux XP2 RVA 0x236da80
bool GrantUnitByClassAndApplyAbility::Apply(Simulation::GreatPeople::ActionObjects& objects, const Simulation::Modifiers::Object& target) const {
    const auto* city_view = dynamic_cast<const Simulation::Modifiers::Events::CityInterface*>(target.get());
    const auto* unit_view = dynamic_cast<const Simulation::Modifiers::Events::UnitInterface*>(target.get());
    const auto* city = city_view ? city_view->GetCity() : nullptr;
    auto location = GameCore::City::Placement::GetLocation(city);
    Simulation::GreatPeople::Id player = city ? city->GetOwner() : -1;
    if (const auto* unit = unit_view ? unit_view->GetUnit() : nullptr) {
        location = unit->GetLocation();
        player = unit->GetOwner();
        const auto& game = objects.world.grants.game;
        city = player == -1 ? nullptr :
            Simulation::Elimination::World::GetCapitalCity(game.players.at(player), objects.world, player);
    }
    if (!city || !location.IsValid() || player == -1) return false;

    const auto& effects = city->queue.effects;
    const auto* source = effects.units;
    if (!source || !source->creation) throw std::logic_error("missing Great Person city training");
    const auto& live = *source->creation;
    const Simulation::Stats::Training training{live.grants.techs, live.grants.civics,
                                   [source](Simulation::GreatPeople::Id type) { return source->CanEverTrain(type); }};
    Simulation::GreatPeople::Id selected = live.stats.GetBestUnitOfPromotionClass(promotion_class, training);
    const auto definitions = live.stats.definitions;
    if (static_cast<std::size_t>(selected) >= definitions.size()) {
        // The fallback picks the first weakest trainable definition, without prerequisite checks.
        Simulation::GreatPeople::Id lowest = INT32_MAX;
        for (std::size_t i = 0; i < definitions.size(); ++i) {
            const auto& row = definitions[i];
            if (!source->CanEverTrain(Simulation::GreatPeople::Id(i)) || row.promotion_class == -1 ||
                row.promotion_class != promotion_class) continue;
            const Simulation::GreatPeople::Id strength = std::max(row.combat, row.ranged);
            if (strength >= lowest) continue;
            lowest = strength;
            selected = Simulation::GreatPeople::Id(i);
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
bool GrantUnitInEachDistrict::Initialize(Simulation::GreatPeople::Id type, bool ignore, bool unique) {
    ignore_defensible = ignore;
    unit_type = type;
    unique_override = unique;
    return true;
}

// Linux XP2 RVA 0x236e130
bool GrantUnitInEachDistrict::Apply(const Simulation::GreatPeople::DistrictGrant& data, const Simulation::GreatPeople::ActionUnit& unit) const {
    auto& grants = data.objects.world.grants;
    const auto owner = unit.GetOwner();
    const auto type = owner != -1 && unique_override ? grants.State(owner).GetBuildUnit(unit_type) : unit_type;
    const auto& rules = data.objects.plots;
    const auto* plot = unit.GetPlot(rules.map);
    if (!plot) return true;
    const auto key = Simulation::TeleportOperations::GetOwningCity(rules.plots.at(plot->index));
    if (!key.IsValid()) return true;
    const auto* city = data.objects.FindCity(key);
    if (!city) return true;
    for (auto id : city->districts) {
        const auto* district = city->districts.GetDistrictByID(id);
        const bool own = city->GetOwner() == unit.GetOwner();
        if (!district || !district->IsComplete()) continue;
        const bool defensible = district->combat ? Simulation::DistrictConstruction::IsDefensible(*district)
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
bool UnitTransferCityAsGiftAndApplyModifier::Initialize(GameEffects::ModifierSystem* effects, std::string modifier) {
    system = effects;
    modifier_id = std::move(modifier);
    return true;
}

// Linux XP2 RVA 0x2372220
bool UnitTransferCityAsGiftAndApplyModifier::Apply(Simulation::GreatPeople::CityStateAction action, const Simulation::GreatPeople::ActionUnit* unit,
                                                   const Transfer& transfer) const {
    const auto* tile = Simulation::GreatPeople::city_state(action, unit);
    if (!tile) return false;
    auto* city = action.objects.FindCity(Simulation::TeleportOperations::GetOwningCity(*tile));
    if (!city) return false;
    auto* manager = action.objects.world.transfers;
    if (!transfer && !manager) throw std::logic_error("missing city transfer manager");
    auto* result = transfer ? transfer(*city, unit->GetOwner(), Simulation::CityTransfer::rejected)
                            : manager->Transfer(*city, unit->GetOwner(), Simulation::CityTransfer::rejected);
    if (!result) return false;
    if (!modifier_id.empty() && system)
        system->AttachModifier(action.objects.MakeObject(result), modifier_id, true);
    return true;
}

// Linux XP2 RVA 0x23723b0
bool UnitTransferCityAsGiftAndApplyModifier::Remove() const { return false; }

// Linux XP2 RVA 0x23723c0
bool UnitTransferCityAsGiftAndApplyModifier::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235e720
const char* BecomeCitySuzerain::GetTypeName() { return "EFFECT_BECOME_CITY_SUZERAIN"; }

// Linux XP2 RVA 0x235e730
void BecomeCitySuzerain::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24d14d0
void BecomeCitySuzerain::Construct() {
    /* XP2 assembly
    0x24d14d0: push   rbx
    0x24d14d1: mov    rbx,rdi
    0x24d14d4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24d14d9: mov    rax,QWORD PTR [rip+0x1643bf8]        # 3b150d8 <vtable for GameEffects::Effects::BecomeCitySuzerain+0xcf820>
    0x24d14e0: add    rax,0x10
    0x24d14e4: mov    QWORD PTR [rbx],rax
    0x24d14e7: pop    rbx
    0x24d14e8: ret
    */
    ::xp2::unimplemented(0x24d14d0);
}

// Linux XP2 RVA 0x236a990
const char* GrantFreeEnvoysHere::GetTypeName() { return "EFFECT_GRANT_FREE_ENVOYS_HERE"; }

// Linux XP2 RVA 0x236a9a0
void GrantFreeEnvoysHere::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e5ad0
void GrantFreeEnvoysHere::Construct() {
    /* XP2 assembly
    0x24e5ad0: push   rbx
    0x24e5ad1: mov    rbx,rdi
    0x24e5ad4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24e5ad9: mov    rax,QWORD PTR [rip+0x162de10]        # 3b138f0 <vtable for GameEffects::Effects::GrantFreeEnvoysHere+0xcb678>
    0x24e5ae0: add    rax,0x10
    0x24e5ae4: mov    QWORD PTR [rbx],rax
    0x24e5ae7: pop    rbx
    0x24e5ae8: ret
    */
    ::xp2::unimplemented(0x24e5ad0);
}

// Linux XP2 RVA 0x236d8e0
const char* GrantUnitByClassAndApplyAbility::GetTypeName() { return "EFFECT_GRANT_UNIT_OF_CLASS_AND_APPLY_ABILITY"; }

// Linux XP2 RVA 0x236d8f0
void GrantUnitByClassAndApplyAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24effa0
void GrantUnitByClassAndApplyAbility::Construct() {
    /* XP2 assembly
    0x24effa0: push   rbx
    0x24effa1: mov    rbx,rdi
    0x24effa4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24effa9: mov    rax,QWORD PTR [rip+0x161fc28]        # 3b0fbd8 <vtable for GameEffects::Effects::GrantUnitByClassAndApplyAbility+0xc6700>
    0x24effb0: add    rax,0x10
    0x24effb4: mov    QWORD PTR [rbx],rax
    0x24effb7: xorps  xmm0,xmm0
    0x24effba: movups XMMWORD PTR [rbx+0x28],xmm0
    0x24effbe: movups XMMWORD PTR [rbx+0x18],xmm0
    0x24effc2: mov    QWORD PTR [rbx+0x38],0x0
    0x24effca: pop    rbx
    0x24effcb: ret
    */
    ::xp2::unimplemented(0x24effa0);
}

// Linux XP2 RVA 0x236dfa0
const char* GrantUnitInEachDistrict::GetTypeName() { return "EFFECT_GRANT_UNIT_IN_EACH_DISTRICT"; }

// Linux XP2 RVA 0x236dfb0
void GrantUnitInEachDistrict::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("IgnoreDefensible")
        .ArgumentType("bool")
        .DefaultValue("True");
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("UniqueOverride")
        .Description("Whether or not to override with unique units")
        .ArgumentType("bool")
        .DefaultValue("False");
}

// XP2 pending 0x24f0a70
void GrantUnitInEachDistrict::Construct() {
    /* XP2 assembly
    0x24f0a70: push   rbx
    0x24f0a71: mov    rbx,rdi
    0x24f0a74: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24f0a79: mov    rax,QWORD PTR [rip+0x161e500]        # 3b0ef80 <vtable for GameEffects::Effects::GrantUnitInEachDistrict+0xc5978>
    0x24f0a80: add    rax,0x10
    0x24f0a84: mov    QWORD PTR [rbx],rax
    0x24f0a87: pop    rbx
    0x24f0a88: ret
    */
    ::xp2::unimplemented(0x24f0a70);
}

// Linux XP2 RVA 0x2372100
const char* UnitTransferCityAsGiftAndApplyModifier::GetTypeName() { return "EFFECT_UNIT_TRANSFER_CITY_AS_GIFT_AND_APPLY_MODIFIER"; }

// Linux XP2 RVA 0x2372110
void UnitTransferCityAsGiftAndApplyModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24fbfd0
void UnitTransferCityAsGiftAndApplyModifier::Construct() {
    /* XP2 assembly
    0x24fbfd0: push   rbx
    0x24fbfd1: mov    rbx,rdi
    0x24fbfd4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24fbfd9: mov    rax,QWORD PTR [rip+0x1621fd8]        # 3b1dfb8 <vtable for GameEffects::Effects::UnitTransferCityAsGiftAndApplyModifier+0xd34a0>
    0x24fbfe0: add    rax,0x10
    0x24fbfe4: mov    QWORD PTR [rbx],rax
    0x24fbfe7: xorps  xmm0,xmm0
    0x24fbfea: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24fbfee: mov    QWORD PTR [rbx+0x20],0x0
    0x24fbff6: pop    rbx
    0x24fbff7: ret
    */
    ::xp2::unimplemented(0x24fbfd0);
}

} // namespace GameEffects::Effects
