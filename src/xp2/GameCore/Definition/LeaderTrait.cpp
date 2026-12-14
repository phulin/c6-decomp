#include "xp2/GameCore/Definition/LeaderTrait.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x22016b0
void LeaderTrait::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x22016b0: add    rdi,0x18
    0x22016b4: test   rsi,rsi
    0x22016b7: je     22016be
    0x22016b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22016be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22016b0);
}

// XP2 pending 0x22016d0
void LeaderTrait::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x22016d0: add    rdi,0x20
    0x22016d4: test   rsi,rsi
    0x22016d7: je     22016de
    0x22016d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22016de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22016d0);
}

// XP2 pending 0x223e040
LeaderTrait::LeaderTrait() {
    /* XP2 assembly
    0x223e040: push   r15
    0x223e042: push   r14
    0x223e044: push   rbx
    0x223e045: mov    rbx,rdi
    0x223e048: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e04d: mov    rax,QWORD PTR [rip+0x18ce06c]        # 3b0c0c0 <vtable for GameCore::Definition::LeaderTrait+0xe6298>
    0x223e054: add    rax,0x10
    0x223e058: mov    QWORD PTR [rbx],rax
    0x223e05b: lea    r14,[rbx+0x18]
    0x223e05f: mov    rdi,r14
    0x223e062: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e067: lea    rdi,[rbx+0x20]
    0x223e06b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e070: pop    rbx
    0x223e071: pop    r14
    0x223e073: pop    r15
    0x223e075: ret
    0x223e076: mov    r15,rax
    0x223e079: mov    rdi,r14
    0x223e07c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e081: jmp    223e086
    0x223e083: mov    r15,rax
    0x223e086: mov    rdi,rbx
    0x223e089: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e08e: mov    rdi,r15
    0x223e091: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223e040);
}

// XP2 pending 0x223e0a0
void LeaderTrait::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223e0a0: mov    DWORD PTR [rdi+0x10],esi
    0x223e0a3: ret
    */
    xp2::unimplemented(0x223e0a0);
}

// XP2 pending 0x227dc30
// XP2 pending 0x227dc60
LeaderTrait::~LeaderTrait() {
    /* XP2 assembly
    0x227dc30: push   rbx
    0x227dc31: mov    rbx,rdi
    0x227dc34: mov    rax,QWORD PTR [rip+0x188e485]        # 3b0c0c0 <vtable for GameCore::Definition::LeaderTrait+0xe6298>
    0x227dc3b: add    rax,0x10
    0x227dc3f: mov    QWORD PTR [rbx],rax
    0x227dc42: lea    rdi,[rbx+0x20]
    0x227dc46: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dc4b: lea    rdi,[rbx+0x18]
    0x227dc4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dc54: mov    rdi,rbx
    0x227dc57: pop    rbx
    0x227dc58: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227dc60: push   rbx
    0x227dc61: mov    rbx,rdi
    0x227dc64: call   1faac80 <GameCore::Definition::LeaderTrait::~LeaderTrait()@plt>
    0x227dc69: mov    rdi,rbx
    0x227dc6c: pop    rbx
    0x227dc6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227dc30);
}

// XP2 pending 0x22e32a0
void LeaderTrait::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e32a0: mov    DWORD PTR [rdi+0x14],esi
    0x22e32a3: ret
    */
    xp2::unimplemented(0x22e32a0);
}

// XP2 pending 0x231cd50
void LeaderTrait::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cd50: ret
    */
    xp2::unimplemented(0x231cd50);
}

} // namespace xp2::GameCore::Definition
