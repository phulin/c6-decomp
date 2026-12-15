#include "GameEffects/Effects/Governors.hpp"
#include "GameCore/Utilities/MakeHash.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definition/GovernorPromotion.hpp"
#include "GameCore/Definition/ReferenceIndices.hpp"
#include "GameCore/Definition/References.hpp"
#include "GameCore/City/Gold.hpp"
#include "RecycledIDContainer.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameEffects/Objects/Governor.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence/EnvoyOrders.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include <algorithm>
#include <limits>
#include <stdexcept>
#include <type_traits>

namespace Simulation {
namespace {
using Int = std::int32_t;

Int negate(Int value) {
    return static_cast<Int>(-static_cast<std::int64_t>(value));
}

Int subtract(Int a, Int b) {
    return static_cast<Int>(static_cast<std::int64_t>(a) - b);
}

Int negative(Int n) { return Int(0u - std::uint32_t(n)); }
} // namespace
}

namespace Simulation::Governors {
namespace {
Int negate(Int a) { return static_cast<Int>(0u - static_cast<std::uint32_t>(a)); }
}
}

namespace Simulation::Governors {

namespace {

void pressure_change(const GameEffects::Effects::AdjustGovernorIdentityPressure& effect, GameCore::Player::Governors& m, GameCore::Governor::Instance& g, Int amount) {
    if (effect.domestic) {
        if (effect.once_per_city) g.EditIdentityPressureDomesticOncePerCity(m, amount);
        else g.EditIdentityPressureDomestic(m, amount);
    } else if (effect.foreign) {
        if (effect.once_per_city) g.EditIdentityPressureForeignOncePerCity(m, amount);
        else g.EditIdentityPressureForeign(m, amount);
    }
}

} // namespace
}

