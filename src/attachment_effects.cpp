#include "c6/attachment_effects.hpp"

#include "c6/city_transfer.hpp"
#include "c6/effect_owners.hpp"
#include "c6/game_effects_objects_alliance.hpp"
#include "c6/game_effects_objects_trade_route.hpp"
#include "c6/governor_effects.hpp"
#include "c6/starting_grants.hpp"
#include "c6/upkeep.hpp"

#include <stdexcept>

namespace c6::modifiers {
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
bool ClearFirst(ModifierSystem& system, const Object& owner, Match matches) {
    const auto owned = system.GetModifiersOwnedBy(owner);
    const auto it = std::find_if(owned.begin(), owned.end(), matches);
    if (it == owned.end()) return false;
    system.ClearModifier(*it);
    return true;
}

bool Matches(const initialization::StartingUnit& unit, const AttachmentBindings& data,
             const ModifierSystem* system, std::uint32_t expected) {
    const auto* def = unit.GetDefinition(data.grants);
    if (!def || !system) return false;
    const auto hash = def->promotion_class.empty() ? UINT32_MAX :
        initialization::MakeHash(def->promotion_class.c_str());
    return hash == expected;
}

city_transfer::Roster& roster(const AttachmentBindings& data, const UnitEffect::Unit& unit) {
    auto* owner = data.grants.game.players.at(unit.GetOwner()).roster;
    if (!owner || &owner->grants.units.at(unit.GetID()) != &unit)
        throw std::logic_error("unit effect requires the current owner's roster");
    return *owner;
}

void change_damage(const AttachmentBindings& data, const UnitEffect::Unit& unit, Id amount) {
    auto& owner = roster(data, unit);
    auto* effects = data.health ? data.health : owner.manager.unit_end;
    if (!effects) throw std::logic_error("unit damage requires health effects");
    combat::ChangeDamage(owner.grants.units.at(unit.GetID()).health, amount, -1, *effects);
}

void set_ignore(const AttachmentBindings& data, const UnitEffect::Unit& unit, bool value) {
    auto& owner = roster(data, unit);
    auto* upkeep = owner.manager.upkeep;
    if (upkeep && upkeep->unit_activation)
        upkeep->unit_activation->units.at(unit.GetID()).SetIgnoreResourceMaintenance(value);
    owner.grants.units.at(unit.GetID()).ignore_resource_maintenance = value;
}

} // namespace

// Linux XP2 RVA 0x2327cd0
bool BaseEffect::Initialize(const Definition&) { return true; }

// Linux XP2 RVA 0x2327ce0
void BaseEffect::AttachModifier(Id) {}

// Linux XP2 RVA 0x2327cf0
void BaseEffect::DetachModifier(Id) {}

// Linux XP2 RVA 0x2327d00
void BaseEffect::BeforeUpdate(Id) {}

// Linux XP2 RVA 0x2327d10
void BaseEffect::AfterUpdate(Id) {}

// Linux XP2 RVA 0x2327d20
bool BaseEffect::Remove(const Object&) { return false; }

// Linux XP2 RVA 0x2327d30
bool BaseEffect::SupportsRemove() const { return true; }

Effect BindEffect(const std::shared_ptr<BaseEffect>& effect) {
    return {
        [effect](Id id) { effect->AttachModifier(id); },
        [effect](Id id) { effect->DetachModifier(id); },
        [effect](Id id) { effect->BeforeUpdate(id); },
        [effect](Id id) { effect->AfterUpdate(id); },
        [effect](const Object& subject, Id) { return effect->Apply(subject); },
        [effect](const Object& subject, Id) { return effect->Remove(subject); }
    };
}

std::optional<EffectFactory> AttachmentBindings::Factory(std::uint32_t type, std::string_view name) {
    std::function<std::shared_ptr<BaseEffect>()> make;
    if (name == DoNothing::GetTypeName()) make = [] { return std::make_shared<DoNothing>(); };
    else if (name == AttachModifierEffect::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierEffect>(*this); };
    else if (name == AttachModifierIfPromotionClassMatches::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierIfPromotionClassMatches>(*this); };
    else if (name == AttachModifierToMinorCivBonusType::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierToMinorCivBonusType>(*this); };
    else if (name == AttachModifierToPlayerType::GetTypeName())
        make = [this] { return std::make_shared<AttachModifierToPlayerType>(*this); };
    else if (name == AdjustUnitDamage::GetTypeName())
        make = [this] { return std::make_shared<AdjustUnitDamage>(*this); };
    else if (name == RestoreUnitMovement::GetTypeName())
        make = [this] { return std::make_shared<RestoreUnitMovement>(*this); };
    else if (name == AdjustUnitIgnoreResourceMaintenance::GetTypeName())
        make = [this] { return std::make_shared<AdjustUnitIgnoreResourceMaintenance>(*this); };
    else return {};
    return MakeEffectFactory(type, std::move(make));
}

