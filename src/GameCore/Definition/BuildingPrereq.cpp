#include "GameCore/Definition/BuildingPrereq.hpp"

namespace GameCore::Definition {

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

// Linux XP2 RVA 0x22269d0
BuildingPrereq::BuildingPrereq() = default;

// XP2 pending 0x2226a30
void BuildingPrereq::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2226a30: mov    DWORD PTR [rdi+0x10],esi
    0x2226a33: ret
    */
    xp2::unimplemented(0x2226a30);
}

// Linux XP2 RVA 0x2279400
// Linux XP2 RVA 0x2279430
BuildingPrereq::~BuildingPrereq() = default;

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

} // namespace GameCore::Definition
