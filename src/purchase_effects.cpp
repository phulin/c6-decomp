#include "c6/purchase_effects.hpp"
#include "c6/found_city.hpp"

#include <algorithm>

namespace c6::purchase_effects {
namespace {

Int negate(Int amount) { return static_cast<Int>(0u - static_cast<std::uint32_t>(amount)); }

void change_building(CityGold& gold, const PlayerBuildingProduction& player, Int type, Int amount) {
    if (gold.GetCity().GetOwner() == -1) return;
    const auto index = player.GetBuildBuilding(type);
    if (index != -1) gold.ChangeBuildingCostModifier(index, amount);
}

bool change_units(CityGold& gold, const initialization::GrantPlayer& owner,
    const AdjustUnitPurchaseCost& effect, bool remove) {
    if (effect.amounts.empty()) return false;
    for (std::size_t i = 0; i < effect.units.size(); ++i) {
        const auto index = owner.GetBuildUnit(effect.units[i]);
        if (index == -1) continue;
        const auto amount = effect.amounts[i < effect.amounts.size() ? i : 0];
        gold.ChangeUnitCostModifier(index, remove ? negate(amount) : amount);
    }
    return true;
}

void change_domain(CityGold& gold, std::span<const TrainingDefinition> definitions,
    const AdjustAllUnitsPurchaseCost& effect, Int amount) {
    for (Int i = 0; i < std::ssize(definitions); ++i) {
        const auto& unit = definitions[i];
        if (!unit.domain_name) continue;
        if (*unit.domain_name != effect.domain && !effect.domain.empty() && effect.domain != "DOMAIN_ALL")
            continue;
        if (unit.formation_class == 2 && !effect.include_civilian) continue;
        gold.ChangeUnitCostModifier(i, amount);
    }
}

} // namespace

// Linux XP2 RVA 0x2345420
bool AdjustBuildingPurchaseCost::Initialize(Int type, Int amount_q8) {
    amount = amount_q8 >> 8;
    building = type;
    return true;
}

// Linux XP2 RVA 0x23454f0
bool AdjustBuildingPurchaseCost::Apply(CityGold& gold, const PlayerBuildingProduction& player) const {
    change_building(gold, player, building, amount);
    return true;
}

// Linux XP2 RVA 0x2345550
bool AdjustBuildingPurchaseCost::Remove(CityGold& gold, const PlayerBuildingProduction& player) const {
    change_building(gold, player, building, negate(amount));
    return true;
}

// Linux XP2 RVA 0x235ab00
bool AdjustUnitPurchaseCost::Initialize(std::span<const Int> types, std::span<const Int> amounts_q8) {
    types = types.first(std::min<std::size_t>(32, types.size()));
    units.assign(types.begin(), types.end());
    amounts.clear();
    for (auto value : amounts_q8.first(std::min<std::size_t>(32, amounts_q8.size())))
        amounts.push_back(value >> 8);
    return true;
}

// Linux XP2 RVA 0x235ac60
bool AdjustUnitPurchaseCost::Apply(CityGold& gold, const initialization::GrantPlayer& owner) const {
    return change_units(gold, owner, *this, false);
}

// Linux XP2 RVA 0x235ad50
bool AdjustUnitPurchaseCost::Remove(CityGold& gold, const initialization::GrantPlayer& owner) const {
    return change_units(gold, owner, *this, true);
}

// Linux XP2 RVA 0x23cd4b0
bool AdjustAllUnitsPurchaseCost::Initialize(Int amount_q8, std::string unit_domain, bool civilians) {
    amount = amount_q8 >> 8;
    domain = std::move(unit_domain);
    include_civilian = civilians;
    return true;
}

// Linux XP2 RVA 0x23cd620
bool AdjustAllUnitsPurchaseCost::Apply(CityGold& gold, std::span<const TrainingDefinition> definitions) const {
    change_domain(gold, definitions, *this, amount);
    return true;
}

// Linux XP2 RVA 0x23cd7e0
bool AdjustAllUnitsPurchaseCost::Remove(CityGold& gold, std::span<const TrainingDefinition> definitions) const {
    change_domain(gold, definitions, *this, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a17e0
bool AdjustAllBuildingsPurchaseCost::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a1860
bool AdjustAllBuildingsPurchaseCost::Apply(CityGold& gold) const {
    for (Int i = 0; i < std::ssize(gold.building_discount); ++i)
        gold.ChangeBuildingCostModifier(i, amount);
    return true;
}

// Linux XP2 RVA 0x23a18e0
bool AdjustAllBuildingsPurchaseCost::Remove(CityGold& gold) const {
    for (Int i = 0; i < std::ssize(gold.building_discount); ++i)
        gold.ChangeBuildingCostModifier(i, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23cd150
bool AdjustAllDistrictsPurchaseCost::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23cd1d0
bool AdjustAllDistrictsPurchaseCost::Apply(CityGold& gold) const {
    for (Int i = 0; i < std::ssize(gold.district_discount); ++i)
        gold.ChangeDistrictCostModifier(i, amount);
    return true;
}

// Linux XP2 RVA 0x23cd250
bool AdjustAllDistrictsPurchaseCost::Remove(CityGold& gold) const {
    for (Int i = 0; i < std::ssize(gold.district_discount); ++i)
        gold.ChangeDistrictCostModifier(i, negate(amount));
    return true;
}

// Linux XP2 RVA 0x23a2d70
bool AdjustCityGoldFromCitizens::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x23a2df0
bool AdjustCityGoldFromCitizens::Apply(CityGold& gold) const {
    gold.ChangeGoldFromCitizens(amount);
    return true;
}

// Linux XP2 RVA 0x23a2e10
bool AdjustCityGoldFromCitizens::Remove(CityGold& gold) const {
    gold.ChangeGoldFromCitizens(negate(amount));
    return true;
}

// Linux XP2 RVA 0x2352e10
bool AdjustPlotPurchaseCost::Initialize(Int amount_q8) {
    amount = amount_q8 >> 8;
    return true;
}

// Linux XP2 RVA 0x2352e90
bool AdjustPlotPurchaseCost::Apply(CityPurchase& city) const {
    city.ChangePlotCostModifier(amount);
    return true;
}

// Linux XP2 RVA 0x2352eb0
bool AdjustPlotPurchaseCost::Remove(CityPurchase& city) const {
    city.ChangePlotCostModifier(negate(amount));
    return true;
}

// Linux XP2 RVA 0x23d5ff0
bool AdjustPlotPurchaseCostTerrain::Initialize(Int type, Int amount_q8) {
    amount = amount_q8 >> 8;
    terrain = type;
    return true;
}

// Linux XP2 RVA 0x23d60b0
bool AdjustPlotPurchaseCostTerrain::Apply(CityPurchase& city) const {
    city.ChangePlotCostTerrainModifier(terrain, amount);
    return true;
}

// Linux XP2 RVA 0x23d60d0
bool AdjustPlotPurchaseCostTerrain::Remove(CityPurchase& city) const {
    city.ChangePlotCostTerrainModifier(terrain, negate(amount));
    return true;
}

// Linux XP2 RVA 0x2369510
bool EnableBuildingFaithPurchase::Initialize(Int type) {
    district = type;
    return true;
}

// Linux XP2 RVA 0x2369590
bool EnableBuildingFaithPurchase::Apply(CityGold& gold, std::span<const BuildingDefinition> definitions) const {
    gold.SetBuildingFaithPurchaseByDistrict(district, true, definitions);
    return true;
}

// Linux XP2 RVA 0x23695b0
bool EnableBuildingFaithPurchase::Remove(CityGold& gold, std::span<const BuildingDefinition> definitions) const {
    gold.SetBuildingFaithPurchaseByDistrict(district, false, definitions);
    return true;
}

// Linux XP2 RVA 0x23695f0
bool EnableSpecificBuildingFaithPurchase::Initialize(Int type) {
    building = type;
    return true;
}

// Linux XP2 RVA 0x2369670
bool EnableSpecificBuildingFaithPurchase::Apply(CityGold& gold) const {
    gold.SetBuildingFaithPurchaseEnabled(building, true);
    return true;
}

// Linux XP2 RVA 0x2369690
bool EnableSpecificBuildingFaithPurchase::Remove(CityGold& gold) const {
    gold.SetBuildingFaithPurchaseEnabled(building, false);
    return true;
}

// Linux XP2 RVA 0x23696d0
bool EnableUnitFaithPurchase::Initialize(std::string unit_tag) {
    tag = std::move(unit_tag);
    return true;
}

// Linux XP2 RVA 0x23697c0
bool EnableUnitFaithPurchase::Apply(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const {
    gold.SetUnitFaithPurchaseByTag(tag, true, definitions, tags, heroes_active);
    return true;
}

// Linux XP2 RVA 0x23697f0
bool EnableUnitFaithPurchase::Remove(CityGold& gold, std::span<const TrainingDefinition> definitions,
        const TagRepository& tags, bool heroes_active) const {
    gold.SetUnitFaithPurchaseByTag(tag, false, definitions, tags, heroes_active);
    return true;
}

} // namespace c6::purchase_effects

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllBuildingsPurchaseCost
// XP2 pending 0x2435830
c6::purchase_effects::AdjustAllBuildingsPurchaseCost::~AdjustAllBuildingsPurchaseCost() {
    /* XP2 assembly
    0x2435830: push   rbx
    0x2435831: mov    rbx,rdi
    0x2435834: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435839: mov    rdi,rbx
    0x243583c: pop    rbx
    0x243583d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435830";
}
// XP2 pending 0x2574170
c6::purchase_effects::AdjustAllBuildingsPurchaseCost::AdjustAllBuildingsPurchaseCost() {
    /* XP2 assembly
    0x2574170: push   rbx
    0x2574171: mov    rbx,rdi
    0x2574174: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2574179: mov    rax,QWORD PTR [rip+0x1592ad0]        # 3b06c50 <vtable for GameEffects::Effects::AdjustAllBuildingsPurchaseCost+0xb6d38>
    0x2574180: add    rax,0x10
    0x2574184: mov    QWORD PTR [rbx],rax
    0x2574187: pop    rbx
    0x2574188: ret
    */
    throw "TODO: reconstruct 0x2574170";
}
// XP2 pending 0x23a17c0
const char * c6::purchase_effects::AdjustAllBuildingsPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x23a17c0: lea    rax,[rip+0xafc524]        # 2e9dceb <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x85bb>
    0x23a17c7: ret
    */
    throw "TODO: reconstruct 0x23a17c0";
}
// XP2 pending 0x23a17d0
void c6::purchase_effects::AdjustAllBuildingsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a17d0: ret
    */
    throw "TODO: reconstruct 0x23a17d0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllDistrictsPurchaseCost
// XP2 pending 0x2437380
c6::purchase_effects::AdjustAllDistrictsPurchaseCost::~AdjustAllDistrictsPurchaseCost() {
    /* XP2 assembly
    0x2437380: push   rbx
    0x2437381: mov    rbx,rdi
    0x2437384: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2437389: mov    rdi,rbx
    0x243738c: pop    rbx
    0x243738d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437380";
}
// XP2 pending 0x25e3e80
c6::purchase_effects::AdjustAllDistrictsPurchaseCost::AdjustAllDistrictsPurchaseCost() {
    /* XP2 assembly
    0x25e3e80: push   rbx
    0x25e3e81: mov    rbx,rdi
    0x25e3e84: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e3e89: mov    rax,QWORD PTR [rip+0x153d0a0]        # 3b20f30 <vtable for GameEffects::Effects::AdjustAllDistrictsPurchaseCost+0xc9078>
    0x25e3e90: add    rax,0x10
    0x25e3e94: mov    QWORD PTR [rbx],rax
    0x25e3e97: pop    rbx
    0x25e3e98: ret
    */
    throw "TODO: reconstruct 0x25e3e80";
}
// XP2 pending 0x23cd130
const char * c6::purchase_effects::AdjustAllDistrictsPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x23cd130: lea    rax,[rip+0xad4ee0]        # 2ea2017 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xc8e7>
    0x23cd137: ret
    */
    throw "TODO: reconstruct 0x23cd130";
}
// XP2 pending 0x23cd140
void c6::purchase_effects::AdjustAllDistrictsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd140: ret
    */
    throw "TODO: reconstruct 0x23cd140";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustAllUnitsPurchaseCost
// XP2 pending 0x24373e0
c6::purchase_effects::AdjustAllUnitsPurchaseCost::~AdjustAllUnitsPurchaseCost() {
    /* XP2 assembly
    0x24373e0: push   rbx
    0x24373e1: mov    rbx,rdi
    0x24373e4: mov    rax,QWORD PTR [rip+0x16d53ed]        # 3b0c7d8 <vtable for GameEffects::Effects::AdjustAllUnitsPurchaseCost+0xb4740>
    0x24373eb: add    rax,0x10
    0x24373ef: mov    QWORD PTR [rbx],rax
    0x24373f2: lea    rdi,[rbx+0x10]
    0x24373f6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24373fb: mov    rdi,rbx
    0x24373fe: pop    rbx
    0x24373ff: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24373e0";
}
// XP2 pending 0x2437410
c6::purchase_effects::AdjustAllUnitsPurchaseCost::~AdjustAllUnitsPurchaseCost() {
    /* XP2 assembly
    0x2437410: push   rbx
    0x2437411: mov    rbx,rdi
    0x2437414: call   1e24020 <GameEffects::Effects::AdjustAllUnitsPurchaseCost::~AdjustAllUnitsPurchaseCost()@plt>
    0x2437419: mov    rdi,rbx
    0x243741c: pop    rbx
    0x243741d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437410";
}
// XP2 pending 0x25e4ec0
c6::purchase_effects::AdjustAllUnitsPurchaseCost::AdjustAllUnitsPurchaseCost() {
    /* XP2 assembly
    0x25e4ec0: push   rbx
    0x25e4ec1: mov    rbx,rdi
    0x25e4ec4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x25e4ec9: mov    rax,QWORD PTR [rip+0x1527908]        # 3b0c7d8 <vtable for GameEffects::Effects::AdjustAllUnitsPurchaseCost+0xb4740>
    0x25e4ed0: add    rax,0x10
    0x25e4ed4: mov    QWORD PTR [rbx],rax
    0x25e4ed7: xorps  xmm0,xmm0
    0x25e4eda: movups XMMWORD PTR [rbx+0x10],xmm0
    0x25e4ede: mov    QWORD PTR [rbx+0x20],0x0
    0x25e4ee6: pop    rbx
    0x25e4ee7: ret
    */
    throw "TODO: reconstruct 0x25e4ec0";
}
// XP2 pending 0x23cd490
const char * c6::purchase_effects::AdjustAllUnitsPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x23cd490: lea    rax,[rip+0xa45ff7]        # 2e1348e <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x19de>
    0x23cd497: ret
    */
    throw "TODO: reconstruct 0x23cd490";
}
// XP2 pending 0x23cd4a0
void c6::purchase_effects::AdjustAllUnitsPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23cd4a0: ret
    */
    throw "TODO: reconstruct 0x23cd4a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustBuildingPurchaseCost
// XP2 pending 0x24310a0
c6::purchase_effects::AdjustBuildingPurchaseCost::~AdjustBuildingPurchaseCost() {
    /* XP2 assembly
    0x24310a0: push   rbx
    0x24310a1: mov    rbx,rdi
    0x24310a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24310a9: mov    rdi,rbx
    0x24310ac: pop    rbx
    0x24310ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24310a0";
}
// XP2 pending 0x246ec20
c6::purchase_effects::AdjustBuildingPurchaseCost::AdjustBuildingPurchaseCost() {
    /* XP2 assembly
    0x246ec20: push   rbx
    0x246ec21: mov    rbx,rdi
    0x246ec24: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x246ec29: mov    rax,QWORD PTR [rip+0x169ff60]        # 3b0eb90 <vtable for GameEffects::Effects::AdjustBuildingPurchaseCost+0xd4738>
    0x246ec30: add    rax,0x10
    0x246ec34: mov    QWORD PTR [rbx],rax
    0x246ec37: pop    rbx
    0x246ec38: ret
    */
    throw "TODO: reconstruct 0x246ec20";
}
// XP2 pending 0x2345400
const char * c6::purchase_effects::AdjustBuildingPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x2345400: lea    rax,[rip+0xb51e2e]        # 2e97235 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1b05>
    0x2345407: ret
    */
    throw "TODO: reconstruct 0x2345400";
}
// XP2 pending 0x2345410
void c6::purchase_effects::AdjustBuildingPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2345410: ret
    */
    throw "TODO: reconstruct 0x2345410";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustCityGoldFromCitizens
// XP2 pending 0x2435a90
c6::purchase_effects::AdjustCityGoldFromCitizens::~AdjustCityGoldFromCitizens() {
    /* XP2 assembly
    0x2435a90: push   rbx
    0x2435a91: mov    rbx,rdi
    0x2435a94: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2435a99: mov    rdi,rbx
    0x2435a9c: pop    rbx
    0x2435a9d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435a90";
}
// XP2 pending 0x2579790
c6::purchase_effects::AdjustCityGoldFromCitizens::AdjustCityGoldFromCitizens() {
    /* XP2 assembly
    0x2579790: push   rbx
    0x2579791: mov    rbx,rdi
    0x2579794: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2579799: mov    rax,QWORD PTR [rip+0x15a0478]        # 3b19c18 <vtable for GameEffects::Effects::AdjustCityGoldFromCitizens+0xc9320>
    0x25797a0: add    rax,0x10
    0x25797a4: mov    QWORD PTR [rbx],rax
    0x25797a7: pop    rbx
    0x25797a8: ret
    */
    throw "TODO: reconstruct 0x2579790";
}
// XP2 pending 0x23a2d50
const char * c6::purchase_effects::AdjustCityGoldFromCitizens::GetTypeName() {
    /* XP2 assembly
    0x23a2d50: lea    rax,[rip+0xa6f1ad]        # 2e11f04 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x454>
    0x23a2d57: ret
    */
    throw "TODO: reconstruct 0x23a2d50";
}
// XP2 pending 0x23a2d60
void c6::purchase_effects::AdjustCityGoldFromCitizens::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23a2d60: ret
    */
    throw "TODO: reconstruct 0x23a2d60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlotPurchaseCost
// XP2 pending 0x2432780
c6::purchase_effects::AdjustPlotPurchaseCost::~AdjustPlotPurchaseCost() {
    /* XP2 assembly
    0x2432780: push   rbx
    0x2432781: mov    rbx,rdi
    0x2432784: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2432789: mov    rdi,rbx
    0x243278c: pop    rbx
    0x243278d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2432780";
}
// XP2 pending 0x24a6b90
c6::purchase_effects::AdjustPlotPurchaseCost::AdjustPlotPurchaseCost() {
    /* XP2 assembly
    0x24a6b90: push   rbx
    0x24a6b91: mov    rbx,rdi
    0x24a6b94: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24a6b99: mov    rax,QWORD PTR [rip+0x1673bc0]        # 3b1a760 <vtable for GameEffects::Effects::AdjustPlotPurchaseCost+0xd9c78>
    0x24a6ba0: add    rax,0x10
    0x24a6ba4: mov    QWORD PTR [rbx],rax
    0x24a6ba7: pop    rbx
    0x24a6ba8: ret
    */
    throw "TODO: reconstruct 0x24a6b90";
}
// XP2 pending 0x2352df0
const char * c6::purchase_effects::AdjustPlotPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x2352df0: lea    rax,[rip+0xac001e]        # 2e12e15 <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1365>
    0x2352df7: ret
    */
    throw "TODO: reconstruct 0x2352df0";
}
// XP2 pending 0x2352e00
void c6::purchase_effects::AdjustPlotPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2352e00: ret
    */
    throw "TODO: reconstruct 0x2352e00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlotPurchaseCostTerrain
