#include "xp2/GameCore/Definition/AiBuildSpecialization.hpp"

namespace xp2::GameCore::Definition {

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

// XP2 pending 0x22211a0
AiBuildSpecialization::AiBuildSpecialization() {
    /* XP2 assembly
    0x22211a0: push   r15
    0x22211a2: push   r14
    0x22211a4: push   r12
    0x22211a6: push   rbx
    0x22211a7: push   rax
    0x22211a8: mov    rbx,rdi
    0x22211ab: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22211b0: mov    rax,QWORD PTR [rip+0x18f7651]        # 3b18808 <vtable for GameCore::Definition::AiBuildSpecialization+0xf52e0>
    0x22211b7: add    rax,0x10
    0x22211bb: mov    QWORD PTR [rbx],rax
    0x22211be: lea    r14,[rbx+0x20]
    0x22211c2: mov    rdi,r14
    0x22211c5: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22211ca: lea    r12,[rbx+0x28]
    0x22211ce: mov    rdi,r12
    0x22211d1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22211d6: lea    rdi,[rbx+0x30]
    0x22211da: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22211df: add    rsp,0x8
    0x22211e3: pop    rbx
    0x22211e4: pop    r12
    0x22211e6: pop    r14
    0x22211e8: pop    r15
    0x22211ea: ret
    0x22211eb: mov    r15,rax
    0x22211ee: mov    rdi,r12
    0x22211f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22211f6: jmp    22211fb
    0x22211f8: mov    r15,rax
    0x22211fb: mov    rdi,r14
    0x22211fe: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2221203: jmp    2221208
    0x2221205: mov    r15,rax
    0x2221208: mov    rdi,rbx
    0x222120b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2221210: mov    rdi,r15
    0x2221213: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x22211a0);
}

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

// XP2 pending 0x2278390
// XP2 pending 0x22783d0
AiBuildSpecialization::~AiBuildSpecialization() {
    /* XP2 assembly
    0x2278390: push   rbx
    0x2278391: mov    rbx,rdi
    0x2278394: mov    rax,QWORD PTR [rip+0x18a046d]        # 3b18808 <vtable for GameCore::Definition::AiBuildSpecialization+0xf52e0>
    0x227839b: add    rax,0x10
    0x227839f: mov    QWORD PTR [rbx],rax
    0x22783a2: lea    rdi,[rbx+0x30]
    0x22783a6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22783ab: lea    rdi,[rbx+0x28]
    0x22783af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22783b4: lea    rdi,[rbx+0x20]
    0x22783b8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22783bd: mov    rdi,rbx
    0x22783c0: pop    rbx
    0x22783c1: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22783d0: push   rbx
    0x22783d1: mov    rbx,rdi
    0x22783d4: call   1e9adf0 <GameCore::Definition::AiBuildSpecialization::~AiBuildSpecialization()@plt>
    0x22783d9: mov    rdi,rbx
    0x22783dc: pop    rbx
    0x22783dd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2278390);
}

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

} // namespace xp2::GameCore::Definition
