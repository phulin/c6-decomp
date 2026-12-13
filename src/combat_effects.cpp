#include "c6/combat_effects.hpp"

#include "c6/city_transfer.hpp"
#include "c6/combat_strength.hpp"
#include "c6/ranged_operations.hpp"

#include <cmath>
#include <stdexcept>

namespace c6::combat {
namespace {
using modifiers::Id;
using modifiers::Object;

Id add(Id a, Id b) { return Id(std::uint32_t(a) + std::uint32_t(b)); }
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }

const PlayerBuildingProduction& production(const found_city::Record& city, const city_transfer::World& world) {
    const auto* buildings = world.city_rules.at(city.GetOwner()).buildings;
    if (!buildings) throw std::invalid_argument("missing owner building replacements");
    return *buildings;
}
} // namespace

// Linux XP2 RVA 0x234de30
bool AdjustNumUnitsSupported::Initialize(Id building_type, Id amount_q8) {
    amount = amount_q8 >> 8;
    building = building_type;
    return true;
}

// Linux XP2 RVA 0x234df00
bool AdjustNumUnitsSupported::Apply(found_city::Record& city, const city_transfer::World& world) {
    building = production(city, world).GetBuildBuilding(building);
    if (building != -1) city.buildings.ChangeNumUnitsSupported(building, amount);
    return true;
}

