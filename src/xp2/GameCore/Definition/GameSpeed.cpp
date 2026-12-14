#include "xp2/GameCore/Definition/GameSpeed.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21e3cd0
const char * GameSpeed::GetGameSpeedType() const {
    /* XP2 assembly
    0x21e3cd0: add    rdi,0x30
    0x21e3cd4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x21e3cd0);
}

// XP2 pending 0x21f9a50
void GameSpeed::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f9a50: push   r14
    0x21f9a52: push   rbx
    0x21f9a53: push   rax
    0x21f9a54: mov    rbx,rdi
    0x21f9a57: test   rsi,rsi
    0x21f9a5a: je     21f9a86
    0x21f9a5c: mov    r14,rsp
    0x21f9a5f: mov    rdi,r14
    0x21f9a62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f9a67: add    rbx,0x38
    0x21f9a6b: mov    rdi,rbx
    0x21f9a6e: mov    rsi,r14
    0x21f9a71: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f9a76: mov    rdi,rsp
    0x21f9a79: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f9a7e: add    rsp,0x8
    0x21f9a82: pop    rbx
    0x21f9a83: pop    r14
    0x21f9a85: ret
    0x21f9a86: add    rbx,0x38
    0x21f9a8a: mov    rdi,rbx
    0x21f9a8d: add    rsp,0x8
    0x21f9a91: pop    rbx
    0x21f9a92: pop    r14
    0x21f9a94: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f9a99: mov    rbx,rax
    0x21f9a9c: mov    rdi,rsp
    0x21f9a9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f9aa4: mov    rdi,rbx
    0x21f9aa7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f9a50);
}

// XP2 pending 0x21f9ab0
void GameSpeed::SetGameSpeedType(const char * gameSpeedType) {
    /* XP2 assembly
    0x21f9ab0: push   r14
    0x21f9ab2: push   rbx
    0x21f9ab3: push   rax
    0x21f9ab4: mov    rbx,rsi
    0x21f9ab7: mov    r14,rdi
    0x21f9aba: lea    rdi,[r14+0x30]
    0x21f9abe: test   rbx,rbx
    0x21f9ac1: je     21f9ad5
    0x21f9ac3: mov    rsi,rbx
    0x21f9ac6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f9acb: mov    rdi,rbx
    0x21f9ace: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f9ad3: jmp    21f9adc
    0x21f9ad5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f9ada: xor    eax,eax
    0x21f9adc: mov    DWORD PTR [r14+0x18],eax
    0x21f9ae0: add    rsp,0x8
    0x21f9ae4: pop    rbx
    0x21f9ae5: pop    r14
    0x21f9ae7: ret
    */
    xp2::unimplemented(0x21f9ab0);
}

