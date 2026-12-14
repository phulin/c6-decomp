#include "GameEffects/Effects/AdjustHealCharges.hpp"
#include "GameEffects/Effects/AdjustUnitDisasterCharges.hpp"
#include "GameEffects/Effects/GrantPlayerYieldUnitCost.hpp"
#include "GameEffects/Effects/GrantFreeUnitByDomain.hpp"
#include "GameEffects/Effects/Attachment.hpp"
#include "GameEffects/Effects/AdjustUnitMaxLevel.hpp"
#include "GameEffects/Effects/AdjustUnitCombatCapture.hpp"
#include "GameEffects/Effects/AdjustUnitEraStrengthModifier.hpp"
#include "GameEffects/Effects/AttachUnitModifier.hpp"
#include "GameEffects/Effects/AssignUnitProperty.hpp"
#include "GameEffects/Effects/AssignCityProperty.hpp"
#include "GameEffects/Effects/AdjustCityIgnoreStrategicResourceRequirements.hpp"
#include "GameEffects/Effects/AssignDistrictProperty.hpp"
#include "GameEffects/Effects/AdjustUnitProperty.hpp"
#include "GameEffects/Effects/AdjustUnitCombatStrengthForEra.hpp"
#include "GameEffects/Effects/AttachModifierToAdjacentPlotUnits.hpp"
#include "GameEffects/Effects/AttachModifierPlotUnitsEffect.hpp"
#include "GameEffects/TypeInfo.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/Objects/Alliance.hpp"
#include "GameEffects/Objects/TradeRoute.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Quests/Upkeep.hpp"

#include <stdexcept>

