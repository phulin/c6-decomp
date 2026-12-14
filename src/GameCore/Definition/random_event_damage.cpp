#include "GameCore/Definition/random_event_damage.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2208ca0
void RandomEvent_Damage::SetDamageType(const char * damageType) {
    /* XP2 assembly
    0x2208ca0: push   r14
    0x2208ca2: push   rbx
    0x2208ca3: push   rax
    0x2208ca4: mov    rbx,rsi
    0x2208ca7: mov    r14,rdi
    0x2208caa: lea    rdi,[r14+0x50]
    0x2208cae: test   rbx,rbx
    0x2208cb1: je     2208cc5
    0x2208cb3: mov    rsi,rbx
    0x2208cb6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2208cbb: mov    rdi,rbx
    0x2208cbe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208cc3: jmp    2208ccc
    0x2208cc5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2208cca: xor    eax,eax
    0x2208ccc: mov    DWORD PTR [r14+0x18],eax
    0x2208cd0: add    rsp,0x8
    0x2208cd4: pop    rbx
    0x2208cd5: pop    r14
    0x2208cd7: ret
    */
    ::xp2::unimplemented(0x2208ca0);
}

// XP2 pending 0x2208ce0
void RandomEvent_Damage::SetRandomEventType(const char * randomEventType) {
    /* XP2 assembly
    0x2208ce0: push   r14
    0x2208ce2: push   rbx
    0x2208ce3: push   rax
    0x2208ce4: mov    rbx,rsi
    0x2208ce7: mov    r14,rdi
    0x2208cea: lea    rdi,[r14+0x58]
    0x2208cee: test   rbx,rbx
    0x2208cf1: je     2208d05
    0x2208cf3: mov    rsi,rbx
    0x2208cf6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2208cfb: mov    rdi,rbx
    0x2208cfe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2208d03: jmp    2208d0c
    0x2208d05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2208d0a: xor    eax,eax
    0x2208d0c: mov    DWORD PTR [r14+0x1c],eax
    0x2208d10: add    rsp,0x8
    0x2208d14: pop    rbx
    0x2208d15: pop    r14
    0x2208d17: ret
    */
    ::xp2::unimplemented(0x2208ce0);
}

// XP2 pending 0x2245b00
void RandomEvent_Damage::Construct() {
    /* XP2 assembly
    0x2245b00: push   r15
    0x2245b02: push   r14
    0x2245b04: push   rbx
    0x2245b05: mov    rbx,rdi
    0x2245b08: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2245b0d: mov    rax,QWORD PTR [rip+0x18cd83c]        # 3b13350 <vtable for GameCore::Definition::RandomEvent_Damage+0xec668>
    0x2245b14: add    rax,0x10
    0x2245b18: mov    QWORD PTR [rbx],rax
    0x2245b1b: lea    rdi,[rbx+0x34]
    0x2245b1f: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245b24: lea    rdi,[rbx+0x3c]
    0x2245b28: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245b2d: lea    rdi,[rbx+0x44]
    0x2245b31: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x2245b36: lea    r14,[rbx+0x50]
    0x2245b3a: mov    rdi,r14
    0x2245b3d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245b42: lea    rdi,[rbx+0x58]
    0x2245b46: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2245b4b: pop    rbx
    0x2245b4c: pop    r14
    0x2245b4e: pop    r15
    0x2245b50: ret
    0x2245b51: mov    r15,rax
    0x2245b54: mov    rdi,r14
    0x2245b57: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2245b5c: jmp    2245b61
    0x2245b5e: mov    r15,rax
    0x2245b61: mov    rdi,rbx
    0x2245b64: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2245b69: mov    rdi,r15
    0x2245b6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2245b00);
}

// XP2 pending 0x2245b80
void RandomEvent_Damage::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2245b80: mov    DWORD PTR [rdi+0x10],esi
    0x2245b83: ret
    */
    ::xp2::unimplemented(0x2245b80);
}

// XP2 pending 0x2245b90
void RandomEvent_Damage::SetCoastalLowlandPercentage(const ::xp2::Type<"GameCore::Optional<int>"> & coastalLowlandPercentage) {
    /* XP2 assembly
    0x2245b90: add    rdi,0x34
    0x2245b94: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2245b90);
}

// XP2 pending 0x2245ba0
void RandomEvent_Damage::SetExtraRangePercentage(int32_t extraRangePercentage) {
    /* XP2 assembly
    0x2245ba0: mov    DWORD PTR [rdi+0x20],esi
    0x2245ba3: ret
    */
    ::xp2::unimplemented(0x2245ba0);
}

