#include "xp2/GameCore/AI/Operation/OperationTarget.hpp"

namespace xp2::GameCore::AI::Operation {

// XP2 pending 0x215cc70
xp2::Type<"AutoVariableString"> OperationTarget::toString() const {
    /* XP2 assembly
    0x215cc70: push   rbp
    0x215cc71: push   r15
    0x215cc73: push   r14
    0x215cc75: push   r13
    0x215cc77: push   r12
    0x215cc79: push   rbx
    0x215cc7a: push   rax
    0x215cc7b: mov    rbx,rsi
    0x215cc7e: mov    r14,rdi
    0x215cc81: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x215cc86: mov    esi,0x40
    0x215cc8b: mov    rdi,r14
    0x215cc8e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x215cc93: mov    r15d,DWORD PTR [rbx]
    0x215cc96: mov    r12d,DWORD PTR [rbx+0x4]
    0x215cc9a: mov    r13d,DWORD PTR [rbx+0x8]
    0x215cc9e: mov    ebp,DWORD PTR [rbx+0xc]
    0x215cca1: add    rbx,0x18
    0x215cca5: mov    rdi,rbx
    0x215cca8: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x215ccad: mov    DWORD PTR [rsp],eax
    0x215ccb0: lea    rsi,[rip+0xccf97c]        # 2e2c633 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x1d3>
    0x215ccb7: xor    eax,eax
    0x215ccb9: mov    rdi,r14
    0x215ccbc: mov    edx,r15d
    0x215ccbf: mov    ecx,r12d
    0x215ccc2: mov    r8d,r13d
    0x215ccc5: mov    r9d,ebp
    0x215ccc8: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x215cccd: mov    rax,r14
    0x215ccd0: add    rsp,0x8
    0x215ccd4: pop    rbx
    0x215ccd5: pop    r12
    0x215ccd7: pop    r13
    0x215ccd9: pop    r14
    0x215ccdb: pop    r15
    0x215ccdd: pop    rbp
    0x215ccde: ret
    0x215ccdf: mov    rbx,rax
    0x215cce2: mov    rdi,r14
    0x215cce5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x215ccea: mov    rdi,rbx
    0x215cced: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x215cc70);
}

// XP2 pending 0x215e040
OperationTarget::OperationTarget() {
    /* XP2 assembly
    0x215e040: push   rbx
    0x215e041: mov    rbx,rdi
    0x215e044: mov    QWORD PTR [rbx],0xffffffffffffffff
    0x215e04b: lea    rdi,[rbx+0x8]
    0x215e04f: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x215e054: lea    rdi,[rbx+0x10]
    0x215e058: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x215e05d: add    rbx,0x18
    0x215e061: mov    rdi,rbx
    0x215e064: pop    rbx
    0x215e065: jmp    1ec5980 <GameCore::Player::ComponentID::ComponentID()@plt>
    */
    xp2::unimplemented(0x215e040);
}

// XP2 pending 0x216d740
GameCore::AI::Operation::OperationTarget & OperationTarget::operator=(GameCore::AI::Operation::OperationTarget &&) {
    /* XP2 assembly
    0x216d740: push   rbx
    0x216d741: mov    rbx,rdi
    0x216d744: mov    rax,QWORD PTR [rsi]
    0x216d747: mov    QWORD PTR [rbx],rax
    0x216d74a: mov    rax,QWORD PTR [rsi+0x8]
    0x216d74e: mov    QWORD PTR [rbx+0x8],rax
    0x216d752: mov    rax,QWORD PTR [rsi+0x10]
    0x216d756: mov    QWORD PTR [rbx+0x10],rax
    0x216d75a: lea    rdi,[rbx+0x18]
    0x216d75e: add    rsi,0x18
    0x216d762: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x216d767: mov    rax,rbx
    0x216d76a: pop    rbx
    0x216d76b: ret
    */
    xp2::unimplemented(0x216d740);
}

// XP2 pending 0x216fdb0
GameCore::AI::Operation::OperationTarget & OperationTarget::operator=(const GameCore::AI::Operation::OperationTarget &) {
    /* XP2 assembly
    0x216fdb0: push   rbx
    0x216fdb1: mov    rbx,rdi
    0x216fdb4: mov    rax,QWORD PTR [rsi+0x10]
    0x216fdb8: mov    QWORD PTR [rbx+0x10],rax
    0x216fdbc: movups xmm0,XMMWORD PTR [rsi]
    0x216fdbf: movups XMMWORD PTR [rbx],xmm0
    0x216fdc2: lea    rdi,[rbx+0x18]
    0x216fdc6: add    rsi,0x18
    0x216fdca: call   1faf400 <GameCore::Player::ComponentID::operator=(GameCore::Player::ComponentID const&)@plt>
    0x216fdcf: mov    rax,rbx
    0x216fdd2: pop    rbx
    0x216fdd3: ret
    */
    xp2::unimplemented(0x216fdb0);
}

} // namespace xp2::GameCore::AI::Operation
