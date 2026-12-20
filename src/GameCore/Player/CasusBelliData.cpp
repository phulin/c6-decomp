#include "GameCore/Player/CasusBelliData.hpp"

namespace GameCore::Player {

// XP2 pending 0x2ab8d10
AutoVariableString CasusBelliData::toString() const {
    /* XP2 assembly
    0x2ab8d10: push   r15
    0x2ab8d12: push   r14
    0x2ab8d14: push   r12
    0x2ab8d16: push   rbx
    0x2ab8d17: push   rax
    0x2ab8d18: mov    rbx,rsi
    0x2ab8d1b: mov    r14,rdi
    0x2ab8d1e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ab8d23: movzx  edx,BYTE PTR [rbx]
    0x2ab8d26: movzx  ecx,BYTE PTR [rbx+0x1]
    0x2ab8d2a: movzx  r8d,BYTE PTR [rbx+0x2]
    0x2ab8d2f: movzx  r9d,BYTE PTR [rbx+0x3]
    0x2ab8d34: movzx  r10d,BYTE PTR [rbx+0x4]
    0x2ab8d39: movzx  r11d,BYTE PTR [rbx+0x5]
    0x2ab8d3e: movzx  r15d,BYTE PTR [rbx+0x6]
    0x2ab8d43: movzx  r12d,BYTE PTR [rbx+0x7]
    0x2ab8d48: movzx  ebx,BYTE PTR [rbx+0x8]
    0x2ab8d4c: sub    rsp,0x8
    0x2ab8d50: lea    rsi,[rip+0x4a2557]        # 2f5b2ae <typeinfo name for GameCore::Player::Diplomacy::ExpelFromTerritory(GameCore::PlayerTypes, GameCore::Player::Diplomacy::ExpelReason, GameCore::PlotCoord*)::$_1+0x181e>
    0x2ab8d57: mov    eax,0x0
    0x2ab8d5c: mov    rdi,r14
    0x2ab8d5f: push   rbx
    0x2ab8d60: push   r12
    0x2ab8d62: push   r15
    0x2ab8d64: push   r11
    0x2ab8d66: push   r10
    0x2ab8d68: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ab8d6d: add    rsp,0x30
    0x2ab8d71: mov    rax,r14
    0x2ab8d74: add    rsp,0x8
    0x2ab8d78: pop    rbx
    0x2ab8d79: pop    r12
    0x2ab8d7b: pop    r14
    0x2ab8d7d: pop    r15
    0x2ab8d7f: ret
    0x2ab8d80: mov    rbx,rax
    0x2ab8d83: mov    rdi,r14
    0x2ab8d86: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ab8d8b: mov    rdi,rbx
    0x2ab8d8e: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ab8d10);
}

// Linux XP2 RVA 0x2acc2f0
CasusBelliData::CasusBelliData()
    : m_bHolyWar(false),
      m_bReconquestWar(false),
      m_bLiberationWar(false),
      m_bProtectorateWar(false),
      m_bColonialWar(false),
      m_bTerritorialWar(false),
      m_bGoldenAgeWar(false),
      m_bRetributionWar(false),
      m_bIdeologicalWar(false) {}

namespace {
constexpr bool CasusBelliData::*causes[]{
    &CasusBelliData::m_bHolyWar,
    &CasusBelliData::m_bReconquestWar,
    &CasusBelliData::m_bLiberationWar,
    &CasusBelliData::m_bProtectorateWar,
    &CasusBelliData::m_bColonialWar,
    &CasusBelliData::m_bTerritorialWar,
    &CasusBelliData::m_bGoldenAgeWar,
    &CasusBelliData::m_bRetributionWar,
    &CasusBelliData::m_bIdeologicalWar
};
}

bool& CasusBelliData::operator[](unsigned slot) { return this->*causes[slot]; }
bool CasusBelliData::operator[](unsigned slot) const { return this->*causes[slot]; }

} // namespace GameCore::Player