// XP2 pending 0x21f9af0
void GameSpeed::SetName(const char * name) {
    /* XP2 assembly
    0x21f9af0: push   r14
    0x21f9af2: push   rbx
    0x21f9af3: push   rax
    0x21f9af4: mov    rbx,rdi
    0x21f9af7: test   rsi,rsi
    0x21f9afa: je     21f9b26
    0x21f9afc: mov    r14,rsp
    0x21f9aff: mov    rdi,r14
    0x21f9b02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f9b07: add    rbx,0x48
    0x21f9b0b: mov    rdi,rbx
    0x21f9b0e: mov    rsi,r14
    0x21f9b11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f9b16: mov    rdi,rsp
    0x21f9b19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f9b1e: add    rsp,0x8
    0x21f9b22: pop    rbx
    0x21f9b23: pop    r14
    0x21f9b25: ret
    0x21f9b26: add    rbx,0x48
    0x21f9b2a: mov    rdi,rbx
    0x21f9b2d: add    rsp,0x8
    0x21f9b31: pop    rbx
    0x21f9b32: pop    r14
    0x21f9b34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f9b39: mov    rbx,rax
    0x21f9b3c: mov    rdi,rsp
    0x21f9b3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f9b44: mov    rdi,rbx
    0x21f9b47: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f9af0);
}

// XP2 pending 0x22350a0
GameSpeed::GameSpeed() {
    /* XP2 assembly
    0x22350a0: push   r15
    0x22350a2: push   r14
    0x22350a4: push   r12
    0x22350a6: push   rbx
    0x22350a7: push   rax
    0x22350a8: mov    rbx,rdi
    0x22350ab: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22350b0: mov    rax,QWORD PTR [rip+0x18d5f31]        # 3b0afe8 <vtable for GameCore::Definition::GameSpeed+0xe5fc0>
    0x22350b7: add    rax,0x10
    0x22350bb: mov    QWORD PTR [rbx],rax
    0x22350be: lea    r14,[rbx+0x30]
    0x22350c2: mov    rdi,r14
    0x22350c5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22350ca: lea    r12,[rbx+0x38]
    0x22350ce: mov    rdi,r12
    0x22350d1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22350d6: lea    rdi,[rbx+0x48]
    0x22350da: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22350df: lea    rdi,[rbx+0x58]
    0x22350e3: call   1e991f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>::DefinitionReferenceCollection()@plt>
    0x22350e8: add    rbx,0x70
    0x22350ec: mov    rdi,rbx
    0x22350ef: add    rsp,0x8
    0x22350f3: pop    rbx
    0x22350f4: pop    r12
    0x22350f6: pop    r14
    0x22350f8: pop    r15
    0x22350fa: jmp    1e762b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::DefinitionReferenceCollection()@plt>
    0x22350ff: mov    r15,rax
    0x2235102: mov    rdi,r12
    0x2235105: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223510a: jmp    223510f
    0x223510c: mov    r15,rax
    0x223510f: mov    rdi,r14
    0x2235112: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235117: jmp    223511c
    0x2235119: mov    r15,rax
    0x223511c: mov    rdi,rbx
    0x223511f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235124: mov    rdi,r15
    0x2235127: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22350a0);
}

// XP2 pending 0x2235130
void GameSpeed::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2235130: mov    DWORD PTR [rdi+0x10],esi
    0x2235133: ret
    */
    xp2::unimplemented(0x2235130);
}

// XP2 pending 0x2235140
void GameSpeed::SetCivicUnlockMaxCost(int32_t civicUnlockMaxCost) {
    /* XP2 assembly
    0x2235140: mov    DWORD PTR [rdi+0x1c],esi
    0x2235143: ret
    */
    xp2::unimplemented(0x2235140);
}

// XP2 pending 0x2235150
void GameSpeed::SetCivicUnlockMinCost(int32_t civicUnlockMinCost) {
    /* XP2 assembly
    0x2235150: mov    DWORD PTR [rdi+0x20],esi
    0x2235153: ret
    */
    xp2::unimplemented(0x2235150);
}

// XP2 pending 0x2235160
void GameSpeed::SetCivicUnlockPerTurnDrop(int32_t civicUnlockPerTurnDrop) {
    /* XP2 assembly
    0x2235160: mov    DWORD PTR [rdi+0x24],esi
    0x2235163: ret
    */
    xp2::unimplemented(0x2235160);
}

// XP2 pending 0x2235170
void GameSpeed::SetCostMultiplier(int32_t costMultiplier) {
    /* XP2 assembly
    0x2235170: mov    DWORD PTR [rdi+0x28],esi
    0x2235173: ret
    */
    xp2::unimplemented(0x2235170);
}

