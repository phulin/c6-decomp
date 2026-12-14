#include "xp2/GameCore/AI/TacticalUnit.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x21a3520
TacticalUnit::TacticalUnit() {
    /* XP2 assembly
    0x21a3520: push   rbx
    0x21a3521: mov    rbx,rdi
    0x21a3524: lea    rdi,[rbx+0xc]
    0x21a3528: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x21a352d: mov    QWORD PTR [rbx],0x0
    0x21a3534: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x21a353b: mov    QWORD PTR [rbx+0x18],0x0
    0x21a3543: mov    eax,0xffffffff
    0x21a3548: mov    QWORD PTR [rbx+0x20],rax
    0x21a354c: mov    DWORD PTR [rbx+0x28],0x0
    0x21a3553: pop    rbx
    0x21a3554: ret
    */
    xp2::unimplemented(0x21a3520);
}

// XP2 pending 0x21a3560
void TacticalUnit::SetID(int iID) {
    /* XP2 assembly
    0x21a3560: mov    DWORD PTR [rdi],esi
    0x21a3562: ret
    */
    xp2::unimplemented(0x21a3560);
}

// XP2 pending 0x21a3570
void TacticalUnit::SetUnitType(GameCore::UnitTypes type) {
    /* XP2 assembly
    0x21a3570: mov    DWORD PTR [rdi+0x20],esi
    0x21a3573: ret
    */
    xp2::unimplemented(0x21a3570);
}

// XP2 pending 0x21a3580
void TacticalUnit::SetAuxIntData(int iAuxData) {
    /* XP2 assembly
    0x21a3580: mov    DWORD PTR [rdi+0x4],esi
    0x21a3583: ret
    */
    xp2::unimplemented(0x21a3580);
}

// XP2 pending 0x21a3600
void TacticalUnit::SetTarget(const GameCore::Map::Plot::Instance * pPlot) {
    /* XP2 assembly
    0x21a3600: mov    QWORD PTR [rdi+0x18],rsi
    0x21a3604: ret
    */
    xp2::unimplemented(0x21a3600);
}

// XP2 pending 0x21a3690
GameCore::UnitTypes TacticalUnit::GetUnitType() const {
    /* XP2 assembly
    0x21a3690: mov    eax,DWORD PTR [rdi+0x20]
    0x21a3693: ret
    */
    xp2::unimplemented(0x21a3690);
}

// XP2 pending 0x21a36a0
int TacticalUnit::GetID() const {
    /* XP2 assembly
    0x21a36a0: mov    eax,DWORD PTR [rdi]
    0x21a36a2: ret
    */
    xp2::unimplemented(0x21a36a0);
}

// XP2 pending 0x21a36d0
void TacticalUnit::SetIntermediateLocation(const GameCore::PlotCoord & loc) {
    /* XP2 assembly
    0x21a36d0: mov    rax,QWORD PTR [rsi]
    0x21a36d3: mov    QWORD PTR [rdi+0xc],rax
    0x21a36d7: ret
    */
    xp2::unimplemented(0x21a36d0);
}

// XP2 pending 0x21a3930
int TacticalUnit::GetExpectedSelfDamage() const {
    /* XP2 assembly
    0x21a3930: mov    eax,DWORD PTR [rdi+0x28]
    0x21a3933: ret
    */
    xp2::unimplemented(0x21a3930);
}

// XP2 pending 0x21a3940
int TacticalUnit::GetExpectedTargetDamage() const {
    /* XP2 assembly
    0x21a3940: mov    eax,DWORD PTR [rdi+0x24]
    0x21a3943: ret
    */
    xp2::unimplemented(0x21a3940);
}

// XP2 pending 0x21a3990
TacticalUnit::TacticalUnit(const GameCore::AI::TacticalUnit &) {
    /* XP2 assembly
    0x21a3990: push   r14
    0x21a3992: push   rbx
    0x21a3993: push   rax
    0x21a3994: mov    rbx,rsi
    0x21a3997: mov    r14,rdi
    0x21a399a: mov    eax,DWORD PTR [rbx+0x8]
    0x21a399d: mov    DWORD PTR [r14+0x8],eax
    0x21a39a1: mov    rax,QWORD PTR [rbx]
    0x21a39a4: mov    QWORD PTR [r14],rax
    0x21a39a7: lea    rdi,[r14+0xc]
    0x21a39ab: lea    rsi,[rbx+0xc]
    0x21a39af: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a39b4: mov    eax,DWORD PTR [rbx+0x28]
    0x21a39b7: mov    DWORD PTR [r14+0x28],eax
    0x21a39bb: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x21a39bf: movups XMMWORD PTR [r14+0x18],xmm0
    0x21a39c4: add    rsp,0x8
    0x21a39c8: pop    rbx
    0x21a39c9: pop    r14
    0x21a39cb: ret
    */
    xp2::unimplemented(0x21a3990);
}

