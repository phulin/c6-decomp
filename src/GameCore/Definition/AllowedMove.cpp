#include "GameCore/Definition/AllowedMove.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21e9190
void AllowedMove::SetAllowedMoveType(const char * allowedMoveType) {
    /* XP2 assembly
    0x21e9190: push   r14
    0x21e9192: push   rbx
    0x21e9193: push   rax
    0x21e9194: mov    rbx,rsi
    0x21e9197: mov    r14,rdi
    0x21e919a: lea    rdi,[r14+0x20]
    0x21e919e: test   rbx,rbx
    0x21e91a1: je     21e91b5
    0x21e91a3: mov    rsi,rbx
    0x21e91a6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e91ab: mov    rdi,rbx
    0x21e91ae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e91b3: jmp    21e91bc
    0x21e91b5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e91ba: xor    eax,eax
    0x21e91bc: mov    DWORD PTR [r14+0x18],eax
    0x21e91c0: add    rsp,0x8
    0x21e91c4: pop    rbx
    0x21e91c5: pop    r14
    0x21e91c7: ret
    */
    xp2::unimplemented(0x21e9190);
}

// Linux XP2 RVA 0x2221ab0
AllowedMove::AllowedMove() = default;

// Linux XP2 RVA 0x2278650
// Linux XP2 RVA 0x2278680
AllowedMove::~AllowedMove() = default;

// XP2 pending 0x231ac50
void AllowedMove::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ac50: push   r14
    0x231ac52: push   rbx
    0x231ac53: push   rax
    0x231ac54: mov    r14,rsi
    0x231ac57: mov    rbx,rdi
    0x231ac5a: call   1e4c9d0 <GameCore::Definition::AllowedMove::GetTypeName() const@plt>
    0x231ac5f: mov    rdi,rbx
    0x231ac62: mov    rsi,r14
    0x231ac65: mov    rdx,rax
    0x231ac68: add    rsp,0x8
    0x231ac6c: pop    rbx
    0x231ac6d: pop    r14
    0x231ac6f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ac50);
}

// XP2 pending 0x231ac80
const char * AllowedMove::GetTypeName() const {
    /* XP2 assembly
    0x231ac80: add    rdi,0x20
    0x231ac84: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231ac80);
}

} // namespace GameCore::Definition