EffectFactory MakeEffectFactory(std::uint32_t type, std::function<std::shared_ptr<BaseEffect>()> make) {
    return EffectFactory{type,
        [make](const Definition& def, const Object& owner) -> std::optional<Effect> {
            auto effect = make();
            effect->context = owner;
            if (!effect->Initialize(def)) return {};
            return BindEffect(effect);
        },
        [make](const Definition& def) { return make()->Initialize(def) ? 0 : 2; }};
}

// Linux XP2 RVA 0x2327d70
std::string_view DoNothing::GetTypeName() { return "EFFECT_DO_NOTHING"; }

// Linux XP2 RVA 0x2327d90
bool DoNothing::Initialize(const Definition&) { return true; }

// Linux XP2 RVA 0x2327da0
bool DoNothing::Apply(const Object&) { return true; }

// Linux XP2 RVA 0x2327db0
bool DoNothing::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235eb40
bool CityEffect::Apply(const Object& object) {
    const auto* subject = dynamic_cast<const events::CityInterface*>(object.get());
    auto* city = subject ? subject->GetCity() : nullptr;
    return city && Apply(*city);
}

// Linux XP2 RVA 0x235e8b0
bool BeliefEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<events::BeliefInterface*>(object.get());
    return owner && Apply(owner->GetBelief());
}

// Linux XP2 RVA 0x235e8f0
bool BeliefEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<events::BeliefInterface*>(object.get());
    return owner && Remove(owner->GetBelief());
}

// Linux XP2 RVA 0x235e930
bool BeliefEffect::Remove(Reference) { return false; }

// Linux XP2 RVA 0x2369460
bool DistrictEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<events::DistrictInterface*>(object.get());
    auto* target = owner ? owner->EditDistrict() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23694a0
bool DistrictEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<events::DistrictInterface*>(object.get());
    auto* target = owner ? owner->EditDistrict() : nullptr;
    return target && Remove(*target);
}

// Linux XP2 RVA 0x23694e0
bool DistrictEffect::Remove(DistrictWork&) { return false; }

// Linux XP2 RVA 0x23adf10
bool GovernorEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<governors::GovernorObject*>(object.get());
    auto* target = owner ? owner->EditGovernor() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23adf50
bool GovernorEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<governors::GovernorObject*>(object.get());
    auto* target = owner ? owner->EditGovernor() : nullptr;
    return target && Remove(*target);
}

// Linux XP2 RVA 0x23af6c0
bool TradeRouteEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<events::TradeRouteInterface*>(object.get());
    auto* target = owner ? owner->EditRoute() : nullptr;
    return target && Apply(*target);
}

// Linux XP2 RVA 0x23af700
bool TradeRouteEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<events::TradeRouteInterface*>(object.get());
    auto* target = owner ? owner->EditRoute() : nullptr;
    return target && Remove(*target);
}

// Linux XP2 RVA 0x23a9f50
bool AllianceEffect::Apply(const Object& object) {
    auto* owner = dynamic_cast<events::AllianceInterface*>(object.get());
    if (!owner) return false;
    const auto pair = owner->GetAlliance();
    auto* first = game.EditValidPlayer(pair.first);
    auto* second = game.EditValidPlayer(pair.second);
    return first && second && Apply(*first, *second);
}

// Linux XP2 RVA 0x23a9fd0
bool AllianceEffect::Remove(const Object& object) {
    auto* owner = dynamic_cast<events::AllianceInterface*>(object.get());
    if (!owner) return false;
    const auto pair = owner->GetAlliance();
    auto* first = game.EditValidPlayer(pair.first);
    auto* second = game.EditValidPlayer(pair.second);
    return first && second && Remove(*first, *second);
}

// Linux XP2 RVA 0x235eb80
bool CityEffect::Remove(const Object& object) {
    const auto* subject = dynamic_cast<const events::CityInterface*>(object.get());
    auto* city = subject ? subject->GetCity() : nullptr;
    return city && Remove(*city);
}

// Linux XP2 RVA 0x235ebc0
bool CityEffect::Remove(found_city::Record&) { return false; }

// Linux XP2 RVA 0x2371be0
bool UnitEffect::Apply(const Object& object) {
    const auto* unit = data_.unit(object);
    return unit && Apply(*unit);
}

