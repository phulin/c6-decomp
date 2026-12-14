#include "xp2/GameCore/Definition/BarbarianTribe_MapConditionSet.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21eab00
void BarbarianTribe_MapConditionSet::SetMapConditionSetType(const char * mapConditionSetType) {
    /* XP2 assembly
    0x21eab00: push   r14
    0x21eab02: push   rbx
    0x21eab03: push   rax
    0x21eab04: mov    rbx,rsi
    0x21eab07: mov    r14,rdi
    0x21eab0a: lea    rdi,[r14+0x28]
    0x21eab0e: test   rbx,rbx
    0x21eab11: je     21eab25
    0x21eab13: mov    rsi,rbx
    0x21eab16: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eab1b: mov    rdi,rbx
    0x21eab1e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eab23: jmp    21eab2c
    0x21eab25: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eab2a: xor    eax,eax
    0x21eab2c: mov    DWORD PTR [r14+0x18],eax
    0x21eab30: add    rsp,0x8
    0x21eab34: pop    rbx
    0x21eab35: pop    r14
    0x21eab37: ret
    */
    xp2::unimplemented(0x21eab00);
}

// XP2 pending 0x21eab40
void BarbarianTribe_MapConditionSet::SetTest(const char * test) {
    /* XP2 assembly
    0x21eab40: push   r14
    0x21eab42: push   rbx
    0x21eab43: push   rax
    0x21eab44: mov    rbx,rsi
    0x21eab47: mov    r14,rdi
    0x21eab4a: lea    rdi,[r14+0x30]
    0x21eab4e: test   rbx,rbx
    0x21eab51: je     21eab65
    0x21eab53: mov    rsi,rbx
    0x21eab56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eab5b: mov    rdi,rbx
    0x21eab5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eab63: jmp    21eab6c
    0x21eab65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eab6a: xor    eax,eax
    0x21eab6c: mov    DWORD PTR [r14+0x1c],eax
    0x21eab70: add    rsp,0x8
    0x21eab74: pop    rbx
    0x21eab75: pop    r14
    0x21eab77: ret
    */
    xp2::unimplemented(0x21eab40);
}

// XP2 pending 0x21eab80
void BarbarianTribe_MapConditionSet::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21eab80: push   r14
    0x21eab82: push   rbx
    0x21eab83: push   rax
    0x21eab84: mov    rbx,rsi
    0x21eab87: mov    r14,rdi
    0x21eab8a: lea    rdi,[r14+0x38]
    0x21eab8e: test   rbx,rbx
    0x21eab91: je     21eaba5
    0x21eab93: mov    rsi,rbx
    0x21eab96: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eab9b: mov    rdi,rbx
    0x21eab9e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eaba3: jmp    21eabac
    0x21eaba5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eabaa: xor    eax,eax
    0x21eabac: mov    DWORD PTR [r14+0x20],eax
    0x21eabb0: add    rsp,0x8
    0x21eabb4: pop    rbx
    0x21eabb5: pop    r14
    0x21eabb7: ret
    */
    xp2::unimplemented(0x21eab80);
}

// XP2 pending 0x2222b50
BarbarianTribe_MapConditionSet::BarbarianTribe_MapConditionSet() {
    /* XP2 assembly
    0x2222b50: push   r15
    0x2222b52: push   r14
    0x2222b54: push   r12
    0x2222b56: push   rbx
    0x2222b57: push   rax
    0x2222b58: mov    rbx,rdi
    0x2222b5b: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2222b60: mov    rax,QWORD PTR [rip+0x18e7641]        # 3b0a1a8 <vtable for GameCore::Definition::BarbarianTribe_MapConditionSet+0xe68c0>
    0x2222b67: add    rax,0x10
    0x2222b6b: mov    QWORD PTR [rbx],rax
    0x2222b6e: lea    r14,[rbx+0x28]
    0x2222b72: mov    rdi,r14
    0x2222b75: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222b7a: lea    r12,[rbx+0x30]
    0x2222b7e: mov    rdi,r12
    0x2222b81: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222b86: lea    rdi,[rbx+0x38]
    0x2222b8a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2222b8f: add    rsp,0x8
    0x2222b93: pop    rbx
    0x2222b94: pop    r12
    0x2222b96: pop    r14
    0x2222b98: pop    r15
    0x2222b9a: ret
    0x2222b9b: mov    r15,rax
    0x2222b9e: mov    rdi,r12
    0x2222ba1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222ba6: jmp    2222bab
    0x2222ba8: mov    r15,rax
    0x2222bab: mov    rdi,r14
    0x2222bae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222bb3: jmp    2222bb8
    0x2222bb5: mov    r15,rax
    0x2222bb8: mov    rdi,rbx
    0x2222bbb: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2222bc0: mov    rdi,r15
    0x2222bc3: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2222b50);
}

// XP2 pending 0x2222bd0
void BarbarianTribe_MapConditionSet::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2222bd0: mov    DWORD PTR [rdi+0x10],esi
    0x2222bd3: ret
    */
    xp2::unimplemented(0x2222bd0);
}