// XP2 pending 0x227c100
// XP2 pending 0x227c150
GameSpeed::~GameSpeed() {
    /* XP2 assembly
    0x227c100: push   rbx
    0x227c101: mov    rbx,rdi
    0x227c104: mov    rax,QWORD PTR [rip+0x188eedd]        # 3b0afe8 <vtable for GameCore::Definition::GameSpeed+0xe5fc0>
    0x227c10b: add    rax,0x10
    0x227c10f: mov    QWORD PTR [rbx],rax
    0x227c112: lea    rdi,[rbx+0x70]
    0x227c116: call   1e60d20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::~DefinitionReferenceCollection()@plt>
    0x227c11b: lea    rdi,[rbx+0x58]
    0x227c11f: call   1e743c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>::~DefinitionReferenceCollection()@plt>
    0x227c124: lea    rdi,[rbx+0x48]
    0x227c128: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c12d: lea    rdi,[rbx+0x38]
    0x227c131: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c136: lea    rdi,[rbx+0x30]
    0x227c13a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c13f: mov    rdi,rbx
    0x227c142: pop    rbx
    0x227c143: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c150: push   rbx
    0x227c151: mov    rbx,rdi
    0x227c154: call   1f4e730 <GameCore::Definition::GameSpeed::~GameSpeed()@plt>
    0x227c159: mov    rdi,rbx
    0x227c15c: pop    rbx
    0x227c15d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c100);
}

// XP2 pending 0x2293a80
int32_t GameSpeed::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2293a80: mov    eax,DWORD PTR [rdi+0x10]
    0x2293a83: ret
    */
    xp2::unimplemented(0x2293a80);
}

// XP2 pending 0x2293d60
void GameSpeed::SetGameSpeedScalingCollection(GameCore::Definition::GameSpeed_ScalingReferenceCollection && gameSpeedScalingCollection) {
    /* XP2 assembly
    0x2293d60: add    rdi,0x58
    0x2293d64: jmp    1e45720 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Scaling>&&)@plt>
    */
    xp2::unimplemented(0x2293d60);
}

// XP2 pending 0x22940e0
void GameSpeed::SetGameSpeedTurnCollection(GameCore::Definition::GameSpeed_TurnReferenceCollection && gameSpeedTurnCollection) {
    /* XP2 assembly
    0x22940e0: add    rdi,0x70
    0x22940e4: jmp    1efa690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::GameSpeed_Turn>&&)@plt>
    */
    xp2::unimplemented(0x22940e0);
}

// XP2 pending 0x22cddc0
void GameSpeed::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22cddc0: mov    DWORD PTR [rdi+0x14],esi
    0x22cddc3: ret
    */
    xp2::unimplemented(0x22cddc0);
}

// XP2 pending 0x231c0e0
void GameSpeed::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c0e0: push   r14
    0x231c0e2: push   rbx
    0x231c0e3: push   rax
    0x231c0e4: mov    r14,rsi
    0x231c0e7: mov    rbx,rdi
    0x231c0ea: call   1f2e000 <GameCore::Definition::GameSpeed::GetTypeName() const@plt>
    0x231c0ef: mov    rdi,rbx
    0x231c0f2: mov    rsi,r14
    0x231c0f5: mov    rdx,rax
    0x231c0f8: add    rsp,0x8
    0x231c0fc: pop    rbx
    0x231c0fd: pop    r14
    0x231c0ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c0e0);
}

// XP2 pending 0x231c110
const char * GameSpeed::GetTypeName() const {
    /* XP2 assembly
    0x231c110: add    rdi,0x30
    0x231c114: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231c110);
}

// XP2 pending 0x295bd70
const char * GameSpeed::GetName() const {
    /* XP2 assembly
    0x295bd70: push   rbx
    0x295bd71: mov    rbx,rdi
    0x295bd74: add    rbx,0x48
    0x295bd78: mov    rdi,rbx
    0x295bd7b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x295bd80: test   al,al
    0x295bd82: je     295bd95
    0x295bd84: mov    rdi,rbx
    0x295bd87: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x295bd8c: mov    rdi,rax
    0x295bd8f: pop    rbx
    0x295bd90: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x295bd95: xor    eax,eax
    0x295bd97: pop    rbx
    0x295bd98: ret
    */
    xp2::unimplemented(0x295bd70);
}

} // namespace xp2::GameCore::Definition