namespace Simulation::Modifiers {
namespace {

Object PlayerObject(const AttachmentBindings& data, Id id) {
    const auto& game = data.grants.game;
    if (id < 0 || id > game.scratch_id) return {};
    const auto* player = game.GetPlayer(id);
    return player ? data.player_object(*player) : Object{};
}

template<class Action>
bool ForMinorBonus(const AttachmentBindings& data, Id bonus, Action action) {
    const auto& game = data.grants.game;
    bool ok = true;
    for (Id id : game.GetWasEverAliveMinors()) {
        const auto* player = game.GetPlayer(id);
        if (!player || player->GetMinorCivBonus(game.config, data.bonuses) != bonus) continue;
        auto object = data.player_object(*player);
        if (!object || !action(object)) ok = false;
    }
    return ok;
}

template<class Match>
bool ClearFirst(GameEffects::ModifierSystem& system, const Object& owner, Match matches) {
    const auto owned = system.GetModifiersOwnedBy(owner);
    const auto it = std::find_if(owned.begin(), owned.end(), matches);
    if (it == owned.end()) return false;
    system.ClearModifier(*it);
    return true;
}

bool Matches(const GameCore::Unit::Instance& unit, const AttachmentBindings& data,
             const GameEffects::ModifierSystem* system, std::uint32_t expected) {
    const auto* def = unit.GetDefinition(data.grants);
    if (!def || !system) return false;
    const auto hash = def->promotion_class.empty() ? UINT32_MAX :
        GameCore::Utilities::MakeHash(def->promotion_class.c_str());
    return hash == expected;
}

CityTransfer::Roster& roster(const AttachmentBindings& data, const GameEffects::Effects::UnitEffect::Unit& unit) {
    auto* owner = data.grants.game.players.at(unit.GetOwner()).roster;
    if (!owner || &owner->grants.units.at(unit.GetID()) != &unit)
        throw std::logic_error("unit effect requires the current owner's roster");
    return *owner;
}

void change_damage(const AttachmentBindings& data, const GameEffects::Effects::UnitEffect::Unit& unit, Id amount) {
    auto& owner = roster(data, unit);
    auto* effects = data.health ? data.health : owner.manager.unit_end;
    if (!effects) throw std::logic_error("unit damage requires health effects");
    Combat::ChangeDamage(owner.grants.units.at(unit.GetID()).health, amount, -1, *effects);
}

void set_ignore(const AttachmentBindings& data, const GameEffects::Effects::UnitEffect::Unit& unit, bool value) {
    auto& owner = roster(data, unit);
    auto* upkeep = owner.manager.upkeep;
    if (upkeep && upkeep->unit_activation)
        upkeep->unit_activation->units.at(unit.GetID()).SetIgnoreResourceMaintenance(value);
    owner.grants.units.at(unit.GetID()).ignore_resource_maintenance = value;
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2327cd0
bool BaseEffect::Initialize(const Simulation::Modifiers::Definition&) { return true; }

// Linux XP2 RVA 0x2327ce0
void BaseEffect::AttachModifier(Simulation::Modifiers::Id) {}

// Linux XP2 RVA 0x2327cf0
void BaseEffect::DetachModifier(Simulation::Modifiers::Id) {}

// Linux XP2 RVA 0x2327d00
void BaseEffect::BeforeUpdate(Simulation::Modifiers::Id) {}

// Linux XP2 RVA 0x2327d10
void BaseEffect::AfterUpdate(Simulation::Modifiers::Id) {}

// Linux XP2 RVA 0x2327d20
bool BaseEffect::Remove(const Simulation::Modifiers::Object&) { return false; }

// Linux XP2 RVA 0x2327d30
bool BaseEffect::SupportsRemove() const { return true; }

} // namespace GameEffects::Effects

namespace Simulation::Modifiers {

Effect BindEffect(const std::shared_ptr<GameEffects::Effects::BaseEffect>& effect) {
    return {
        [effect](Id id) { effect->AttachModifier(id); },
        [effect](Id id) { effect->DetachModifier(id); },
        [effect](Id id) { effect->BeforeUpdate(id); },
        [effect](Id id) { effect->AfterUpdate(id); },
        [effect](const Object& subject, Id) { return effect->Apply(subject); },
        [effect](const Object& subject, Id) { return effect->Remove(subject); }
    };
}

GameCore::Unit::Instance* AttachmentBindings::EditSubject(const GameCore::Unit::Instance& object) const {
    const auto owner = grants.players.find(object.GetOwner());
    if (owner == grants.players.end() || owner->second.grants != &grants) return nullptr;
    auto& player = owner->second.grants->players.at(object.GetOwner());
    auto* unit = player.FindByID(object.GetID());
    return unit == &object ? unit : nullptr;
}

std::optional<EffectFactory> AttachmentBindings::Factory(std::uint32_t type, std::string_view name) {
    std::function<std::shared_ptr<GameEffects::Effects::BaseEffect>()> make;
    if (name == GameEffects::Effects::AdjustHealCharges::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustHealCharges>(*this); });
    if (name == GameEffects::Effects::AdjustUnitDisasterCharges::GetTypeName())
        return MakeEffectFactory(type, [this] { return std::make_shared<GameEffects::Effects::AdjustUnitDisasterCharges>(*this); });
    if (name == GameEffects::Effects::DoNothing::GetTypeName()) make = [] { return std::make_shared<GameEffects::Effects::DoNothing>(); };
    else if (name == GameEffects::Effects::GrantFreeUnitByDomain::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::GrantFreeUnitByDomain>(*this); };
    else if (name == GameEffects::Effects::GrantPlayerYieldUnitCost::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::GrantPlayerYieldUnitCost>(*this); };
    else if (name == GameEffects::Effects::AttachModifierToAdjacentPlotUnits::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AttachModifierToAdjacentPlotUnits>(*this); };
    else if (name == GameEffects::Effects::AttachModifierPlotUnitsEffect::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AttachModifierPlotUnitsEffect>(*this); };
    else if (name == GameEffects::Effects::AttachModifierEffect::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AttachModifierEffect>(*this); };
    else if (name == GameEffects::Effects::AttachModifierIfPromotionClassMatches::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AttachModifierIfPromotionClassMatches>(*this); };
    else if (name == GameEffects::Effects::AttachModifierToMinorCivBonusType::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AttachModifierToMinorCivBonusType>(*this); };
    else if (name == GameEffects::Effects::AttachModifierToPlayerType::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AttachModifierToPlayerType>(*this); };
    else if (name == GameEffects::Effects::AdjustUnitCombatCapture::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AdjustUnitCombatCapture>(*this); };
    else if (name == GameEffects::Effects::AdjustUnitEraStrengthModifier::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AdjustUnitEraStrengthModifier>(*this); };
    else if (name == GameEffects::Effects::AttachUnitModifier::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AttachUnitModifier>(*this); };
    else if (name == GameEffects::Effects::AdjustUnitDamage::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AdjustUnitDamage>(*this); };
    else if (name == GameEffects::Effects::RestoreUnitMovement::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::RestoreUnitMovement>(*this); };
    else if (name == GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance>(*this); };
    else if (name == GameEffects::Effects::AdjustUnitMaxLevel::GetTypeName())
        make = [] { return std::make_shared<GameEffects::Effects::AdjustUnitMaxLevel>(); };
    else if (name == GameEffects::Effects::AssignUnitProperty::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AssignUnitProperty>(*this); };
    else if (name == GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements::GetTypeName())
        make = [] { return std::make_shared<GameEffects::Effects::AdjustCityIgnoreStrategicResourceRequirements>(); };
    else if (name == GameEffects::Effects::AssignCityProperty::GetTypeName())
        make = [] { return std::make_shared<GameEffects::Effects::AssignCityProperty>(); };
    else if (name == GameEffects::Effects::AssignDistrictProperty::GetTypeName())
        make = [] { return std::make_shared<GameEffects::Effects::AssignDistrictProperty>(); };
    else if (name == GameEffects::Effects::AdjustUnitProperty::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AdjustUnitProperty>(*this); };
    else if (name == GameEffects::Effects::AdjustUnitCombatStrengthForEra::GetTypeName())
        make = [this] { return std::make_shared<GameEffects::Effects::AdjustUnitCombatStrengthForEra>(*this); };
    else return {};
    return MakeEffectFactory(type, std::move(make));
}

EffectFactory MakeEffectFactory(std::uint32_t type, std::function<std::shared_ptr<GameEffects::Effects::BaseEffect>()> make) {
    return EffectFactory{type,
        [make](const Definition& def, const Object& owner) -> std::optional<Effect> {
            auto effect = make();
            effect->context = owner;
            if (!effect->Initialize(def)) return {};
            return BindEffect(effect);
        },
        [make](const Definition& def) { return make()->Initialize(def) ? 0 : 2; }};
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2327d70
std::string_view DoNothing::GetTypeName() { return "EFFECT_DO_NOTHING"; }

// Linux XP2 RVA 0x2327d90
bool DoNothing::Initialize(const Simulation::Modifiers::Definition&) { return true; }

// Linux XP2 RVA 0x2327da0
bool DoNothing::Apply(const Simulation::Modifiers::Object&) { return true; }

// Linux XP2 RVA 0x2327db0
bool DoNothing::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235eb40
bool CityEffect::Apply(const Simulation::Modifiers::Object& object) {
    const auto* subject = dynamic_cast<const Simulation::Modifiers::Events::CityInterface*>(object.get());
    auto* city = subject ? subject->GetCity() : nullptr;
    return city && Apply(*city);
}

// Linux XP2 RVA 0x235e8b0
bool BeliefEffect::Apply(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<Simulation::Modifiers::Events::BeliefInterface*>(object.get());
    return owner && Apply(owner->GetBelief());
}

// Linux XP2 RVA 0x235e8f0
bool BeliefEffect::Remove(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<Simulation::Modifiers::Events::BeliefInterface*>(object.get());
    return owner && Remove(owner->GetBelief());
}

// Linux XP2 RVA 0x235e930
bool BeliefEffect::Remove(Reference) { return false; }

// Linux XP2 RVA 0x2369460
bool DistrictEffect::Apply(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<Simulation::Modifiers::Events::DistrictInterface*>(object.get());
    auto* target = owner ? owner->EditDistrict() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23694a0
bool DistrictEffect::Remove(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<Simulation::Modifiers::Events::DistrictInterface*>(object.get());
    auto* target = owner ? owner->EditDistrict() : nullptr;
    return target && Remove(*target);
}

// Linux XP2 RVA 0x23694e0
bool DistrictEffect::Remove(Simulation::DistrictWork&) { return false; }

// Linux XP2 RVA 0x23adf10
bool GovernorEffect::Apply(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<GameEffects::Objects::Governor*>(object.get());
    auto* target = owner ? owner->EditGovernor() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23adf50
bool GovernorEffect::Remove(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<GameEffects::Objects::Governor*>(object.get());
    auto* target = owner ? owner->EditGovernor() : nullptr;
    return target && Remove(*target);
}

// Linux XP2 RVA 0x23af6c0
bool TradeRouteEffect::Apply(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<Simulation::Modifiers::Events::TradeRouteInterface*>(object.get());
    auto* target = owner ? owner->EditRoute() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23af700
bool TradeRouteEffect::Remove(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<Simulation::Modifiers::Events::TradeRouteInterface*>(object.get());
    auto* target = owner ? owner->EditRoute() : nullptr;
    return target && Remove(*target);
}

// Linux XP2 RVA 0x23a9f50
bool AllianceEffect::Apply(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<Simulation::Modifiers::Events::AllianceInterface*>(object.get());
    if (!owner) return false;
    const auto pair = owner->GetAlliance();
    auto* first = game.EditValidPlayer(pair.first);
    auto* second = game.EditValidPlayer(pair.second);
    return first && second && Apply(*first, *second);
}

// Linux XP2 RVA 0x23a9fd0
bool AllianceEffect::Remove(const Simulation::Modifiers::Object& object) {
    auto* owner = dynamic_cast<Simulation::Modifiers::Events::AllianceInterface*>(object.get());
    if (!owner) return false;
    const auto pair = owner->GetAlliance();
    auto* first = game.EditValidPlayer(pair.first);
    auto* second = game.EditValidPlayer(pair.second);
    return first && second && Remove(*first, *second);
}

// Linux XP2 RVA 0x235eb80
bool CityEffect::Remove(const Simulation::Modifiers::Object& object) {
    const auto* subject = dynamic_cast<const Simulation::Modifiers::Events::CityInterface*>(object.get());
    auto* city = subject ? subject->GetCity() : nullptr;
    return city && Remove(*city);
}

// Linux XP2 RVA 0x235ebc0
bool CityEffect::Remove(GameCore::City::Instance&) { return false; }

// Linux XP2 RVA 0x2371be0
bool UnitEffect::Apply(const Simulation::Modifiers::Object& object) {
    auto* interface = object ? dynamic_cast<Simulation::Modifiers::Events::UnitInterface*>(object.get()) : nullptr;
    const auto* unit = interface ? interface->EditUnit() : nullptr;
    return unit && Apply(*unit);
}

// Linux XP2 RVA 0x2371c20
bool UnitEffect::Remove(const Simulation::Modifiers::Object& object) {
    auto* interface = object ? dynamic_cast<Simulation::Modifiers::Events::UnitInterface*>(object.get()) : nullptr;
    const auto* unit = interface ? interface->EditUnit() : nullptr;
    return unit && Remove(*unit);
}

// Linux XP2 RVA 0x2371c60
bool UnitEffect::Remove(const Unit&) { return false; }

// Linux XP2 RVA 0x235e370
std::string_view AttachModifierEffect::GetTypeName() { return "EFFECT_ATTACH_MODIFIER"; }

// Linux XP2 RVA 0x235e3d0
bool AttachModifierEffect::Initialize(const Simulation::Modifiers::Definition& def) {
    system_ = data_.system;
    id_ = GameEffects::ArgumentProcessor(def, context).GetStringValue("ModifierId", "");
    arguments_ = def->GetArguments();
    std::erase_if(arguments_,
        // Linux XP2 RVA 0x23fcba0
        [](const GameEffects::ArgumentDefinition& arg) { return arg.name == "ModifierId"; });
    return system_ && !id_.empty();
}

// Linux XP2 RVA 0x235e5b0
bool AttachModifierEffect::Apply(const Simulation::Modifiers::Object& object) {
    return system_ && system_->AttachModifier(object, id_, arguments_, true).code == 0;
}

// Linux XP2 RVA 0x235e650
bool AttachModifierEffect::Remove(const Simulation::Modifiers::Object& object) {
    return system_ && Simulation::Modifiers::ClearFirst(*system_, object,
        // Linux XP2 RVA 0x23fcc00
        [this](const Simulation::Modifiers::Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x235e710
bool AttachModifierEffect::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d8c00
std::string_view AttachModifierIfPromotionClassMatches::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_IF_PROMOTION_CLASS_MATCHES";
}

// Linux XP2 RVA 0x23d8c90
bool AttachModifierIfPromotionClassMatches::Initialize(const Simulation::Modifiers::Definition& def) {
    system_ = data_.system;
    promotion_class_ = data_.promotion_class ? data_.promotion_class(def) : UINT32_MAX;
    id_ = GameEffects::ArgumentProcessor(def, context).GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d8dc0
bool AttachModifierIfPromotionClassMatches::Apply(const Unit& unit) {
    if (!Simulation::Modifiers::Matches(unit, data_, system_, promotion_class_)) return false;
    return system_->AttachModifier(data_.unit_object(unit), id_, true).code == 0;
}

// Linux XP2 RVA 0x23d8e90
bool AttachModifierIfPromotionClassMatches::Remove(const Unit& unit) {
    if (!Simulation::Modifiers::Matches(unit, data_, system_, promotion_class_)) return false;
    return Simulation::Modifiers::ClearFirst(*system_, data_.unit_object(unit),
        // Linux XP2 RVA 0x2419c10
        [this](const Simulation::Modifiers::Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x23d8fd0
std::string_view AttachModifierToMinorCivBonusType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_MINORCIVBONUSTYPE";
}

// Linux XP2 RVA 0x23d9060
bool AttachModifierToMinorCivBonusType::Initialize(const Simulation::Modifiers::Definition& def) {
    system_ = data_.system;
    GameEffects::ArgumentProcessor args(def, context);
    const auto it = data_.bonuses.indices.find(args.GetStringValue("MinorCivBonusType", ""));
    bonus_ = it == data_.bonuses.indices.end() ? -1 : it->second;
    id_ = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d9190
bool AttachModifierToMinorCivBonusType::Apply(const Simulation::Modifiers::Object&) {
    return system_ && Simulation::Modifiers::ForMinorBonus(data_, bonus_, [&](const Simulation::Modifiers::Object& object) {
        return system_->AttachModifier(object, id_, true).code == 0;
    });
}

// Linux XP2 RVA 0x23d92a0
bool AttachModifierToMinorCivBonusType::Remove(const Simulation::Modifiers::Object&) {
    return system_ && Simulation::Modifiers::ForMinorBonus(data_, bonus_, [&](const Simulation::Modifiers::Object& object) {
        return Simulation::Modifiers::ClearFirst(*system_, object,
            // Linux XP2 RVA 0x2419cd0
            [this](const Simulation::Modifiers::Modifier& m) { return m->GetDefinition()->GetId() == id_; });
    });
}

// Linux XP2 RVA 0x23d9440
std::string_view AttachModifierToPlayerType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE";
}

// Linux XP2 RVA 0x23d94d0
bool AttachModifierToPlayerType::Initialize(const Simulation::Modifiers::Definition& def) {
    system_ = data_.system;
    GameEffects::ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    player_ = args.GetNumericValue("PlayerType", -256) >> 8;
    id_ = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d9620
bool AttachModifierToPlayerType::Apply(const Simulation::Modifiers::Object&) {
    if (!system_) return false;
    const auto object = Simulation::Modifiers::PlayerObject(data_, player_);
    return object && system_->AttachModifier(object, id_, true).code == 0;
}

// Linux XP2 RVA 0x23d96d0
bool AttachModifierToPlayerType::Remove(const Simulation::Modifiers::Object&) {
    if (!system_) return false;
    const auto object = Simulation::Modifiers::PlayerObject(data_, player_);
    return object && Simulation::Modifiers::ClearFirst(*system_, object,
        // Linux XP2 RVA 0x2419d90
        [this](const Simulation::Modifiers::Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x24b4c70
AdjustUnitDamage::AdjustUnitDamage(Simulation::Modifiers::AttachmentBindings& data) : UnitEffect(data) {}

// Linux XP2 RVA 0x23569a0
std::string_view AdjustUnitDamage::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_DAMAGE";
}

// Linux XP2 RVA 0x23569c0
bool AdjustUnitDamage::Initialize(const Simulation::Modifiers::Definition& def) {
    GameEffects::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2356a40
bool AdjustUnitDamage::Apply(const Unit& unit) {
    Simulation::Modifiers::change_damage(data_, unit, amount_);
    return true;
}

// Linux XP2 RVA 0x2356a70
bool AdjustUnitDamage::Remove(const Unit& unit) {
    Simulation::Modifiers::change_damage(data_, unit, -amount_);
    return true;
}

// Linux XP2 RVA 0x24fa170
RestoreUnitMovement::RestoreUnitMovement(Simulation::Modifiers::AttachmentBindings& data) : UnitEffect(data) {}

// Linux XP2 RVA 0x2371090
std::string_view RestoreUnitMovement::GetTypeName() {
    return "EFFECT_RESTORE_UNIT_MOVEMENT";
}

// Linux XP2 RVA 0x23710b0
bool RestoreUnitMovement::Initialize(const Simulation::Modifiers::Definition& def) {
    movement_only_ = GameEffects::ArgumentProcessor(def, context).GetBooleanValue("MovementOnly", false);
    return true;
}

// Linux XP2 RVA 0x2371110
bool RestoreUnitMovement::Apply(const Unit& unit) {
    auto& turn = Simulation::Modifiers::roster(data_, unit).manager;
    turn.player.RestoreUnitMovement(unit.GetID(), turn.effects);
    if (!movement_only_) turn.RestoreAttacksRemaining(unit.GetID());
    return true;
}

// Linux XP2 RVA 0x2371160
bool RestoreUnitMovement::Remove(const Unit&) {
    return false;
}

// Linux XP2 RVA 0x24be310
AdjustUnitIgnoreResourceMaintenance::AdjustUnitIgnoreResourceMaintenance(Simulation::Modifiers::AttachmentBindings& data) : UnitEffect(data) {}

// Linux XP2 RVA 0x2358920
std::string_view AdjustUnitIgnoreResourceMaintenance::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_IGNORE_RESOURCE_MAINTENANCE";
}

// Linux XP2 RVA 0x23589a0
bool AdjustUnitIgnoreResourceMaintenance::Initialize(const Simulation::Modifiers::Definition& def) {
    ignore_ = GameEffects::ArgumentProcessor(def, context).GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x2358a00
bool AdjustUnitIgnoreResourceMaintenance::Apply(const Unit& unit) {
    Simulation::Modifiers::set_ignore(data_, unit, ignore_);
    return true;
}

// Linux XP2 RVA 0x2358a20
bool AdjustUnitIgnoreResourceMaintenance::Remove(const Unit& unit) {
    Simulation::Modifiers::set_ignore(data_, unit, !ignore_);
    return true;
}

// Linux XP2 RVA 0x23569b0
void AdjustUnitDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2358930
void AdjustUnitIgnoreResourceMaintenance::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustUnitIgnoreResourceMaintenance");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting a unit's resistance to water damage");
    info.Argument("Ignore")
        .Description("When set to true, the unit no longer accrues resource maintenance.")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// XP2 pending 0x2597930
void AllianceEffect::Construct() {
    /* XP2 assembly
    0x2597930: push   rbx
    0x2597931: mov    rbx,rdi
    0x2597934: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2597939: mov    rax,QWORD PTR [rip+0x1588928]        # 3b20268 <vtable for GameEffects::Effects::AllianceEffect+0xcc1d0>
    0x2597940: add    rax,0x10
    0x2597944: mov    QWORD PTR [rbx],rax
    0x2597947: pop    rbx
    0x2597948: ret
    */
    ::xp2::unimplemented(0x2597930);
}

// Linux XP2 RVA 0x235e380
void AttachModifierEffect::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Attach Modifier");
    info.Description("Attach a modifier of the specified ID to the object.");
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
}

// XP2 pending 0x24d0d00
void AttachModifierEffect::Construct() {
    /* XP2 assembly
    0x24d0d00: push   rbx
    0x24d0d01: mov    rbx,rdi
    0x24d0d04: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x24d0d09: mov    rax,QWORD PTR [rip+0x16380e0]        # 3b08df0 <vtable for GameEffects::Effects::AttachModifierEffect+0xc35c8>
    0x24d0d10: add    rax,0x10
    0x24d0d14: mov    QWORD PTR [rbx],rax
    0x24d0d17: xorps  xmm0,xmm0
    0x24d0d1a: movups XMMWORD PTR [rbx+0x30],xmm0
    0x24d0d1e: movups XMMWORD PTR [rbx+0x20],xmm0
    0x24d0d22: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24d0d26: lea    rdi,[rbx+0x38]
    0x24d0d2a: pop    rbx
    0x24d0d2b: jmp    1fb81b0 <GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition>::Allocator()@plt>
    */
    ::xp2::unimplemented(0x24d0d00);
}

// Linux XP2 RVA 0x23d8c10
void AttachModifierIfPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Attach Modifier to all units with a particular PromotionClass");
    info.Description("Attach a modifier of the specified ID to the units matching the specified UnitPromotionClassType.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("UnitPromotionClassType")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x2616e80
void AttachModifierIfPromotionClassMatches::Construct() {
    /* XP2 assembly
    0x2616e80: push   rbx
    0x2616e81: mov    rbx,rdi
    0x2616e84: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2616e89: mov    rax,QWORD PTR [rip+0x14f4358]        # 3b0b1e8 <vtable for GameEffects::Effects::AttachModifierIfPromotionClassMatches+0xad4f0>
    0x2616e90: add    rax,0x10
    0x2616e94: mov    QWORD PTR [rbx],rax
    0x2616e97: xorps  xmm0,xmm0
    0x2616e9a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x2616e9e: mov    QWORD PTR [rbx+0x28],0x0
    0x2616ea6: pop    rbx
    0x2616ea7: ret
    */
    ::xp2::unimplemented(0x2616e80);
}

// Linux XP2 RVA 0x23d8fe0
void AttachModifierToMinorCivBonusType::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Attach Modifier to MinorCivBonusType");
    info.Description("Attach a modifier of the specified ID to the players matching the specified MinorCivBonusType.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("MinorCivBonusType")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x2617400
void AttachModifierToMinorCivBonusType::Construct() {
    /* XP2 assembly
    0x2617400: push   rbx
    0x2617401: mov    rbx,rdi
    0x2617404: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2617409: mov    rax,QWORD PTR [rip+0x14fe868]        # 3b15c78 <vtable for GameEffects::Effects::AttachModifierToMinorCivBonusType+0xb7ee0>
    0x2617410: add    rax,0x10
    0x2617414: mov    QWORD PTR [rbx],rax
    0x2617417: xorps  xmm0,xmm0
    0x261741a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x261741e: mov    QWORD PTR [rbx+0x28],0x0
    0x2617426: pop    rbx
    0x2617427: ret
    */
    ::xp2::unimplemented(0x2617400);
}

// Linux XP2 RVA 0x23d9450
void AttachModifierToPlayerType::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("Attach Modifier to PlayerType");
    info.Description("Attach a modifier of the specified ID to the specified PlayerType.");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Argument("ModifierId")
        .ArgumentType("text")
        .IsRequired();
    info.Argument("PlayerType")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x2617980
void AttachModifierToPlayerType::Construct() {
    /* XP2 assembly
    0x2617980: push   rbx
    0x2617981: mov    rbx,rdi
    0x2617984: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2617989: mov    rax,QWORD PTR [rip+0x14f1d58]        # 3b096e8 <vtable for GameEffects::Effects::AttachModifierToPlayerType+0xab8c0>
    0x2617990: add    rax,0x10
    0x2617994: mov    QWORD PTR [rbx],rax
    0x2617997: xorps  xmm0,xmm0
    0x261799a: movups XMMWORD PTR [rbx+0x18],xmm0
    0x261799e: mov    QWORD PTR [rbx+0x28],0x0
    0x26179a6: pop    rbx
    0x26179a7: ret
    */
    ::xp2::unimplemented(0x2617980);
}

// XP2 pending 0x2327d40
void BaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2327d40: ret
    */
    ::xp2::unimplemented(0x2327d40);
}

// Linux XP2 RVA 0x2327d50
bool BaseEffect::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x2327d60
bool BaseEffect::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// XP2 pending 0x243bc60
void BaseEffect::Construct() {
    /* XP2 assembly
    0x243bc60: push   rbx
    0x243bc61: mov    rbx,rdi
    0x243bc64: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x243bc69: mov    rax,QWORD PTR [rip+0x16d0fe8]        # 3b0cc58 <vtable for GameEffects::Effects::BaseEffect+0xd45d0>
    0x243bc70: add    rax,0x10
    0x243bc74: mov    QWORD PTR [rbx],rax
    0x243bc77: pop    rbx
    0x243bc78: ret
    */
    ::xp2::unimplemented(0x243bc60);
}

// XP2 pending 0x246b030
void BeliefEffect::Construct() {
    /* XP2 assembly
    0x246b030: push   rbx
    0x246b031: mov    rbx,rdi
    0x246b034: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x246b039: mov    rax,QWORD PTR [rip+0x16a8ca0]        # 3b13ce0 <vtable for GameEffects::Effects::BeliefEffect+0xce388>
    0x246b040: add    rax,0x10
    0x246b044: mov    QWORD PTR [rbx],rax
    0x246b047: pop    rbx
    0x246b048: ret
    */
    ::xp2::unimplemented(0x246b030);
}

// XP2 pending 0x2468510
void CityEffect::Construct() {
    /* XP2 assembly
    0x2468510: push   rbx
    0x2468511: mov    rbx,rdi
    0x2468514: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2468519: mov    rax,QWORD PTR [rip+0x16a39a8]        # 3b0bec8 <vtable for GameEffects::Effects::CityEffect+0xc6440>
    0x2468520: add    rax,0x10
    0x2468524: mov    QWORD PTR [rbx],rax
    0x2468527: pop    rbx
    0x2468528: ret
    */
    ::xp2::unimplemented(0x2468510);
}

// XP2 pending 0x2480e50
void DistrictEffect::Construct() {
    /* XP2 assembly
    0x2480e50: push   rbx
    0x2480e51: mov    rbx,rdi
    0x2480e54: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2480e59: mov    rax,QWORD PTR [rip+0x1689110]        # 3b09f70 <vtable for GameEffects::Effects::DistrictEffect+0xc2818>
    0x2480e60: add    rax,0x10
    0x2480e64: mov    QWORD PTR [rbx],rax
    0x2480e67: pop    rbx
    0x2480e68: ret
    */
    ::xp2::unimplemented(0x2480e50);
}

// Linux XP2 RVA 0x2327d80
void DoNothing::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x243fdf0
void DoNothing::Construct() {
    /* XP2 assembly
    0x243fdf0: push   rbx
    0x243fdf1: mov    rbx,rdi
    0x243fdf4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x243fdf9: mov    rax,QWORD PTR [rip+0x16e1070]        # 3b20e70 <vtable for GameEffects::Effects::DoNothing+0xe8758>
    0x243fe00: add    rax,0x10
    0x243fe04: mov    QWORD PTR [rbx],rax
    0x243fe07: pop    rbx
    0x243fe08: ret
    */
    ::xp2::unimplemented(0x243fdf0);
}

// Linux XP2 RVA 0x23adf00
bool GovernorEffect::Initialize(const Simulation::Modifiers::Definition&) { return true; }

// XP2 pending 0x25834f0
void GovernorEffect::Construct() {
    /* XP2 assembly
    0x25834f0: push   rbx
    0x25834f1: mov    rbx,rdi
    0x25834f4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25834f9: mov    rax,QWORD PTR [rip+0x1584f90]        # 3b08490 <vtable for GameEffects::Effects::GovernorEffect+0xb3258>
    0x2583500: add    rax,0x10
    0x2583504: mov    QWORD PTR [rbx],rax
    0x2583507: pop    rbx
    0x2583508: ret
    */
    ::xp2::unimplemented(0x25834f0);
}

// Linux XP2 RVA 0x23710a0
void RestoreUnitMovement::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23af6b0
bool TradeRouteEffect::Initialize(const Simulation::Modifiers::Definition&) { return true; }

// XP2 pending 0x2592790
void TradeRouteEffect::Construct() {
    /* XP2 assembly
    0x2592790: push   rbx
    0x2592791: mov    rbx,rdi
    0x2592794: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2592799: mov    rax,QWORD PTR [rip+0x15774d0]        # 3b09c70 <vtable for GameEffects::Effects::TradeRouteEffect+0xb4378>
    0x25927a0: add    rax,0x10
    0x25927a4: mov    QWORD PTR [rbx],rax
    0x25927a7: pop    rbx
    0x25927a8: ret
    */
    ::xp2::unimplemented(0x2592790);
}

// XP2 pending 0x2424860
void UnitEffect::Construct() {
    /* XP2 assembly
    0x2424860: push   rbx
    0x2424861: mov    rbx,rdi
    0x2424864: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2424869: mov    rax,QWORD PTR [rip+0x16f1c20]        # 3b16490 <vtable for GameEffects::Effects::UnitEffect+0xcba18>
    0x2424870: add    rax,0x10
    0x2424874: mov    QWORD PTR [rbx],rax
    0x2424877: pop    rbx
    0x2424878: ret
    */
    ::xp2::unimplemented(0x2424860);
}

} // namespace GameEffects::Effects
