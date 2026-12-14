#include "GameCore/Definition/BarbarianTribeForce.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21e9f70
void BarbarianTribeForce::SetAttackForceType(const char * attackForceType) {
    /* XP2 assembly
    0x21e9f70: add    rdi,0x18
    0x21e9f74: test   rsi,rsi
    0x21e9f77: je     21e9f7e
    0x21e9f79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9f7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e9f70);
}

// XP2 pending 0x21e9f90
void BarbarianTribeForce::SetSpecificTribeType(const char * specificTribeType) {
    /* XP2 assembly
    0x21e9f90: push   r14
    0x21e9f92: push   rbx
    0x21e9f93: push   rax
    0x21e9f94: mov    rbx,rdi
    0x21e9f97: test   rsi,rsi
    0x21e9f9a: je     21e9fc6
    0x21e9f9c: mov    r14,rsp
    0x21e9f9f: mov    rdi,r14
    0x21e9fa2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9fa7: add    rbx,0x20
    0x21e9fab: mov    rdi,rbx
    0x21e9fae: mov    rsi,r14
    0x21e9fb1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9fb6: mov    rdi,rsp
    0x21e9fb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9fbe: add    rsp,0x8
    0x21e9fc2: pop    rbx
    0x21e9fc3: pop    r14
    0x21e9fc5: ret
    0x21e9fc6: add    rbx,0x20
    0x21e9fca: mov    rdi,rbx
    0x21e9fcd: add    rsp,0x8
    0x21e9fd1: pop    rbx
    0x21e9fd2: pop    r14
    0x21e9fd4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9fd9: mov    rbx,rax
    0x21e9fdc: mov    rdi,rsp
    0x21e9fdf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9fe4: mov    rdi,rbx
    0x21e9fe7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9f90);
}

// XP2 pending 0x21e9ff0
void BarbarianTribeForce::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21e9ff0: push   r14
    0x21e9ff2: push   rbx
    0x21e9ff3: push   rax
    0x21e9ff4: mov    rbx,rdi
    0x21e9ff7: test   rsi,rsi
    0x21e9ffa: je     21ea026
    0x21e9ffc: mov    r14,rsp
    0x21e9fff: mov    rdi,r14
    0x21ea002: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ea007: add    rbx,0x30
    0x21ea00b: mov    rdi,rbx
    0x21ea00e: mov    rsi,r14
    0x21ea011: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ea016: mov    rdi,rsp
    0x21ea019: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea01e: add    rsp,0x8
    0x21ea022: pop    rbx
    0x21ea023: pop    r14
    0x21ea025: ret
    0x21ea026: add    rbx,0x30
    0x21ea02a: mov    rdi,rbx
    0x21ea02d: add    rsp,0x8
    0x21ea031: pop    rbx
    0x21ea032: pop    r14
    0x21ea034: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ea039: mov    rbx,rax
    0x21ea03c: mov    rdi,rsp
    0x21ea03f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea044: mov    rdi,rbx
    0x21ea047: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e9ff0);
}

// Linux XP2 RVA 0x22224e0
BarbarianTribeForce::BarbarianTribeForce() = default;

// XP2 pending 0x2222560
void BarbarianTribeForce::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2222560: mov    DWORD PTR [rdi+0x10],esi
    0x2222563: ret
    */
    xp2::unimplemented(0x2222560);
}

// Linux XP2 RVA 0x22788c0
// Linux XP2 RVA 0x2278900
BarbarianTribeForce::~BarbarianTribeForce() = default;

// XP2 pending 0x22ada30
void BarbarianTribeForce::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ada30: mov    DWORD PTR [rdi+0x14],esi
    0x22ada33: ret
    */
    xp2::unimplemented(0x22ada30);
}

// XP2 pending 0x231ae10
void BarbarianTribeForce::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ae10: ret
    */
    xp2::unimplemented(0x231ae10);
}

} // namespace GameCore::Definition
