#include "GameCore/AI/CitySettleSiteEvaluation.hpp"

namespace GameCore::AI {

// XP2 pending 0x211edb0
AutoVariableString CitySettleSiteEvaluation::toString() const {
    /* XP2 assembly
    0x211edb0: push   rbp
    0x211edb1: push   r15
    0x211edb3: push   r14
    0x211edb5: push   rbx
    0x211edb6: push   rax
    0x211edb7: mov    rbx,rsi
    0x211edba: mov    r14,rdi
    0x211edbd: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x211edc2: mov    esi,0x18
    0x211edc7: mov    rdi,r14
    0x211edca: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x211edcf: mov    r15d,DWORD PTR [rbx]
    0x211edd2: mov    ebp,DWORD PTR [rbx+0x4]
    0x211edd5: add    rbx,0x8
    0x211edd9: mov    rdi,rbx
    0x211eddc: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x211ede1: mov    ebx,eax
    0x211ede3: lea    rsi,[rip+0xd090e6]        # 2e27ed0 <typeinfo name for GameCore::Message::Slot<GameCore::AI::Governors, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Governors*, bool (GameCore::AI::Governors::*)(GameCore::AI::Control::Handle&))::{lambda(GameCore::AI::Control::Handle&)#1}+0x90>
    0x211edea: xor    eax,eax
    0x211edec: mov    rdi,r14
    0x211edef: mov    edx,r15d
    0x211edf2: mov    ecx,ebp
    0x211edf4: mov    r8d,ebx
    0x211edf7: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x211edfc: mov    rax,r14
    0x211edff: add    rsp,0x8
    0x211ee03: pop    rbx
    0x211ee04: pop    r14
    0x211ee06: pop    r15
    0x211ee08: pop    rbp
    0x211ee09: ret
    0x211ee0a: mov    rbx,rax
    0x211ee0d: mov    rdi,r14
    0x211ee10: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x211ee15: mov    rdi,rbx
    0x211ee18: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x211edb0);
}

// Linux XP2 RVA 0x21281e0
CitySettleSiteEvaluation::CitySettleSiteEvaluation() : Location(PlotCoord::Default()), Score(-1) {}

// Linux XP2 RVA 0x212bfa0
CitySettleSiteEvaluation::CitySettleSiteEvaluation(CitySettleSiteEvaluation&&) = default;

// Linux XP2 RVA 0x212d0b0
CitySettleSiteEvaluation& CitySettleSiteEvaluation::operator=(const CitySettleSiteEvaluation&) = default;

// Linux XP2 RVA 0x212d7f0
bool CitySettleSiteEvaluation::operator<(const CitySettleSiteEvaluation& other) const {
    return Score.raw > other.Score.raw;
}

// Linux XP2 RVA 0x212d800
CitySettleSiteEvaluation& CitySettleSiteEvaluation::operator=(CitySettleSiteEvaluation&&) = default;

// Linux XP2 RVA 0x2134520
CitySettleSiteEvaluation::CitySettleSiteEvaluation(const CitySettleSiteEvaluation&) = default;

} // namespace GameCore::AI
