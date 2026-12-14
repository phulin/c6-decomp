#include "xp2/GameEffects/SimpleRequirementSetDefinition.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2430cd0
// XP2 pending 0x2430d00
SimpleRequirementSetDefinition::~SimpleRequirementSetDefinition() {
    /* XP2 assembly
    0x2430cd0: push   rbx
    0x2430cd1: mov    rbx,rdi
    0x2430cd4: mov    rax,QWORD PTR [rip+0x16e7345]        # 3b18020 <vtable for GameEffects::SimpleRequirementSetDefinition+0xef430>
    0x2430cdb: add    rax,0x10
    0x2430cdf: mov    QWORD PTR [rbx],rax
    0x2430ce2: lea    rdi,[rbx+0x28]
    0x2430ce6: call   1f6aa00 <std::__1::__vector_base<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >, GameEffects::Memory::Allocator<std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> > > >::~__vector_base()@plt>
    0x2430ceb: lea    rdi,[rbx+0x8]
    0x2430cef: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430cf4: mov    rdi,rbx
    0x2430cf7: pop    rbx
    0x2430cf8: jmp    1e8a430 <GameEffects::IRequirementSetDefinition::~IRequirementSetDefinition()@plt>
    */
    /* XP2 assembly
    0x2430d00: push   rbx
    0x2430d01: mov    rbx,rdi
    0x2430d04: call   1fb1250 <GameEffects::SimpleRequirementSetDefinition::~SimpleRequirementSetDefinition()@plt>
    0x2430d09: mov    rdi,rbx
    0x2430d0c: pop    rbx
    0x2430d0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430cd0);
}

} // namespace xp2::GameEffects
