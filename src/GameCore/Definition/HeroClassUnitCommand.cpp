#include "GameCore/Definition/HeroClassUnitCommand.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21fee90
void HeroClassUnitCommand::SetHeroClassType(const char * heroClassType) {
    /* XP2 assembly
    0x21fee90: push   r14
    0x21fee92: push   rbx
    0x21fee93: push   rax
    0x21fee94: mov    rbx,rsi
    0x21fee97: mov    r14,rdi
    0x21fee9a: lea    rdi,[r14+0x20]
    0x21fee9e: test   rbx,rbx
    0x21feea1: je     21feeb5
    0x21feea3: mov    rsi,rbx
    0x21feea6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21feeab: mov    rdi,rbx
    0x21feeae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21feeb3: jmp    21feebc
    0x21feeb5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21feeba: xor    eax,eax
    0x21feebc: mov    DWORD PTR [r14+0x18],eax
    0x21feec0: add    rsp,0x8
    0x21feec4: pop    rbx
    0x21feec5: pop    r14
    0x21feec7: ret
    */
    xp2::unimplemented(0x21fee90);
}

// XP2 pending 0x21feed0
void HeroClassUnitCommand::SetUnitCommandType(const char * unitCommandType) {
    /* XP2 assembly
    0x21feed0: push   r14
    0x21feed2: push   rbx
    0x21feed3: push   rax
    0x21feed4: mov    rbx,rsi
    0x21feed7: mov    r14,rdi
    0x21feeda: lea    rdi,[r14+0x28]
    0x21feede: test   rbx,rbx
    0x21feee1: je     21feef5
    0x21feee3: mov    rsi,rbx
    0x21feee6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21feeeb: mov    rdi,rbx
    0x21feeee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21feef3: jmp    21feefc
    0x21feef5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21feefa: xor    eax,eax
    0x21feefc: mov    DWORD PTR [r14+0x1c],eax
    0x21fef00: add    rsp,0x8
    0x21fef04: pop    rbx
    0x21fef05: pop    r14
    0x21fef07: ret
    */
    xp2::unimplemented(0x21feed0);
}

// Linux XP2 RVA 0x2239e10
HeroClassUnitCommand::HeroClassUnitCommand() = default;

// Linux XP2 RVA 0x227d280
// Linux XP2 RVA 0x227d2b0
HeroClassUnitCommand::~HeroClassUnitCommand() = default;

// XP2 pending 0x231ca20
void HeroClassUnitCommand::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ca20: ret
    */
    xp2::unimplemented(0x231ca20);
}

} // namespace GameCore::Definition
