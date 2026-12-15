#include "GameCore/City/UnitTraining.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Effects/UnitProgression.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definition/Unit.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Owner.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Effects/Player.hpp"
#include "GameEffects/Objects/EffectOwners.hpp"
#include "GameEffects/TypeInfo.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation::UnitProgression {
namespace {
Id negate(Id value) { return Id(0u - Hash(value)); }

void change_charges(Unit& unit, Id amount, SkipTurn::Effects& effects, GameCore::Unit::Manager& lifetime) {
    Builder::ChangeBuildCharges(unit, amount, effects);
    if (!Builder::GetBuildCharges(unit) && !unit.health.GetCombat(true)) lifetime.Kill(&unit, true, -1);
}
} // namespace
} // namespace Simulation::UnitProgression

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2349bd0
bool AdjustCorpsArmyPrereq::Initialize(bool is_corps, const std::string& domain_name,
                                       Simulation::UnitProgression::Id civic_type, Simulation::UnitProgression::Id technology_type) {
    corps = is_corps;
    domain = Simulation::NameToDomainType(GameCore::Utilities::MakeHash(domain_name.c_str()));
    civic = civic_type;
    tech = technology_type;
    return true;
}

// Linux XP2 RVA 0x2349d20
bool AdjustCorpsArmyPrereq::Apply(Simulation::PlayerUnitProduction& player) const {
    if (civic != -1) player.SetCorpsArmyUnlockCivic(domain == 2, corps, civic);
    if (tech != -1) player.SetCorpsArmyUnlockTech(domain == 2, corps, tech);
    return true;
}

// Linux XP2 RVA 0x2349d90
bool AdjustCorpsArmyPrereq::Remove() const { return false; }

