#include "GameCore/Definition/AiBuildSpecialization.hpp"

namespace GameCore::Definition {

// XP2 pending 0x210ad50
uint32_t AiBuildSpecialization::GetCollectionIndex() const {
    /* XP2 assembly
    0x210ad50: mov    eax,DWORD PTR [rdi+0x14]
    0x210ad53: ret
    */
    xp2::unimplemented(0x210ad50);
}

// XP2 pending 0x210ad60
int32_t AiBuildSpecialization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x210ad60: mov    eax,DWORD PTR [rdi+0x10]
    0x210ad63: ret
    */
    xp2::unimplemented(0x210ad60);
}

// XP2 pending 0x21e8510
void AiBuildSpecialization::SetBuildingYield(const char * buildingYield) {
    /* XP2 assembly
    0x21e8510: push   r14
    0x21e8512: push   rbx
    0x21e8513: push   rax
    0x21e8514: mov    rbx,rdi
    0x21e8517: test   rsi,rsi
    0x21e851a: je     21e8546
    0x21e851c: mov    r14,rsp
    0x21e851f: mov    rdi,r14
    0x21e8522: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e8527: add    rbx,0x30
    0x21e852b: mov    rdi,rbx
    0x21e852e: mov    rsi,r14
    0x21e8531: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e8536: mov    rdi,rsp
    0x21e8539: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e853e: add    rsp,0x8
    0x21e8542: pop    rbx
    0x21e8543: pop    r14
    0x21e8545: ret
    0x21e8546: add    rbx,0x30
    0x21e854a: mov    rdi,rbx
    0x21e854d: add    rsp,0x8
    0x21e8551: pop    rbx
    0x21e8552: pop    r14
    0x21e8554: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e8559: mov    rbx,rax
    0x21e855c: mov    rdi,rsp
    0x21e855f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e8564: mov    rdi,rbx
    0x21e8567: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21e8510);
}

// XP2 pending 0x21e8570
void AiBuildSpecialization::SetPrioritizationYield(const char * prioritizationYield) {
    /* XP2 assembly
    0x21e8570: add    rdi,0x20
    0x21e8574: test   rsi,rsi
    0x21e8577: je     21e857e
    0x21e8579: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e857e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e8570);
}

// XP2 pending 0x21e8590
void AiBuildSpecialization::SetSpecializationType(const char * specializationType) {
    /* XP2 assembly
    0x21e8590: add    rdi,0x28
    0x21e8594: test   rsi,rsi
    0x21e8597: je     21e859e
    0x21e8599: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e859e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21e8590);
}

// Linux XP2 RVA 0x22211a0
AiBuildSpecialization::AiBuildSpecialization() = default;

// XP2 pending 0x2221220
void AiBuildSpecialization::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2221220: mov    DWORD PTR [rdi+0x10],esi
    0x2221223: ret
    */
    xp2::unimplemented(0x2221220);
}

// XP2 pending 0x2221230
void AiBuildSpecialization::SetIsIncludeDefense(bool includeDefense) {
    /* XP2 assembly
    0x2221230: mov    al,BYTE PTR [rdi+0x40]
    0x2221233: and    al,0xfe
    0x2221235: or     al,sil
    0x2221238: mov    BYTE PTR [rdi+0x40],al
    0x222123b: ret
    */
    xp2::unimplemented(0x2221230);
}

// XP2 pending 0x2221240
void AiBuildSpecialization::SetIsIncludeMilitaryUnits(bool includeMilitaryUnits) {
    /* XP2 assembly
    0x2221240: mov    al,BYTE PTR [rdi+0x40]
    0x2221243: add    sil,sil
    0x2221246: and    al,0xfd
    0x2221248: or     al,sil
    0x222124b: mov    BYTE PTR [rdi+0x40],al
    0x222124e: ret
    */
    xp2::unimplemented(0x2221240);
}

// XP2 pending 0x2221250
void AiBuildSpecialization::SetIsIncludePopulation(bool includePopulation) {
    /* XP2 assembly
    0x2221250: mov    al,BYTE PTR [rdi+0x40]
    0x2221253: shl    sil,0x2
    0x2221257: and    al,0xfb
    0x2221259: or     al,sil
    0x222125c: mov    BYTE PTR [rdi+0x40],al
    0x222125f: ret
    */
    xp2::unimplemented(0x2221250);
}

// XP2 pending 0x2221260
void AiBuildSpecialization::SetIsIncludeTradeUnits(bool includeTradeUnits) {
    /* XP2 assembly
    0x2221260: mov    al,BYTE PTR [rdi+0x40]
    0x2221263: shl    sil,0x3
    0x2221267: and    al,0xf7
    0x2221269: or     al,sil
    0x222126c: mov    BYTE PTR [rdi+0x40],al
    0x222126f: ret
    */
    xp2::unimplemented(0x2221260);
}

// XP2 pending 0x2221270
void AiBuildSpecialization::SetPriorityOffset(int32_t priorityOffset) {
    /* XP2 assembly
    0x2221270: mov    DWORD PTR [rdi+0x18],esi
    0x2221273: ret
    */
    xp2::unimplemented(0x2221270);
}

// Linux XP2 RVA 0x2278390
// Linux XP2 RVA 0x22783d0
AiBuildSpecialization::~AiBuildSpecialization() = default;

// XP2 pending 0x2282e70
void AiBuildSpecialization::SetPriorityReference(const GameCore::Definition::Yield * priorityReference) {
    /* XP2 assembly
    0x2282e70: mov    QWORD PTR [rdi+0x48],rsi
    0x2282e74: ret
    */
    xp2::unimplemented(0x2282e70);
}

// XP2 pending 0x2282ea0
void AiBuildSpecialization::SetYieldReference(const GameCore::Definition::Yield * yieldReference) {
    /* XP2 assembly
    0x2282ea0: mov    QWORD PTR [rdi+0x50],rsi
    0x2282ea4: ret
    */
    xp2::unimplemented(0x2282ea0);
}

// XP2 pending 0x22a8450
void AiBuildSpecialization::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22a8450: mov    DWORD PTR [rdi+0x14],esi
    0x22a8453: ret
    */
    xp2::unimplemented(0x22a8450);
}

// XP2 pending 0x231aa50
void AiBuildSpecialization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231aa50: ret
    */
    xp2::unimplemented(0x231aa50);
}

} // namespace GameCore::Definition
