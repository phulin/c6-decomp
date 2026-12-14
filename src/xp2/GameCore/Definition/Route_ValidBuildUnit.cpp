#include "xp2/GameCore/Definition/Route_ValidBuildUnit.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2216c00
void Route_ValidBuildUnit::SetRouteType(const char * routeType) {
    /* XP2 assembly
    0x2216c00: add    rdi,0x18
    0x2216c04: test   rsi,rsi
    0x2216c07: je     2216c0e
    0x2216c09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216c0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216c00);
}

// XP2 pending 0x2216c20
void Route_ValidBuildUnit::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x2216c20: add    rdi,0x20
    0x2216c24: test   rsi,rsi
    0x2216c27: je     2216c2e
    0x2216c29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2216c2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2216c20);
}

// XP2 pending 0x226d6c0
Route_ValidBuildUnit::Route_ValidBuildUnit() {
    /* XP2 assembly
    0x226d6c0: push   r15
    0x226d6c2: push   r14
    0x226d6c4: push   rbx
    0x226d6c5: mov    rbx,rdi
    0x226d6c8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226d6cd: mov    rax,QWORD PTR [rip+0x189d9fc]        # 3b0b0d0 <vtable for GameCore::Definition::Route_ValidBuildUnit+0xe3ca8>
    0x226d6d4: add    rax,0x10
    0x226d6d8: mov    QWORD PTR [rbx],rax
    0x226d6db: lea    r14,[rbx+0x18]
    0x226d6df: mov    rdi,r14
    0x226d6e2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d6e7: lea    rdi,[rbx+0x20]
    0x226d6eb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226d6f0: pop    rbx
    0x226d6f1: pop    r14
    0x226d6f3: pop    r15
    0x226d6f5: ret
    0x226d6f6: mov    r15,rax
    0x226d6f9: mov    rdi,r14
    0x226d6fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226d701: jmp    226d706
    0x226d703: mov    r15,rax
    0x226d706: mov    rdi,rbx
    0x226d709: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226d70e: mov    rdi,r15
    0x226d711: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226d6c0);
}

// XP2 pending 0x226d720
void Route_ValidBuildUnit::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226d720: mov    DWORD PTR [rdi+0x10],esi
    0x226d723: ret
    */
    xp2::unimplemented(0x226d720);
}

// XP2 pending 0x22800d0
// XP2 pending 0x2280100
Route_ValidBuildUnit::~Route_ValidBuildUnit() {
    /* XP2 assembly
    0x22800d0: push   rbx
    0x22800d1: mov    rbx,rdi
    0x22800d4: mov    rax,QWORD PTR [rip+0x188aff5]        # 3b0b0d0 <vtable for GameCore::Definition::Route_ValidBuildUnit+0xe3ca8>
    0x22800db: add    rax,0x10
    0x22800df: mov    QWORD PTR [rbx],rax
    0x22800e2: lea    rdi,[rbx+0x20]
    0x22800e6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22800eb: lea    rdi,[rbx+0x18]
    0x22800ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22800f4: mov    rdi,rbx
    0x22800f7: pop    rbx
    0x22800f8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280100: push   rbx
    0x2280101: mov    rbx,rdi
    0x2280104: call   1e829f0 <GameCore::Definition::Route_ValidBuildUnit::~Route_ValidBuildUnit()@plt>
    0x2280109: mov    rdi,rbx
    0x228010c: pop    rbx
    0x228010d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x22800d0);
}

// XP2 pending 0x2301580
void Route_ValidBuildUnit::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2301580: mov    DWORD PTR [rdi+0x14],esi
    0x2301583: ret
    */
    xp2::unimplemented(0x2301580);
}

// XP2 pending 0x231e130
void Route_ValidBuildUnit::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e130: ret
    */
    xp2::unimplemented(0x231e130);
}

// XP2 pending 0x23206c0
int32_t Route_ValidBuildUnit::GetDatabaseRowId() const {
    /* XP2 assembly
    0x23206c0: mov    eax,DWORD PTR [rdi+0x10]
    0x23206c3: ret
    */
    xp2::unimplemented(0x23206c0);
}

// XP2 pending 0x2320a80
void Route_ValidBuildUnit::SetRouteReference(const GameCore::Definition::Route * routeReference) {
    /* XP2 assembly
    0x2320a80: mov    QWORD PTR [rdi+0x28],rsi
    0x2320a84: ret
    */
    xp2::unimplemented(0x2320a80);
}

// XP2 pending 0x2320ab0
void Route_ValidBuildUnit::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2320ab0: mov    QWORD PTR [rdi+0x30],rsi
    0x2320ab4: ret
    */
    xp2::unimplemented(0x2320ab0);
}

} // namespace xp2::GameCore::Definition
