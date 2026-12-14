#include "xp2/GameCore/Definition/UnitAbilityModifier.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x20dfbf0
const char * UnitAbilityModifier::GetModifierId() const {
    /* XP2 assembly
    0x20dfbf0: add    rdi,0x18
    0x20dfbf4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x20dfbf0);
}

// XP2 pending 0x221c420
void UnitAbilityModifier::SetModifierId(const char * modifierId) {
    /* XP2 assembly
    0x221c420: add    rdi,0x18
    0x221c424: test   rsi,rsi
    0x221c427: je     221c42e
    0x221c429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c42e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221c420);
}

// XP2 pending 0x221c440
void UnitAbilityModifier::SetUnitAbilityType(const char * unitAbilityType) {
    /* XP2 assembly
    0x221c440: add    rdi,0x20
    0x221c444: test   rsi,rsi
    0x221c447: je     221c44e
    0x221c449: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221c44e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x221c440);
}

// XP2 pending 0x2275410
UnitAbilityModifier::UnitAbilityModifier() {
    /* XP2 assembly
    0x2275410: push   r15
    0x2275412: push   r14
    0x2275414: push   rbx
    0x2275415: mov    rbx,rdi
    0x2275418: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x227541d: mov    rax,QWORD PTR [rip+0x18a6fdc]        # 3b1c400 <vtable for GameCore::Definition::UnitAbilityModifier+0xf4598>
    0x2275424: add    rax,0x10
    0x2275428: mov    QWORD PTR [rbx],rax
    0x227542b: lea    r14,[rbx+0x18]
    0x227542f: mov    rdi,r14
    0x2275432: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275437: lea    rdi,[rbx+0x20]
    0x227543b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2275440: pop    rbx
    0x2275441: pop    r14
    0x2275443: pop    r15
    0x2275445: ret
    0x2275446: mov    r15,rax
    0x2275449: mov    rdi,r14
    0x227544c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2275451: jmp    2275456
    0x2275453: mov    r15,rax
    0x2275456: mov    rdi,rbx
    0x2275459: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x227545e: mov    rdi,r15
    0x2275461: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2275410);
}

// XP2 pending 0x2275470
void UnitAbilityModifier::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2275470: mov    DWORD PTR [rdi+0x10],esi
    0x2275473: ret
    */
    xp2::unimplemented(0x2275470);
}

// XP2 pending 0x22814e0
// XP2 pending 0x2281510
UnitAbilityModifier::~UnitAbilityModifier() {
    /* XP2 assembly
    0x22814e0: push   rbx
    0x22814e1: mov    rbx,rdi
    0x22814e4: mov    rax,QWORD PTR [rip+0x189af15]        # 3b1c400 <vtable for GameCore::Definition::UnitAbilityModifier+0xf4598>
    0x22814eb: add    rax,0x10
    0x22814ef: mov    QWORD PTR [rbx],rax
    0x22814f2: lea    rdi,[rbx+0x20]
    0x22814f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22814fb: lea    rdi,[rbx+0x18]
    0x22814ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2281504: mov    rdi,rbx
    0x2281507: pop    rbx
    0x2281508: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2281510: push   rbx
    0x2281511: mov    rbx,rdi
    0x2281514: call   1e41ac0 <GameCore::Definition::UnitAbilityModifier::~UnitAbilityModifier()@plt>
    0x2281519: mov    rdi,rbx
    0x228151c: pop    rbx
    0x228151d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22814e0);
}

// XP2 pending 0x2312570
void UnitAbilityModifier::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2312570: mov    DWORD PTR [rdi+0x14],esi
    0x2312573: ret
    */
    xp2::unimplemented(0x2312570);
}

// XP2 pending 0x231eec0
void UnitAbilityModifier::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231eec0: ret
    */
    xp2::unimplemented(0x231eec0);
}

// XP2 pending 0x2324a40
int32_t UnitAbilityModifier::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2324a40: mov    eax,DWORD PTR [rdi+0x10]
    0x2324a43: ret
    */
    xp2::unimplemented(0x2324a40);
}

} // namespace xp2::GameCore::Definition
