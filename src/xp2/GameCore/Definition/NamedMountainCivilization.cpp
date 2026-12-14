#include "xp2/GameCore/Definition/NamedMountainCivilization.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203d20
void NamedMountainCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2203d20: add    rdi,0x18
    0x2203d24: test   rsi,rsi
    0x2203d27: je     2203d2e
    0x2203d29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203d2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203d20);
}

// XP2 pending 0x2203d40
void NamedMountainCivilization::SetNamedMountainType(const char * namedMountainType) {
    /* XP2 assembly
    0x2203d40: add    rdi,0x20
    0x2203d44: test   rsi,rsi
    0x2203d47: je     2203d4e
    0x2203d49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203d4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203d40);
}

// XP2 pending 0x22401c0
NamedMountainCivilization::NamedMountainCivilization() {
    /* XP2 assembly
    0x22401c0: push   r15
    0x22401c2: push   r14
    0x22401c4: push   rbx
    0x22401c5: mov    rbx,rdi
    0x22401c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22401cd: mov    rax,QWORD PTR [rip+0x18c647c]        # 3b06650 <vtable for GameCore::Definition::NamedMountainCivilization+0xe02e8>
    0x22401d4: add    rax,0x10
    0x22401d8: mov    QWORD PTR [rbx],rax
    0x22401db: lea    r14,[rbx+0x18]
    0x22401df: mov    rdi,r14
    0x22401e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22401e7: lea    rdi,[rbx+0x20]
    0x22401eb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22401f0: pop    rbx
    0x22401f1: pop    r14
    0x22401f3: pop    r15
    0x22401f5: ret
    0x22401f6: mov    r15,rax
    0x22401f9: mov    rdi,r14
    0x22401fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2240201: jmp    2240206
    0x2240203: mov    r15,rax
    0x2240206: mov    rdi,rbx
    0x2240209: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x224020e: mov    rdi,r15
    0x2240211: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22401c0);
}

// XP2 pending 0x2240220
void NamedMountainCivilization::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2240220: mov    DWORD PTR [rdi+0x10],esi
    0x2240223: ret
    */
    xp2::unimplemented(0x2240220);
}

// XP2 pending 0x227e3e0
// XP2 pending 0x227e410
NamedMountainCivilization::~NamedMountainCivilization() {
    /* XP2 assembly
    0x227e3e0: push   rbx
    0x227e3e1: mov    rbx,rdi
    0x227e3e4: mov    rax,QWORD PTR [rip+0x1888265]        # 3b06650 <vtable for GameCore::Definition::NamedMountainCivilization+0xe02e8>
    0x227e3eb: add    rax,0x10
    0x227e3ef: mov    QWORD PTR [rbx],rax
    0x227e3f2: lea    rdi,[rbx+0x20]
    0x227e3f6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e3fb: lea    rdi,[rbx+0x18]
    0x227e3ff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e404: mov    rdi,rbx
    0x227e407: pop    rbx
    0x227e408: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e410: push   rbx
    0x227e411: mov    rbx,rdi
    0x227e414: call   1e01620 <GameCore::Definition::NamedMountainCivilization::~NamedMountainCivilization()@plt>
    0x227e419: mov    rdi,rbx
    0x227e41c: pop    rbx
    0x227e41d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e3e0);
}

// XP2 pending 0x229a1a0
int32_t NamedMountainCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a1a0: mov    eax,DWORD PTR [rdi+0x10]
    0x229a1a3: ret
    */
    xp2::unimplemented(0x229a1a0);
}

// XP2 pending 0x229a210
void NamedMountainCivilization::SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference) {
    /* XP2 assembly
    0x229a210: mov    QWORD PTR [rdi+0x28],rsi
    0x229a214: ret
    */
    xp2::unimplemented(0x229a210);
}

// XP2 pending 0x22eacc0
void NamedMountainCivilization::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22eacc0: mov    DWORD PTR [rdi+0x14],esi
    0x22eacc3: ret
    */
    xp2::unimplemented(0x22eacc0);
}

// XP2 pending 0x231d1d0
void NamedMountainCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d1d0: ret
    */
    xp2::unimplemented(0x231d1d0);
}

} // namespace xp2::GameCore::Definition
