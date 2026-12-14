#include "xp2/GameCore/Player/DistrictCreateUnit.hpp"

namespace xp2::GameCore::Player {

// XP2 pending 0x2ae4410
DistrictCreateUnit::DistrictCreateUnit() {
    /* XP2 assembly
    0x2ae4410: push   rbx
    0x2ae4411: mov    rbx,rdi
    0x2ae4414: mov    DWORD PTR [rbx],0xffffffff
    0x2ae441a: lea    rdi,[rip+0x319bed]        # 2dfe00e <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x4de>
    0x2ae4421: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2ae4426: mov    DWORD PTR [rbx+0x4],eax
    0x2ae4429: pop    rbx
    0x2ae442a: ret
    */
    xp2::unimplemented(0x2ae4410);
}

// XP2 pending 0x2ae48b0
xp2::Type<"AutoVariableString"> DistrictCreateUnit::toString() const {
    /* XP2 assembly
    0x2ae48b0: push   r14
    0x2ae48b2: push   rbx
    0x2ae48b3: push   rax
    0x2ae48b4: mov    r14,rsi
    0x2ae48b7: mov    rbx,rdi
    0x2ae48ba: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2ae48bf: mov    esi,0x100
    0x2ae48c4: mov    rdi,rbx
    0x2ae48c7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2ae48cc: mov    edx,DWORD PTR [r14]
    0x2ae48cf: mov    ecx,DWORD PTR [r14+0x4]
    0x2ae48d3: lea    rsi,[rip+0x47916b]        # 2f5da45 <RecycledIDContainerVersion_Current+0x2bd>
    0x2ae48da: xor    eax,eax
    0x2ae48dc: mov    rdi,rbx
    0x2ae48df: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2ae48e4: mov    rax,rbx
    0x2ae48e7: add    rsp,0x8
    0x2ae48eb: pop    rbx
    0x2ae48ec: pop    r14
    0x2ae48ee: ret
    0x2ae48ef: mov    r14,rax
    0x2ae48f2: mov    rdi,rbx
    0x2ae48f5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2ae48fa: mov    rdi,r14
    0x2ae48fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2ae48b0);
}

} // namespace xp2::GameCore::Player