// XP2 pending 0x24381a0
c6::purchase_effects::AdjustPlotPurchaseCostTerrain::~AdjustPlotPurchaseCostTerrain() {
    /* XP2 assembly
    0x24381a0: push   rbx
    0x24381a1: mov    rbx,rdi
    0x24381a4: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24381a9: mov    rdi,rbx
    0x24381ac: pop    rbx
    0x24381ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24381a0";
}
// XP2 pending 0x2608ca0
c6::purchase_effects::AdjustPlotPurchaseCostTerrain::AdjustPlotPurchaseCostTerrain() {
    /* XP2 assembly
    0x2608ca0: push   rbx
    0x2608ca1: mov    rbx,rdi
    0x2608ca4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x2608ca9: mov    rax,QWORD PTR [rip+0x1507f28]        # 3b10bd8 <vtable for GameEffects::Effects::AdjustPlotPurchaseCostTerrain+0xb4910>
    0x2608cb0: add    rax,0x10
    0x2608cb4: mov    QWORD PTR [rbx],rax
    0x2608cb7: pop    rbx
    0x2608cb8: ret
    */
    throw "TODO: reconstruct 0x2608ca0";
}
// XP2 pending 0x23d5fd0
const char * c6::purchase_effects::AdjustPlotPurchaseCostTerrain::GetTypeName() {
    /* XP2 assembly
    0x23d5fd0: lea    rax,[rip+0xacd7d9]        # 2ea37b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xe080>
    0x23d5fd7: ret
    */
    throw "TODO: reconstruct 0x23d5fd0";
}
// XP2 pending 0x23d5fe0
void c6::purchase_effects::AdjustPlotPurchaseCostTerrain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23d5fe0: ret
    */
    throw "TODO: reconstruct 0x23d5fe0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitPurchaseCost
