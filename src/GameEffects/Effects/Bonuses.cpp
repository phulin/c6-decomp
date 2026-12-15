#include "GameEffects/Effects/Bonuses.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/District/Pillage.hpp"
#include <algorithm>

namespace Simulation::PlayerEffects {
namespace {

Id negative(Id amount) { return static_cast<Id>(0u - amount); }

Id pillage_amount(Id amount_q8) {
    const auto amount = AsInt(amount_q8);
    return amount > 9 ? amount : static_cast<Id>(100u * amount - 100u);
}

} // namespace
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234c2b0
bool AdjustFlatBonus::Initialize(Simulation::PlayerEffects::Id amount_q8, const std::string& bonus_type) {
    amount = Simulation::PlayerEffects::AsInt(amount_q8);
    bonus = GameCore::Utilities::MakeHash(bonus_type.c_str());
    return true;
}

// Linux XP2 RVA 0x234c3a0
bool AdjustFlatBonus::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeFlatBonus(bonus, amount);
    return true;
}

// Linux XP2 RVA 0x234c3c0
bool AdjustFlatBonus::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeFlatBonus(bonus, Simulation::PlayerEffects::negative(amount));
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x234e2a0
bool AdjustPlayerCityTiles::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x234e320
bool AdjustPlayerCityTiles::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeNumberOfModifiedCityTiles(amount);
    return true;
}

// Linux XP2 RVA 0x234e340
bool AdjustPlayerCityTiles::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeNumberOfModifiedCityTiles(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23a96e0
bool AdjustUnitPillageDistrictModifier::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    context = args.context;
    amount = Simulation::PlayerEffects::pillage_amount(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a97c0
bool AdjustUnitPillageDistrictModifier::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangePillageDistrictModifiers(amount);
    return true;
}

// Linux XP2 RVA 0x23a97e0
bool AdjustUnitPillageDistrictModifier::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangePillageDistrictModifiers(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23a9820
bool AdjustUnitPillageImprovementModifier::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::pillage_amount(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23a98b0
bool AdjustUnitPillageImprovementModifier::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangePillageImprovementModifiers(amount);
    return true;
}

// Linux XP2 RVA 0x23a98d0
bool AdjustUnitPillageImprovementModifier::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangePillageImprovementModifiers(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23d3c80
bool AdjustPlayerHealingFromDispersal::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d3d00
bool AdjustPlayerHealingFromDispersal::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeHealingFromDispersal(amount);
    return false;
}

// Linux XP2 RVA 0x23d3d20
bool AdjustPlayerHealingFromDispersal::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeHealingFromDispersal(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dc860
bool FoundForeignContinentCityTradeRouteCapacity::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23dc8e0
bool FoundForeignContinentCityTradeRouteCapacity::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeFoundForeignContinentCityTradeRoute(amount);
    return true;
}

// Linux XP2 RVA 0x23dc900
bool FoundForeignContinentCityTradeRouteCapacity::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeFoundForeignContinentCityTradeRoute(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dc920
bool FoundForeignContinentCityTradeRouteCapacity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dc970
bool GoldenAgeTradeRouteCapacity::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23dc9f0
bool GoldenAgeTradeRouteCapacity::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeGoldenAgeAddTradeRoute(amount);
    return true;
}

// Linux XP2 RVA 0x23dca10
bool GoldenAgeTradeRouteCapacity::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeGoldenAgeAddTradeRoute(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23dca30
bool GoldenAgeTradeRouteCapacity::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23dce30
bool GrantInfluenceTokenLevyMilitary::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23dceb0
bool GrantInfluenceTokenLevyMilitary::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeModifiedLevyTokens(amount);
    return false;
}

// Linux XP2 RVA 0x23dced0
bool GrantInfluenceTokenLevyMilitary::Remove(Simulation::PlayerEffects::Bonuses&) const {
    return false;
}

// Linux XP2 RVA 0x23dcee0
bool GrantInfluenceTokenLevyMilitary::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23d3b70
bool AdjustPlayerGreatPersonFavorModifier::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    amount = Simulation::PlayerEffects::AsInt(args.amount_q8);
    return true;
}

// Linux XP2 RVA 0x23d3bf0
bool AdjustPlayerGreatPersonFavorModifier::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangGreatPersonFavorModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d3c20
bool AdjustPlayerGreatPersonFavorModifier::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangGreatPersonFavorModifier(Simulation::PlayerEffects::negative(amount));
    return true;
}

