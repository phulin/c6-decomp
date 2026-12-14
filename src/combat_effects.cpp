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
    throw "TODO: reconstruct 0x2574c30";
}
// XP2 pending 0x2435870
c6::combat::AdjustAlliancePlayerStrengthModifier::~AdjustAlliancePlayerStrengthModifier() {
    /* XP2 assembly
    0x2435870: push   rbx
    0x2435871: mov    rbx,rdi
    0x2435874: mov    rax,QWORD PTR [rip+0x16e7e6d]        # 3b1d6e8 <vtable for GameEffects::Effects::AdjustAlliancePlayerStrengthModifier+0xcd690>
    0x243587b: add    rax,0x10
    0x243587f: mov    QWORD PTR [rbx],rax
    0x2435882: lea    rdi,[rbx+0x8]
    0x2435886: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x243588b: mov    rdi,rbx
    0x243588e: pop    rbx
    0x243588f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2435870";
}
// XP2 pending 0x24358a0
c6::combat::AdjustAlliancePlayerStrengthModifier::~AdjustAlliancePlayerStrengthModifier() {
    /* XP2 assembly
    0x24358a0: push   rbx
    0x24358a1: mov    rbx,rdi
    0x24358a4: call   1eb0710 <GameEffects::Effects::AdjustAlliancePlayerStrengthModifier::~AdjustAlliancePlayerStrengthModifier()@plt>
    0x24358a9: mov    rdi,rbx
    0x24358ac: pop    rbx
    0x24358ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24358a0";
}
// XP2 pending 0x23a1a50
void c6::combat::AdjustAlliancePlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a1a50: ret
    */
    throw "TODO: reconstruct 0x23a1a50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAttackerStrengthModifier
// XP2 pending 0x25751a0
c6::combat::AdjustAttackerStrengthModifier::AdjustAttackerStrengthModifier() {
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
    throw "TODO: reconstruct 0x25751a0";
}
// XP2 pending 0x24358c0
c6::combat::AdjustAttackerStrengthModifier::~AdjustAttackerStrengthModifier() {
    /* XP2 assembly
    0x24358c0: push   rbx
    0x24358c1: mov    rbx,rdi
    0x24358c4: mov    rax,QWORD PTR [rip+0x16ddc85]        # 3b13550 <vtable for GameEffects::Effects::AdjustAttackerStrengthModifier+0xc3468>
    0x24358cb: add    rax,0x10
    0x24358cf: mov    QWORD PTR [rbx],rax
    0x24358d2: lea    rdi,[rbx+0x10]
    0x24358d6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24358db: mov    rdi,rbx
    0x24358de: pop    rbx
    0x24358df: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24358c0";
}
// XP2 pending 0x24358f0
c6::combat::AdjustAttackerStrengthModifier::~AdjustAttackerStrengthModifier() {
    /* XP2 assembly
    0x24358f0: push   rbx
    0x24358f1: mov    rbx,rdi
    0x24358f4: call   1f195c0 <GameEffects::Effects::AdjustAttackerStrengthModifier::~AdjustAttackerStrengthModifier()@plt>
    0x24358f9: mov    rdi,rbx
    0x24358fc: pop    rbx
    0x24358fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24358f0";
}
// XP2 pending 0x23a1c50
void c6::combat::AdjustAttackerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a1c50: ret
    */
    throw "TODO: reconstruct 0x23a1c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustDefenderStrengthModifier
// XP2 pending 0x25803a0
c6::combat::AdjustDefenderStrengthModifier::AdjustDefenderStrengthModifier() {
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
    throw "TODO: reconstruct 0x25803a0";
}
// XP2 pending 0x2435d10
c6::combat::AdjustDefenderStrengthModifier::~AdjustDefenderStrengthModifier() {
    /* XP2 assembly
    0x2435d10: push   rbx
    0x2435d11: mov    rbx,rdi
    0x2435d14: mov    rax,QWORD PTR [rip+0x16ea555]        # 3b20270 <vtable for GameEffects::Effects::AdjustDefenderStrengthModifier+0xced08>
    0x2435d1b: add    rax,0x10
    0x2435d1f: mov    QWORD PTR [rbx],rax
    0x2435d22: lea    rdi,[rbx+0x10]
    0x2435d26: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2435d2b: mov    rdi,rbx
    0x2435d2e: pop    rbx
    0x2435d2f: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x2435d10";
}
// XP2 pending 0x2435d40
c6::combat::AdjustDefenderStrengthModifier::~AdjustDefenderStrengthModifier() {
    /* XP2 assembly
    0x2435d40: push   rbx
    0x2435d41: mov    rbx,rdi
    0x2435d44: call   1f28f00 <GameEffects::Effects::AdjustDefenderStrengthModifier::~AdjustDefenderStrengthModifier()@plt>
    0x2435d49: mov    rdi,rbx
    0x2435d4c: pop    rbx
    0x2435d4d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435d40";
}
// XP2 pending 0x23a4350
void c6::combat::AdjustDefenderStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a4350: ret
    */
    throw "TODO: reconstruct 0x23a4350";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustNumUnitsSupported
// XP2 pending 0x2431f60
c6::combat::AdjustNumUnitsSupported::~AdjustNumUnitsSupported() {
    /* XP2 assembly
    0x2431f60: push   rbx
    0x2431f61: mov    rbx,rdi
    0x2431f64: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2431f69: mov    rdi,rbx
    0x2431f6c: pop    rbx
    0x2431f6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2431f60";
}
// XP2 pending 0x2492140
c6::combat::AdjustNumUnitsSupported::AdjustNumUnitsSupported() {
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
    throw "TODO: reconstruct 0x2492140";
}
// XP2 pending 0x234de10
const char * c6::combat::AdjustNumUnitsSupported::GetTypeName() {
    /* XP2 assembly
    0x234de10: lea    rax,[rip+0xb4a023]        # 2e97e3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x270a>
    0x234de17: ret
    */
    throw "TODO: reconstruct 0x234de10";
}
// XP2 pending 0x234de20
void c6::combat::AdjustNumUnitsSupported::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x234de20: ret
    */
    throw "TODO: reconstruct 0x234de20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerStrengthModifier
// XP2 pending 0x249cfe0
c6::combat::AdjustPlayerStrengthModifier::AdjustPlayerStrengthModifier() {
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
    throw "TODO: reconstruct 0x249cfe0";
}
// XP2 pending 0x24323a0
c6::combat::AdjustPlayerStrengthModifier::~AdjustPlayerStrengthModifier() {
    /* XP2 assembly
    0x24323a0: push   rbx
    0x24323a1: mov    rbx,rdi
    0x24323a4: mov    rax,QWORD PTR [rip+0x16edbfd]        # 3b1ffa8 <vtable for GameEffects::Effects::AdjustPlayerStrengthModifier+0xe0630>
    0x24323ab: add    rax,0x10
    0x24323af: mov    QWORD PTR [rbx],rax
    0x24323b2: lea    rdi,[rbx+0x28]
    0x24323b6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24323bb: add    rbx,0x10
    0x24323bf: mov    rdi,rbx
    0x24323c2: pop    rbx
    0x24323c3: jmp    1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    */
    throw "TODO: reconstruct 0x24323a0";
}
// XP2 pending 0x24323d0
c6::combat::AdjustPlayerStrengthModifier::~AdjustPlayerStrengthModifier() {
    /* XP2 assembly
    0x24323d0: push   rbx
    0x24323d1: mov    rbx,rdi
    0x24323d4: call   1f04960 <GameEffects::Effects::AdjustPlayerStrengthModifier::~AdjustPlayerStrengthModifier()@plt>
    0x24323d9: mov    rdi,rbx
    0x24323dc: pop    rbx
    0x24323dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24323d0";
}
// XP2 pending 0x2350290
void c6::combat::AdjustPlayerStrengthModifier::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2350290: ret
    */
    throw "TODO: reconstruct 0x2350290";
}
// XP2 pending 0x2350940
void c6::combat::AdjustPlayerStrengthModifier::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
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
    throw "TODO: reconstruct 0x2350940";
}
// XP2 pending 0x2350970
bool c6::combat::AdjustPlayerStrengthModifier::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x2350970: xor    eax,eax
    0x2350972: ret
    */
    throw "TODO: reconstruct 0x2350970";
}
// XP2 pending 0x2350980
bool c6::combat::AdjustPlayerStrengthModifier::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x2350980: xor    eax,eax
    0x2350982: ret
    */
    throw "TODO: reconstruct 0x2350980";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitAttackRange
// XP2 pending 0x2432bd0
c6::combat::AdjustUnitAttackRange::~AdjustUnitAttackRange() {
    /* XP2 assembly
    0x2432bd0: push   rbx
    0x2432bd1: mov    rbx,rdi
    0x2432bd4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432bd9: mov    rdi,rbx
    0x2432bdc: pop    rbx
    0x2432bdd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432bd0";
}
// XP2 pending 0x24b1140
c6::combat::AdjustUnitAttackRange::AdjustUnitAttackRange() {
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
    throw "TODO: reconstruct 0x24b1140";
}
// XP2 pending 0x23554d0
const char * c6::combat::AdjustUnitAttackRange::GetTypeName() {
    /* XP2 assembly
    0x23554d0: lea    rax,[rip+0xb435a2]        # 2e98a79 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3349>
    0x23554d7: ret
    */
    throw "TODO: reconstruct 0x23554d0";
}
// XP2 pending 0x23554e0
void c6::combat::AdjustUnitAttackRange::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23554e0: ret
    */
    throw "TODO: reconstruct 0x23554e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitBypassWallsPromotionClass
// XP2 pending 0x24384a0
c6::combat::AdjustUnitBypassWallsPromotionClass::~AdjustUnitBypassWallsPromotionClass() {
    /* XP2 assembly
    0x24384a0: push   rbx
    0x24384a1: mov    rbx,rdi
    0x24384a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24384a9: mov    rdi,rbx
    0x24384ac: pop    rbx
    0x24384ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24384a0";
}
// XP2 pending 0x2610da0
c6::combat::AdjustUnitBypassWallsPromotionClass::AdjustUnitBypassWallsPromotionClass() {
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
    throw "TODO: reconstruct 0x2610da0";
}
// XP2 pending 0x23d7890
const char * c6::combat::AdjustUnitBypassWallsPromotionClass::GetTypeName() {
    /* XP2 assembly
    0x23d7890: lea    rax,[rip+0xacc36b]        # 2ea3c02 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe4d2>
    0x23d7897: ret
    */
    throw "TODO: reconstruct 0x23d7890";
}
// XP2 pending 0x23d78a0
void c6::combat::AdjustUnitBypassWallsPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d78a0: ret
    */
    throw "TODO: reconstruct 0x23d78a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitCombatUnitCapture
// XP2 pending 0x2593db0
c6::combat::AdjustUnitCombatUnitCapture::AdjustUnitCombatUnitCapture() {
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
    throw "TODO: reconstruct 0x2593db0";
}
// XP2 pending 0x24364b0
c6::combat::AdjustUnitCombatUnitCapture::~AdjustUnitCombatUnitCapture() {
    /* XP2 assembly
    0x24364b0: push   rbx
    0x24364b1: mov    rbx,rdi
    0x24364b4: mov    rax,QWORD PTR [rip+0x16d2ae5]        # 3b08fa0 <vtable for GameEffects::Effects::AdjustUnitCombatUnitCapture+0xb55c8>
    0x24364bb: add    rax,0x10
    0x24364bf: mov    QWORD PTR [rbx],rax
    0x24364c2: lea    rdi,[rbx+0x28]
    0x24364c6: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x24364cb: lea    rdi,[rbx+0x10]
    0x24364cf: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24364d4: mov    rdi,rbx
    0x24364d7: pop    rbx
    0x24364d8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24364b0";
}
// XP2 pending 0x24364e0
c6::combat::AdjustUnitCombatUnitCapture::~AdjustUnitCombatUnitCapture() {
    /* XP2 assembly
    0x24364e0: push   rbx
    0x24364e1: mov    rbx,rdi
    0x24364e4: call   1e54ca0 <GameEffects::Effects::AdjustUnitCombatUnitCapture::~AdjustUnitCombatUnitCapture()@plt>
    0x24364e9: mov    rdi,rbx
    0x24364ec: pop    rbx
    0x24364ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24364e0";
}
// XP2 pending 0x23a9020
void c6::combat::AdjustUnitCombatUnitCapture::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a9020: ret
    */
    throw "TODO: reconstruct 0x23a9020";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackPromotionClass
// XP2 pending 0x2438510
c6::combat::AdjustUnitEnableWallAttackPromotionClass::~AdjustUnitEnableWallAttackPromotionClass() {
    /* XP2 assembly
    0x2438510: push   rbx
    0x2438511: mov    rbx,rdi
    0x2438514: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438519: mov    rdi,rbx
    0x243851c: pop    rbx
    0x243851d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438510";
}
// XP2 pending 0x2611860
c6::combat::AdjustUnitEnableWallAttackPromotionClass::AdjustUnitEnableWallAttackPromotionClass() {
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
    throw "TODO: reconstruct 0x2611860";
}
// XP2 pending 0x23d7af0
const char * c6::combat::AdjustUnitEnableWallAttackPromotionClass::GetTypeName() {
    /* XP2 assembly
    0x23d7af0: lea    rax,[rip+0xacc15f]        # 2ea3c56 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe526>
    0x23d7af7: ret
    */
    throw "TODO: reconstruct 0x23d7af0";
}
// XP2 pending 0x23d7b00
void c6::combat::AdjustUnitEnableWallAttackPromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7b00: ret
    */
    throw "TODO: reconstruct 0x23d7b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitEnableWallAttackWholeGamePromotionClass
// XP2 pending 0x2438550
c6::combat::AdjustUnitEnableWallAttackWholeGamePromotionClass::~AdjustUnitEnableWallAttackWholeGamePromotionClass() {
    /* XP2 assembly
    0x2438550: push   rbx
    0x2438551: mov    rbx,rdi
    0x2438554: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2438559: mov    rdi,rbx
    0x243855c: pop    rbx
    0x243855d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438550";
}
// XP2 pending 0x2612320
c6::combat::AdjustUnitEnableWallAttackWholeGamePromotionClass::AdjustUnitEnableWallAttackWholeGamePromotionClass() {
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
    throw "TODO: reconstruct 0x2612320";
}
// XP2 pending 0x23d7ca0
const char * c6::combat::AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeName() {
    /* XP2 assembly
    0x23d7ca0: lea    rax,[rip+0xa3b54e]        # 2e131f5 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1745>
    0x23d7ca7: ret
    */
    throw "TODO: reconstruct 0x23d7ca0";
}
// XP2 pending 0x23d7cb0
void c6::combat::AdjustUnitEnableWallAttackWholeGamePromotionClass::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d7cb0: ret
    */
    throw "TODO: reconstruct 0x23d7cb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPostCombatYield
// XP2 pending 0x2614e40
c6::combat::AdjustUnitPostCombatYield::AdjustUnitPostCombatYield() {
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
    throw "TODO: reconstruct 0x2614e40";
}
// XP2 pending 0x2438660
c6::combat::AdjustUnitPostCombatYield::~AdjustUnitPostCombatYield() {
    /* XP2 assembly
    0x2438660: mov    rax,QWORD PTR [rip+0x16d9199]        # 3b11800 <vtable for GameEffects::Effects::AdjustUnitPostCombatYield+0xb3eb8>
    0x2438667: add    rax,0x10
    0x243866b: mov    QWORD PTR [rdi],rax
    0x243866e: add    rdi,0x8
    0x2438672: jmp    1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    */
    throw "TODO: reconstruct 0x2438660";
}
// XP2 pending 0x2438680
c6::combat::AdjustUnitPostCombatYield::~AdjustUnitPostCombatYield() {
    /* XP2 assembly
    0x2438680: push   rbx
    0x2438681: mov    rbx,rdi
    0x2438684: call   1e0a380 <GameEffects::Effects::AdjustUnitPostCombatYield::~AdjustUnitPostCombatYield()@plt>
    0x2438689: mov    rdi,rbx
    0x243868c: pop    rbx
    0x243868d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2438680";
}
// XP2 pending 0x23d83f0
void c6::combat::AdjustUnitPostCombatYield::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d83f0: ret
    */
    throw "TODO: reconstruct 0x23d83f0";
}
// XP2 pending 0x23d8630
void c6::combat::AdjustUnitPostCombatYield::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23d8630: ret
    */
    throw "TODO: reconstruct 0x23d8630";
}
// XP2 pending 0x23d8640
bool c6::combat::AdjustUnitPostCombatYield::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, GameCore::FixedPoint & value) const {
    /* XP2 assembly
    0x23d8640: xor    eax,eax
    0x23d8642: ret
    */
    throw "TODO: reconstruct 0x23d8640";
}
// XP2 pending 0x23d8650
bool c6::combat::AdjustUnitPostCombatYield::GetMetaDataValue(const std::__1::string & fieldName, GameEffects::ModifierObjectReference subject, int modifierId, std::__1::string & value) const {
    /* XP2 assembly
    0x23d8650: xor    eax,eax
    0x23d8652: ret
    */
    throw "TODO: reconstruct 0x23d8650";
}
#endif // XP2 scaffold
