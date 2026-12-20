#include "Simulation/CityTransfer/Player.hpp"
#include "Simulation/CityTransfer/Roster.hpp"
#include "GameCore/Player/Units.hpp"

#include "GameCore/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Unit/InitializationParameters.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x20bd020
const Units::UnitList& Units::GetList() const { return m_kUnits; }

Units::UnitList& Units::EditList() { return m_kUnits; }

// Linux XP2 RVA 0x1fe4da0
Units::UnitList::iterator Units::begin() { return m_kUnits.begin(); }

// Linux XP2 RVA 0x1fe4db0
Units::UnitList::iterator Units::end() { return m_kUnits.end(); }

// Linux XP2 RVA 0x2036bb0
Units::UnitList::const_iterator Units::begin() const { return m_kUnits.begin(); }

// Linux XP2 RVA 0x2036bc0
Units::UnitList::const_iterator Units::end() const { return m_kUnits.end(); }

// Linux XP2 RVA 0x24230f0
void Units::ChangeExtraSpreadCharges(int iChange) {
    m_iExtraSpreadCharges.edit() = int(std::uint32_t(m_iExtraSpreadCharges.m_value) + iChange);
}

int Units::GetExtraSpreadCharges() const { return m_iExtraSpreadCharges.m_value; }

void Units::SetParent(Instance* parent) { m_pkParent = parent; }

// Linux XP2 RVA 0x2ba5580
GameCore::Unit::Instance* Units::Find(GameCore::IDType id) const { return m_kUnits.Find(id); }

// Linux XP2 RVA 0x2ba52c0
GameCore::Unit::Instance* Units::Create(const GameCore::Unit::InitializationParameters& kParameters,
                                        const GameCore::Unit::Placement::Parameters& kPlacement) {
    auto* roster = m_pkParent.IsNULL() ? nullptr : m_pkParent->roster;
    if (!roster || &roster->grants.units.Native() != this)
        throw std::logic_error("unit placement needs a live player roster");
    auto& world = roster->player.world.cities;
    auto* unit = world.grants.Create(roster->player.owner, kParameters.m_eUnitTypeHash,
        kParameters.m_CityID.GetID(), {kParameters.m_uiID, kParameters.m_uiFormationID,
                                       kParameters.m_bDoNotName, kParameters.m_StartsLevied});
    if (!unit) return nullptr;
    if (world.grants.Set(*unit, kPlacement.m_kWhere, 1, 0)) return unit;
    world.Destroy(unit);
    return nullptr;
}