// Linux XP2 RVA 0x23d3c50
bool AdjustPlayerGreatPersonFavorModifier::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x236a0b0
bool GrantCombatAdjacency::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    enable = args.enable;
    return true;
}

// Linux XP2 RVA 0x236a110
bool GrantCombatAdjacency::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.SetCombatAdjacency(enable);
    return true;
}

// Linux XP2 RVA 0x236a130
bool GrantCombatAdjacency::Remove(Simulation::PlayerEffects::Bonuses&) const {
    return false;
}

// Linux XP2 RVA 0x236a140
bool GrantCombatAdjacency::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23cfc00
bool AdjustDistrictAddNavalUnit::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    district = args.district;
    return true;
}

// Linux XP2 RVA 0x23cfc70
bool AdjustDistrictAddNavalUnit::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.SetDistrictAddNavalUnits(district);
    return true;
}

// Linux XP2 RVA 0x23cfc90
bool AdjustDistrictAddNavalUnit::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.RemoveDistrictAddNavalUnits(district);
    return true;
}

// Linux XP2 RVA 0x23cfcb0
bool AdjustDistrictAddNavalUnit::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d6b60
bool AdjustSettledForeignContinentUnitClass::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    promotion = args.promotion_class;
    return true;
}

// Linux XP2 RVA 0x23d6bd0
bool AdjustSettledForeignContinentUnitClass::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.SetFoundForeignContinentCityAddUnitClasses(promotion);
    return true;
}

// Linux XP2 RVA 0x23d6bf0
bool AdjustSettledForeignContinentUnitClass::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.RemoveFoundForeignContinentCityAddUnitClasses(promotion);
    return true;
}

// Linux XP2 RVA 0x23d6c10
bool AdjustSettledForeignContinentUnitClass::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23d31a0
bool AdjustPlayerCapital::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    district = args.district;
    project = args.project;
    return true;
}

// Linux XP2 RVA 0x23d3250
bool AdjustPlayerCapital::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    if (district != -1) target.SetMoveCapitalDistrict(district);
    if (project != -1) target.SetMoveCapitalProject(project);
    return true;
}

// Linux XP2 RVA 0x23d3290
bool AdjustPlayerCapital::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    if (district != -1) target.SetMoveCapitalDistrict(-1);
    if (project != -1) target.SetMoveCapitalProject(-1);
    return true;
}

// Linux XP2 RVA 0x23d8030
bool AdjustUnitIgnoreStrategicResourceLevied::Initialize(const Simulation::PlayerEffects::BonusArguments& args) {
    ignore = args.ignore;
    return true;
}