// Linux XP2 RVA 0x234df60
bool AdjustNumUnitsSupported::Remove(found_city::Record& city, const city_transfer::World& world) {
    building = production(city, world).GetBuildBuilding(building);
    if (building != -1) city.buildings.ChangeNumUnitsSupported(building, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23554f0
bool AdjustUnitAttackRange::Initialize(Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2355570
bool AdjustUnitAttackRange::Apply(initialization::StartingUnit& unit) const {
    unit.ChangeAttackRange(amount);
    return true;
}

// Linux XP2 RVA 0x2355590
bool AdjustUnitAttackRange::Remove(initialization::StartingUnit& unit) const {
    unit.ChangeAttackRange(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d78b0
bool AdjustUnitBypassWallsPromotionClass::Initialize(Id promotion_class) {
    index = promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d7920
bool AdjustUnitBypassWallsPromotionClass::Apply(
    ranged_operations::Actor& unit, const ranged_operations::PromotionClasses& classes) const {
    unit.AddBypassWallsPromotionClass(index, classes);
    return true;
}

// Linux XP2 RVA 0x23d7940
bool AdjustUnitBypassWallsPromotionClass::Remove(
    ranged_operations::Actor& unit, const ranged_operations::PromotionClasses& classes) const {
    unit.RemoveBypassWallsPromotionClass(index, classes);
    return true;
}

// Linux XP2 RVA 0x23d7b10
bool AdjustUnitEnableWallAttackPromotionClass::Initialize(Id promotion_class) {
    index = promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d7b80
bool AdjustUnitEnableWallAttackPromotionClass::Apply(
    ranged_operations::Actor& unit, const ranged_operations::PromotionClasses& classes) const {
    unit.AddEnableWallAttackPromotionClass(index, classes);
    return true;
}

// Linux XP2 RVA 0x23d7ba0
bool AdjustUnitEnableWallAttackPromotionClass::Remove(
    ranged_operations::Actor& unit, const ranged_operations::PromotionClasses& classes) const {
    unit.RemoveEnableWallAttackPromotionClass(index, classes);
    return true;
}

// Linux XP2 RVA 0x23d7cc0
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Initialize(Id promotion_class) {
    index = promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d7d30
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Apply(initialization::GrantPlayer& player) const {
    player.ChangeEnableWallAttackWholeGamePromotionClass(index, 1);
    return true;
}

// Linux XP2 RVA 0x23d7d50
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Remove(initialization::GrantPlayer& player) const {
    player.ChangeEnableWallAttackWholeGamePromotionClass(index, -1);
    return true;
}

namespace {
StrengthProposal* proposal(const Object& subject) {
    auto* object = dynamic_cast<ProposalObject*>(subject.get());
    return object ? &object->EditCombat() : nullptr;
}

Id property(const plot_yield::PropertyMap& map, std::uint32_t key) {
    const auto row = map.find(key);
    return row == map.end() ? 0 : row->second.AsInt();
}

Id stacked(const Object& subject, const std::string& name, Id amount, Id percent, bool removing = false) {
    if (percent == 100) return amount;
    Id count = modifiers::ModifierSystem::GetModifierAffectedByCount(name, subject);
    if (count <= Id(removing)) return amount;
    if (removing) --count;
    const float base = float(percent) * 0.01f * float(amount);
    const float power = std::pow(base, float(count));
    // cvttss2si returns integer indefinite on an invalid conversion.
    return add(amount, power >= -0x1p31f && power < 0x1p31f ? Id(power) : INT32_MIN);
}

Id definition_index(const modifiers::ArgumentProcessor& args, std::string_view key,
                    const std::function<Id(std::string_view)>& resolve) {
    std::string value;
    return resolve && args.TryGetValue(key, value) ? resolve(value) : -1;
}

template<class T>
modifiers::EffectFactory factory(const ProposalBindings& data, std::uint32_t type) {
    return {type,
        [&data](const modifiers::Definition& def, const Object& owner) -> std::optional<modifiers::Effect> {
            auto effect = std::make_shared<T>(data);
            effect->context = owner;
            if (!effect->Initialize(def)) return {};
            return modifiers::BindEffect(effect);
        },
        [&data](const modifiers::Definition& def) { return T(data).Initialize(def) ? 0 : 2; }};
}
} // namespace

std::optional<modifiers::EffectFactory> ProposalBindings::Factory(std::uint32_t type, std::string_view name) const {
    if (name == AdjustPlayerStrengthModifier::GetTypeName()) return factory<AdjustPlayerStrengthModifier>(*this, type);
    if (name == AdjustAttackerStrengthModifier::GetTypeName()) return factory<AdjustAttackerStrengthModifier>(*this, type);
    if (name == AdjustDefenderStrengthModifier::GetTypeName()) return factory<AdjustDefenderStrengthModifier>(*this, type);
    if (name == AdjustAlliancePlayerStrengthModifier::GetTypeName())
        return factory<AdjustAlliancePlayerStrengthModifier>(*this, type);
    if (name == AdjustUnitCombatUnitCapture::GetTypeName()) return factory<AdjustUnitCombatUnitCapture>(*this, type);
    if (name == AdjustUnitPostCombatYield::GetTypeName()) return factory<AdjustUnitPostCombatYield>(*this, type);
    return {};
}

// Linux XP2 RVA 0x2350280
std::string_view AdjustPlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23502a0
bool AdjustPlayerStrengthModifier::Initialize(const Definition& def) {
    modifiers::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    name_ = def->GetId();
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    stack_percent_ = args.GetNumericValue("StackPercent", 100 * 256) >> 8;
    key_ = initialization::MakeHash(args.GetStringValue("Key", "").c_str());
    scalar_q8_ = args.GetNumericValue("Scalar", 256);
    max_ = args.GetNumericValue("Max", -256) >> 8;
    inverse_ = args.GetBooleanValue("InversePlayerScaling", false);
    if (max_ == -1) max_ = INT32_MAX;
    total_ = 0;
    advanced_start_ = args.GetNumericValue("AdvancedStartMultiplier", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23505b0
void AdjustPlayerStrengthModifier::AttachModifier(Id) {}

// Linux XP2 RVA 0x23505c0
void AdjustPlayerStrengthModifier::DetachModifier(Id) {}

// Linux XP2 RVA 0x23505d0
void AdjustPlayerStrengthModifier::BeforeUpdate(Id) {}

// Linux XP2 RVA 0x23505e0
void AdjustPlayerStrengthModifier::AfterUpdate(Id) {}

// Linux XP2 RVA 0x23505f0
bool AdjustPlayerStrengthModifier::Apply(const Object& subject) {
    total_ = 0;
    const auto* player = data_.player ? data_.player(context) : nullptr;
    auto* combat = proposal(subject);
    if (!player || !combat) return true;

    const auto adjust = [&](Id amount) {
        combat->AdjustPlayerStrengthModifier(player->GetID(), amount);
        total_ = add(total_, amount);
    };
    adjust(stacked(subject, name_, amount_, stack_percent_));
    Id turn_bonus = 0;
    if (data_.game.GetGameEndTurn()) {
        const Id product = Id(std::int64_t(advanced_start_) * data_.game.GetGameStartTurn());
        const Id end = data_.game.GetGameEndTurn();
        if (!end || (product == INT32_MIN && end == -1)) throw std::domain_error("invalid turn ratio");
        turn_bonus = product / end;
    }
    adjust(turn_bonus);
    if (key_ == UINT32_MAX) return true;

    Id value = 0;
    const auto* unit = data_.unit ? data_.unit(context) : nullptr;
    if (unit) value = property(unit->GetDynamicProperties(), key_);
    if (!value) value = property(player->GetDynamicProperties(), key_);
    const auto* game = data_.owner_game ? data_.owner_game(context) : nullptr;
    if (!value && game) value = property(game->GetDynamicProperties(), key_);
    if (!value) return true;

    // Keep the intermediate Q8 percentage, including the division remainder loss.
    Id percent_q8 = Id(std::int64_t(scalar_q8_) * 100);
    if (inverse_) {
        const Id majors = Id(data_.game.GetPlayerManager().GetWasEverAliveMajorsCount());
        if (!majors) throw std::domain_error("inverse scaling requires a major player");
        percent_q8 /= majors;
    }
    const Id value_q8 = Id(std::uint32_t(value) << 8);
    const Id scaled_q8 = Id(std::int64_t(value_q8) * percent_q8 / (100 * 256));
    adjust(std::min(max_, scaled_q8 >> 8));
    return true;
}

// Linux XP2 RVA 0x23508d0
bool AdjustPlayerStrengthModifier::Remove(const Object& subject) {
    const auto* player = data_.player ? data_.player(context) : nullptr;
    auto* combat = proposal(subject);
    if (player && combat) combat->AdjustPlayerStrengthModifier(player->GetID(), negate(total_));
    return true;
}

// Linux XP2 RVA 0x2432390
bool AdjustPlayerStrengthModifier::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x23a1a40
std::string_view AdjustAlliancePlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_ALLIANCE_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a1a60
bool AdjustAlliancePlayerStrengthModifier::Initialize(const Definition& def) {
    modifiers::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1b40
bool AdjustAlliancePlayerStrengthModifier::Apply(const Object& subject) {
    const auto pair = data_.alliance ? data_.alliance(context) : std::nullopt;
    auto* combat = proposal(subject);
    if (pair && combat)
        combat->AdjustPlayerStrengthModifier(combat->HasPlayer(pair->first) ? pair->first : pair->second, amount_);
    return true;
}

// Linux XP2 RVA 0x23a1bc0
bool AdjustAlliancePlayerStrengthModifier::Remove(const Object& subject) {
    const auto pair = data_.alliance ? data_.alliance(context) : std::nullopt;
    auto* combat = proposal(subject);
    if (pair && combat)
        combat->AdjustPlayerStrengthModifier(combat->HasPlayer(pair->first) ? pair->first : pair->second, negate(amount_));
    return true;
}

// Linux XP2 RVA 0x23a1c40
std::string_view AdjustAttackerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_ATTACKER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a1c60
bool AdjustAttackerStrengthModifier::Initialize(const Definition& def) {
    modifiers::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    name_ = def->GetId();
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    stack_percent_ = args.GetNumericValue("StackPercent", 100 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1d60
bool AdjustAttackerStrengthModifier::Apply(const Object& subject) {
    auto* combat = proposal(subject);
    if (!combat) return true;
    auto player = combat->attacking_district_owner;
    if (!player && combat->attacker) player = combat->attacker->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, stacked(subject, name_, amount_, stack_percent_));
    return true;
}

// Linux XP2 RVA 0x23a1e20
bool AdjustAttackerStrengthModifier::Remove(const Object& subject) {
    auto* combat = proposal(subject);
    if (!combat) return true;
    auto player = combat->attacking_district_owner;
    if (!player && combat->attacker) player = combat->attacker->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, negate(stacked(subject, name_, amount_, stack_percent_, true)));
    return true;
}

// Linux XP2 RVA 0x23a4340
std::string_view AdjustDefenderStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_DEFENDER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a4360
bool AdjustDefenderStrengthModifier::Initialize(const Definition& def) {
    modifiers::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    name_ = def->GetId();
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    stack_percent_ = args.GetNumericValue("StackPercent", 100 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a4460
bool AdjustDefenderStrengthModifier::Apply(const Object& subject) {
    auto* combat = proposal(subject);
    if (!combat) return true;
    auto player = combat->defending_district_owner;
    if (!player && combat->defender) player = combat->defender->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, stacked(subject, name_, amount_, stack_percent_));
    return true;
}

// Linux XP2 RVA 0x23a4520
bool AdjustDefenderStrengthModifier::Remove(const Object& subject) {
    auto* combat = proposal(subject);
    if (!combat) return true;
    auto player = combat->defending_district_owner;
    if (!player && combat->defender) player = combat->defender->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, negate(stacked(subject, name_, amount_, stack_percent_, true)));
    return true;
}

// Linux XP2 RVA 0x23a9010
std::string_view AdjustUnitCombatUnitCapture::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_COMBAT_UNIT_CAPTURE";
}

// Linux XP2 RVA 0x23a9030
bool AdjustUnitCombatUnitCapture::Initialize(const Definition& def) {
    modifiers::ArgumentProcessor args{def, context};
    capture_ = args.GetBooleanValue("CanCapture", false);
    type_ = definition_index(args, "UnitType", data_.unit_type);
    return true;
}

// Linux XP2 RVA 0x23a9140
bool AdjustUnitCombatUnitCapture::Apply(const Object& subject) {
    const auto* player = data_.player ? data_.player(context) : nullptr;
    if (auto* combat = proposal(subject)) {
        if (!player) throw std::invalid_argument("unit capture requires a player owner");
        combat->SetCaptureCombatUnits(capture_);
        combat->SetCaptureUnitType(type_);
    }
    return true;
}

// Linux XP2 RVA 0x23a91a0
bool AdjustUnitCombatUnitCapture::Remove(const Object& subject) {
    if (data_.player) data_.player(context);
    if (auto* combat = proposal(subject)) {
        combat->SetCaptureCombatUnits(!capture_);
        combat->SetCaptureUnitType(type_);
    }
    return true;
}

// Linux XP2 RVA 0x23d83e0
std::string_view AdjustUnitPostCombatYield::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_POST_COMBAT_YIELD";
}

// Linux XP2 RVA 0x23d8400
bool AdjustUnitPostCombatYield::Initialize(const Definition& def) {
    modifiers::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    yield_ = definition_index(args, "YieldType", data_.yield_type);
    percent_ = args.GetNumericValue("PercentDefeatedStrength", 0) >> 8;
    earlier_ = args.GetBooleanValue("OnlyWhenDefeatedEarlierEraUnit", false);
    religious_ = args.GetBooleanValue("ReligiousCombat", false);
    return true;
}

// Linux XP2 RVA 0x23d8560
bool AdjustUnitPostCombatYield::Apply(const Object& subject) {
    const auto* player = data_.player ? data_.player(context) : nullptr;
    auto* combat = proposal(subject);
    if (player && combat)
        combat->AddPostCombatYield(player->GetID(), yield_, percent_, earlier_, religious_);
    return false;
}

// Linux XP2 RVA 0x23d85e0
void AdjustUnitPostCombatYield::AttachModifier(Id) {}

// Linux XP2 RVA 0x23d85f0
void AdjustUnitPostCombatYield::DetachModifier(Id) {}

// Linux XP2 RVA 0x23d8600
bool AdjustUnitPostCombatYield::Remove(const Object&) { return false; }

// Linux XP2 RVA 0x23d8610
void AdjustUnitPostCombatYield::BeforeUpdate(Id) {}

// Linux XP2 RVA 0x23d8620
void AdjustUnitPostCombatYield::AfterUpdate(Id) {}

// Linux XP2 RVA 0x2438650
bool AdjustUnitPostCombatYield::SupportsRemove() const { return true; }

} // namespace c6::combat

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAlliancePlayerStrengthModifier
// XP2 pending 0x2574c30
c6::combat::AdjustAlliancePlayerStrengthModifier::AdjustAlliancePlayerStrengthModifier() {
    throw "TODO: reconstruct 0x2574c30";
}
// XP2 pending 0x2435870
c6::combat::AdjustAlliancePlayerStrengthModifier::~AdjustAlliancePlayerStrengthModifier() {
    throw "TODO: reconstruct 0x2435870";
}
// XP2 pending 0x24358a0
c6::combat::AdjustAlliancePlayerStrengthModifier::~AdjustAlliancePlayerStrengthModifier() {
    throw "TODO: reconstruct 0x24358a0";
}
// XP2 pending 0x23a1a50
void c6::combat::AdjustAlliancePlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a1a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAttackerStrengthModifier
// XP2 pending 0x25751a0
c6::combat::AdjustAttackerStrengthModifier::AdjustAttackerStrengthModifier() {
    throw "TODO: reconstruct 0x25751a0";
}
// XP2 pending 0x24358c0
c6::combat::AdjustAttackerStrengthModifier::~AdjustAttackerStrengthModifier() {
    throw "TODO: reconstruct 0x24358c0";
}
// XP2 pending 0x24358f0
c6::combat::AdjustAttackerStrengthModifier::~AdjustAttackerStrengthModifier() {
    throw "TODO: reconstruct 0x24358f0";
}
// XP2 pending 0x23a1c50
void c6::combat::AdjustAttackerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a1c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDefenderStrengthModifier
// XP2 pending 0x25803a0
c6::combat::AdjustDefenderStrengthModifier::AdjustDefenderStrengthModifier() {
    throw "TODO: reconstruct 0x25803a0";
}
// XP2 pending 0x2435d10
c6::combat::AdjustDefenderStrengthModifier::~AdjustDefenderStrengthModifier() {
    throw "TODO: reconstruct 0x2435d10";
}
// XP2 pending 0x2435d40
c6::combat::AdjustDefenderStrengthModifier::~AdjustDefenderStrengthModifier() {
    throw "TODO: reconstruct 0x2435d40";
}
// XP2 pending 0x23a4350
void c6::combat::AdjustDefenderStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a4350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNumUnitsSupported
// XP2 pending 0x2431f60
c6::combat::AdjustNumUnitsSupported::~AdjustNumUnitsSupported() {
    throw "TODO: reconstruct 0x2431f60";
}
// XP2 pending 0x2492140
c6::combat::AdjustNumUnitsSupported::AdjustNumUnitsSupported() {
    throw "TODO: reconstruct 0x2492140";
}
// XP2 pending 0x234de10
const char * c6::combat::AdjustNumUnitsSupported::GetTypeName() {
    throw "TODO: reconstruct 0x234de10";
}
// XP2 pending 0x234de20
void c6::combat::AdjustNumUnitsSupported::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x234de20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerStrengthModifier
// XP2 pending 0x249cfe0
c6::combat::AdjustPlayerStrengthModifier::AdjustPlayerStrengthModifier() {
    throw "TODO: reconstruct 0x249cfe0";
}
// XP2 pending 0x24323a0
c6::combat::AdjustPlayerStrengthModifier::~AdjustPlayerStrengthModifier() {
    throw "TODO: reconstruct 0x24323a0";
}
// XP2 pending 0x24323d0
c6::combat::AdjustPlayerStrengthModifier::~AdjustPlayerStrengthModifier() {
    throw "TODO: reconstruct 0x24323d0";
}
// XP2 pending 0x2350290
void c6::combat::AdjustPlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2350290";
}
// XP2 pending 0x2350940
void c6::combat::AdjustPlayerStrengthModifier::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x2350940";
}
// XP2 pending 0x2350970
bool c6::combat::AdjustPlayerStrengthModifier::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x2350970";
}
// XP2 pending 0x2350980
bool c6::combat::AdjustPlayerStrengthModifier::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x2350980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackRange
// XP2 pending 0x2432bd0
c6::combat::AdjustUnitAttackRange::~AdjustUnitAttackRange() {
    throw "TODO: reconstruct 0x2432bd0";
}
// XP2 pending 0x24b1140
c6::combat::AdjustUnitAttackRange::AdjustUnitAttackRange() {
    throw "TODO: reconstruct 0x24b1140";
}
// XP2 pending 0x23554d0
const char * c6::combat::AdjustUnitAttackRange::GetTypeName() {
    throw "TODO: reconstruct 0x23554d0";
}
// XP2 pending 0x23554e0
void c6::combat::AdjustUnitAttackRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23554e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassWallsPromotionClass
// XP2 pending 0x24384a0
c6::combat::AdjustUnitBypassWallsPromotionClass::~AdjustUnitBypassWallsPromotionClass() {
    throw "TODO: reconstruct 0x24384a0";
}
// XP2 pending 0x2610da0
c6::combat::AdjustUnitBypassWallsPromotionClass::AdjustUnitBypassWallsPromotionClass() {
    throw "TODO: reconstruct 0x2610da0";
}
// XP2 pending 0x23d7890
const char * c6::combat::AdjustUnitBypassWallsPromotionClass::GetTypeName() {
    throw "TODO: reconstruct 0x23d7890";
}
// XP2 pending 0x23d78a0
void c6::combat::AdjustUnitBypassWallsPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d78a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatUnitCapture
// XP2 pending 0x2593db0
c6::combat::AdjustUnitCombatUnitCapture::AdjustUnitCombatUnitCapture() {
    throw "TODO: reconstruct 0x2593db0";
}
// XP2 pending 0x24364b0
c6::combat::AdjustUnitCombatUnitCapture::~AdjustUnitCombatUnitCapture() {
    throw "TODO: reconstruct 0x24364b0";
}
// XP2 pending 0x24364e0
c6::combat::AdjustUnitCombatUnitCapture::~AdjustUnitCombatUnitCapture() {
    throw "TODO: reconstruct 0x24364e0";
}
// XP2 pending 0x23a9020
void c6::combat::AdjustUnitCombatUnitCapture::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23a9020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass
// XP2 pending 0x2438510
c6::combat::AdjustUnitEnableWallAttackPromotionClass::~AdjustUnitEnableWallAttackPromotionClass() {
    throw "TODO: reconstruct 0x2438510";
}
// XP2 pending 0x2611860
c6::combat::AdjustUnitEnableWallAttackPromotionClass::AdjustUnitEnableWallAttackPromotionClass() {
    throw "TODO: reconstruct 0x2611860";
}
// XP2 pending 0x23d7af0
const char * c6::combat::AdjustUnitEnableWallAttackPromotionClass::GetTypeName() {
    throw "TODO: reconstruct 0x23d7af0";
}
// XP2 pending 0x23d7b00
void c6::combat::AdjustUnitEnableWallAttackPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d7b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass
// XP2 pending 0x2438550
c6::combat::AdjustUnitEnableWallAttackWholeGamePromotionClass::~AdjustUnitEnableWallAttackWholeGamePromotionClass() {
    throw "TODO: reconstruct 0x2438550";
}
// XP2 pending 0x2612320
c6::combat::AdjustUnitEnableWallAttackWholeGamePromotionClass::AdjustUnitEnableWallAttackWholeGamePromotionClass() {
    throw "TODO: reconstruct 0x2612320";
}
// XP2 pending 0x23d7ca0
const char * c6::combat::AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeName() {
    throw "TODO: reconstruct 0x23d7ca0";
}
// XP2 pending 0x23d7cb0
void c6::combat::AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d7cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostCombatYield
// XP2 pending 0x2614e40
c6::combat::AdjustUnitPostCombatYield::AdjustUnitPostCombatYield() {
    throw "TODO: reconstruct 0x2614e40";
}
// XP2 pending 0x2438660
c6::combat::AdjustUnitPostCombatYield::~AdjustUnitPostCombatYield() {
    throw "TODO: reconstruct 0x2438660";
}
// XP2 pending 0x2438680
c6::combat::AdjustUnitPostCombatYield::~AdjustUnitPostCombatYield() {
    throw "TODO: reconstruct 0x2438680";
}
// XP2 pending 0x23d83f0
void c6::combat::AdjustUnitPostCombatYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d83f0";
}
// XP2 pending 0x23d8630
void c6::combat::AdjustUnitPostCombatYield::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    throw "TODO: reconstruct 0x23d8630";
}
// XP2 pending 0x23d8640
bool c6::combat::AdjustUnitPostCombatYield::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    throw "TODO: reconstruct 0x23d8640";
}
// XP2 pending 0x23d8650
bool c6::combat::AdjustUnitPostCombatYield::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    throw "TODO: reconstruct 0x23d8650";
}
#endif // XP2 scaffold