// Linux XP2 RVA 0x2371c20
bool UnitEffect::Remove(const Object& object) {
    const auto* unit = data_.unit(object);
    return unit && Remove(*unit);
}

// Linux XP2 RVA 0x2371c60
bool UnitEffect::Remove(const Unit&) { return false; }

// Linux XP2 RVA 0x235e370
std::string_view AttachModifierEffect::GetTypeName() { return "EFFECT_ATTACH_MODIFIER"; }

// Linux XP2 RVA 0x235e3d0
bool AttachModifierEffect::Initialize(const Definition& def) {
    system_ = data_.system;
    id_ = ArgumentProcessor(def, context).GetStringValue("ModifierId", "");
    arguments_ = def->GetArguments();
    std::erase_if(arguments_,
        // Linux XP2 RVA 0x23fcba0
        [](const ArgumentDefinition& arg) { return arg.name == "ModifierId"; });
    return system_ && !id_.empty();
}

// Linux XP2 RVA 0x235e5b0
bool AttachModifierEffect::Apply(const Object& object) {
    return system_ && system_->AttachModifier(object, id_, arguments_, true).code == 0;
}

// Linux XP2 RVA 0x235e650
bool AttachModifierEffect::Remove(const Object& object) {
    return system_ && ClearFirst(*system_, object,
        // Linux XP2 RVA 0x23fcc00
        [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x235e710
bool AttachModifierEffect::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23d8c00
std::string_view AttachModifierIfPromotionClassMatches::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_IF_PROMOTION_CLASS_MATCHES";
}

// Linux XP2 RVA 0x23d8c90
bool AttachModifierIfPromotionClassMatches::Initialize(const Definition& def) {
    system_ = data_.system;
    promotion_class_ = data_.promotion_class ? data_.promotion_class(def) : UINT32_MAX;
    id_ = ArgumentProcessor(def, context).GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d8dc0
bool AttachModifierIfPromotionClassMatches::Apply(const Unit& unit) {
    if (!Matches(unit, data_, system_, promotion_class_)) return false;
    return system_->AttachModifier(data_.unit_object(unit), id_, true).code == 0;
}

// Linux XP2 RVA 0x23d8e90
bool AttachModifierIfPromotionClassMatches::Remove(const Unit& unit) {
    if (!Matches(unit, data_, system_, promotion_class_)) return false;
    return ClearFirst(*system_, data_.unit_object(unit),
        // Linux XP2 RVA 0x2419c10
        [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x23d8fd0
std::string_view AttachModifierToMinorCivBonusType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_MINORCIVBONUSTYPE";
}

// Linux XP2 RVA 0x23d9060
bool AttachModifierToMinorCivBonusType::Initialize(const Definition& def) {
    system_ = data_.system;
    ArgumentProcessor args(def, context);
    const auto it = data_.bonuses.indices.find(args.GetStringValue("MinorCivBonusType", ""));
    bonus_ = data_.minor_bonus ? data_.minor_bonus(def) :
        (it == data_.bonuses.indices.end() ? -1 : it->second);
    id_ = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d9190
bool AttachModifierToMinorCivBonusType::Apply(const Object&) {
    return system_ && ForMinorBonus(data_, bonus_, [&](const Object& object) {
        return system_->AttachModifier(object, id_, true).code == 0;
    });
}

// Linux XP2 RVA 0x23d92a0
bool AttachModifierToMinorCivBonusType::Remove(const Object&) {
    return system_ && ForMinorBonus(data_, bonus_, [&](const Object& object) {
        return ClearFirst(*system_, object,
            // Linux XP2 RVA 0x2419cd0
            [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
    });
}

// Linux XP2 RVA 0x23d9440
std::string_view AttachModifierToPlayerType::GetTypeName() {
    return "EFFECT_ATTACH_MODIFIER_TO_PLAYERTYPE";
}

// Linux XP2 RVA 0x23d94d0
bool AttachModifierToPlayerType::Initialize(const Definition& def) {
    system_ = data_.system;
    ArgumentProcessor args(def, context);
    args.functions = data_.functions;
    player_ = args.GetNumericValue("PlayerType", -256) >> 8;
    id_ = args.GetStringValue("ModifierId", "");
    return true;
}

// Linux XP2 RVA 0x23d9620
bool AttachModifierToPlayerType::Apply(const Object&) {
    if (!system_) return false;
    const auto object = PlayerObject(data_, player_);
    return object && system_->AttachModifier(object, id_, true).code == 0;
}

// Linux XP2 RVA 0x23d96d0
bool AttachModifierToPlayerType::Remove(const Object&) {
    if (!system_) return false;
    const auto object = PlayerObject(data_, player_);
    return object && ClearFirst(*system_, object,
        // Linux XP2 RVA 0x2419d90
        [this](const Modifier& m) { return m->GetDefinition()->GetId() == id_; });
}

// Linux XP2 RVA 0x24b4c70
AdjustUnitDamage::AdjustUnitDamage(AttachmentBindings& data) : UnitEffect(data) {}

// Linux XP2 RVA 0x23569a0
std::string_view AdjustUnitDamage::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_DAMAGE";
}

// Linux XP2 RVA 0x23569c0
bool AdjustUnitDamage::Initialize(const Definition& def) {
    ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x2356a40
bool AdjustUnitDamage::Apply(const Unit& unit) {
    change_damage(data_, unit, amount_);
    return true;
}

// Linux XP2 RVA 0x2356a70
bool AdjustUnitDamage::Remove(const Unit& unit) {
    change_damage(data_, unit, -amount_);
    return true;
}

// Linux XP2 RVA 0x24fa170
RestoreUnitMovement::RestoreUnitMovement(AttachmentBindings& data) : UnitEffect(data) {}

// Linux XP2 RVA 0x2371090
std::string_view RestoreUnitMovement::GetTypeName() {
    return "EFFECT_RESTORE_UNIT_MOVEMENT";
}

// Linux XP2 RVA 0x23710b0
bool RestoreUnitMovement::Initialize(const Definition& def) {
    movement_only_ = ArgumentProcessor(def, context).GetBooleanValue("MovementOnly", false);
    return true;
}

// Linux XP2 RVA 0x2371110
bool RestoreUnitMovement::Apply(const Unit& unit) {
    auto& turn = roster(data_, unit).manager;
    turn.player.RestoreUnitMovement(unit.GetID(), turn.effects);
    if (!movement_only_) turn.RestoreAttacksRemaining(unit.GetID());
    return true;
}

// Linux XP2 RVA 0x2371160
bool RestoreUnitMovement::Remove(const Unit&) {
    return false;
}

// Linux XP2 RVA 0x24be310
AdjustUnitIgnoreResourceMaintenance::AdjustUnitIgnoreResourceMaintenance(AttachmentBindings& data) : UnitEffect(data) {}

// Linux XP2 RVA 0x2358920
std::string_view AdjustUnitIgnoreResourceMaintenance::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_IGNORE_RESOURCE_MAINTENANCE";
}

// Linux XP2 RVA 0x23589a0
bool AdjustUnitIgnoreResourceMaintenance::Initialize(const Definition& def) {
    ignore_ = ArgumentProcessor(def, context).GetBooleanValue("Ignore", false);
    return true;
}

// Linux XP2 RVA 0x2358a00
bool AdjustUnitIgnoreResourceMaintenance::Apply(const Unit& unit) {
    set_ignore(data_, unit, ignore_);
    return true;
}

// Linux XP2 RVA 0x2358a20
bool AdjustUnitIgnoreResourceMaintenance::Remove(const Unit& unit) {
    set_ignore(data_, unit, !ignore_);
    return true;
}

} // namespace c6::modifiers

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierEffect
// XP2 pending 0x24d0d00
c6::modifiers::AttachModifierEffect::AttachModifierEffect() {
    throw "TODO: reconstruct 0x24d0d00";
}
// XP2 pending 0x2433af0
c6::modifiers::AttachModifierEffect::~AttachModifierEffect() {
    throw "TODO: reconstruct 0x2433af0";
}
// XP2 pending 0x2433b20
c6::modifiers::AttachModifierEffect::~AttachModifierEffect() {
    throw "TODO: reconstruct 0x2433b20";
}
// XP2 pending 0x235e380
void c6::modifiers::AttachModifierEffect::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x235e380";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierIfPromotionClassMatches
// XP2 pending 0x2438740
c6::modifiers::AttachModifierIfPromotionClassMatches::~AttachModifierIfPromotionClassMatches() {
    throw "TODO: reconstruct 0x2438740";
}
// XP2 pending 0x2438770
c6::modifiers::AttachModifierIfPromotionClassMatches::~AttachModifierIfPromotionClassMatches() {
    throw "TODO: reconstruct 0x2438770";
}
// XP2 pending 0x2616e80
c6::modifiers::AttachModifierIfPromotionClassMatches::AttachModifierIfPromotionClassMatches() {
    throw "TODO: reconstruct 0x2616e80";
}
// XP2 pending 0x23d8c10
void c6::modifiers::AttachModifierIfPromotionClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d8c10";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierToMinorCivBonusType
// XP2 pending 0x2617400
c6::modifiers::AttachModifierToMinorCivBonusType::AttachModifierToMinorCivBonusType() {
    throw "TODO: reconstruct 0x2617400";
}
// XP2 pending 0x2438790
c6::modifiers::AttachModifierToMinorCivBonusType::~AttachModifierToMinorCivBonusType() {
    throw "TODO: reconstruct 0x2438790";
}
// XP2 pending 0x24387c0
c6::modifiers::AttachModifierToMinorCivBonusType::~AttachModifierToMinorCivBonusType() {
    throw "TODO: reconstruct 0x24387c0";
}
// XP2 pending 0x23d8fe0
void c6::modifiers::AttachModifierToMinorCivBonusType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d8fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AttachModifierToPlayerType
// XP2 pending 0x2617980
c6::modifiers::AttachModifierToPlayerType::AttachModifierToPlayerType() {
    throw "TODO: reconstruct 0x2617980";
}
// XP2 pending 0x24387e0
c6::modifiers::AttachModifierToPlayerType::~AttachModifierToPlayerType() {
    throw "TODO: reconstruct 0x24387e0";
}
// XP2 pending 0x2438810
c6::modifiers::AttachModifierToPlayerType::~AttachModifierToPlayerType() {
    throw "TODO: reconstruct 0x2438810";
}
// XP2 pending 0x23d9450
void c6::modifiers::AttachModifierToPlayerType::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d9450";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::BaseEffect
// XP2 pending 0x243bc60
c6::modifiers::BaseEffect::BaseEffect() {
    throw "TODO: reconstruct 0x243bc60";
}
// XP2 pending 0x2430a30
c6::modifiers::BaseEffect::~BaseEffect() {
    throw "TODO: reconstruct 0x2430a30";
}
// XP2 pending 0x2431c70
c6::modifiers::BaseEffect::~BaseEffect() {
    throw "TODO: reconstruct 0x2431c70";
}
// XP2 pending 0x2327d40
void c6::modifiers::BaseEffect::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2327d40";
}
// XP2 pending 0x2327d50
bool c6::modifiers::BaseEffect::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x2327d50";
}
// XP2 pending 0x2327d60
bool c6::modifiers::BaseEffect::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x2327d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::CityEffect
// XP2 pending 0x2468510
c6::modifiers::CityEffect::CityEffect() {
    throw "TODO: reconstruct 0x2468510";
}
// XP2 pending 0x2433b90
c6::modifiers::CityEffect::~CityEffect() {
    throw "TODO: reconstruct 0x2433b90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::DoNothing
// XP2 pending 0x2430a40
c6::modifiers::DoNothing::~DoNothing() {
    throw "TODO: reconstruct 0x2430a40";
}
// XP2 pending 0x243fdf0
c6::modifiers::DoNothing::DoNothing() {
    throw "TODO: reconstruct 0x243fdf0";
}
// XP2 pending 0x2327d80
void c6::modifiers::DoNothing::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2327d80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::UnitEffect
// XP2 pending 0x2424860
c6::modifiers::UnitEffect::UnitEffect() {
    throw "TODO: reconstruct 0x2424860";
}
// XP2 pending 0x2434e30
c6::modifiers::UnitEffect::~UnitEffect() {
    throw "TODO: reconstruct 0x2434e30";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitDamage
// XP2 pending 0x2432d90
c6::modifiers::AdjustUnitDamage::~AdjustUnitDamage() {
    throw "TODO: reconstruct 0x2432d90";
}
// XP2 pending 0x23569b0
void c6::modifiers::AdjustUnitDamage::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23569b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::RestoreUnitMovement
// XP2 pending 0x2434d50
c6::modifiers::RestoreUnitMovement::~RestoreUnitMovement() {
    throw "TODO: reconstruct 0x2434d50";
}
// XP2 pending 0x23710a0
void c6::modifiers::RestoreUnitMovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23710a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitIgnoreResourceMaintenance
// XP2 pending 0x24331a0
c6::modifiers::AdjustUnitIgnoreResourceMaintenance::~AdjustUnitIgnoreResourceMaintenance() {
    throw "TODO: reconstruct 0x24331a0";
}
// XP2 pending 0x2358930
void c6::modifiers::AdjustUnitIgnoreResourceMaintenance::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2358930";
}
#endif // XP2 scaffold
