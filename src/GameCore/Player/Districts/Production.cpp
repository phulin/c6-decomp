#include "GameCore/Player/Districts/Production.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "XP2/Types.hpp"

#include <algorithm>

namespace GameCore::Player {

const eastl::vector<DistrictCreateYield>& Districts::CreationYields() const {
    return m_aCreationYields.m_value;
}

const eastl::vector<DistrictCreateUnit>& Districts::CreationUnits() const {
    return m_aCreationUnits.m_value;
}

const eastl::vector<DistrictAndBuildingsCreateUnitWithAbilityByClass>& Districts::AbilityGrants() const {
    return m_aDistrictAndBuildingsCreationUnits.m_value;
}

const eastl::vector<DistrictUnlockTech>& Districts::UnlockTechs() const {
    return m_aUnlockTechs.m_value;
}

const eastl::vector<DistrictUnlockCivic>& Districts::UnlockCivics() const {
    return m_aUnlockCivics.m_value;
}


// Linux XP2 RVA 0x2ae1800
void Districts::AddDistrictCreateYield(YieldTypes yield, DistrictTypes district, int amount,
    bool per_appeal, bool require_improvement, ImprovementTypes improvement) {
    DistrictCreateYield row;
    row.m_eYield = yield;
    row.m_eDistrict = district;
    row.m_iAmount = amount;
    row.m_bYieldBasedOnAppeal = per_appeal;
    row.m_bMustReplaceImprovement = require_improvement;
    row.m_eImprovement = improvement;
    m_aCreationYields.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae18a0
void Districts::RemoveDistrictCreateYield(YieldTypes yield, DistrictTypes district) {
    auto& rows = m_aCreationYields.edit();
    // Linux XP2 RVA 0x2ae2fb0
    const auto matches = [yield, district](const DistrictCreateYield& row) {
        return row.m_eYield == yield && row.m_eDistrict == district;
    };
    const auto it = std::ranges::find_if(rows, matches);
    if (it != rows.end()) rows.erase(it);
}

// Linux XP2 RVA 0x2ae1d60
void Districts::RemoveDistrictCreateUnit(DistrictTypes district) {
    auto& rows = m_aCreationUnits.edit();
    // Linux XP2 RVA 0x2ae2fd0
    const auto matches = [district](const DistrictCreateUnit& row) { return row.m_eDistrict == district; };
    const auto it = std::ranges::find_if(rows, matches);
    if (it != rows.end()) rows.erase(it);
}

// Linux XP2 RVA 0x2ae1e10
UnitTypes Districts::GetDistrictCreationUnit(DistrictTypes district) const {
    // Linux XP2 RVA 0x2ae2fe0
    const auto matches = [district](const DistrictCreateUnit& row) { return row.m_eDistrict == district; };
    const auto& rows = CreationUnits();
    const auto it = std::ranges::find_if(rows, matches);
    return it == rows.end() ? UnitTypes{-1} : UnitTypes{ResolveCreationUnit(it->m_eUnitTypeHash)};
}

// Linux XP2 RVA 0x2ae1eb0
void Districts::AddDistrictAndBuildingsCreateUnitWithAbilityByClass(
    UnitAbilityTypes ability, DistrictTypes type, UnitPromotionClassTypes promotion_class) {
    DistrictAndBuildingsCreateUnitWithAbilityByClass row;
    row.m_eAbility = ability;
    row.m_eDistrict = type;
    row.m_ePromotionClass = promotion_class;
    m_aDistrictAndBuildingsCreationUnits.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae1f10
void Districts::RemoveDistrictAndBuildingsCreateUnitWithAbilityByClass(
    UnitAbilityTypes ability, DistrictTypes type, UnitPromotionClassTypes promotion_class) {
    auto& rows = m_aDistrictAndBuildingsCreationUnits.edit();
    const auto it = std::ranges::find_if(rows, [&](const auto& row) {
        return row.m_eAbility == ability && row.m_eDistrict == type && row.m_ePromotionClass == promotion_class;
    });
    if (it != rows.end()) rows.erase(it);
}

// Linux XP2 RVA 0x2ae22b0
CivicTypes Districts::FindDistrictUnlockModifiedCivic(DistrictTypes district) const {
    for (const auto& row : UnlockCivics())
        if (row.m_eDistrict == district) return row.m_eCivic;
    return CivicTypes{-1};
}

// Linux XP2 RVA 0x2ae2300
void Districts::SetDistrictUnlockCivic(DistrictTypes district, CivicTypes civic) {
    DistrictUnlockCivic row;
    row.m_eDistrict = district;
    row.m_eCivic = civic;
    m_aUnlockCivics.edit().push_back(row);
}

// Linux XP2 RVA 0x2ae23c0
TechTypes Districts::FindDistrictUnlockModifiedTech(DistrictTypes district) const {
    for (const auto& row : UnlockTechs())
        if (row.m_eDistrict == district) return row.m_eTechnology;
    return TechTypes{-1};
}

// Linux XP2 RVA 0x2ae2410
void Districts::SetDistrictUnlockTech(DistrictTypes district, TechTypes tech) {
    DistrictUnlockTech row;
    row.m_eDistrict = district;
    row.m_eTechnology = tech;
    m_aUnlockTechs.edit().push_back(row);
}

// XP2 pending 0x2ae08f0
void Districts::Destruct() {
    /* XP2 assembly
    0x2ae08f0: push   r14
    0x2ae08f2: push   rbx
    0x2ae08f3: push   rax
    0x2ae08f4: mov    rbx,rdi
    0x2ae08f7: call   1f797c0 <GameCore::Player::Districts::Uninitialize()@plt>
    0x2ae08fc: lea    rdi,[rbx+0x2c8]
    0x2ae0903: call   1f408e0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0908: lea    rdi,[rbx+0x298]
    0x2ae090f: call   1fae0c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0914: lea    rdi,[rbx+0x268]
    0x2ae091b: call   1f9ab00 <FAutoVariable<eastl::vector<GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0920: lea    rdi,[rbx+0x238]
    0x2ae0927: call   1ea23c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateUnit, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae092c: lea    rdi,[rbx+0x208]
    0x2ae0933: call   1e82520 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0938: lea    rdi,[rbx+0x1e0]
    0x2ae093f: call   1ed60b0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0944: lea    rdi,[rbx+0x1b8]
    0x2ae094b: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0950: lea    rdi,[rbx+0x190]
    0x2ae0957: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae095c: lea    rdi,[rbx+0x168]
    0x2ae0963: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0968: lea    rdi,[rbx+0x140]
    0x2ae096f: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0974: lea    rdi,[rbx+0x118]
    0x2ae097b: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0980: lea    rdi,[rbx+0x100]
    0x2ae0987: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae098c: lea    rdi,[rbx+0xe8]
    0x2ae0993: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0998: lea    rdi,[rbx+0xa0]
    0x2ae099f: call   1ecb260 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2ae09a4: lea    rdi,[rbx+0x98]
    0x2ae09ab: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2ae09b0: mov    rdi,rbx
    0x2ae09b3: add    rsp,0x8
    0x2ae09b7: pop    rbx
    0x2ae09b8: pop    r14
    0x2ae09ba: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2ae09bf: mov    r14,rax
    0x2ae09c2: lea    rdi,[rbx+0x2c8]
    0x2ae09c9: call   1f408e0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockCivic, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09ce: lea    rdi,[rbx+0x298]
    0x2ae09d5: call   1fae0c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictUnlockTech, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09da: lea    rdi,[rbx+0x268]
    0x2ae09e1: call   1f9ab00 <FAutoVariable<eastl::vector<GameCore::Player::DistrictAndBuildingsCreateUnitWithAbilityByClass, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09e6: lea    rdi,[rbx+0x238]
    0x2ae09ed: call   1ea23c0 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateUnit, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09f2: lea    rdi,[rbx+0x208]
    0x2ae09f9: call   1e82520 <FAutoVariable<eastl::vector<GameCore::Player::DistrictCreateYield, eastl::allocator>, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae09fe: lea    rdi,[rbx+0x1e0]
    0x2ae0a05: call   1ed60b0 <FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a0a: lea    rdi,[rbx+0x1b8]
    0x2ae0a11: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a16: lea    rdi,[rbx+0x190]
    0x2ae0a1d: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a22: lea    rdi,[rbx+0x168]
    0x2ae0a29: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a2e: lea    rdi,[rbx+0x140]
    0x2ae0a35: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a3a: lea    rdi,[rbx+0x118]
    0x2ae0a41: call   1fae490 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a46: lea    rdi,[rbx+0x100]
    0x2ae0a4d: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a52: lea    rdi,[rbx+0xe8]
    0x2ae0a59: call   1e2f170 <FAutoVariable<int, GameCore::Player::Districts>::~FAutoVariable()@plt>
    0x2ae0a5e: lea    rdi,[rbx+0xa0]
    0x2ae0a65: call   1ecb260 <RecycledIDContainer<GameCore::District::Instance, 8u, 16u>::~RecycledIDContainer()@plt>
    0x2ae0a6a: lea    rdi,[rbx+0x98]
    0x2ae0a71: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2ae0a76: mov    rdi,rbx
    0x2ae0a79: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2ae0a7e: mov    rdi,r14
    0x2ae0a81: call   1fcd1f0 <__clang_call_terminate>
    */
    ::xp2::unimplemented(0x2ae08f0);
}

// XP2 pending 0x2ae21f0
AutoVariableString Districts::toString() const {
    /* XP2 assembly
    0x2ae21f0: push   r14
    0x2ae21f2: push   rbx
    0x2ae21f3: push   rax
    0x2ae21f4: mov    r14,rsi
    0x2ae21f7: mov    rbx,rdi
    0x2ae21fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ae21ff: lea    rsi,[rip+0x47b798]        # 2f5d99e <RecycledIDContainerVersion_Current+0x216>
    0x2ae2206: mov    rdi,rbx
    0x2ae2209: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ae220e: add    r14,0x1e0
    0x2ae2215: mov    rdi,rbx
    0x2ae2218: mov    rsi,r14
    0x2ae221b: call   1e5d7d0 <AutoVariableString& operator<< <Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts>(AutoVariableString&, FAutoVariable<Types::Vector<GameCore::DistrictTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Districts> const&)@plt>
    0x2ae2220: mov    rax,rbx
    0x2ae2223: add    rsp,0x8
    0x2ae2227: pop    rbx
    0x2ae2228: pop    r14
    0x2ae222a: ret
    0x2ae222b: mov    r14,rax
    0x2ae222e: mov    rdi,rbx
    0x2ae2231: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ae2236: mov    rdi,r14
    0x2ae2239: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2ae21f0);
}

} // namespace GameCore::Player