// Linux XP2 RVA 0x23d8090
bool AdjustUnitIgnoreStrategicResourceLevied::Apply(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeIgnoreStrategicResourceLevied(ignore ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d80c0
bool AdjustUnitIgnoreStrategicResourceLevied::Remove(Simulation::PlayerEffects::Bonuses& target) const {
    target.ChangeIgnoreStrategicResourceLevied(ignore ? -1 : 1);
    return true;
}

} // namespace GameEffects::Effects

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23cfbe0
const char* AdjustDistrictAddNavalUnit::GetTypeName() { return "EFFECT_DISTRICT_ADD_NAVAL_UNIT"; }

// Linux XP2 RVA 0x23cfbf0
void AdjustDistrictAddNavalUnit::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25f0000
void AdjustDistrictAddNavalUnit::Construct() {
    /* XP2 assembly
    0x25f0000: push   rbx
    0x25f0001: mov    rbx,rdi
    0x25f0004: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25f0009: mov    rax,QWORD PTR [rip+0x1528908]        # 3b18918 <vtable for GameEffects::Effects::AdjustDistrictAddNavalUnit+0xbf410>
    0x25f0010: add    rax,0x10
    0x25f0014: mov    QWORD PTR [rbx],rax
    0x25f0017: pop    rbx
    0x25f0018: ret
    */
    ::xp2::unimplemented(0x25f0000);
}

// Linux XP2 RVA 0x234c290
const char* AdjustFlatBonus::GetTypeName() { return "EFFECT_ADJUST_FLAT_BONUS"; }

// Linux XP2 RVA 0x234c2a0
void AdjustFlatBonus::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2489fa0
void AdjustFlatBonus::Construct() {
    /* XP2 assembly
    0x2489fa0: push   rbx
    0x2489fa1: mov    rbx,rdi
    0x2489fa4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2489fa9: mov    rax,QWORD PTR [rip+0x1696aa0]        # 3b20a50 <vtable for GameEffects::Effects::AdjustFlatBonus+0xe33e8>
    0x2489fb0: add    rax,0x10
    0x2489fb4: mov    QWORD PTR [rbx],rax
    0x2489fb7: pop    rbx
    0x2489fb8: ret
    */
    ::xp2::unimplemented(0x2489fa0);
}

// Linux XP2 RVA 0x23d3180
const char* AdjustPlayerCapital::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CAPITAL"; }

// Linux XP2 RVA 0x23d3190
void AdjustPlayerCapital::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x25fd9d0
void AdjustPlayerCapital::Construct() {
    /* XP2 assembly
    0x25fd9d0: push   rbx
    0x25fd9d1: mov    rbx,rdi
    0x25fd9d4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x25fd9d9: mov    rax,QWORD PTR [rip+0x150faf8]        # 3b0d4d8 <vtable for GameEffects::Effects::AdjustPlayerCapital+0xb26d0>
    0x25fd9e0: add    rax,0x10
    0x25fd9e4: mov    QWORD PTR [rbx],rax
    0x25fd9e7: pop    rbx
    0x25fd9e8: ret
    */
    ::xp2::unimplemented(0x25fd9d0);
}

// Linux XP2 RVA 0x234e280
const char* AdjustPlayerCityTiles::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CITY_TILES"; }

// Linux XP2 RVA 0x234e290
void AdjustPlayerCityTiles::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24936c0
void AdjustPlayerCityTiles::Construct() {
    /* XP2 assembly
    0x24936c0: push   rbx
    0x24936c1: mov    rbx,rdi
    0x24936c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24936c9: mov    rax,QWORD PTR [rip+0x167dae8]        # 3b111b8 <vtable for GameEffects::Effects::AdjustPlayerCityTiles+0xd29c0>
    0x24936d0: add    rax,0x10
    0x24936d4: mov    QWORD PTR [rbx],rax
    0x24936d7: pop    rbx
    0x24936d8: ret
    */
    ::xp2::unimplemented(0x24936c0);
}

// Linux XP2 RVA 0x23d3b50
const char* AdjustPlayerGreatPersonFavorModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_GREATPERSON_FAVOR_MODIFIER"; }

// Linux XP2 RVA 0x23d3b60
void AdjustPlayerGreatPersonFavorModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2600030
void AdjustPlayerGreatPersonFavorModifier::Construct() {
    /* XP2 assembly
    0x2600030: push   rbx
    0x2600031: mov    rbx,rdi
    0x2600034: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2600039: mov    rax,QWORD PTR [rip+0x150b2a8]        # 3b0b2e8 <vtable for GameEffects::Effects::AdjustPlayerGreatPersonFavorModifier+0xb0060>
    0x2600040: add    rax,0x10
    0x2600044: mov    QWORD PTR [rbx],rax
    0x2600047: pop    rbx
    0x2600048: ret
    */
    ::xp2::unimplemented(0x2600030);
}

// Linux XP2 RVA 0x23d3c60
const char* AdjustPlayerHealingFromDispersal::GetTypeName() { return "EFFECT_ADJUST_PLAYER_HEALING_FROM_DISPERSAL"; }

// Linux XP2 RVA 0x23d3c70
void AdjustPlayerHealingFromDispersal::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2600590
void AdjustPlayerHealingFromDispersal::Construct() {
    /* XP2 assembly
    0x2600590: push   rbx
    0x2600591: mov    rbx,rdi
    0x2600594: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2600599: mov    rax,QWORD PTR [rip+0x1515468]        # 3b15a08 <vtable for GameEffects::Effects::AdjustPlayerHealingFromDispersal+0xba6e0>
    0x26005a0: add    rax,0x10
    0x26005a4: mov    QWORD PTR [rbx],rax
    0x26005a7: pop    rbx
    0x26005a8: ret
    */
    ::xp2::unimplemented(0x2600590);
}

// Linux XP2 RVA 0x23d6b40
const char* AdjustSettledForeignContinentUnitClass::GetTypeName() { return "EFFECT_SETTLED_FOREIGN_CONTINENT_UNIT_CLASS"; }

// Linux XP2 RVA 0x23d6b50
void AdjustSettledForeignContinentUnitClass::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x260c7c0
void AdjustSettledForeignContinentUnitClass::Construct() {
    /* XP2 assembly
    0x260c7c0: push   rbx
    0x260c7c1: mov    rbx,rdi
    0x260c7c4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x260c7c9: mov    rax,QWORD PTR [rip+0x1510e30]        # 3b1d600 <vtable for GameEffects::Effects::AdjustSettledForeignContinentUnitClass+0xc0c58>
    0x260c7d0: add    rax,0x10
    0x260c7d4: mov    QWORD PTR [rbx],rax
    0x260c7d7: pop    rbx
    0x260c7d8: ret
    */
    ::xp2::unimplemented(0x260c7c0);
}

// Linux XP2 RVA 0x23d8010
const char* AdjustUnitIgnoreStrategicResourceLevied::GetTypeName() { return "EFFECT_ADJUST_UNIT_IGNORE_STRATEGIC_RESOURCE_LEVIED"; }

// Linux XP2 RVA 0x23d8020
void AdjustUnitIgnoreStrategicResourceLevied::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x26138a0
void AdjustUnitIgnoreStrategicResourceLevied::Construct() {
    /* XP2 assembly
    0x26138a0: push   rbx
    0x26138a1: mov    rbx,rdi
    0x26138a4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x26138a9: mov    rax,QWORD PTR [rip+0x14f5a30]        # 3b092e0 <vtable for GameEffects::Effects::AdjustUnitIgnoreStrategicResourceLevied+0xabc18>
    0x26138b0: add    rax,0x10
    0x26138b4: mov    QWORD PTR [rbx],rax
    0x26138b7: pop    rbx
    0x26138b8: ret
    */
    ::xp2::unimplemented(0x26138a0);
}

// Linux XP2 RVA 0x23a96c0
const char* AdjustUnitPillageDistrictModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_DISTRICT_MODIFIER"; }

// Linux XP2 RVA 0x23a96d0
void AdjustUnitPillageDistrictModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2595e00
void AdjustUnitPillageDistrictModifier::Construct() {
    /* XP2 assembly
    0x2595e00: push   rbx
    0x2595e01: mov    rbx,rdi
    0x2595e04: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2595e09: mov    rax,QWORD PTR [rip+0x15715a0]        # 3b073b0 <vtable for GameEffects::Effects::AdjustUnitPillageDistrictModifier+0xb3628>
    0x2595e10: add    rax,0x10
    0x2595e14: mov    QWORD PTR [rbx],rax
    0x2595e17: xorps  xmm0,xmm0
    0x2595e1a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x2595e1e: pop    rbx
    0x2595e1f: ret
    */
    ::xp2::unimplemented(0x2595e00);
}

// Linux XP2 RVA 0x23a9800
const char* AdjustUnitPillageImprovementModifier::GetTypeName() { return "EFFECT_ADJUST_UNIT_PILLAGE_IMPROVEMENT_MODIFIER"; }

// Linux XP2 RVA 0x23a9810
void AdjustUnitPillageImprovementModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2596360
void AdjustUnitPillageImprovementModifier::Construct() {
    /* XP2 assembly
    0x2596360: push   rbx
    0x2596361: mov    rbx,rdi
    0x2596364: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2596369: mov    rax,QWORD PTR [rip+0x1581488]        # 3b177f8 <vtable for GameEffects::Effects::AdjustUnitPillageImprovementModifier+0xc39d0>
    0x2596370: add    rax,0x10
    0x2596374: mov    QWORD PTR [rbx],rax
    0x2596377: pop    rbx
    0x2596378: ret
    */
    ::xp2::unimplemented(0x2596360);
}

// Linux XP2 RVA 0x23dc820
const char* FoundForeignContinentCityTradeRouteCapacity::GetTypeName() { return "EFFECT_GRANT_FOUND_FOREIGN_CITY_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23dc830
void FoundForeignContinentCityTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x261da60
void FoundForeignContinentCityTradeRouteCapacity::Construct() {
    /* XP2 assembly
    0x261da60: push   rbx
    0x261da61: mov    rbx,rdi
    0x261da64: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261da69: mov    rax,QWORD PTR [rip+0x14edca8]        # 3b0b718 <vtable for GameEffects::Effects::FoundForeignContinentCityTradeRouteCapacity+0xaccc0>
    0x261da70: add    rax,0x10
    0x261da74: mov    QWORD PTR [rbx],rax
    0x261da77: pop    rbx
    0x261da78: ret
    */
    ::xp2::unimplemented(0x261da60);
}

// Linux XP2 RVA 0x23dc930
const char* GoldenAgeTradeRouteCapacity::GetTypeName() { return "EFFECT_GRANT_GOLDEN_AGE_TRADE_ROUTE_CAPACITY"; }

// Linux XP2 RVA 0x23dc940
void GoldenAgeTradeRouteCapacity::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x261dfc0
void GoldenAgeTradeRouteCapacity::Construct() {
    /* XP2 assembly
    0x261dfc0: push   rbx
    0x261dfc1: mov    rbx,rdi
    0x261dfc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261dfc9: mov    rax,QWORD PTR [rip+0x14e88f0]        # 3b068c0 <vtable for GameEffects::Effects::GoldenAgeTradeRouteCapacity+0xa7dc8>
    0x261dfd0: add    rax,0x10
    0x261dfd4: mov    QWORD PTR [rbx],rax
    0x261dfd7: pop    rbx
    0x261dfd8: ret
    */
    ::xp2::unimplemented(0x261dfc0);
}

// Linux XP2 RVA 0x236a090
const char* GrantCombatAdjacency::GetTypeName() { return "EFFECT_GRANT_COMBAT_ADJACENCY"; }

// Linux XP2 RVA 0x236a0a0
void GrantCombatAdjacency::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x24e4460
void GrantCombatAdjacency::Construct() {
    /* XP2 assembly
    0x24e4460: push   rbx
    0x24e4461: mov    rbx,rdi
    0x24e4464: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x24e4469: mov    rax,QWORD PTR [rip+0x1635020]        # 3b19490 <vtable for GameEffects::Effects::GrantCombatAdjacency+0xd1498>
    0x24e4470: add    rax,0x10
    0x24e4474: mov    QWORD PTR [rbx],rax
    0x24e4477: pop    rbx
    0x24e4478: ret
    */
    ::xp2::unimplemented(0x24e4460);
}

// Linux XP2 RVA 0x23dcdf0
const char* GrantInfluenceTokenLevyMilitary::GetTypeName() { return "EFFECT_GRANT_INFLUENCE_TOKEN_LEVY_MILITARY"; }

// Linux XP2 RVA 0x23dce00
void GrantInfluenceTokenLevyMilitary::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.Argument("Amount")
        .ArgumentType("int")
        .IsRequired();
}

// XP2 pending 0x261efc0
void GrantInfluenceTokenLevyMilitary::Construct() {
    /* XP2 assembly
    0x261efc0: push   rbx
    0x261efc1: mov    rbx,rdi
    0x261efc4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x261efc9: mov    rax,QWORD PTR [rip+0x14f19d0]        # 3b109a0 <vtable for GameEffects::Effects::GrantInfluenceTokenLevyMilitary+0xb1cc8>
    0x261efd0: add    rax,0x10
    0x261efd4: mov    QWORD PTR [rbx],rax
    0x261efd7: pop    rbx
    0x261efd8: ret
    */
    ::xp2::unimplemented(0x261efc0);
}

} // namespace GameEffects::Effects
