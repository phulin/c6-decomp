#include "xp2/GameCore/City/YieldPerTerrainType.hpp"

namespace xp2::GameCore::City {

// XP2 pending 0x289cb10
YieldPerTerrainType::YieldPerTerrainType() {
    /* XP2 assembly
    0x289cb10: add    rdi,0x8
    0x289cb14: jmp    1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    */
    xp2::unimplemented(0x289cb10);
}

// XP2 pending 0x289cd50
xp2::Type<"AutoVariableString"> YieldPerTerrainType::toString() const {
    /* XP2 assembly
    0x289cd50: push   rbp
    0x289cd51: push   r15
    0x289cd53: push   r14
    0x289cd55: push   rbx
    0x289cd56: push   rax
    0x289cd57: mov    rbx,rsi
    0x289cd5a: mov    r14,rdi
    0x289cd5d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x289cd62: mov    esi,0x100
    0x289cd67: mov    rdi,r14
    0x289cd6a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x289cd6f: mov    r15d,DWORD PTR [rbx]
    0x289cd72: mov    ebp,DWORD PTR [rbx+0x4]
    0x289cd75: add    rbx,0x8
    0x289cd79: mov    rdi,rbx
    0x289cd7c: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x289cd81: mov    ebx,eax
    0x289cd83: lea    rsi,[rip+0x686bd0]        # 2f2395a <typeinfo name for GameCore::City::Instance::SubscribeToSignals()::$_5+0xb4a>
    0x289cd8a: xor    eax,eax
    0x289cd8c: mov    rdi,r14
    0x289cd8f: mov    edx,r15d
    0x289cd92: mov    ecx,ebp
    0x289cd94: mov    r8d,ebx
    0x289cd97: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x289cd9c: mov    rax,r14
    0x289cd9f: add    rsp,0x8
    0x289cda3: pop    rbx
    0x289cda4: pop    r14
    0x289cda6: pop    r15
    0x289cda8: pop    rbp
    0x289cda9: ret
    0x289cdaa: mov    rbx,rax
    0x289cdad: mov    rdi,r14
    0x289cdb0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x289cdb5: mov    rdi,rbx
    0x289cdb8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x289cd50);
}

// XP2 pending 0x289e660
GameCore::City::YieldPerTerrainType & YieldPerTerrainType::operator=(const GameCore::City::YieldPerTerrainType &) {
    /* XP2 assembly
    0x289e660: push   rbx
    0x289e661: mov    rbx,rdi
    0x289e664: mov    rax,QWORD PTR [rsi]
    0x289e667: mov    QWORD PTR [rbx],rax
    0x289e66a: lea    rdi,[rbx+0x8]
    0x289e66e: add    rsi,0x8
    0x289e672: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x289e677: mov    rax,rbx
    0x289e67a: pop    rbx
    0x289e67b: ret
    */
    xp2::unimplemented(0x289e660);
}

// XP2 pending 0x289e770
YieldPerTerrainType::YieldPerTerrainType(const GameCore::City::YieldPerTerrainType &) {
    /* XP2 assembly
    0x289e770: mov    rax,QWORD PTR [rsi]
    0x289e773: mov    QWORD PTR [rdi],rax
    0x289e776: add    rdi,0x8
    0x289e77a: add    rsi,0x8
    0x289e77e: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x289e770);
}

// XP2 pending 0x28aa970
YieldPerTerrainType::YieldPerTerrainType(GameCore::City::YieldPerTerrainType &&) {
    /* XP2 assembly
    0x28aa970: mov    rax,QWORD PTR [rsi]
    0x28aa973: mov    QWORD PTR [rdi],rax
    0x28aa976: add    rdi,0x8
    0x28aa97a: add    rsi,0x8
    0x28aa97e: jmp    1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    */
    xp2::unimplemented(0x28aa970);
}

// XP2 pending 0x28aaac0
GameCore::City::YieldPerTerrainType & YieldPerTerrainType::operator=(GameCore::City::YieldPerTerrainType &&) {
    /* XP2 assembly
    0x28aaac0: push   rbx
    0x28aaac1: mov    rbx,rdi
    0x28aaac4: mov    rax,QWORD PTR [rsi]
    0x28aaac7: mov    QWORD PTR [rbx],rax
    0x28aaaca: lea    rdi,[rbx+0x8]
    0x28aaace: add    rsi,0x8
    0x28aaad2: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28aaad7: mov    rax,rbx
    0x28aaada: pop    rbx
    0x28aaadb: ret
    */
    xp2::unimplemented(0x28aaac0);
}

} // namespace xp2::GameCore::City