// Linux XP2 RVA 0x2349da0
bool AdjustCorpsArmyPrereq::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2355410
bool AdjustUnitAttackExperienceModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2355490
bool AdjustUnitAttackExperienceModifier::Apply(UnitReference unit) {
    if (!unit->roster || !unit->roster->experience) return false;
    unit->EditExperience().ChangeAttackingExperienceModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x23554b0
bool AdjustUnitAttackExperienceModifier::Remove(UnitReference unit) {
    if (!unit->roster || !unit->roster->experience) return false;
    unit->EditExperience().ChangeAttackingExperienceModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2355690
bool AdjustUnitBuildCharges::Initialize(const Simulation::Initialization::StartingGrants& grants, Owner modifier_owner,
                                        Simulation::UnitProgression::Id amount_q8, Simulation::UnitProgression::Id unit_type) {
    owner = std::move(modifier_owner);
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    type = unit_type;
    if (type == -1) {
        if (const auto* builder = grants.FindUnitDefinition(0x11d57532))
            type = Simulation::UnitProgression::Id(builder - grants.types.data());
    }
    return true;
}

// Linux XP2 RVA 0x23557d0
void AdjustUnitBuildCharges::AttachModifier(Simulation::UnitProgression::Id) const {
    if (auto* player = owner ? owner() : nullptr) player->ChangeExtraBuildCharges(type, amount);
}

// Linux XP2 RVA 0x2355830
void AdjustUnitBuildCharges::DetachModifier(Simulation::UnitProgression::Id) const {
    if (auto* player = owner ? owner() : nullptr) player->ChangeExtraBuildCharges(type, Simulation::UnitProgression::negate(amount));
}

// Linux XP2 RVA 0x23558b0
bool AdjustUnitBuildCharges::Apply(Simulation::UnitProgression::Unit& unit, Simulation::SkipTurn::Effects& effects, GameCore::Unit::Manager& lifetime) const {
    Simulation::UnitProgression::change_charges(unit, amount, effects, lifetime);
    return true;
}

// Linux XP2 RVA 0x2355900
bool AdjustUnitBuildCharges::Remove(Simulation::UnitProgression::Unit& unit, Simulation::SkipTurn::Effects& effects, GameCore::Unit::Manager& lifetime) const {
    Simulation::UnitProgression::change_charges(unit, Simulation::UnitProgression::negate(amount), effects, lifetime);
    return true;
}

// Linux XP2 RVA 0x23574b0
bool AdjustUnitExperienceLevel::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2357530
bool AdjustUnitExperienceLevel::Apply(UnitReference unit) {
    if (!unit || !unit->roster || !unit->roster->experience) return false;
    const auto level = unit->roster->GetExperience(*unit).GetLevel();
    Simulation::UnitUpgrade::SetLevel(unit->EditExperience(), static_cast<int>(unsigned(level) + m_Amount));
    return true;
}

// Linux XP2 RVA 0x2357580
bool AdjustUnitExperienceLevel::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x2357590
bool AdjustUnitExperienceLevel::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23575c0
bool AdjustUnitExperienceModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iAmount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2357640
bool AdjustUnitExperienceModifier::Apply(UnitReference unit) {
    if (!unit->roster || !unit->roster->experience) return false;
    unit->EditExperience().ChangeGeneralExperienceModifier(m_iAmount);
    return true;
}

// Linux XP2 RVA 0x2357660
bool AdjustUnitExperienceModifier::Remove(UnitReference unit) {
    if (!unit->roster || !unit->roster->experience) return false;
    unit->EditExperience().ChangeGeneralExperienceModifier(static_cast<int>(0u - m_iAmount));
    return true;
}

// Linux XP2 RVA 0x2359700
bool AdjustUnitMilitaryFormation::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto name = args.GetStringValue("MilitaryFormationType", "NO_MILITARY_FORMATION");
    m_eFormationType = GameCore::MilitaryFormationTypes(
        Simulation::UnitProgression::NameToMilitaryFormationType(GameCore::Utilities::MakeHash(name.c_str())));
    return true;
}

// Linux XP2 RVA 0x23597b0
bool AdjustUnitMilitaryFormation::Apply(UnitReference unit) {
    if (!unit) return false;
    auto data = unit->unit_services.lock();
    if (!data || !data->training) return false;
    data->training->SetMilitaryFormation(*unit, int(m_eFormationType));
    return true;
}

// Linux XP2 RVA 0x23597d0
bool AdjustUnitMilitaryFormation::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x23597e0
bool AdjustUnitMilitaryFormation::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x2359a90
bool AdjustUnitNWDeferredCharges::Initialize(Simulation::UnitProgression::Id amount_q8) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x2359b10
bool AdjustUnitNWDeferredCharges::Apply(Simulation::UnitProgression::Unit& unit) const {
    unit.EditReligion().ChangeNWDeferredCharges(amount);
    return true;
}

// Linux XP2 RVA 0x2359b30
bool AdjustUnitNWDeferredCharges::Remove(Simulation::UnitProgression::Unit& unit) const {
    unit.EditReligion().ChangeNWDeferredCharges(Simulation::UnitProgression::negate(amount));
    return true;
}

// Linux XP2 RVA 0x2359ee0
bool AdjustUnitOwner::Initialize(const EffectParameters& parameters) {
    const auto* owner = parameters.Owner ? parameters.Owner->TryQueryInterface<IPlayerInterface>() : nullptr;
    if (!owner) return false;
    m_OwnerID = owner->GetPlayerId();
    return true;
}

// Linux XP2 RVA 0x2359f10
bool AdjustUnitOwner::Apply(UnitReference unit) {
    if (!unit) return true;
    auto data = unit->unit_services.lock();
    if (!data || !data->ownership) return false;
    data->ownership->ChangeOwner(unit, int(m_OwnerID), false, false, nullptr);
    return true;
}

// Linux XP2 RVA 0x2359f50
bool AdjustUnitOwner::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x2359f60
bool AdjustUnitOwner::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x235afc0
bool AdjustUnitRelicUponDeath::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    const auto source = args.GetStringValue("RelicSource", "");
    m_eRelicSource = GameCore::RelicSource(source.empty() ? -1 : int(GameCore::Utilities::MakeHash(source.c_str())));
    return true;
}

// Linux XP2 RVA 0x235b0c0
bool AdjustUnitRelicUponDeath::Apply(UnitReference unit) {
    unit->EditReligion().SetRelicUponDeath(int(m_eRelicSource));
    return true;
}