// XP2 pending 0x21a3a10
const GameCore::PlotCoord & TacticalUnit::GetIntermediateLocation() const {
    /* XP2 assembly
    0x21a3a10: lea    rax,[rdi+0xc]
    0x21a3a14: ret
    */
    xp2::unimplemented(0x21a3a10);
}

// XP2 pending 0x21a3a20
const GameCore::Map::Plot::Instance * TacticalUnit::GetTarget() const {
    /* XP2 assembly
    0x21a3a20: mov    rax,QWORD PTR [rdi+0x18]
    0x21a3a24: ret
    */
    xp2::unimplemented(0x21a3a20);
}

// XP2 pending 0x21a3a60
int TacticalUnit::GetAuxIntData() const {
    /* XP2 assembly
    0x21a3a60: mov    eax,DWORD PTR [rdi+0x4]
    0x21a3a63: ret
    */
    xp2::unimplemented(0x21a3a60);
}

// XP2 pending 0x21a3bb0
void TacticalUnit::SetMovesToTarget(int iMoves) {
    /* XP2 assembly
    0x21a3bb0: mov    DWORD PTR [rdi+0x8],esi
    0x21a3bb3: ret
    */
    xp2::unimplemented(0x21a3bb0);
}

// XP2 pending 0x21a3c10
void TacticalUnit::SetExpectedTargetDamage(int damage) {
    /* XP2 assembly
    0x21a3c10: mov    DWORD PTR [rdi+0x24],esi
    0x21a3c13: ret
    */
    xp2::unimplemented(0x21a3c10);
}

// XP2 pending 0x21a3c20
void TacticalUnit::SetExpectedSelfDamage(int damage) {
    /* XP2 assembly
    0x21a3c20: mov    DWORD PTR [rdi+0x28],esi
    0x21a3c23: ret
    */
    xp2::unimplemented(0x21a3c20);
}

// XP2 pending 0x21a68d0
TacticalUnit::TacticalUnit(GameCore::AI::TacticalUnit &&) {
    /* XP2 assembly
    0x21a68d0: push   r14
    0x21a68d2: push   rbx
    0x21a68d3: push   rax
    0x21a68d4: mov    rbx,rsi
    0x21a68d7: mov    r14,rdi
    0x21a68da: mov    eax,DWORD PTR [rbx+0x8]
    0x21a68dd: mov    DWORD PTR [r14+0x8],eax
    0x21a68e1: mov    rax,QWORD PTR [rbx]
    0x21a68e4: mov    QWORD PTR [r14],rax
    0x21a68e7: lea    rdi,[r14+0xc]
    0x21a68eb: lea    rsi,[rbx+0xc]
    0x21a68ef: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x21a68f4: mov    eax,DWORD PTR [rbx+0x28]
    0x21a68f7: mov    DWORD PTR [r14+0x28],eax
    0x21a68fb: movups xmm0,XMMWORD PTR [rbx+0x18]
    0x21a68ff: movups XMMWORD PTR [r14+0x18],xmm0
    0x21a6904: add    rsp,0x8
    0x21a6908: pop    rbx
    0x21a6909: pop    r14
    0x21a690b: ret
    */
    xp2::unimplemented(0x21a68d0);
}

// XP2 pending 0x21a6d10
bool TacticalUnit::operator<(const GameCore::AI::TacticalUnit & unit) const {
    /* XP2 assembly
    0x21a6d10: push   rbp
    0x21a6d11: push   rbx
    0x21a6d12: push   rax
    0x21a6d13: mov    rbx,rsi
    0x21a6d16: call   1eed130 <GameCore::AI::TacticalUnit::GetMovesToTarget() const@plt>
    0x21a6d1b: mov    ebp,eax
    0x21a6d1d: mov    rdi,rbx
    0x21a6d20: call   1eed130 <GameCore::AI::TacticalUnit::GetMovesToTarget() const@plt>
    0x21a6d25: cmp    ebp,eax
    0x21a6d27: setl   al
    0x21a6d2a: add    rsp,0x8
    0x21a6d2e: pop    rbx
    0x21a6d2f: pop    rbp
    0x21a6d30: ret
    */
    xp2::unimplemented(0x21a6d10);
}

// XP2 pending 0x21a6d40
int TacticalUnit::GetMovesToTarget() const {
    /* XP2 assembly
    0x21a6d40: mov    eax,DWORD PTR [rdi+0x8]
    0x21a6d43: ret
    */
    xp2::unimplemented(0x21a6d40);
}

} // namespace xp2::GameCore::AI
