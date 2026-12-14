#include "xp2/GameCore/Definition/Resource_YieldChange.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216720
void Resource_YieldChange::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x2216720: add    rdi,0x20
    0x2216724: test   rsi,rsi
    0x2216727: je     221672e
    0x2216729: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221672e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216720);
}

// XP2 pending 0x2216740
void Resource_YieldChange::SetYieldType(const char * yieldType) {
    /* XP2 assembly
    0x2216740: add    rdi,0x28
    0x2216744: test   rsi,rsi
    0x2216747: je     221674e
    0x2216749: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221674e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216740);
}

// XP2 pending 0x226cf90
Resource_YieldChange::Resource_YieldChange() {
    /* XP2 assembly
    0x226cf90: push   r15
    0x226cf92: push   r14
    0x226cf94: push   rbx
    0x226cf95: mov    rbx,rdi
    0x226cf98: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226cf9d: mov    rax,QWORD PTR [rip+0x189c28c]        # 3b09230 <vtable for GameCore::Definition::Resource_YieldChange+0xe1ec8>
    0x226cfa4: add    rax,0x10
    0x226cfa8: mov    QWORD PTR [rbx],rax
    0x226cfab: lea    r14,[rbx+0x20]
    0x226cfaf: mov    rdi,r14
    0x226cfb2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cfb7: lea    rdi,[rbx+0x28]
    0x226cfbb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226cfc0: pop    rbx
    0x226cfc1: pop    r14
    0x226cfc3: pop    r15
    0x226cfc5: ret
    0x226cfc6: mov    r15,rax
    0x226cfc9: mov    rdi,r14
    0x226cfcc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226cfd1: jmp    226cfd6
    0x226cfd3: mov    r15,rax
    0x226cfd6: mov    rdi,rbx
    0x226cfd9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226cfde: mov    rdi,r15
    0x226cfe1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226cf90);
}

// XP2 pending 0x226cff0
void Resource_YieldChange::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226cff0: mov    DWORD PTR [rdi+0x10],esi
    0x226cff3: ret
    */
    xp2::unimplemented(0x226cff0);
}

// XP2 pending 0x226d000
void Resource_YieldChange::SetYieldChange(int32_t yieldChange) {
    /* XP2 assembly
    0x226d000: mov    DWORD PTR [rdi+0x18],esi
    0x226d003: ret
    */
    xp2::unimplemented(0x226d000);
}

// XP2 pending 0x227ff80
// XP2 pending 0x227ffb0
Resource_YieldChange::~Resource_YieldChange() {
    /* XP2 assembly
    0x227ff80: push   rbx
    0x227ff81: mov    rbx,rdi
    0x227ff84: mov    rax,QWORD PTR [rip+0x18892a5]        # 3b09230 <vtable for GameCore::Definition::Resource_YieldChange+0xe1ec8>
    0x227ff8b: add    rax,0x10
    0x227ff8f: mov    QWORD PTR [rbx],rax
    0x227ff92: lea    rdi,[rbx+0x28]
    0x227ff96: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ff9b: lea    rdi,[rbx+0x20]
    0x227ff9f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ffa4: mov    rdi,rbx
    0x227ffa7: pop    rbx
    0x227ffa8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ffb0: push   rbx
    0x227ffb1: mov    rbx,rdi
    0x227ffb4: call   1e019b0 <GameCore::Definition::Resource_YieldChange::~Resource_YieldChange()@plt>
    0x227ffb9: mov    rdi,rbx
    0x227ffbc: pop    rbx
    0x227ffbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227ff80);
}

// XP2 pending 0x22ff6f0
void Resource_YieldChange::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ff6f0: mov    DWORD PTR [rdi+0x14],esi
    0x22ff6f3: ret
    */
    xp2::unimplemented(0x22ff6f0);
}

// XP2 pending 0x231dfb0
void Resource_YieldChange::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231dfb0: ret
    */
    xp2::unimplemented(0x231dfb0);
}

// XP2 pending 0x2320190
int32_t Resource_YieldChange::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2320190: mov    eax,DWORD PTR [rdi+0x10]
    0x2320193: ret
    */
    xp2::unimplemented(0x2320190);
}

// XP2 pending 0x23205d0
void Resource_YieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x23205d0: mov    QWORD PTR [rdi+0x30],rsi
    0x23205d4: ret
    */
    xp2::unimplemented(0x23205d0);
}

} // namespace xp2::GameCore::Definition
