#include "xp2/GameEffects/ModifierLibrary.hpp"

namespace xp2::GameEffects {

// XP2 pending 0x232ec40
ModifierLibrary::ModifierLibrary(GameEffects::Instance & gameEffects) {
    /* XP2 assembly
    0x232ec40: mov    rax,QWORD PTR [rip+0x17e8ce9]        # 3b17930 <vtable for GameEffects::ModifierLibrary+0xef340>
    0x232ec47: add    rax,0x10
    0x232ec4b: mov    QWORD PTR [rdi],rax
    0x232ec4e: mov    QWORD PTR [rdi+0x8],rsi
    0x232ec52: add    rdi,0x10
    0x232ec56: jmp    1e8bb70 <GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::FactoryRepository()@plt>
    */
    xp2::unimplemented(0x232ec40);
}

// XP2 pending 0x232ec60
// XP2 pending 0x232ec80
ModifierLibrary::~ModifierLibrary() {
    /* XP2 assembly
    0x232ec60: mov    rax,QWORD PTR [rip+0x17e8cc9]        # 3b17930 <vtable for GameEffects::ModifierLibrary+0xef340>
    0x232ec67: add    rax,0x10
    0x232ec6b: mov    QWORD PTR [rdi],rax
    0x232ec6e: add    rdi,0x10
    0x232ec72: jmp    1ed9150 <GameEffects::FactoryRepository<unsigned int, std::__1::shared_ptr<GameEffects::IModifierFactory> >::~FactoryRepository()@plt>
    */
    /* XP2 assembly
    0x232ec80: push   rbx
    0x232ec81: mov    rbx,rdi
    0x232ec84: call   1e03280 <GameEffects::ModifierLibrary::~ModifierLibrary()@plt>
    0x232ec89: mov    rdi,rbx
    0x232ec8c: pop    rbx
    0x232ec8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x232ec60);
}

} // namespace xp2::GameEffects