// XP2 pending 0x24335b0
c6::purchase_effects::AdjustUnitPurchaseCost::~AdjustUnitPurchaseCost() {
    /* XP2 assembly
    0x24335b0: push   rbx
    0x24335b1: mov    rbx,rdi
    0x24335b4: mov    rax,QWORD PTR [rip+0x16d9c15]        # 3b0d1d0 <vtable for GameEffects::Effects::AdjustUnitPurchaseCost+0xc8c68>
    0x24335bb: add    rax,0x10
    0x24335bf: mov    QWORD PTR [rbx],rax
    0x24335c2: lea    rdi,[rbx+0x20]
    0x24335c6: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24335cb: lea    rdi,[rbx+0x8]
    0x24335cf: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24335d4: mov    rdi,rbx
    0x24335d7: pop    rbx
    0x24335d8: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24335b0";
}
// XP2 pending 0x24335e0
c6::purchase_effects::AdjustUnitPurchaseCost::~AdjustUnitPurchaseCost() {
    /* XP2 assembly
    0x24335e0: push   rbx
    0x24335e1: mov    rbx,rdi
    0x24335e4: call   1e341f0 <GameEffects::Effects::AdjustUnitPurchaseCost::~AdjustUnitPurchaseCost()@plt>
    0x24335e9: mov    rdi,rbx
    0x24335ec: pop    rbx
    0x24335ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24335e0";
}
// XP2 pending 0x24c6a70
c6::purchase_effects::AdjustUnitPurchaseCost::AdjustUnitPurchaseCost() {
    /* XP2 assembly
    0x24c6a70: push   r15
    0x24c6a72: push   r14
    0x24c6a74: push   rbx
    0x24c6a75: mov    rbx,rdi
    0x24c6a78: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24c6a7d: mov    rax,QWORD PTR [rip+0x164674c]        # 3b0d1d0 <vtable for GameEffects::Effects::AdjustUnitPurchaseCost+0xc8c68>
    0x24c6a84: add    rax,0x10
    0x24c6a88: mov    QWORD PTR [rbx],rax
    0x24c6a8b: lea    r14,[rbx+0x8]
    0x24c6a8f: mov    rdi,r14
    0x24c6a92: call   1e66a70 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24c6a97: lea    rdi,[rbx+0x20]
    0x24c6a9b: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x24c6aa0: pop    rbx
    0x24c6aa1: pop    r14
    0x24c6aa3: pop    r15
    0x24c6aa5: ret
    0x24c6aa6: mov    r15,rax
    0x24c6aa9: mov    rdi,r14
    0x24c6aac: call   1f66f10 <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x24c6ab1: jmp    24c6ab6
    0x24c6ab3: mov    r15,rax
    0x24c6ab6: mov    rdi,rbx
    0x24c6ab9: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x24c6abe: mov    rdi,r15
    0x24c6ac1: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x24c6a70";
}
// XP2 pending 0x235aae0
const char * c6::purchase_effects::AdjustUnitPurchaseCost::GetTypeName() {
    /* XP2 assembly
    0x235aae0: lea    rax,[rip+0xb3e8b8]        # 2e9939f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x3c6f>
    0x235aae7: ret
    */
    throw "TODO: reconstruct 0x235aae0";
}
// XP2 pending 0x235aaf0
void c6::purchase_effects::AdjustUnitPurchaseCost::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x235aaf0: ret
    */
    throw "TODO: reconstruct 0x235aaf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableBuildingFaithPurchase
// XP2 pending 0x2434270
c6::purchase_effects::EnableBuildingFaithPurchase::~EnableBuildingFaithPurchase() {
    /* XP2 assembly
    0x2434270: push   rbx
    0x2434271: mov    rbx,rdi
    0x2434274: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434279: mov    rdi,rbx
    0x243427c: pop    rbx
    0x243427d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434270";
}
// XP2 pending 0x24e0430
c6::purchase_effects::EnableBuildingFaithPurchase::EnableBuildingFaithPurchase() {
    /* XP2 assembly
    0x24e0430: push   rbx
    0x24e0431: mov    rbx,rdi
    0x24e0434: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e0439: mov    rax,QWORD PTR [rip+0x1630588]        # 3b109c8 <vtable for GameEffects::Effects::EnableBuildingFaithPurchase+0xc91e8>
    0x24e0440: add    rax,0x10
    0x24e0444: mov    QWORD PTR [rbx],rax
    0x24e0447: pop    rbx
    0x24e0448: ret
    */
    throw "TODO: reconstruct 0x24e0430";
}
// XP2 pending 0x23694f0
const char * c6::purchase_effects::EnableBuildingFaithPurchase::GetTypeName() {
    /* XP2 assembly
    0x23694f0: lea    rax,[rip+0xb31885]        # 2e9ad7c <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x564c>
    0x23694f7: ret
    */
    throw "TODO: reconstruct 0x23694f0";
}
// XP2 pending 0x2369500
void c6::purchase_effects::EnableBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2369500: ret
    */
    throw "TODO: reconstruct 0x2369500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableSpecificBuildingFaithPurchase
// XP2 pending 0x2434290
c6::purchase_effects::EnableSpecificBuildingFaithPurchase::~EnableSpecificBuildingFaithPurchase() {
    /* XP2 assembly
    0x2434290: push   rbx
    0x2434291: mov    rbx,rdi
    0x2434294: call   1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    0x2434299: mov    rdi,rbx
    0x243429c: pop    rbx
    0x243429d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2434290";
}
// XP2 pending 0x24e0990
c6::purchase_effects::EnableSpecificBuildingFaithPurchase::EnableSpecificBuildingFaithPurchase() {
    /* XP2 assembly
    0x24e0990: push   rbx
    0x24e0991: mov    rbx,rdi
    0x24e0994: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e0999: mov    rax,QWORD PTR [rip+0x1635f88]        # 3b16928 <vtable for GameEffects::Effects::EnableSpecificBuildingFaithPurchase+0xcf0a0>
    0x24e09a0: add    rax,0x10
    0x24e09a4: mov    QWORD PTR [rbx],rax
    0x24e09a7: pop    rbx
    0x24e09a8: ret
    */
    throw "TODO: reconstruct 0x24e0990";
}
// XP2 pending 0x23695d0
const char * c6::purchase_effects::EnableSpecificBuildingFaithPurchase::GetTypeName() {
    /* XP2 assembly
    0x23695d0: lea    rax,[rip+0xb317cb]        # 2e9ada2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x5672>
    0x23695d7: ret
    */
    throw "TODO: reconstruct 0x23695d0";
}
// XP2 pending 0x23695e0
void c6::purchase_effects::EnableSpecificBuildingFaithPurchase::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23695e0: ret
    */
    throw "TODO: reconstruct 0x23695e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::EnableUnitFaithPurchase
