#include "GameCore/Definition/WMD.hpp"
#include "c6/initialization/make_hash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x20e3270
const char* WMD::GetTypeName() const {
    return m_WeaponType.c_str();
}

// Linux XP2 RVA 0x221f370
void WMD::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221f390
void WMD::SetWeaponType(const char* weaponType) {
    m_WeaponType = weaponType ? weaponType : "";
    m_WeaponTypeHash = weaponType ? c6::initialization::MakeHash(weaponType) : 0;
}

// Linux XP2 RVA 0x22778d0
WMD::WMD() = default;

// Linux XP2 RVA 0x2281da0
// Linux XP2 RVA 0x2281dd0
WMD::~WMD() = default;

// XP2 pending 0x231f440
void WMD::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231f440: push   r14
    0x231f442: push   rbx
    0x231f443: push   rax
    0x231f444: mov    r14,rsi
    0x231f447: mov    rbx,rdi
    0x231f44a: call   1f2ecd0 <GameCore::Definition::WMD::GetTypeName() const@plt>
    0x231f44f: mov    rdi,rbx
    0x231f452: mov    rsi,r14
    0x231f455: mov    rdx,rax
    0x231f458: add    rsp,0x8
    0x231f45c: pop    rbx
    0x231f45d: pop    r14
    0x231f45f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231f440);
}

// Linux XP2 RVA 0x295c090
const char* WMD::GetName() const {
    return m_Name.c_str();
}

} // namespace GameCore::Definition
