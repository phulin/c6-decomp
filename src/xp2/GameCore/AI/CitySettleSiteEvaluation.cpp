#include "xp2/GameCore/AI/CitySettleSiteEvaluation.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x211edb0
xp2::Type<"AutoVariableString"> CitySettleSiteEvaluation::toString() const {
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

// XP2 pending 0x21281e0
CitySettleSiteEvaluation::CitySettleSiteEvaluation() {
    /* XP2 assembly
    0x21281e0: push   rbx
    0x21281e1: mov    rbx,rdi
    0x21281e4: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21281e9: add    rbx,0x8
    0x21281ed: mov    esi,0xffffffff
    0x21281f2: mov    rdi,rbx
    0x21281f5: pop    rbx
    0x21281f6: jmp    1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    */
    xp2::unimplemented(0x21281e0);
}

// XP2 pending 0x212bfa0
CitySettleSiteEvaluation::CitySettleSiteEvaluation(GameCore::AI::CitySettleSiteEvaluation &&) {
    /* XP2 assembly
    0x212bfa0: push   r14
    0x212bfa2: push   rbx
    0x212bfa3: push   rax
    0x212bfa4: mov    r14,rsi
    0x212bfa7: mov    rbx,rdi
    0x212bfaa: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x212bfaf: add    rbx,0x8
    0x212bfb3: add    r14,0x8
    0x212bfb7: mov    rdi,rbx
    0x212bfba: mov    rsi,r14
    0x212bfbd: add    rsp,0x8
    0x212bfc1: pop    rbx
    0x212bfc2: pop    r14
    0x212bfc4: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x212bfa0);
}

// XP2 pending 0x212d0b0
GameCore::AI::CitySettleSiteEvaluation & CitySettleSiteEvaluation::operator=(const GameCore::AI::CitySettleSiteEvaluation &) {
    /* XP2 assembly
    0x212d0b0: push   rbx
    0x212d0b1: mov    rbx,rdi
    0x212d0b4: mov    rax,QWORD PTR [rsi]
    0x212d0b7: mov    QWORD PTR [rbx],rax
    0x212d0ba: lea    rdi,[rbx+0x8]
    0x212d0be: add    rsi,0x8
    0x212d0c2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x212d0c7: mov    rax,rbx
    0x212d0ca: pop    rbx
    0x212d0cb: ret
    */
    xp2::unimplemented(0x212d0b0);
}

// XP2 pending 0x212d7f0
bool CitySettleSiteEvaluation::operator<(const GameCore::AI::CitySettleSiteEvaluation & other) const {
    /* XP2 assembly
    0x212d7f0: add    rdi,0x8
    0x212d7f4: add    rsi,0x8
    0x212d7f8: jmp    1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    */
    xp2::unimplemented(0x212d7f0);
}

// XP2 pending 0x212d800
GameCore::AI::CitySettleSiteEvaluation & CitySettleSiteEvaluation::operator=(GameCore::AI::CitySettleSiteEvaluation &&) {
    /* XP2 assembly
    0x212d800: push   rbx
    0x212d801: mov    rbx,rdi
    0x212d804: mov    rax,QWORD PTR [rsi]
    0x212d807: mov    QWORD PTR [rbx],rax
    0x212d80a: lea    rdi,[rbx+0x8]
    0x212d80e: add    rsi,0x8
    0x212d812: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x212d817: mov    rax,rbx
    0x212d81a: pop    rbx
    0x212d81b: ret
    */
    xp2::unimplemented(0x212d800);
}

// XP2 pending 0x2134520
CitySettleSiteEvaluation::CitySettleSiteEvaluation(const GameCore::AI::CitySettleSiteEvaluation &) {
    /* XP2 assembly
    0x2134520: push   r14
    0x2134522: push   rbx
    0x2134523: push   rax
    0x2134524: mov    r14,rsi
    0x2134527: mov    rbx,rdi
    0x213452a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x213452f: add    rbx,0x8
    0x2134533: add    r14,0x8
    0x2134537: mov    rdi,rbx
    0x213453a: mov    rsi,r14
    0x213453d: add    rsp,0x8
    0x2134541: pop    rbx
    0x2134542: pop    r14
    0x2134544: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x2134520);
}

} // namespace xp2::GameCore::AI