// XP2 pending 0x24342b0
c6::purchase_effects::EnableUnitFaithPurchase::~EnableUnitFaithPurchase() {
    /* XP2 assembly
    0x24342b0: push   rbx
    0x24342b1: mov    rbx,rdi
    0x24342b4: mov    rax,QWORD PTR [rip+0x16d3015]        # 3b072d0 <vtable for GameEffects::Effects::EnableUnitFaithPurchase+0xbf9a8>
    0x24342bb: add    rax,0x10
    0x24342bf: mov    QWORD PTR [rbx],rax
    0x24342c2: lea    rdi,[rbx+0x8]
    0x24342c6: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x24342cb: mov    rdi,rbx
    0x24342ce: pop    rbx
    0x24342cf: jmp    1f72000 <GameEffects::Effects::BaseEffect::~BaseEffect()@plt>
    */
    throw "TODO: reconstruct 0x24342b0";
}
// XP2 pending 0x24342e0
c6::purchase_effects::EnableUnitFaithPurchase::~EnableUnitFaithPurchase() {
    /* XP2 assembly
    0x24342e0: push   rbx
    0x24342e1: mov    rbx,rdi
    0x24342e4: call   1f7e0e0 <GameEffects::Effects::EnableUnitFaithPurchase::~EnableUnitFaithPurchase()@plt>
    0x24342e9: mov    rdi,rbx
    0x24342ec: pop    rbx
    0x24342ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24342e0";
}
// XP2 pending 0x24e0ef0
c6::purchase_effects::EnableUnitFaithPurchase::EnableUnitFaithPurchase() {
    /* XP2 assembly
    0x24e0ef0: push   rbx
    0x24e0ef1: mov    rbx,rdi
    0x24e0ef4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24e0ef9: mov    rax,QWORD PTR [rip+0x16263d0]        # 3b072d0 <vtable for GameEffects::Effects::EnableUnitFaithPurchase+0xbf9a8>
    0x24e0f00: add    rax,0x10
    0x24e0f04: mov    QWORD PTR [rbx],rax
    0x24e0f07: xorps  xmm0,xmm0
    0x24e0f0a: movups XMMWORD PTR [rbx+0x8],xmm0
    0x24e0f0e: mov    QWORD PTR [rbx+0x18],0x0
    0x24e0f16: pop    rbx
    0x24e0f17: ret
    */
    throw "TODO: reconstruct 0x24e0ef0";
}
// XP2 pending 0x23696b0
const char * c6::purchase_effects::EnableUnitFaithPurchase::GetTypeName() {
    /* XP2 assembly
    0x23696b0: lea    rax,[rip+0xaaa0f5]        # 2e137ac <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x1cfc>
    0x23696b7: ret
    */
    throw "TODO: reconstruct 0x23696b0";
}
// XP2 pending 0x23696c0
void c6::purchase_effects::EnableUnitFaithPurchase::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23696c0: ret
    */
    throw "TODO: reconstruct 0x23696c0";
}
#endif // XP2 scaffold