namespace Simulation::Governors {

namespace {

std::optional<Int> recipient(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) {
    const auto* city = g.EditAssignedCity(m);
    if (!city) return {};
    if (!m.envoys) throw std::logic_error("governor influence effect needs EnvoyOrders");
    const auto owner = city->identity.owner;
    if (!Influence::CanReceiveInfluenceFrom(m.envoys->Target(owner, g.GetOwner()), g.GetOwner()))
        return {};
    return owner;
}

} // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5250
bool AdjustGovernorIdentityPressure::Initialize(std::optional<Simulation::Governors::Int> amount_q8,
        std::optional<bool> domestic_cities, std::optional<bool> foreign_cities, std::optional<bool> once) {
    amount = amount_q8.value_or(0) >> 8;
    domestic = domestic_cities.value_or(false);
    foreign = foreign_cities.value_or(false);
    once_per_city = once.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a5350
bool AdjustGovernorIdentityPressure::Apply(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    Simulation::Governors::pressure_change(*this, m, g, amount);
    return true;
}

// Linux XP2 RVA 0x23a53b0
bool AdjustGovernorIdentityPressure::Remove(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    Simulation::Governors::pressure_change(*this, m, g, Simulation::Governors::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23ade40
bool GovernorAdjustIdentityPerTitle::Initialize(std::optional<Simulation::Governors::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23adec0
bool GovernorAdjustIdentityPerTitle::Apply(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    g.ChangeIdentityPerTitle(m, amount);
    return true;
}

// Linux XP2 RVA 0x23adee0
bool GovernorAdjustIdentityPerTitle::Remove(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    g.ChangeIdentityPerTitle(m, Simulation::Governors::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d1b10
bool AdjustIgnoreIdentityPressure::Initialize(std::optional<bool> ignore) {
    enabled = ignore.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23d1b70
bool AdjustIgnoreIdentityPressure::Apply(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    g.ChangeIgnoreIdentityPressure(m, enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d1ba0
bool AdjustIgnoreIdentityPressure::Remove(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    g.ChangeIgnoreIdentityPressure(m, enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d0d90
bool AdjustGovernorAlliancePoints::Initialize(std::optional<Simulation::Governors::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0e10
bool AdjustGovernorAlliancePoints::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& g) const {
    g.ChangeAlliancePoints(amount);
    return true;
}

// Linux XP2 RVA 0x23d0e30
bool AdjustGovernorAlliancePoints::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& g) const {
    g.ChangeAlliancePoints(Simulation::Governors::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d0e70
bool AdjustGovernorGrievenceScore::Initialize(std::optional<Simulation::Governors::Int> score_q8, std::optional<Simulation::Governors::Int> turns_q8) {
    score = score_q8.value_or(0) >> 8;
    turns = turns_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0f40
bool AdjustGovernorGrievenceScore::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& g) const {
    g.AddModifiedGrievancePoints(score, turns);
    return true;
}

// Linux XP2 RVA 0x23d0f60
bool AdjustGovernorGrievenceScore::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& g) const {
    g.RemoveModifiedGrievancePoints(score, turns);
    return true;
}

// Linux XP2 RVA 0x23d61f0
bool AdjustPreventStructuralDamage::Initialize(std::optional<bool> value) {
    prevent = value.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23d6250
bool AdjustPreventStructuralDamage::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& g) const {
    g.ChangePreventStructuralDamage(prevent ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d6280
bool AdjustPreventStructuralDamage::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& g) const {
    g.ChangePreventStructuralDamage(prevent ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23a76e0
bool AdjustPlayerGovernorPoints::Initialize(std::optional<Simulation::Governors::Int> delta_q8) {
    amount = delta_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23a7760
bool AdjustPlayerGovernorPoints::Apply(GameCore::Player::Governors& m) const {
    m.ChangeGovernorPoints(amount);
    return true;
}

// Linux XP2 RVA 0x23a7780
bool AdjustPlayerGovernorPoints::Remove(GameCore::Player::Governors& m) const {
    m.ChangeGovernorPoints(Simulation::Governors::negate(amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a3ee0
bool AdjustCityYieldModifierPerGovernorTitle::Initialize(std::optional<Simulation::Governors::Int> yield_type,
                                                         std::optional<Simulation::Governors::Int> amount) {
    yield = yield_type.value_or(-1);
    amount_q8 = static_cast<Simulation::Governors::Int>(static_cast<Simulation::Governors::Hash>(amount.value_or(0) >> 8) << 8);
    return true;
}

// Linux XP2 RVA 0x23a3fb0
bool AdjustCityYieldModifierPerGovernorTitle::Apply(GameCore::Player::Governors& m, Simulation::Governors::Site& site) const {
    site.ChangeYieldModifierPerGovernorTitle(m, yield, amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a3ff0
bool AdjustCityYieldModifierPerGovernorTitle::Remove(GameCore::Player::Governors& m, Simulation::Governors::Site& site) const {
    site.ChangeYieldModifierPerGovernorTitle(m, yield, Simulation::Governors::negate(amount_q8));
    return true;
}

// Linux XP2 RVA 0x23a29c0
bool AdjustCityAmenitiesFromGovernors::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a2a40
bool AdjustCityAmenitiesFromGovernors::Apply(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromGovernors(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a2a60
bool AdjustCityAmenitiesFromGovernors::Remove(CityReference city) {
    city->EditGrowth().sources.amenities.ChangeAmenitiesFromGovernors(Simulation::Governors::negate(m_Amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23adb00
bool GovernorAdjustCityTokensGranted::Initialize(std::optional<Simulation::Governors::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23adb80
bool GovernorAdjustCityTokensGranted::Apply(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    if (auto city = Simulation::Governors::recipient(m, g))
        m.envoys->ChangeVirtualTokensReceived(*city, g.GetOwner(), amount);
    return true;
}

// Linux XP2 RVA 0x23adc00
bool GovernorAdjustCityTokensGranted::Remove(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    if (auto city = Simulation::Governors::recipient(m, g))
        m.envoys->ChangeVirtualTokensReceived(*city, g.GetOwner(), Simulation::Governors::negate(amount));
    return true;
}

// Linux XP2 RVA 0x23adca0
bool GovernorAdjustCityTokensGrantedModifier::Initialize(std::optional<Simulation::Governors::Int> percent_q8) {
    percent = percent_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23add20
bool GovernorAdjustCityTokensGrantedModifier::Apply(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    if (auto city = Simulation::Governors::recipient(m, g))
        m.envoys->ChangeTokensReceivedModifier(*city, g.GetOwner(), percent);
    return true;
}

// Linux XP2 RVA 0x23adda0
bool GovernorAdjustCityTokensGrantedModifier::Remove(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    if (auto city = Simulation::Governors::recipient(m, g))
        m.envoys->ChangeTokensReceivedModifier(*city, g.GetOwner(), Simulation::Governors::negate(percent));
    return true;
}

// Linux XP2 RVA 0x23ad9f0
bool GovernorAdjustCityCopyLuxuriesForImport::Initialize() { return true; }

// Linux XP2 RVA 0x23ada00
bool GovernorAdjustCityCopyLuxuriesForImport::Apply(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    if (auto city = Simulation::Governors::recipient(m, g))
        m.envoys->IncrementCopyLuxuriesCount(*city, g.GetOwner());
    return true;
}

// Linux XP2 RVA 0x23ada70
bool GovernorAdjustCityCopyLuxuriesForImport::Remove(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    if (auto city = Simulation::Governors::recipient(m, g))
        m.envoys->DecrementCopyLuxuriesCount(*city, g.GetOwner());
    return true;
}

// Linux XP2 RVA 0x23dca60
bool GovernorAdjustCityCopyStrategicsForImport::Initialize() { return true; }

// Linux XP2 RVA 0x23dca70
bool GovernorAdjustCityCopyStrategicsForImport::Apply(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    if (auto city = Simulation::Governors::recipient(m, g))
        m.envoys->IncrementCopyStrategicsCount(*city, g.GetOwner());
    return true;
}

// Linux XP2 RVA 0x23dcae0
bool GovernorAdjustCityCopyStrategicsForImport::Remove(GameCore::Player::Governors& m, GameCore::Governor::Instance& g) const {
    if (auto city = Simulation::Governors::recipient(m, g))
        m.envoys->DecrementCopyStrategicsCount(*city, g.GetOwner());
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce440
const char* AdjustCanFaithPurchaseDistricts::GetTypeName() { return "EFFECT_ADJUST_CAN_FAITH_PURCHASE_DISTRICTS"; }

// Linux XP2 RVA 0x23ce450
void AdjustCanFaithPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e84a0
void AdjustCanFaithPurchaseDistricts::Construct() {
    /* XP2 assembly
    0x25e84a0: push   rbx
    0x25e84a1: mov    rbx,rdi
    0x25e84a4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25e84a9: mov    rax,QWORD PTR [rip+0x15248e8]        # 3b0cd98 <vtable for GameEffects::Effects::AdjustCanFaithPurchaseDistricts+0xb46d0>
    0x25e84b0: add    rax,0x10
    0x25e84b4: mov    QWORD PTR [rbx],rax
    0x25e84b7: pop    rbx
    0x25e84b8: ret
    */
    ::xp2::unimplemented(0x25e84a0);
}

// Linux XP2 RVA 0x23ce520
const char* AdjustChangeResourcePowerProvidedGovernor::GetTypeName() { return "EFFECT_ADJUST_RESOURCE_POWER_PROVIDED_GOVERNOR"; }

// Linux XP2 RVA 0x23ce530
void AdjustChangeResourcePowerProvidedGovernor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25e8a00
void AdjustChangeResourcePowerProvidedGovernor::Construct() {
    /* XP2 assembly
    0x25e8a00: push   rbx
    0x25e8a01: mov    rbx,rdi
    0x25e8a04: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25e8a09: mov    rax,QWORD PTR [rip+0x152c8f0]        # 3b15300 <vtable for GameEffects::Effects::AdjustChangeResourcePowerProvidedGovernor+0xbcb98>
    0x25e8a10: add    rax,0x10
    0x25e8a14: mov    QWORD PTR [rbx],rax
    0x25e8a17: pop    rbx
    0x25e8a18: ret
    */
    ::xp2::unimplemented(0x25e8a00);
}

// Linux XP2 RVA 0x23a29a0
const char* AdjustCityAmenitiesFromGovernors::GetTypeName() { return "EFFECT_ADJUST_CITY_AMENITIES_FROM_GOVERNORS"; }

// Linux XP2 RVA 0x23a29b0
void AdjustCityAmenitiesFromGovernors::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a2ba0
const char* AdjustCityCanPurchaseDistricts::GetTypeName() { return "EFFECT_ADJUST_CITY_CAN_PURCHASE_DISTRICTS"; }

// Linux XP2 RVA 0x23a2bb0
void AdjustCityCanPurchaseDistricts::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2578cd0
void AdjustCityCanPurchaseDistricts::Construct() {
    /* XP2 assembly
    0x2578cd0: push   rbx
    0x2578cd1: mov    rbx,rdi
    0x2578cd4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2578cd9: mov    rax,QWORD PTR [rip+0x15a1ba8]        # 3b1a888 <vtable for GameEffects::Effects::AdjustCityCanPurchaseDistricts+0xca0d0>
    0x2578ce0: add    rax,0x10
    0x2578ce4: mov    QWORD PTR [rbx],rax
    0x2578ce7: pop    rbx
    0x2578ce8: ret
    */
    ::xp2::unimplemented(0x2578cd0);
}

// Linux XP2 RVA 0x23a3ec0
const char* AdjustCityYieldModifierPerGovernorTitle::GetTypeName() { return "EFFECT_ADJUST_CITY_YIELD_MODIFIER_PER_GOVERNOR_TITLE"; }

// Linux XP2 RVA 0x23a3ed0
void AdjustCityYieldModifierPerGovernorTitle::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x257f360
void AdjustCityYieldModifierPerGovernorTitle::Construct() {
    /* XP2 assembly
    0x257f360: push   rbx
    0x257f361: mov    rbx,rdi
    0x257f364: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x257f369: mov    rax,QWORD PTR [rip+0x15a13b0]        # 3b20720 <vtable for GameEffects::Effects::AdjustCityYieldModifierPerGovernorTitle+0xcf398>
    0x257f370: add    rax,0x10
    0x257f374: mov    QWORD PTR [rbx],rax
    0x257f377: add    rbx,0xc
    0x257f37b: mov    rdi,rbx
    0x257f37e: pop    rbx
    0x257f37f: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    ::xp2::unimplemented(0x257f360);
}

// Linux XP2 RVA 0x23d02e0
const char* AdjustExtraHealGovernor::GetTypeName() { return "EFFECT_ADJUST_EXTRA_HEAL_GOVERNOR"; }

// Linux XP2 RVA 0x23d02f0
void AdjustExtraHealGovernor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f2040
void AdjustExtraHealGovernor::Construct() {
    /* XP2 assembly
    0x25f2040: push   rbx
    0x25f2041: mov    rbx,rdi
    0x25f2044: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f2049: mov    rax,QWORD PTR [rip+0x152adb8]        # 3b1ce08 <vtable for GameEffects::Effects::AdjustExtraHealGovernor+0xc3540>
    0x25f2050: add    rax,0x10
    0x25f2054: mov    QWORD PTR [rbx],rax
    0x25f2057: pop    rbx
    0x25f2058: ret
    */
    ::xp2::unimplemented(0x25f2040);
}

// Linux XP2 RVA 0x23d03c0
const char* AdjustFeatureNoImprovementAppealGovernor::GetTypeName() { return "EFFECT_ADJUST_FEATURE_NO_IMPROVEMENT_APPEAL_GOVERNOR"; }

// Linux XP2 RVA 0x23d03d0
void AdjustFeatureNoImprovementAppealGovernor::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f25a0
void AdjustFeatureNoImprovementAppealGovernor::Construct() {
    /* XP2 assembly
    0x25f25a0: push   rbx
    0x25f25a1: mov    rbx,rdi
    0x25f25a4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f25a9: mov    rax,QWORD PTR [rip+0x152d568]        # 3b1fb18 <vtable for GameEffects::Effects::AdjustFeatureNoImprovementAppealGovernor+0xc61b0>
    0x25f25b0: add    rax,0x10
    0x25f25b4: mov    QWORD PTR [rbx],rax
    0x25f25b7: pop    rbx
    0x25f25b8: ret
    */
    ::xp2::unimplemented(0x25f25a0);
}

// Linux XP2 RVA 0x23d0d70
const char* AdjustGovernorAlliancePoints::GetTypeName() { return "EFFECT_ADJUST_GOVERNOR_ALLIANCE_POINTS"; }

// Linux XP2 RVA 0x23d0d80
void AdjustGovernorAlliancePoints::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f42f0
void AdjustGovernorAlliancePoints::Construct() {
    /* XP2 assembly
    0x25f42f0: push   rbx
    0x25f42f1: mov    rbx,rdi
    0x25f42f4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f42f9: mov    rax,QWORD PTR [rip+0x1527590]        # 3b1b890 <vtable for GameEffects::Effects::AdjustGovernorAlliancePoints+0xc1c08>
    0x25f4300: add    rax,0x10
    0x25f4304: mov    QWORD PTR [rbx],rax
    0x25f4307: pop    rbx
    0x25f4308: ret
    */
    ::xp2::unimplemented(0x25f42f0);
}

// Linux XP2 RVA 0x23d0e50
const char* AdjustGovernorGrievenceScore::GetTypeName() { return "EFFECT_ADJUST_GOVERNOR_GRIEVENCE_SCORE"; }

// Linux XP2 RVA 0x23d0e60
void AdjustGovernorGrievenceScore::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f4850
void AdjustGovernorGrievenceScore::Construct() {
    /* XP2 assembly
    0x25f4850: push   rbx
    0x25f4851: mov    rbx,rdi
    0x25f4854: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f4859: mov    rax,QWORD PTR [rip+0x15190d0]        # 3b0d930 <vtable for GameEffects::Effects::AdjustGovernorGrievenceScore+0xb3c08>
    0x25f4860: add    rax,0x10
    0x25f4864: mov    QWORD PTR [rbx],rax
    0x25f4867: pop    rbx
    0x25f4868: ret
    */
    ::xp2::unimplemented(0x25f4850);
}

// Linux XP2 RVA 0x23a5120
const char* AdjustGovernorIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_GOVERNOR_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23a5130
void AdjustGovernorIdentityPressure::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustGovernorIdentityPressure");
    info.SubjectInterface<GameEffects::IGovernorInterface>();
    info.Description("Game Effect for adjusting the external domestic and foreign identity pressure strengths of a Governor.");
    info.Argument("Amount")
        .Description("The delta amount of pressure to modify the strength.")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("DomesticCities")
        .Description("If true, the effect will apply the value to the Governor's external domestic pressure.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("ForeignCities")
        .Description("If true, the effect will apply the value to the Governor's external foreign pressure.")
        .ArgumentType("bool")
        .DefaultValue("false");
    info.Argument("ForeignCities")
        .Description("If true, the effect will apply only once per")
        .ArgumentType("bool")
        .DefaultValue("false");
}

// XP2 pending 0x25834d0
void AdjustGovernorIdentityPressure::Construct() {
    /* XP2 assembly
    0x25834d0: push   rbx
    0x25834d1: mov    rbx,rdi
    0x25834d4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25834d9: mov    rax,QWORD PTR [rip+0x158aae8]        # 3b0dfc8 <vtable for GameEffects::Effects::AdjustGovernorIdentityPressure+0xbc4d0>
    0x25834e0: add    rax,0x10
    0x25834e4: mov    QWORD PTR [rbx],rax
    0x25834e7: pop    rbx
    0x25834e8: ret
    */
    ::xp2::unimplemented(0x25834d0);
}

// Linux XP2 RVA 0x23d1af0
const char* AdjustIgnoreIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_IGNORE_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23d1b00
void AdjustIgnoreIdentityPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f73d0
void AdjustIgnoreIdentityPressure::Construct() {
    /* XP2 assembly
    0x25f73d0: push   rbx
    0x25f73d1: mov    rbx,rdi
    0x25f73d4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25f73d9: mov    rax,QWORD PTR [rip+0x15260e8]        # 3b1d4c8 <vtable for GameEffects::Effects::AdjustIgnoreIdentityPressure+0xc32a0>
    0x25f73e0: add    rax,0x10
    0x25f73e4: mov    QWORD PTR [rbx],rax
    0x25f73e7: pop    rbx
    0x25f73e8: ret
    */
    ::xp2::unimplemented(0x25f73d0);
}

// Linux XP2 RVA 0x23a76c0
const char* AdjustPlayerGovernorPoints::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GOVERNOR_POINTS"; }

// Linux XP2 RVA 0x23a76d0
void AdjustPlayerGovernorPoints::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x258e110
void AdjustPlayerGovernorPoints::Construct() {
    /* XP2 assembly
    0x258e110: push   rbx
    0x258e111: mov    rbx,rdi
    0x258e114: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x258e119: mov    rax,QWORD PTR [rip+0x158a3f8]        # 3b18518 <vtable for GameEffects::Effects::AdjustPlayerGovernorPoints+0xc5600>
    0x258e120: add    rax,0x10
    0x258e124: mov    QWORD PTR [rbx],rax
    0x258e127: pop    rbx
    0x258e128: ret
    */
    ::xp2::unimplemented(0x258e110);
}

// Linux XP2 RVA 0x23d61d0
const char* AdjustPreventStructuralDamage::GetTypeName() { return "EFFECT_ADJUST_PREVENT_STRUCTURAL_DAMAGE"; }

// Linux XP2 RVA 0x23d61e0
void AdjustPreventStructuralDamage::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2609760
void AdjustPreventStructuralDamage::Construct() {
    /* XP2 assembly
    0x2609760: push   rbx
    0x2609761: mov    rbx,rdi
    0x2609764: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x2609769: mov    rax,QWORD PTR [rip+0x1507f48]        # 3b116b8 <vtable for GameEffects::Effects::AdjustPreventStructuralDamage+0xb52b0>
    0x2609770: add    rax,0x10
    0x2609774: mov    QWORD PTR [rbx],rax
    0x2609777: pop    rbx
    0x2609778: ret
    */
    ::xp2::unimplemented(0x2609760);
}

// Linux XP2 RVA 0x23ad9d0
const char* GovernorAdjustCityCopyLuxuriesForImport::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_COPY_LUXURIES_FOR_IMPORT"; }

// Linux XP2 RVA 0x23ad9e0
void GovernorAdjustCityCopyLuxuriesForImport::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x259f430
void GovernorAdjustCityCopyLuxuriesForImport::Construct() {
    /* XP2 assembly
    0x259f430: push   rbx
    0x259f431: mov    rbx,rdi
    0x259f434: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x259f439: mov    rax,QWORD PTR [rip+0x156fa40]        # 3b0ee80 <vtable for GameEffects::Effects::GovernorAdjustCityCopyLuxuriesForImport+0xb9ec8>
    0x259f440: add    rax,0x10
    0x259f444: mov    QWORD PTR [rbx],rax
    0x259f447: pop    rbx
    0x259f448: ret
    */
    ::xp2::unimplemented(0x259f430);
}

// Linux XP2 RVA 0x23dca40
const char* GovernorAdjustCityCopyStrategicsForImport::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_COPY_STRATEGICS_FOR_IMPORT"; }

// Linux XP2 RVA 0x23dca50
void GovernorAdjustCityCopyStrategicsForImport::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x261e500
void GovernorAdjustCityCopyStrategicsForImport::Construct() {
    /* XP2 assembly
    0x261e500: push   rbx
    0x261e501: mov    rbx,rdi
    0x261e504: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x261e509: mov    rax,QWORD PTR [rip+0x1500e50]        # 3b1f360 <vtable for GameEffects::Effects::GovernorAdjustCityCopyStrategicsForImport+0xc07c8>
    0x261e510: add    rax,0x10
    0x261e514: mov    QWORD PTR [rbx],rax
    0x261e517: pop    rbx
    0x261e518: ret
    */
    ::xp2::unimplemented(0x261e500);
}

// Linux XP2 RVA 0x23adae0
const char* GovernorAdjustCityTokensGranted::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED"; }

// Linux XP2 RVA 0x23adaf0
void GovernorAdjustCityTokensGranted::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x259f990
void GovernorAdjustCityTokensGranted::Construct() {
    /* XP2 assembly
    0x259f990: push   rbx
    0x259f991: mov    rbx,rdi
    0x259f994: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x259f999: mov    rax,QWORD PTR [rip+0x157c1d0]        # 3b1bb70 <vtable for GameEffects::Effects::GovernorAdjustCityTokensGranted+0xc6b18>
    0x259f9a0: add    rax,0x10
    0x259f9a4: mov    QWORD PTR [rbx],rax
    0x259f9a7: pop    rbx
    0x259f9a8: ret
    */
    ::xp2::unimplemented(0x259f990);
}

// Linux XP2 RVA 0x23adc80
const char* GovernorAdjustCityTokensGrantedModifier::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_CITY_TOKENS_GRANTED_MODIFIER"; }

// Linux XP2 RVA 0x23adc90
void GovernorAdjustCityTokensGrantedModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x259fef0
void GovernorAdjustCityTokensGrantedModifier::Construct() {
    /* XP2 assembly
    0x259fef0: push   rbx
    0x259fef1: mov    rbx,rdi
    0x259fef4: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x259fef9: mov    rax,QWORD PTR [rip+0x1577618]        # 3b17518 <vtable for GameEffects::Effects::GovernorAdjustCityTokensGrantedModifier+0xc2420>
    0x259ff00: add    rax,0x10
    0x259ff04: mov    QWORD PTR [rbx],rax
    0x259ff07: pop    rbx
    0x259ff08: ret
    */
    ::xp2::unimplemented(0x259fef0);
}

// Linux XP2 RVA 0x23ade20
const char* GovernorAdjustIdentityPerTitle::GetTypeName() { return "EFFECT_GOVERNOR_ADJUST_IDENITITY_PER_TITLE"; }

// Linux XP2 RVA 0x23ade30
void GovernorAdjustIdentityPerTitle::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25a0450
void GovernorAdjustIdentityPerTitle::Construct() {
    /* XP2 assembly
    0x25a0450: push   rbx
    0x25a0451: mov    rbx,rdi
    0x25a0454: call   1f7ee20 <GameEffects::Effects::GovernorEffect::GovernorEffect()@plt>
    0x25a0459: mov    rax,QWORD PTR [rip+0x157c228]        # 3b1c688 <vtable for GameEffects::Effects::GovernorAdjustIdentityPerTitle+0xc74f0>
    0x25a0460: add    rax,0x10
    0x25a0464: mov    QWORD PTR [rbx],rax
    0x25a0467: pop    rbx
    0x25a0468: ret
    */
    ::xp2::unimplemented(0x25a0450);
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d0300
bool AdjustExtraHealGovernor::Initialize(std::optional<Simulation::Governors::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0380
bool AdjustExtraHealGovernor::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeExtraHeal(amount);
    return true;
}

// Linux XP2 RVA 0x23d03a0
bool AdjustExtraHealGovernor::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeExtraHeal(Simulation::negate(amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce540
bool AdjustChangeResourcePowerProvidedGovernor::Initialize(std::optional<Simulation::Governors::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23ce5c0
bool AdjustChangeResourcePowerProvidedGovernor::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeResourcePowerProvidedChange(amount);
    return true;
}

// Linux XP2 RVA 0x23ce5e0
bool AdjustChangeResourcePowerProvidedGovernor::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeResourcePowerProvidedChange(Simulation::subtract(0, amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a2bc0
bool AdjustCityCanPurchaseDistricts::Initialize(std::optional<bool> can_purchase) {
    enabled = can_purchase.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23a2c20
bool AdjustCityCanPurchaseDistricts::Apply(GameCore::Player::Governors&, Simulation::Governors::Site& site) const {
    if (!site.purchase) throw std::logic_error("district purchase effect needs city purchase binding");
    site.purchase->SetCanPurchaseDistricts(enabled);
    return true;
}

// Linux XP2 RVA 0x23a2c40
bool AdjustCityCanPurchaseDistricts::Remove(GameCore::Player::Governors&, Simulation::Governors::Site& site) const {
    if (!site.purchase) throw std::logic_error("district purchase effect needs city purchase binding");
    site.purchase->SetCanPurchaseDistricts(!enabled);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23ce460
bool AdjustCanFaithPurchaseDistricts::Initialize(std::optional<bool> can_purchase) {
    enabled = can_purchase.value_or(false);
    return true;
}

// Linux XP2 RVA 0x23ce4c0
bool AdjustCanFaithPurchaseDistricts::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeFaithPurchaseDistricts(enabled ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23ce4f0
bool AdjustCanFaithPurchaseDistricts::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeFaithPurchaseDistricts(enabled ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d03e0
bool AdjustFeatureNoImprovementAppealGovernor::Initialize(std::optional<Simulation::Governors::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0460
bool AdjustFeatureNoImprovementAppealGovernor::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeFeatureNoImprovementAppealModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d0480
bool AdjustFeatureNoImprovementAppealGovernor::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeFeatureNoImprovementAppealModifier(Simulation::negative(amount));
    return true;
}

} // namespace GameEffects::Effects
