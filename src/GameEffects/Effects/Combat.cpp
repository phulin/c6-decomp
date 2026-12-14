#include "GameEffects/Effects/AdjustUnitStrengthFromCulturalIdentity.hpp"
#include "GameEffects/Effects/Combat.hpp"
#include "GameEffects/Effects/GrantStrengthPerAdjacentUnitType.hpp"

#include "GameCore/City/Transfer.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "GameCore/Combat/Ranged.hpp"

#include <cmath>
#include <stdexcept>

namespace Simulation::Combat {
namespace {
using Modifiers::Id;
using Modifiers::Object;

Id add(Id a, Id b) { return Id(std::uint32_t(a) + std::uint32_t(b)); }
Id negate(Id value) { return Id(0u - std::uint32_t(value)); }

const PlayerBuildingProduction& production(const GameCore::City::Instance& city, const CityTransfer::World& world) {
    const auto* buildings = world.city_rules.at(city.GetOwner()).buildings;
    if (!buildings) throw std::invalid_argument("missing owner building replacements");
    return *buildings;
}
} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234de30
bool AdjustNumUnitsSupported::Initialize(Simulation::Modifiers::Id building_type, Simulation::Modifiers::Id amount_q8) {
    amount = amount_q8 >> 8;
    building = building_type;
    return true;
}

// Linux XP2 RVA 0x234df00
bool AdjustNumUnitsSupported::Apply(GameCore::City::Instance& city, const Simulation::CityTransfer::World& world) {
    building = Simulation::Combat::production(city, world).GetBuildBuilding(building);
    if (building != -1) city.buildings.ChangeNumUnitsSupported(building, amount);
    return true;
}

// Linux XP2 RVA 0x234df60
bool AdjustNumUnitsSupported::Remove(GameCore::City::Instance& city, const Simulation::CityTransfer::World& world) {
    building = Simulation::Combat::production(city, world).GetBuildBuilding(building);
    if (building != -1) city.buildings.ChangeNumUnitsSupported(building, Simulation::Combat::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23554f0
bool AdjustUnitAttackRange::Initialize(Simulation::Modifiers::Id amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2355570
bool AdjustUnitAttackRange::Apply(GameCore::Unit::Instance& unit) const {
    unit.ChangeAttackRange(amount);
    return true;
}

// Linux XP2 RVA 0x2355590
bool AdjustUnitAttackRange::Remove(GameCore::Unit::Instance& unit) const {
    unit.ChangeAttackRange(Simulation::Combat::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d78b0
bool AdjustUnitBypassWallsPromotionClass::Initialize(Simulation::Modifiers::Id promotion_class) {
    index = promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d7920
bool AdjustUnitBypassWallsPromotionClass::Apply(
    Simulation::RangedOperations::Actor& unit, const Simulation::RangedOperations::PromotionClasses& classes) const {
    unit.AddBypassWallsPromotionClass(index, classes);
    return true;
}

// Linux XP2 RVA 0x23d7940
bool AdjustUnitBypassWallsPromotionClass::Remove(
    Simulation::RangedOperations::Actor& unit, const Simulation::RangedOperations::PromotionClasses& classes) const {
    unit.RemoveBypassWallsPromotionClass(index, classes);
    return true;
}

// Linux XP2 RVA 0x23d7b10
bool AdjustUnitEnableWallAttackPromotionClass::Initialize(Simulation::Modifiers::Id promotion_class) {
    index = promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d7b80
bool AdjustUnitEnableWallAttackPromotionClass::Apply(
    Simulation::RangedOperations::Actor& unit, const Simulation::RangedOperations::PromotionClasses& classes) const {
    unit.AddEnableWallAttackPromotionClass(index, classes);
    return true;
}

// Linux XP2 RVA 0x23d7ba0
bool AdjustUnitEnableWallAttackPromotionClass::Remove(
    Simulation::RangedOperations::Actor& unit, const Simulation::RangedOperations::PromotionClasses& classes) const {
    unit.RemoveEnableWallAttackPromotionClass(index, classes);
    return true;
}

// Linux XP2 RVA 0x23d7cc0
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Initialize(Simulation::Modifiers::Id promotion_class) {
    index = promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d7d30
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Apply(Simulation::Initialization::GrantPlayer& player) const {
    player.ChangeEnableWallAttackWholeGamePromotionClass(index, 1);
    return true;
}

// Linux XP2 RVA 0x23d7d50
bool AdjustUnitEnableWallAttackWholeGamePromotionClass::Remove(Simulation::Initialization::GrantPlayer& player) const {
    player.ChangeEnableWallAttackWholeGamePromotionClass(index, -1);
    return true;
}

} // namespace GameEffects::Effects

namespace Simulation::Combat {

namespace {
GameEffects::ProposedCombat* proposal(const Object& subject) {
    auto* object = dynamic_cast<GameEffects::Objects::ProposedCombat*>(subject.get());
    return object ? &object->EditCombat() : nullptr;
}

Id property(const PlotYield::PropertyMap& map, std::uint32_t key) {
    const auto row = map.find(key);
    return row == map.end() ? 0 : row->second.AsInt();
}

Id stacked(const Object& subject, const std::string& name, Id amount, Id percent, bool removing = false) {
    if (percent == 100) return amount;
    Id count = GameEffects::ModifierSystem::GetModifierAffectedByCount(name, subject);
    if (count <= Id(removing)) return amount;
    if (removing) --count;
    const float base = float(percent) * 0.01f * float(amount);
    const float power = std::pow(base, float(count));
    // cvttss2si returns integer indefinite on an invalid conversion.
    return add(amount, power >= -0x1p31f && power < 0x1p31f ? Id(power) : INT32_MIN);
}

Id definition_index(const GameEffects::ArgumentProcessor& args, std::string_view key,
                    const std::function<Id(std::string_view)>& resolve) {
    std::string value;
    return resolve && args.TryGetValue(key, value) ? resolve(value) : -1;
}

template<class T>
Modifiers::EffectFactory factory(const ProposalBindings& data, std::uint32_t type) {
    return {type,
        [&data](const Modifiers::Definition& def, const Object& owner) -> std::optional<Modifiers::Effect> {
            auto effect = std::make_shared<T>(data, owner);
            if (!effect->Initialize(def)) return {};
            return Modifiers::BindEffect(effect);
        },
        [&data](const Modifiers::Definition& def) { return T(data).Initialize(def) ? 0 : 2; }};
}
} // namespace

std::optional<Modifiers::EffectFactory> ProposalBindings::Factory(std::uint32_t type, std::string_view name) const {
    using GameEffects::Effects::AdjustUnitStrengthFromCulturalIdentity;
    if (name == GameEffects::Effects::GrantStrengthPerAdjacentUnitType::GetTypeName())
        return AdjacentUnitFactory(type);
    if (name == AdjustUnitStrengthFromCulturalIdentity::GetTypeName())
        return factory<AdjustUnitStrengthFromCulturalIdentity>(*this, type);
    if (name == GameEffects::Effects::AdjustPlayerStrengthModifier::GetTypeName()) return factory<GameEffects::Effects::AdjustPlayerStrengthModifier>(*this, type);
    if (name == GameEffects::Effects::AdjustAttackerStrengthModifier::GetTypeName()) return factory<GameEffects::Effects::AdjustAttackerStrengthModifier>(*this, type);
    if (name == GameEffects::Effects::AdjustDefenderStrengthModifier::GetTypeName()) return factory<GameEffects::Effects::AdjustDefenderStrengthModifier>(*this, type);
    if (name == GameEffects::Effects::AdjustAlliancePlayerStrengthModifier::GetTypeName())
        return factory<GameEffects::Effects::AdjustAlliancePlayerStrengthModifier>(*this, type);
    if (name == GameEffects::Effects::AdjustUnitCombatUnitCapture::GetTypeName()) return factory<GameEffects::Effects::AdjustUnitCombatUnitCapture>(*this, type);
    if (name == GameEffects::Effects::AdjustUnitPostCombatYield::GetTypeName()) return factory<GameEffects::Effects::AdjustUnitPostCombatYield>(*this, type);
    return {};
}

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2350280
std::string_view AdjustPlayerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_PLAYER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23502a0
bool AdjustPlayerStrengthModifier::Initialize(const Definition& def) {
    GameEffects::ArgumentProcessor args{def, owner_};
    args.functions = data_.functions;
    modifier_id_ = def->GetId();
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    stack_percent_ = args.GetNumericValue("StackPercent", 100 * 256) >> 8;
    key_ = GameCore::Utilities::MakeHash(args.GetStringValue("Key", "").c_str());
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
    const auto* player = data_.player ? data_.player(owner_) : nullptr;
    auto* combat = Simulation::Combat::proposal(subject);
    if (!player || !combat) return true;

    const auto adjust = [&](Id amount) {
        combat->AdjustPlayerStrengthModifier(player->GetID(), amount);
        total_ = Simulation::Combat::add(total_, amount);
    };
    adjust(Simulation::Combat::stacked(subject, modifier_id_, amount_, stack_percent_));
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
    const auto* unit = data_.unit ? data_.unit(owner_) : nullptr;
    if (unit) value = Simulation::Combat::property(unit->GetDynamicProperties(), key_);
    if (!value) value = Simulation::Combat::property(player->GetDynamicProperties(), key_);
    const auto* game = data_.owner_game ? data_.owner_game(owner_) : nullptr;
    if (!value && game) value = Simulation::Combat::property(game->GetDynamicProperties(), key_);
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
    const auto* player = data_.player ? data_.player(owner_) : nullptr;
    auto* combat = Simulation::Combat::proposal(subject);
    if (player && combat) combat->AdjustPlayerStrengthModifier(player->GetID(), Simulation::Combat::negate(total_));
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
    GameEffects::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1b40
bool AdjustAlliancePlayerStrengthModifier::Apply(const Object& subject) {
    const auto pair = data_.alliance ? data_.alliance(context) : std::nullopt;
    auto* combat = Simulation::Combat::proposal(subject);
    if (pair && combat)
        combat->AdjustPlayerStrengthModifier(combat->HasPlayer(pair->first) ? pair->first : pair->second, amount_);
    return true;
}

// Linux XP2 RVA 0x23a1bc0
bool AdjustAlliancePlayerStrengthModifier::Remove(const Object& subject) {
    const auto pair = data_.alliance ? data_.alliance(context) : std::nullopt;
    auto* combat = Simulation::Combat::proposal(subject);
    if (pair && combat)
        combat->AdjustPlayerStrengthModifier(combat->HasPlayer(pair->first) ? pair->first : pair->second, Simulation::Combat::negate(amount_));
    return true;
}

// Linux XP2 RVA 0x23a1c40
std::string_view AdjustAttackerStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_ATTACKER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a1c60
bool AdjustAttackerStrengthModifier::Initialize(const Definition& def) {
    GameEffects::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    name_ = def->GetId();
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    stack_percent_ = args.GetNumericValue("StackPercent", 100 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1d60
bool AdjustAttackerStrengthModifier::Apply(const Object& subject) {
    auto* combat = Simulation::Combat::proposal(subject);
    if (!combat) return true;
    auto player = combat->attacking_district_owner;
    if (!player && combat->attacker) player = combat->attacker->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, Simulation::Combat::stacked(subject, name_, amount_, stack_percent_));
    return true;
}

// Linux XP2 RVA 0x23a1e20
bool AdjustAttackerStrengthModifier::Remove(const Object& subject) {
    auto* combat = Simulation::Combat::proposal(subject);
    if (!combat) return true;
    auto player = combat->attacking_district_owner;
    if (!player && combat->attacker) player = combat->attacker->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, Simulation::Combat::negate(Simulation::Combat::stacked(subject, name_, amount_, stack_percent_, true)));
    return true;
}

// Linux XP2 RVA 0x23a4340
std::string_view AdjustDefenderStrengthModifier::GetTypeName() {
    return "EFFECT_ADJUST_DEFENDER_STRENGTH_MODIFIER";
}

// Linux XP2 RVA 0x23a4360
bool AdjustDefenderStrengthModifier::Initialize(const Definition& def) {
    GameEffects::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    name_ = def->GetId();
    amount_ = args.GetNumericValue("Amount", 0) >> 8;
    stack_percent_ = args.GetNumericValue("StackPercent", 100 * 256) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a4460
bool AdjustDefenderStrengthModifier::Apply(const Object& subject) {
    auto* combat = Simulation::Combat::proposal(subject);
    if (!combat) return true;
    auto player = combat->defending_district_owner;
    if (!player && combat->defender) player = combat->defender->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, Simulation::Combat::stacked(subject, name_, amount_, stack_percent_));
    return true;
}

// Linux XP2 RVA 0x23a4520
bool AdjustDefenderStrengthModifier::Remove(const Object& subject) {
    auto* combat = Simulation::Combat::proposal(subject);
    if (!combat) return true;
    auto player = combat->defending_district_owner;
    if (!player && combat->defender) player = combat->defender->owner;
    if (!player) return false;
    combat->AdjustPlayerStrengthModifier(*player, Simulation::Combat::negate(Simulation::Combat::stacked(subject, name_, amount_, stack_percent_, true)));
    return true;
}

// Linux XP2 RVA 0x23a9010
std::string_view AdjustUnitCombatUnitCapture::GetTypeName() {
    return "EFFECT_ADJUST_UNIT_COMBAT_UNIT_CAPTURE";
}

// Linux XP2 RVA 0x23a9030
bool AdjustUnitCombatUnitCapture::Initialize(const Definition& def) {
    GameEffects::ArgumentProcessor args{def, owner_};
    modifier_id_ = def->GetId();
    capture_ = args.GetBooleanValue("CanCapture", false);
    type_ = Simulation::Combat::definition_index(args, "UnitType", data_.unit_type);
    return true;
}

// Linux XP2 RVA 0x23a9140
bool AdjustUnitCombatUnitCapture::Apply(const Object& subject) {
    const auto* player = data_.player ? data_.player(owner_) : nullptr;
    if (auto* combat = Simulation::Combat::proposal(subject)) {
        if (!player) throw std::invalid_argument("unit capture requires a player owner");
        combat->SetCaptureCombatUnits(capture_);
        combat->SetCaptureUnitType(type_);
    }
    return true;
}

// Linux XP2 RVA 0x23a91a0
bool AdjustUnitCombatUnitCapture::Remove(const Object& subject) {
    if (data_.player) data_.player(owner_);
    if (auto* combat = Simulation::Combat::proposal(subject)) {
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
    GameEffects::ArgumentProcessor args{def, context};
    args.functions = data_.functions;
    yield_ = Simulation::Combat::definition_index(args, "YieldType", data_.yield_type);
    percent_ = args.GetNumericValue("PercentDefeatedStrength", 0) >> 8;
    earlier_ = args.GetBooleanValue("OnlyWhenDefeatedEarlierEraUnit", false);
    religious_ = args.GetBooleanValue("ReligiousCombat", false);
    return true;
}

// Linux XP2 RVA 0x23d8560
bool AdjustUnitPostCombatYield::Apply(const Object& subject) {
    const auto* player = data_.player ? data_.player(context) : nullptr;
    auto* combat = Simulation::Combat::proposal(subject);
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

// Linux XP2 RVA 0x23a1a50
void AdjustAlliancePlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2574c30
void AdjustAlliancePlayerStrengthModifier::Construct() {
    /* XP2 assembly
    0x2574c30: push   rbx
    0x2574c31: mov    rbx,rdi
    0x2574c34: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2574c39: mov    rax,QWORD PTR [rip+0x15a8aa8]        # 3b1d6e8 <vtable for GameEffects::Effects::AdjustAlliancePlayerStrengthModifier+0xcd690>
    0x2574c40: add    rax,0x10
    0x2574c44: mov    QWORD PTR [rbx],rax
    0x2574c47: xorps  xmm0,xmm0
    0x2574c4a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2574c4e: pop    rbx
    0x2574c4f: ret
    */
    ::xp2::unimplemented(0x2574c30);
}

// Linux XP2 RVA 0x23a1c50
void AdjustAttackerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25751a0
void AdjustAttackerStrengthModifier::Construct() {
    /* XP2 assembly
    0x25751a0: push   rbx
    0x25751a1: mov    rbx,rdi
    0x25751a4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25751a9: mov    rax,QWORD PTR [rip+0x159e3a0]        # 3b13550 <vtable for GameEffects::Effects::AdjustAttackerStrengthModifier+0xc3468>
    0x25751b0: add    rax,0x10
    0x25751b4: mov    QWORD PTR [rbx],rax
    0x25751b7: xorps  xmm0,xmm0
    0x25751ba: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25751be: mov    QWORD PTR [rbx+0x20],0x0
    0x25751c6: pop    rbx
    0x25751c7: ret
    */
    ::xp2::unimplemented(0x25751a0);
}

// Linux XP2 RVA 0x23a4350
void AdjustDefenderStrengthModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25803a0
void AdjustDefenderStrengthModifier::Construct() {
    /* XP2 assembly
    0x25803a0: push   rbx
    0x25803a1: mov    rbx,rdi
    0x25803a4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x25803a9: mov    rax,QWORD PTR [rip+0x159fec0]        # 3b20270 <vtable for GameEffects::Effects::AdjustDefenderStrengthModifier+0xced08>
    0x25803b0: add    rax,0x10
    0x25803b4: mov    QWORD PTR [rbx],rax
    0x25803b7: xorps  xmm0,xmm0
    0x25803ba: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25803be: mov    QWORD PTR [rbx+0x20],0x0
    0x25803c6: pop    rbx
    0x25803c7: ret
    */
    ::xp2::unimplemented(0x25803a0);
}

// Linux XP2 RVA 0x234de10
const char* AdjustNumUnitsSupported::GetTypeName() { return "EFFECT_ADJUST_NUM_UNITS_SUPPORTED"; }

// Linux XP2 RVA 0x234de20
void AdjustNumUnitsSupported::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2492140
void AdjustNumUnitsSupported::Construct() {
    /* XP2 assembly
    0x2492140: push   rbx
    0x2492141: mov    rbx,rdi
    0x2492144: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2492149: mov    rax,QWORD PTR [rip+0x168e420]        # 3b20570 <vtable for GameEffects::Effects::AdjustNumUnitsSupported+0xe1ff8>
    0x2492150: add    rax,0x10
    0x2492154: mov    QWORD PTR [rbx],rax
    0x2492157: pop    rbx
    0x2492158: ret
    */
    ::xp2::unimplemented(0x2492140);
}

// Linux XP2 RVA 0x2350290
void AdjustPlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2350940
void AdjustPlayerStrengthModifier::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x2350940: push   rbx
    0x2350941: mov    rbx,rsi
    0x2350944: mov    esi,DWORD PTR [rdi+0x54]
    0x2350947: mov    rdi,rbx
    0x235094a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x235094f: mov    rdi,rbx
    0x2350952: call   1ec0130 <Localization::String::GetArgumentCount() const@plt>
    0x2350957: lea    rdx,[rip+0xbb94d4]        # 2f09e32 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::ICities, GameCore::Cache::Map::CityContainer>+0x122>
    0x235095e: mov    rdi,rbx
    0x2350961: mov    esi,eax
    0x2350963: pop    rbx
    0x2350964: jmp    1f97a40 <Localization::String::NameArgument(unsigned int, char const*)@plt>
    */
    ::xp2::unimplemented(0x2350940);
}

// Linux XP2 RVA 0x2350970
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x2350980
bool AdjustPlayerStrengthModifier::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// XP2 pending 0x249cfe0
void AdjustPlayerStrengthModifier::Construct() {
    /* XP2 assembly
    0x249cfe0: push   rbx
    0x249cfe1: mov    rbx,rdi
    0x249cfe4: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x249cfe9: mov    rax,QWORD PTR [rip+0x1682fb8]        # 3b1ffa8 <vtable for GameEffects::Effects::AdjustPlayerStrengthModifier+0xe0630>
    0x249cff0: add    rax,0x10
    0x249cff4: mov    QWORD PTR [rbx],rax
    0x249cff7: xorps  xmm0,xmm0
    0x249cffa: movups XMMWORD PTR [rbx+0x20],xmm0
    0x249cffe: movups XMMWORD PTR [rbx+0x10],xmm0
    0x249d002: mov    QWORD PTR [rbx+0x30],0x0
    0x249d00a: lea    rdi,[rbx+0x48]
    0x249d00e: pop    rbx
    0x249d00f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x249cfe0);
}

// Linux XP2 RVA 0x23554d0
const char* AdjustUnitAttackRange::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_RANGE"; }

// Linux XP2 RVA 0x23554e0
void AdjustUnitAttackRange::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b1140
void AdjustUnitAttackRange::Construct() {
    /* XP2 assembly
    0x24b1140: push   rbx
    0x24b1141: mov    rbx,rdi
    0x24b1144: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b1149: mov    rax,QWORD PTR [rip+0x1659e78]        # 3b0afc8 <vtable for GameEffects::Effects::AdjustUnitAttackRange+0xc9250>
    0x24b1150: add    rax,0x10
    0x24b1154: mov    QWORD PTR [rbx],rax
    0x24b1157: pop    rbx
    0x24b1158: ret
    */
    ::xp2::unimplemented(0x24b1140);
}

// Linux XP2 RVA 0x23d7890
const char* AdjustUnitBypassWallsPromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_BYPASS_WALLS_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x23d78a0
void AdjustUnitBypassWallsPromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2610da0
void AdjustUnitBypassWallsPromotionClass::Construct() {
    /* XP2 assembly
    0x2610da0: push   rbx
    0x2610da1: mov    rbx,rdi
    0x2610da4: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2610da9: mov    rax,QWORD PTR [rip+0x15017d8]        # 3b12588 <vtable for GameEffects::Effects::AdjustUnitBypassWallsPromotionClass+0xb53c0>
    0x2610db0: add    rax,0x10
    0x2610db4: mov    QWORD PTR [rbx],rax
    0x2610db7: pop    rbx
    0x2610db8: ret
    */
    ::xp2::unimplemented(0x2610da0);
}

// Linux XP2 RVA 0x23a9020
void AdjustUnitCombatUnitCapture::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2593db0
void AdjustUnitCombatUnitCapture::Construct() {
    /* XP2 assembly
    0x2593db0: push   rbx
    0x2593db1: mov    rbx,rdi
    0x2593db4: call   1f92e60 <GameEffects::Effects::BaseEffect::BaseEffect()@plt>
    0x2593db9: mov    rax,QWORD PTR [rip+0x15751e0]        # 3b08fa0 <vtable for GameEffects::Effects::AdjustUnitCombatUnitCapture+0xb55c8>
    0x2593dc0: add    rax,0x10
    0x2593dc4: mov    QWORD PTR [rbx],rax
    0x2593dc7: xorps  xmm0,xmm0
    0x2593dca: movups XMMWORD PTR [rbx+0x20],xmm0
    0x2593dce: movups XMMWORD PTR [rbx+0x10],xmm0
    0x2593dd2: mov    QWORD PTR [rbx+0x30],0x0
    0x2593dda: pop    rbx
    0x2593ddb: ret
    */
    ::xp2::unimplemented(0x2593db0);
}

// Linux XP2 RVA 0x23d7af0
const char* AdjustUnitEnableWallAttackPromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x23d7b00
void AdjustUnitEnableWallAttackPromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2611860
void AdjustUnitEnableWallAttackPromotionClass::Construct() {
    /* XP2 assembly
    0x2611860: push   rbx
    0x2611861: mov    rbx,rdi
    0x2611864: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x2611869: mov    rax,QWORD PTR [rip+0x1504a70]        # 3b162e0 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass+0xb8fd8>
    0x2611870: add    rax,0x10
    0x2611874: mov    QWORD PTR [rbx],rax
    0x2611877: pop    rbx
    0x2611878: ret
    */
    ::xp2::unimplemented(0x2611860);
}

// Linux XP2 RVA 0x23d7ca0
const char* AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeName() { return "EFFECT_ADJUST_UNIT_ENABLE_WALL_ATTACK_WHOLE_GAME_PROMOTION_CLASS"; }

// Linux XP2 RVA 0x23d7cb0
void AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2612320
void AdjustUnitEnableWallAttackWholeGamePromotionClass::Construct() {
    /* XP2 assembly
    0x2612320: push   rbx
    0x2612321: mov    rbx,rdi
    0x2612324: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2612329: mov    rax,QWORD PTR [rip+0x15077e0]        # 3b19b10 <vtable for GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass+0xbc6c8>
    0x2612330: add    rax,0x10
    0x2612334: mov    QWORD PTR [rbx],rax
    0x2612337: pop    rbx
    0x2612338: ret
    */
    ::xp2::unimplemented(0x2612320);
}

// Linux XP2 RVA 0x23d83f0
void AdjustUnitPostCombatYield::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x23d8630
void AdjustUnitPostCombatYield::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23d8630: ret
    */
    ::xp2::unimplemented(0x23d8630);
}

// Linux XP2 RVA 0x23d8640
bool AdjustUnitPostCombatYield::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, GameCore::FixedPoint &) const { return false; }

// Linux XP2 RVA 0x23d8650
bool AdjustUnitPostCombatYield::GetMetaDataValue(const std::string &, GameEffects::ModifierObjectReference, int, std::string &) const { return false; }

// XP2 pending 0x2614e40
void AdjustUnitPostCombatYield::Construct() {
    /* XP2 assembly
    0x2614e40: push   rbx
    0x2614e41: mov    rbx,rdi
    0x2614e44: call   1efb440 <GameEffects::IModifierEffect::IModifierEffect()@plt>
    0x2614e49: mov    rax,QWORD PTR [rip+0x14fc9b0]        # 3b11800 <vtable for GameEffects::Effects::AdjustUnitPostCombatYield+0xb3eb8>
    0x2614e50: add    rax,0x10
    0x2614e54: mov    QWORD PTR [rbx],rax
    0x2614e57: xorps  xmm0,xmm0
    0x2614e5a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2614e5e: pop    rbx
    0x2614e5f: ret
    */
    ::xp2::unimplemented(0x2614e40);
}

} // namespace GameEffects::Effects
