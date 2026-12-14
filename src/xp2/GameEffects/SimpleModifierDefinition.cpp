#include "xp2/GameEffects/SimpleModifierDefinition.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x2430c20
// XP2 pending 0x2430c60
SimpleModifierDefinition::~SimpleModifierDefinition() {
    /* XP2 assembly
    0x2430c20: push   rbx
    0x2430c21: mov    rbx,rdi
    0x2430c24: mov    rax,QWORD PTR [rip+0x16d681d]        # 3b07448 <vtable for GameEffects::SimpleModifierDefinition+0xde958>
    0x2430c2b: add    rax,0x10
    0x2430c2f: mov    QWORD PTR [rbx],rax
    0x2430c32: lea    rdi,[rbx+0x68]
    0x2430c36: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430c3b: lea    rdi,[rbx+0x50]
    0x2430c3f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430c44: lea    rdi,[rbx+0x38]
    0x2430c48: call   1ec2d40 <std::__1::__vector_base<GameEffects::ArgumentDefinition, GameEffects::Memory::Allocator<GameEffects::ArgumentDefinition> >::~__vector_base()@plt>
    0x2430c4d: lea    rdi,[rbx+0x18]
    0x2430c51: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2430c56: mov    rdi,rbx
    0x2430c59: pop    rbx
    0x2430c5a: jmp    1eb4620 <GameEffects::IModifierDefinition::~IModifierDefinition()@plt>
    */
    /* XP2 assembly
    0x2430c60: push   rbx
    0x2430c61: mov    rbx,rdi
    0x2430c64: call   1ede820 <GameEffects::SimpleModifierDefinition::~SimpleModifierDefinition()@plt>
    0x2430c69: mov    rdi,rbx
    0x2430c6c: pop    rbx
    0x2430c6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2430c20);
}

} // namespace xp2::GameEffects