// XP2 pending 0x2245bb0
void RandomEvent_Damage::SetFalloutDuration(int32_t falloutDuration) {
    /* XP2 assembly
    0x2245bb0: mov    DWORD PTR [rdi+0x24],esi
    0x2245bb3: ret
    */
    ::xp2::unimplemented(0x2245bb0);
}

// XP2 pending 0x2245bc0
void RandomEvent_Damage::SetMaxHP(int32_t maxHP) {
    /* XP2 assembly
    0x2245bc0: mov    DWORD PTR [rdi+0x28],esi
    0x2245bc3: ret
    */
    ::xp2::unimplemented(0x2245bc0);
}

// XP2 pending 0x2245bd0
void RandomEvent_Damage::SetMaxTurn(const ::xp2::Type<"GameCore::Optional<int>"> & maxTurn) {
    /* XP2 assembly
    0x2245bd0: add    rdi,0x3c
    0x2245bd4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2245bd0);
}

// XP2 pending 0x2245be0
void RandomEvent_Damage::SetMinHP(int32_t minHP) {
    /* XP2 assembly
    0x2245be0: mov    DWORD PTR [rdi+0x2c],esi
    0x2245be3: ret
    */
    ::xp2::unimplemented(0x2245be0);
}

// XP2 pending 0x2245bf0
void RandomEvent_Damage::SetMinTurn(const ::xp2::Type<"GameCore::Optional<int>"> & minTurn) {
    /* XP2 assembly
    0x2245bf0: add    rdi,0x44
    0x2245bf4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2245bf0);
}

// XP2 pending 0x2245c00
void RandomEvent_Damage::SetPercentage(int32_t percentage) {
    /* XP2 assembly
    0x2245c00: mov    DWORD PTR [rdi+0x30],esi
    0x2245c03: ret
    */
    ::xp2::unimplemented(0x2245c00);
}

// XP2 pending 0x227f590
// XP2 pending 0x227f5c0
void RandomEvent_Damage::Destruct() {
    /* XP2 assembly
    0x227f590: push   rbx
    0x227f591: mov    rbx,rdi
    0x227f594: mov    rax,QWORD PTR [rip+0x1893db5]        # 3b13350 <vtable for GameCore::Definition::RandomEvent_Damage+0xec668>
    0x227f59b: add    rax,0x10
    0x227f59f: mov    QWORD PTR [rbx],rax
    0x227f5a2: lea    rdi,[rbx+0x58]
    0x227f5a6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f5ab: lea    rdi,[rbx+0x50]
    0x227f5af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227f5b4: mov    rdi,rbx
    0x227f5b7: pop    rbx
    0x227f5b8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227f5c0: push   rbx
    0x227f5c1: mov    rbx,rdi
    0x227f5c4: call   1e875a0 <GameCore::Definition::RandomEvent_Damage::~RandomEvent_Damage()@plt>
    0x227f5c9: mov    rdi,rbx
    0x227f5cc: pop    rbx
    0x227f5cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227f590);
}

// XP2 pending 0x229c890
int32_t RandomEvent_Damage::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229c890: mov    eax,DWORD PTR [rdi+0x10]
    0x229c893: ret
    */
    ::xp2::unimplemented(0x229c890);
}

// XP2 pending 0x229da30
void RandomEvent_Damage::SetRandomEventReference(const GameCore::Definition::RandomEvent * randomEventReference) {
    /* XP2 assembly
    0x229da30: mov    QWORD PTR [rdi+0x60],rsi
    0x229da34: ret
    */
    ::xp2::unimplemented(0x229da30);
}

// XP2 pending 0x22f9040
void RandomEvent_Damage::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22f9040: mov    DWORD PTR [rdi+0x14],esi
    0x22f9043: ret
    */
    ::xp2::unimplemented(0x22f9040);
}

// XP2 pending 0x231da20
void RandomEvent_Damage::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231da20: ret
    */
    ::xp2::unimplemented(0x231da20);
}

} // namespace GameCore::Definition