// XP2 pending 0x2222be0
void BarbarianTribe_MapConditionSet::SetPriority(int32_t priority) {
    /* XP2 assembly
    0x2222be0: mov    DWORD PTR [rdi+0x24],esi
    0x2222be3: ret
    */
    xp2::unimplemented(0x2222be0);
}

// XP2 pending 0x2278a70
// XP2 pending 0x2278ab0
BarbarianTribe_MapConditionSet::~BarbarianTribe_MapConditionSet() {
    /* XP2 assembly
    0x2278a70: push   rbx
    0x2278a71: mov    rbx,rdi
    0x2278a74: mov    rax,QWORD PTR [rip+0x189172d]        # 3b0a1a8 <vtable for GameCore::Definition::BarbarianTribe_MapConditionSet+0xe68c0>
    0x2278a7b: add    rax,0x10
    0x2278a7f: mov    QWORD PTR [rbx],rax
    0x2278a82: lea    rdi,[rbx+0x38]
    0x2278a86: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278a8b: lea    rdi,[rbx+0x30]
    0x2278a8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278a94: lea    rdi,[rbx+0x28]
    0x2278a98: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278a9d: mov    rdi,rbx
    0x2278aa0: pop    rbx
    0x2278aa1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278ab0: push   rbx
    0x2278ab1: mov    rbx,rdi
    0x2278ab4: call   1efc130 <GameCore::Definition::BarbarianTribe_MapConditionSet::~BarbarianTribe_MapConditionSet()@plt>
    0x2278ab9: mov    rdi,rbx
    0x2278abc: pop    rbx
    0x2278abd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2278a70);
}

// XP2 pending 0x2283c90
int32_t BarbarianTribe_MapConditionSet::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2283c90: mov    eax,DWORD PTR [rdi+0x10]
    0x2283c93: ret
    */
    xp2::unimplemented(0x2283c90);
}

// XP2 pending 0x2283cf0
void BarbarianTribe_MapConditionSet::SetTribeTypeReference(const GameCore::Definition::BarbarianTribe * tribeTypeReference) {
    /* XP2 assembly
    0x2283cf0: mov    QWORD PTR [rdi+0x40],rsi
    0x2283cf4: ret
    */
    xp2::unimplemented(0x2283cf0);
}

// XP2 pending 0x22acf20
void BarbarianTribe_MapConditionSet::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22acf20: mov    DWORD PTR [rdi+0x14],esi
    0x22acf23: ret
    */
    xp2::unimplemented(0x22acf20);
}

// XP2 pending 0x22ad450
uint32_t BarbarianTribe_MapConditionSet::GetTypeHash() const {
    /* XP2 assembly
    0x22ad450: mov    eax,DWORD PTR [rdi+0x18]
    0x22ad453: ret
    */
    xp2::unimplemented(0x22ad450);
}

// XP2 pending 0x231ad80
void BarbarianTribe_MapConditionSet::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ad80: push   r14
    0x231ad82: push   rbx
    0x231ad83: push   rax
    0x231ad84: mov    r14,rsi
    0x231ad87: mov    rbx,rdi
    0x231ad8a: call   1ea34e0 <GameCore::Definition::BarbarianTribe_MapConditionSet::GetTypeName() const@plt>
    0x231ad8f: mov    rdi,rbx
    0x231ad92: mov    rsi,r14
    0x231ad95: mov    rdx,rax
    0x231ad98: add    rsp,0x8
    0x231ad9c: pop    rbx
    0x231ad9d: pop    r14
    0x231ad9f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231ad80);
}

// XP2 pending 0x231adb0
const char * BarbarianTribe_MapConditionSet::GetTypeName() const {
    /* XP2 assembly
    0x231adb0: add    rdi,0x28
    0x231adb4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x231adb0);
}

// XP2 pending 0x263cfd0
uint32_t BarbarianTribe_MapConditionSet::GetTribeTypeHash() const {
    /* XP2 assembly
    0x263cfd0: mov    eax,DWORD PTR [rdi+0x20]
    0x263cfd3: ret
    */
    xp2::unimplemented(0x263cfd0);
}

// XP2 pending 0x263cfe0
int32_t BarbarianTribe_MapConditionSet::GetPriority() const {
    /* XP2 assembly
    0x263cfe0: mov    eax,DWORD PTR [rdi+0x24]
    0x263cfe3: ret
    */
    xp2::unimplemented(0x263cfe0);
}

// XP2 pending 0x263d020
uint32_t BarbarianTribe_MapConditionSet::GetMapConditionSetTypeHash() const {
    /* XP2 assembly
    0x263d020: mov    eax,DWORD PTR [rdi+0x18]
    0x263d023: ret
    */
    xp2::unimplemented(0x263d020);
}

} // namespace xp2::GameCore::Definition
