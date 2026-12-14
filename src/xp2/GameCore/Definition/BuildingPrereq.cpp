#include "xp2/GameCore/Definition/BuildingPrereq.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ed800
void BuildingPrereq::SetBuilding(const char * building) {
    /* XP2 assembly
    0x21ed800: add    rdi,0x18
    0x21ed804: test   rsi,rsi
    0x21ed807: je     21ed80e
    0x21ed809: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ed80e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ed800);
}

// XP2 pending 0x21ed820
void BuildingPrereq::SetPrereqBuilding(const char * prereqBuilding) {
    /* XP2 assembly
    0x21ed820: add    rdi,0x20
    0x21ed824: test   rsi,rsi
    0x21ed827: je     21ed82e
    0x21ed829: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ed82e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21ed820);
}

// XP2 pending 0x22269d0
BuildingPrereq::BuildingPrereq() {
    /* XP2 assembly
    0x22269d0: push   r15
    0x22269d2: push   r14
    0x22269d4: push   rbx
    0x22269d5: mov    rbx,rdi
    0x22269d8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22269dd: mov    rax,QWORD PTR [rip+0x18ebae4]        # 3b124c8 <vtable for GameCore::Definition::BuildingPrereq+0xee920>
    0x22269e4: add    rax,0x10
    0x22269e8: mov    QWORD PTR [rbx],rax
    0x22269eb: lea    r14,[rbx+0x18]
    0x22269ef: mov    rdi,r14
    0x22269f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22269f7: lea    rdi,[rbx+0x20]
    0x22269fb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2226a00: pop    rbx
    0x2226a01: pop    r14
    0x2226a03: pop    r15
    0x2226a05: ret
    0x2226a06: mov    r15,rax
    0x2226a09: mov    rdi,r14
    0x2226a0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2226a11: jmp    2226a16
    0x2226a13: mov    r15,rax
    0x2226a16: mov    rdi,rbx
    0x2226a19: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2226a1e: mov    rdi,r15
    0x2226a21: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22269d0);
}

// XP2 pending 0x2226a30
void BuildingPrereq::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2226a30: mov    DWORD PTR [rdi+0x10],esi
    0x2226a33: ret
    */
    xp2::unimplemented(0x2226a30);
}

// XP2 pending 0x2279400
// XP2 pending 0x2279430
BuildingPrereq::~BuildingPrereq() {
    /* XP2 assembly
    0x2279400: push   rbx
    0x2279401: mov    rbx,rdi
    0x2279404: mov    rax,QWORD PTR [rip+0x18990bd]        # 3b124c8 <vtable for GameCore::Definition::BuildingPrereq+0xee920>
    0x227940b: add    rax,0x10
    0x227940f: mov    QWORD PTR [rbx],rax
    0x2279412: lea    rdi,[rbx+0x20]
    0x2279416: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227941b: lea    rdi,[rbx+0x18]
    0x227941f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279424: mov    rdi,rbx
    0x2279427: pop    rbx
    0x2279428: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279430: push   rbx
    0x2279431: mov    rbx,rdi
    0x2279434: call   1f73630 <GameCore::Definition::BuildingPrereq::~BuildingPrereq()@plt>
    0x2279439: mov    rdi,rbx
    0x227943c: pop    rbx
    0x227943d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2279400);
}

// XP2 pending 0x22874a0
int32_t BuildingPrereq::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22874a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22874a3: ret
    */
    xp2::unimplemented(0x22874a0);
}

// XP2 pending 0x22874c0
void BuildingPrereq::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x22874c0: mov    QWORD PTR [rdi+0x28],rsi
    0x22874c4: ret
    */
    xp2::unimplemented(0x22874c0);
}

// XP2 pending 0x22874f0
void BuildingPrereq::SetPrereqBuildingReference(const GameCore::Definition::Building * prereqBuildingReference) {
    /* XP2 assembly
    0x22874f0: mov    QWORD PTR [rdi+0x30],rsi
    0x22874f4: ret
    */
    xp2::unimplemented(0x22874f0);
}

// XP2 pending 0x22b4550
void BuildingPrereq::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b4550: mov    DWORD PTR [rdi+0x14],esi
    0x22b4553: ret
    */
    xp2::unimplemented(0x22b4550);
}

// XP2 pending 0x231b160
void BuildingPrereq::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b160: ret
    */
    xp2::unimplemented(0x231b160);
}

} // namespace xp2::GameCore::Definition
