#include "xp2/GameCore/Barbarian/CampLocationEvaluation.hpp"

namespace xp2::GameCore::Barbarian {

// XP2 pending 0x2831f50
xp2::Type<"AutoVariableString"> CampLocationEvaluation::toString() const {
    /* XP2 assembly
    0x2831f50: push   rbx
    0x2831f51: mov    rbx,rdi
    0x2831f54: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2831f59: mov    rax,rbx
    0x2831f5c: pop    rbx
    0x2831f5d: ret
    */
    xp2::unimplemented(0x2831f50);
}

// XP2 pending 0x283cc80
CampLocationEvaluation::CampLocationEvaluation(GameCore::Barbarian::CampLocationEvaluation &&) {
    /* XP2 assembly
    0x283cc80: push   r14
    0x283cc82: push   rbx
    0x283cc83: push   rax
    0x283cc84: mov    r14,rsi
    0x283cc87: mov    rbx,rdi
    0x283cc8a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x283cc8f: add    rbx,0x8
    0x283cc93: add    r14,0x8
    0x283cc97: mov    rdi,rbx
    0x283cc9a: mov    rsi,r14
    0x283cc9d: add    rsp,0x8
    0x283cca1: pop    rbx
    0x283cca2: pop    r14
    0x283cca4: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x283cc80);
}

// XP2 pending 0x283ce40
GameCore::Barbarian::CampLocationEvaluation & CampLocationEvaluation::operator=(const GameCore::Barbarian::CampLocationEvaluation &) {
    /* XP2 assembly
    0x283ce40: push   rbx
    0x283ce41: mov    rbx,rdi
    0x283ce44: mov    rax,QWORD PTR [rsi]
    0x283ce47: mov    QWORD PTR [rbx],rax
    0x283ce4a: lea    rdi,[rbx+0x8]
    0x283ce4e: add    rsi,0x8
    0x283ce52: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x283ce57: mov    rax,rbx
    0x283ce5a: pop    rbx
    0x283ce5b: ret
    */
    xp2::unimplemented(0x283ce40);
}

// XP2 pending 0x283d590
GameCore::Barbarian::CampLocationEvaluation & CampLocationEvaluation::operator=(GameCore::Barbarian::CampLocationEvaluation &&) {
    /* XP2 assembly
    0x283d590: push   rbx
    0x283d591: mov    rbx,rdi
    0x283d594: mov    rax,QWORD PTR [rsi]
    0x283d597: mov    QWORD PTR [rbx],rax
    0x283d59a: lea    rdi,[rbx+0x8]
    0x283d59e: add    rsi,0x8
    0x283d5a2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x283d5a7: mov    rax,rbx
    0x283d5aa: pop    rbx
    0x283d5ab: ret
    */
    xp2::unimplemented(0x283d590);
}

} // namespace xp2::GameCore::Barbarian
