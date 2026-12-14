#include "xp2/GameCore/Definition/StartingBoostedTechnology.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218640
void StartingBoostedTechnology::SetEra(const char * era) {
    /* XP2 assembly
    0x2218640: add    rdi,0x18
    0x2218644: test   rsi,rsi
    0x2218647: je     221864e
    0x2218649: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221864e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2218640);
}

// XP2 pending 0x2218660
void StartingBoostedTechnology::SetTechnology(const char * technology) {
    /* XP2 assembly
    0x2218660: add    rdi,0x20
    0x2218664: test   rsi,rsi
    0x2218667: je     221866e
    0x2218669: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221866e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2218660);
}

// XP2 pending 0x226f350
StartingBoostedTechnology::StartingBoostedTechnology() {
    /* XP2 assembly
    0x226f350: push   r15
    0x226f352: push   r14
    0x226f354: push   rbx
    0x226f355: mov    rbx,rdi
    0x226f358: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f35d: mov    rax,QWORD PTR [rip+0x18a1fec]        # 3b11350 <vtable for GameCore::Definition::StartingBoostedTechnology+0xe9b28>
    0x226f364: add    rax,0x10
    0x226f368: mov    QWORD PTR [rbx],rax
    0x226f36b: lea    r14,[rbx+0x18]
    0x226f36f: mov    rdi,r14
    0x226f372: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f377: lea    rdi,[rbx+0x20]
    0x226f37b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f380: pop    rbx
    0x226f381: pop    r14
    0x226f383: pop    r15
    0x226f385: ret
    0x226f386: mov    r15,rax
    0x226f389: mov    rdi,r14
    0x226f38c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f391: jmp    226f396
    0x226f393: mov    r15,rax
    0x226f396: mov    rdi,rbx
    0x226f399: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f39e: mov    rdi,r15
    0x226f3a1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226f350);
}

// XP2 pending 0x226f3b0
void StartingBoostedTechnology::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226f3b0: mov    DWORD PTR [rdi+0x10],esi
    0x226f3b3: ret
    */
    xp2::unimplemented(0x226f3b0);
}

// XP2 pending 0x2280680
// XP2 pending 0x22806b0
StartingBoostedTechnology::~StartingBoostedTechnology() {
    /* XP2 assembly
    0x2280680: push   rbx
    0x2280681: mov    rbx,rdi
    0x2280684: mov    rax,QWORD PTR [rip+0x1890cc5]        # 3b11350 <vtable for GameCore::Definition::StartingBoostedTechnology+0xe9b28>
    0x228068b: add    rax,0x10
    0x228068f: mov    QWORD PTR [rbx],rax
    0x2280692: lea    rdi,[rbx+0x20]
    0x2280696: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228069b: lea    rdi,[rbx+0x18]
    0x228069f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22806a4: mov    rdi,rbx
    0x22806a7: pop    rbx
    0x22806a8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x22806b0: push   rbx
    0x22806b1: mov    rbx,rdi
    0x22806b4: call   1e99ef0 <GameCore::Definition::StartingBoostedTechnology::~StartingBoostedTechnology()@plt>
    0x22806b9: mov    rdi,rbx
    0x22806bc: pop    rbx
    0x22806bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280680);
}

// XP2 pending 0x22921f0
int32_t StartingBoostedTechnology::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22921f0: mov    eax,DWORD PTR [rdi+0x10]
    0x22921f3: ret
    */
    xp2::unimplemented(0x22921f0);
}

// XP2 pending 0x2307930
void StartingBoostedTechnology::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2307930: mov    DWORD PTR [rdi+0x14],esi
    0x2307933: ret
    */
    xp2::unimplemented(0x2307930);
}

// XP2 pending 0x231e650
void StartingBoostedTechnology::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e650: ret
    */
    xp2::unimplemented(0x231e650);
}

// XP2 pending 0x2321170
void StartingBoostedTechnology::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321170: mov    QWORD PTR [rdi+0x28],rsi
    0x2321174: ret
    */
    xp2::unimplemented(0x2321170);
}

// XP2 pending 0x23211a0
void StartingBoostedTechnology::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x23211a0: mov    QWORD PTR [rdi+0x30],rsi
    0x23211a4: ret
    */
    xp2::unimplemented(0x23211a0);
}

} // namespace xp2::GameCore::Definition
