#include "xp2/GameCore/Unit/Operations/XP2/BuildImprovementAdjacent.hpp"

namespace xp2::GameCore::Unit::Operations::XP2 {

// XP2 pending 0x2dc5260
BuildImprovementAdjacent::~BuildImprovementAdjacent() {
    /* XP2 assembly
    0x2dc5260: push   rbx
    0x2dc5261: mov    rbx,rdi
    0x2dc5264: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc5269: mov    rdi,rbx
    0x2dc526c: pop    rbx
    0x2dc526d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc5260);
}

// XP2 pending 0x2dc3c50
xp2::Type<"AutoVariableString"> BuildImprovementAdjacent::ClassParameters::toString() const {
    /* XP2 assembly
    0x2dc3c50: push   rbp
    0x2dc3c51: push   r14
    0x2dc3c53: push   rbx
    0x2dc3c54: sub    rsp,0x10
    0x2dc3c58: mov    rbx,rsi
    0x2dc3c5b: mov    r14,rdi
    0x2dc3c5e: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2dc3c63: mov    esi,0x80
    0x2dc3c68: mov    rdi,r14
    0x2dc3c6b: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2dc3c70: mov    ebp,DWORD PTR [rbx+0x14]
    0x2dc3c73: mov    edi,ebp
    0x2dc3c75: call   1e90ac0 <GameCore::Types::GetName(GameCore::ImprovementTypes)@plt>
    0x2dc3c7a: mov    rcx,rax
    0x2dc3c7d: mov    eax,DWORD PTR [rbx+0x8]
    0x2dc3c80: mov    r8d,DWORD PTR [rbx+0xc]
    0x2dc3c84: mov    r9d,DWORD PTR [rbx+0x10]
    0x2dc3c88: mov    DWORD PTR [rsp],eax
    0x2dc3c8b: lea    rsi,[rip+0x1d6483]        # 2f9a115 <typeinfo name for std::__1::default_delete<GameCore::Unit::Operations::XP2::BuildImprovement::ClassParameters>+0xd5>
    0x2dc3c92: xor    eax,eax
    0x2dc3c94: mov    rdi,r14
    0x2dc3c97: mov    edx,ebp
    0x2dc3c99: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2dc3c9e: mov    rax,r14
    0x2dc3ca1: add    rsp,0x10
    0x2dc3ca5: pop    rbx
    0x2dc3ca6: pop    r14
    0x2dc3ca8: pop    rbp
    0x2dc3ca9: ret
    0x2dc3caa: mov    rbx,rax
    0x2dc3cad: mov    rdi,r14
    0x2dc3cb0: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2dc3cb5: mov    rdi,rbx
    0x2dc3cb8: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2dc3c50);
}

// XP2 pending 0x2dc5240
BuildImprovementAdjacent::ClassParameters::~ClassParameters() {
    /* XP2 assembly
    0x2dc5240: push   rbx
    0x2dc5241: mov    rbx,rdi
    0x2dc5244: call   1f17660 <GameCore::SharedParameters::Instance::~Instance()@plt>
    0x2dc5249: mov    rdi,rbx
    0x2dc524c: pop    rbx
    0x2dc524d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2dc5240);
}

} // namespace xp2::GameCore::Unit::Operations::XP2
