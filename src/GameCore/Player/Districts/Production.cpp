#include "GameCore/Player/Districts/Production.hpp"
#include "AutoVariableString.hpp"
#include "FAutoArchive.hpp"
#include "XP2/Types.hpp"

#include <algorithm>

namespace GameCore::Player {

Districts::Districts(std::span<const Simulation::ZoningDefinition> rows, std::vector<int> initial,
                     Instance* player, Simulation::ArchiveSync* sync)
    : definitions(rows), m_syncArchive(*this, "PlayerDistricts", sync), owner(player) {
    costs.push_back(initial.data(), initial.size());
}


// Linux XP2 RVA 0x2ae0a90
void Districts::Uninitialize() {
    archive_id = UINT32_MAX;
    m_syncArchive.SetID(archive_id);
    Clear();
    costs.clear();
    StreamValue(m_aCreationYields).clear();
    StreamValue(m_aCreationUnits).clear();
    StreamValue(m_aDistrictAndBuildingsCreationUnits).clear();
    StreamValue(m_aUnlockTechs).clear();
    StreamValue(m_aUnlockCivics).clear();
}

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

// Linux XP2 RVA 0x2ae08f0
Districts::~Districts() { Uninitialize(); }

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