// XP2 pending 0x2ba84f0
AutoVariableString Units::toString() const {
    /* XP2 assembly
    0x2ba84f0: push   r14
    0x2ba84f2: push   rbx
    0x2ba84f3: push   rax
    0x2ba84f4: mov    r14,rsi
    0x2ba84f7: mov    rbx,rdi
    0x2ba84fa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ba84ff: lea    rsi,[rip+0x3c1cc1]        # 2f6a1c7 <RecycledIDContainerVersion_Current+0x5b3>
    0x2ba8506: mov    rdi,rbx
    0x2ba8509: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba850e: lea    rsi,[r14+0x120]
    0x2ba8515: mov    rdi,rbx
    0x2ba8518: call   1e54420 <AutoVariableString& operator<< <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba851d: lea    rsi,[rip+0x3c1cb3]        # 2f6a1d7 <RecycledIDContainerVersion_Current+0x5c3>
    0x2ba8524: mov    rdi,rbx
    0x2ba8527: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba852c: lea    rsi,[r14+0x190]
    0x2ba8533: mov    rdi,rbx
    0x2ba8536: call   1eb2c00 <AutoVariableString& operator<< <Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba853b: lea    rsi,[rip+0x3c1cab]        # 2f6a1ed <RecycledIDContainerVersion_Current+0x5d9>
    0x2ba8542: mov    rdi,rbx
    0x2ba8545: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba854a: lea    rsi,[r14+0x148]
    0x2ba8551: mov    rdi,rbx
    0x2ba8554: call   1e77700 <AutoVariableString& operator<< <bool, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<bool, GameCore::Player::Units> const&)@plt>
    0x2ba8559: lea    rsi,[rip+0x3c1ca2]        # 2f6a202 <RecycledIDContainerVersion_Current+0x5ee>
    0x2ba8560: mov    rdi,rbx
    0x2ba8563: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8568: lea    rsi,[r14+0x160]
    0x2ba856f: mov    rdi,rbx
    0x2ba8572: call   1e77700 <AutoVariableString& operator<< <bool, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<bool, GameCore::Player::Units> const&)@plt>
    0x2ba8577: lea    rsi,[rip+0x3c1c96]        # 2f6a214 <RecycledIDContainerVersion_Current+0x600>
    0x2ba857e: mov    rdi,rbx
    0x2ba8581: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8586: lea    rsi,[r14+0x178]
    0x2ba858d: mov    rdi,rbx
    0x2ba8590: call   1e77700 <AutoVariableString& operator<< <bool, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<bool, GameCore::Player::Units> const&)@plt>
    0x2ba8595: lea    rsi,[rip+0x3c1c8a]        # 2f6a226 <RecycledIDContainerVersion_Current+0x612>
    0x2ba859c: mov    rdi,rbx
    0x2ba859f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba85a4: lea    rsi,[r14+0x1b8]
    0x2ba85ab: mov    rdi,rbx
    0x2ba85ae: call   1ef8580 <AutoVariableString& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba85b3: lea    rsi,[rip+0x378a2d]        # 2f20fe7 <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xa77>
    0x2ba85ba: mov    rdi,rbx
    0x2ba85bd: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba85c2: lea    rsi,[r14+0x208]
    0x2ba85c9: mov    rdi,rbx
    0x2ba85cc: call   1f1ccc0 <AutoVariableString& operator<< <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba85d1: lea    rsi,[rip+0x378a76]        # 2f2104e <typeinfo name for GameCore::City::BuildQueue::RemoveDistrictProgress(GameCore::District::Instance*)::$_3+0xade>
    0x2ba85d8: mov    rdi,rbx
    0x2ba85db: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba85e0: lea    rsi,[r14+0x230]
    0x2ba85e7: mov    rdi,rbx
    0x2ba85ea: call   1ef8580 <AutoVariableString& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba85ef: lea    rsi,[rip+0x3c1c44]        # 2f6a23a <RecycledIDContainerVersion_Current+0x626>
    0x2ba85f6: mov    rdi,rbx
    0x2ba85f9: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba85fe: lea    rsi,[r14+0x258]
    0x2ba8605: mov    rdi,rbx
    0x2ba8608: call   1ef8580 <AutoVariableString& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba860d: lea    rsi,[rip+0x3c1c53]        # 2f6a267 <RecycledIDContainerVersion_Current+0x653>
    0x2ba8614: mov    rdi,rbx
    0x2ba8617: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba861c: lea    rsi,[r14+0x280]
    0x2ba8623: mov    rdi,rbx
    0x2ba8626: call   1e54420 <AutoVariableString& operator<< <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba862b: lea    rsi,[rip+0x3c1c46]        # 2f6a278 <RecycledIDContainerVersion_Current+0x664>
    0x2ba8632: mov    rdi,rbx
    0x2ba8635: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba863a: lea    rsi,[r14+0x2a8]
    0x2ba8641: mov    rdi,rbx
    0x2ba8644: call   1e54420 <AutoVariableString& operator<< <Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<GameCore::UnitTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba8649: lea    rsi,[rip+0x3c1c40]        # 2f6a290 <RecycledIDContainerVersion_Current+0x67c>
    0x2ba8650: mov    rdi,rbx
    0x2ba8653: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8658: lea    rsi,[r14+0x2d0]
    0x2ba865f: mov    rdi,rbx
    0x2ba8662: call   1e50020 <AutoVariableString& operator<< <eastl::hash_map<unsigned int, eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<eastl::hash_map<unsigned int, eastl::hash_map<unsigned int, unsigned int, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, eastl::hash<unsigned int>, eastl::equal_to<unsigned int>, eastl::allocator, false>, GameCore::Player::Units> const&)@plt>
    0x2ba8667: lea    rsi,[rip+0x3c1c3d]        # 2f6a2ab <RecycledIDContainerVersion_Current+0x697>
    0x2ba866e: mov    rdi,rbx
    0x2ba8671: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8676: lea    rsi,[r14+0x320]
    0x2ba867d: mov    rdi,rbx
    0x2ba8680: call   1ef8580 <AutoVariableString& operator<< <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Units> const&)@plt>
    0x2ba8685: lea    rsi,[rip+0x3c1c36]        # 2f6a2c2 <RecycledIDContainerVersion_Current+0x6ae>
    0x2ba868c: mov    rdi,rbx
    0x2ba868f: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2ba8694: add    r14,0x348
    0x2ba869b: mov    rdi,rbx
    0x2ba869e: mov    rsi,r14
    0x2ba86a1: call   1efa170 <AutoVariableString& operator<< <int, GameCore::Player::Units>(AutoVariableString&, FAutoVariable<int, GameCore::Player::Units> const&)@plt>
    0x2ba86a6: mov    rax,rbx
    0x2ba86a9: add    rsp,0x8
    0x2ba86ad: pop    rbx
    0x2ba86ae: pop    r14
    0x2ba86b0: ret
    0x2ba86b1: mov    r14,rax
    0x2ba86b4: mov    rdi,rbx
    0x2ba86b7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ba86bc: mov    rdi,r14
    0x2ba86bf: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ba84f0);
}

} // namespace GameCore::Player