// Linux XP2 RVA 0x235b0e0
bool AdjustUnitRelicUponDeath::Remove(UnitReference unit) {
    unit->EditReligion().SetRelicUponDeath(-1);
    return true;
}

// Linux XP2 RVA 0x2369930
bool GrantAbility::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Ability = GameCore::UnitAbilityTypes(
        args.GetDefinitionIndex("AbilityType", GameCore::Definitions::GetUnitAbilityDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x23699a0
bool GrantAbility::Apply(UnitReference unit) {
    unit->AddAbilityCount(m_Ability);
    return true;
}

// Linux XP2 RVA 0x23699c0
bool GrantAbility::Remove(UnitReference unit) {
    unit->RemoveAbilityCount(m_Ability);
    return true;
}

// Linux XP2 RVA 0x236c7c0
bool GrantPromotion::Initialize(std::span<const Simulation::UnitProgression::Id> indices) {
    promotions.clear();
    promotions.reserve(32);
    for (Simulation::UnitProgression::Id index : indices.first(std::min<std::size_t>(indices.size(), 32))) promotions.push_back(index);
    return true;
}

// Linux XP2 RVA 0x236c890
bool GrantPromotion::Apply(GameCore::Unit::Experience& xp) const {
    for (std::size_t i = 0; i < promotions.size(); ++i) xp.GrantPromotion(promotions[i], true);
    return true;
}

// Linux XP2 RVA 0x236c900
bool GrantPromotion::Remove() const { return false; }

// Linux XP2 RVA 0x236c910
bool GrantPromotion::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x236e960
bool GrantUnitWithExperience::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Experience = GameCore::FixedPoint::AsInt(args.GetNumericValue("Experience", 0));
    m_UnitType = GameCore::UnitTypes(args.GetDefinitionIndex("UnitType", GameCore::Definitions::GetUnitDefinitions(), UINT32_MAX));
    m_UniqueOverride = args.GetBooleanValue("UniqueOverride", false);
    return true;
}

// Linux XP2 RVA 0x236ea50
bool GrantUnitWithExperience::Apply(UnitReference source) {
    if (!source->roster || !source->roster->experience) return false;
    const int type = int(m_UnitType);
    auto& grants = *source->roster;
    const Simulation::UnitProgression::Id owner = source->GetOwner();
    Simulation::UnitProgression::Id build = type;
    if (owner != -1 && m_UniqueOverride) build = grants.players.at(owner).GetBuildUnit(type);
    // The original type lookup does not gate creation or replace a missing override.
    (void)GameCore::Definitions::GetUnitDefinitions().Find(unsigned(type));
    const auto* plot = source->GetPlot(*grants.game.map);
    const auto location = plot ? plot->GetLocation() : Simulation::Initialization::invalid;
    if (!location.IsValid()) return true;
    auto* unit = grants.InitUnit(owner, build, Simulation::PlotCoord::Copy(location));
    if (!unit) return true;
    Simulation::UnitProgression::Id delta = m_Experience;
    if (delta < 0) {
        const Simulation::UnitProgression::Id threshold = grants.GetExperience(*unit).GetExperienceForNextLevel();
        delta = Simulation::UnitProgression::Id(Simulation::UnitProgression::Hash(threshold) - Simulation::UnitProgression::Hash(grants.GetExperience(*unit).GetExperiencePoints()));
    }
    unit->EditExperience().ChangeExperience(delta);
    // InitUnit also signals creation before placement. XP2 dispatches again after XP.
    grants.game.GetSignals().unit_created.Emit(unit, nullptr);
    auto& state = grants.players.at(owner);
    auto* stats = grants.game.players.at(owner).EditStats();
    if (!stats) stats = state.statistics;
    if (!stats) throw std::logic_error("unit grant requires owner statistics");
    const auto& moving = state.movement.units.at(unit->id);
    stats->UnitConstructed({unit->health, unit->type, moving.domain, moving.ranged_combat,
                            moving.bombard_combat, unit->health.ranged_modifier,
                            unit->health.GetBombardStrengthModifier(), unit->levied, unit->military_formation == -1});
    return true;
}

// Linux XP2 RVA 0x236ebb0
bool GrantUnitWithExperience::Remove(UnitReference) { return false; }

// Linux XP2 RVA 0x236ebc0
bool GrantUnitWithExperience::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23a41b0
bool AdjustCorpsArmyModifiedStrength::Initialize(bool is_corps, const std::string& domain_name, Simulation::UnitProgression::Id amount_q8) {
    corps = is_corps;
    domain = Simulation::NameToDomainType(GameCore::Utilities::MakeHash(domain_name.c_str()));
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a42e0
bool AdjustCorpsArmyModifiedStrength::Apply(Simulation::Initialization::GrantPlayer& player) const {
    player.SetModifiedArmyCorpsStrength(domain == 2, corps, amount);
    return true;
}

// Linux XP2 RVA 0x23a4310
bool AdjustCorpsArmyModifiedStrength::Remove(Simulation::Initialization::GrantPlayer& player) const {
    player.SetModifiedArmyCorpsStrength(domain == 2, corps, Simulation::UnitProgression::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d9800
bool ChangeUnitOperationAvailable::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_eOperationType = GameCore::UnitOperationTypes(
        args.GetDefinitionIndex("OperationType", GameCore::Definitions::GetUnitOperationDefinitions(), UINT32_MAX));
    m_bAvailable = args.GetBooleanValue("Available", false);
    return true;
}

// Linux XP2 RVA 0x23d98a0
bool ChangeUnitOperationAvailable::Apply(UnitReference unit) {
    if (!unit->disabled_operations) return false;
    unit->disabled_operations->SetOperationDisabled(int(m_eOperationType), !m_bAvailable);
    return true;
}

// Linux XP2 RVA 0x23d98c0
bool ChangeUnitOperationAvailable::Remove(UnitReference unit) {
    if (!unit->disabled_operations) return false;
    unit->disabled_operations->SetOperationDisabled(int(m_eOperationType), m_bAvailable);
    return true;
}

// Linux XP2 RVA 0x23a4190
const char* AdjustCorpsArmyModifiedStrength::GetTypeName() { return "EFFECT_ADJUST_CORPS_ARMY_MODIFIED_STRENGTH"; }

// Linux XP2 RVA 0x23a41a0
void AdjustCorpsArmyModifiedStrength::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257fe30
void AdjustCorpsArmyModifiedStrength::Construct() {
    /* XP2 assembly
    0x257fe30: push   rbx
    0x257fe31: mov    rbx,rdi
    0x257fe34: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x257fe39: mov    rax,QWORD PTR [rip+0x1591710]        # 3b11550 <vtable for GameEffects::Effects::AdjustCorpsArmyModifiedStrength+0xc0088>
    0x257fe40: add    rax,0x10
    0x257fe44: mov    QWORD PTR [rbx],rax
    0x257fe47: pop    rbx
    0x257fe48: ret
    */
    ::xp2::unimplemented(0x257fe30);
}

// Linux XP2 RVA 0x2349bb0
const char* AdjustCorpsArmyPrereq::GetTypeName() { return "EFFECT_ADJUST_CORPS_ARMY_PREREQ"; }

// Linux XP2 RVA 0x2349bc0
void AdjustCorpsArmyPrereq::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x247fda0
void AdjustCorpsArmyPrereq::Construct() {
    /* XP2 assembly
    0x247fda0: push   rbx
    0x247fda1: mov    rbx,rdi
    0x247fda4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x247fda9: mov    rax,QWORD PTR [rip+0x1688ac8]        # 3b08878 <vtable for GameEffects::Effects::AdjustCorpsArmyPrereq+0xcc4d0>
    0x247fdb0: add    rax,0x10
    0x247fdb4: mov    QWORD PTR [rbx],rax
    0x247fdb7: pop    rbx
    0x247fdb8: ret
    */
    ::xp2::unimplemented(0x247fda0);
}

// Linux XP2 RVA 0x23553f0
const char* AdjustUnitAttackExperienceModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_ATTACK_EXPERIENCE_MODIFIER"; }

// Linux XP2 RVA 0x2355400
void AdjustUnitAttackExperienceModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2355890
const char* AdjustUnitBuildCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_BUILD_CHARGES"; }

// Linux XP2 RVA 0x23558a0
void AdjustUnitBuildCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24b1c00
void AdjustUnitBuildCharges::Construct() {
    /* XP2 assembly
    0x24b1c00: push   rbx
    0x24b1c01: mov    rbx,rdi
    0x24b1c04: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24b1c09: mov    rax,QWORD PTR [rip+0x166d6f8]        # 3b1f308 <vtable for GameEffects::Effects::AdjustUnitBuildCharges+0xdd450>
    0x24b1c10: add    rax,0x10
    0x24b1c14: mov    QWORD PTR [rbx],rax
    0x24b1c17: xorps  xmm0,xmm0
    0x24b1c1a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24b1c1e: pop    rbx
    0x24b1c1f: ret
    */
    ::xp2::unimplemented(0x24b1c00);
}

// Linux XP2 RVA 0x2357490
const char* AdjustUnitExperienceLevel::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXPERIENCE_LEVEL"; }

// Linux XP2 RVA 0x23574a0
void AdjustUnitExperienceLevel::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23575a0
const char* AdjustUnitExperienceModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_EXPERIENCE_MODIFIER"; }

// Linux XP2 RVA 0x23575b0
void AdjustUnitExperienceModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23596e0
const char* AdjustUnitMilitaryFormation::GetTypeName() { return "EFFECT_ADJUST_UNIT_MILITARY_FORMATION"; }

// Linux XP2 RVA 0x23596f0
void AdjustUnitMilitaryFormation::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2359a70
const char* AdjustUnitNWDeferredCharges::GetTypeName() { return "EFFECT_ADJUST_UNIT_NATURAL_WONDER_DEFERRED_CHARGES"; }

// Linux XP2 RVA 0x2359a80
void AdjustUnitNWDeferredCharges::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24c2900
void AdjustUnitNWDeferredCharges::Construct() {
    /* XP2 assembly
    0x24c2900: push   rbx
    0x24c2901: mov    rbx,rdi
    0x24c2904: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24c2909: mov    rax,QWORD PTR [rip+0x1656180]        # 3b18a90 <vtable for GameEffects::Effects::AdjustUnitNWDeferredCharges+0xd4c98>
    0x24c2910: add    rax,0x10
    0x24c2914: mov    QWORD PTR [rbx],rax
    0x24c2917: xorps  xmm0,xmm0
    0x24c291a: movups XMMWORD PTR [rbx+0x10],xmm0
    0x24c291e: pop    rbx
    0x24c291f: ret
    */
    ::xp2::unimplemented(0x24c2900);
}

// Linux XP2 RVA 0x2359ec0
const char* AdjustUnitOwner::GetTypeName() { return "EFFECT_ADJUST_UNIT_OWNER"; }

// Linux XP2 RVA 0x2359ed0
void AdjustUnitOwner::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x235afa0
const char* AdjustUnitRelicUponDeath::GetTypeName() { return "EFFECT_ADJUST_UNIT_RELIC_UPON_DEATH"; }

// Linux XP2 RVA 0x235afb0
void AdjustUnitRelicUponDeath::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d97e0
const char* ChangeUnitOperationAvailable::GetTypeName() { return "EFFECT_CHANGE_UNIT_OPERATION_AVAILABILITY"; }

// Linux XP2 RVA 0x23d97f0
void ChangeUnitOperationAvailable::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2369910
const char* GrantAbility::GetTypeName() { return "EFFECT_GRANT_ABILITY"; }

// Linux XP2 RVA 0x2369920
void GrantAbility::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x236c770
const char* GrantPromotion::GetTypeName() { return "EFFECT_GRANT_PROMOTION"; }

// Linux XP2 RVA 0x236c780
void GrantPromotion::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("PromotionType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNITPROMOTION")
        .IsRequired();
}

// XP2 pending 0x24ecd10
void GrantPromotion::Construct() {
    /* XP2 assembly
    0x24ecd10: push   r14
    0x24ecd12: push   rbx
    0x24ecd13: push   rax
    0x24ecd14: mov    rbx,rdi
    0x24ecd17: call   1e04b20 <GameEffects::Effects::UnitEffect::UnitEffect()@plt>
    0x24ecd1c: mov    rax,QWORD PTR [rip+0x1631eb5]        # 3b1ebd8 <vtable for GameEffects::Effects::GrantPromotion+0xd5c90>
    0x24ecd23: add    rax,0x10
    0x24ecd27: mov    QWORD PTR [rbx],rax
    0x24ecd2a: lea    rdi,[rbx+0x8]
    0x24ecd2e: call   1eef2a0 <Types::Vector<GameCore::UnitPromotionTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24ecd33: add    rsp,0x8
    0x24ecd37: pop    rbx
    0x24ecd38: pop    r14
    0x24ecd3a: ret
    0x24ecd3b: mov    r14,rax
    0x24ecd3e: mov    rdi,rbx
    0x24ecd41: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24ecd46: mov    rdi,r14
    0x24ecd49: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x24ecd10);
}

// Linux XP2 RVA 0x236e8b0
const char* GrantUnitWithExperience::GetTypeName() { return "EFFECT_GRANT_UNIT_WITH_EXPERIENCE"; }

// Linux XP2 RVA 0x236e8c0
void GrantUnitWithExperience::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Experience")
        .ArgumentType("int")
        .IsRequired();
    info.Argument("UnitType")
        .ArgumentType("database")
        .DatabaseKind("KIND_UNIT")
        .IsRequired();
    info.Argument("UniqueOverride")
        .Description("Whether or not to override with unique units")
        .ArgumentType("bool")
        .DefaultValue("False");
}

// Linux XP2 RVA 0x235a860
bool AdjustUnitPromoteNoFinishMoves::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_NoFinishMoves = args.GetBooleanValue("NoFinishMoves", false);
    return true;
}

// Linux XP2 RVA 0x235a8c0
bool AdjustUnitPromoteNoFinishMoves::Apply(UnitReference unit) {
    if (!unit->roster || !unit->roster->experience) return false;
    unit->EditExperience().ChangePromoteNoFinishMoves(m_NoFinishMoves ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x235a8f0
bool AdjustUnitPromoteNoFinishMoves::Remove(UnitReference unit) {
    if (!unit->roster || !unit->roster->experience) return false;
    unit->EditExperience().ChangePromoteNoFinishMoves(m_NoFinishMoves ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x235a920
bool AdjustUnitPromoteNoFinishMoves::SupportsRemove() const { return true; }

// Linux XP2 RVA 0x235a840
const char* AdjustUnitPromoteNoFinishMoves::GetTypeName() { return "EFFECT_ADJUST_UNIT_PROMOTE_NO_FINISH_MOVES"; }

// Linux XP2 RVA 0x235a850
void AdjustUnitPromoteNoFinishMoves::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d5f10
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iCostDiscount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d5f90
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Apply(PlayerReference player) {
    player->EditUnits()->ChangeUpgradeCostModifier(m_iCostDiscount);
    return true;
}

// Linux XP2 RVA 0x23d5fb0
bool AdjustPlayerUnitUpgradeResourceCostDiscount::Remove(PlayerReference player) {
    player->EditUnits()->ChangeUpgradeCostModifier(static_cast<int>(0u - m_iCostDiscount));
    return true;
}

// Linux XP2 RVA 0x23d5ea0
const char* AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeName() { return "EFFECT_ADJUST_PLAYER_UNIT_UPGRADE_RESOURCE_COST_DISCOUNT"; }

// Linux XP2 RVA 0x23d5eb0
void AdjustPlayerUnitUpgradeResourceCostDiscount::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerUnitUpgradeResourceCostDiscount");
    info.SubjectInterface<GameEffects::IUnitInterface>();
    info.Description("Game Effect for adjusting the strategic resource cost for unit upgrades");
    info.Argument("Amount")
        .Description("The integer percent value of discount on strategic resources required for unit upgrades")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

} // namespace GameEffects::Effects
