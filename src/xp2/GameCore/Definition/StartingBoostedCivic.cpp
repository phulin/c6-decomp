#include "xp2/GameCore/Definition/StartingBoostedCivic.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2218540
void StartingBoostedCivic::SetCivic(const char * civic) {
    /* XP2 assembly
    0x2218540: add    rdi,0x18
    0x2218544: test   rsi,rsi
    0x2218547: je     221854e
    0x2218549: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221854e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2218540);
}

// XP2 pending 0x2218560
void StartingBoostedCivic::SetEra(const char * era) {
    /* XP2 assembly
    0x2218560: add    rdi,0x20
    0x2218564: test   rsi,rsi
    0x2218567: je     221856e
    0x2218569: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x221856e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2218560);
}

// XP2 pending 0x226f0e0
StartingBoostedCivic::StartingBoostedCivic() {
    /* XP2 assembly
    0x226f0e0: push   r15
    0x226f0e2: push   r14
    0x226f0e4: push   rbx
    0x226f0e5: mov    rbx,rdi
    0x226f0e8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x226f0ed: mov    rax,QWORD PTR [rip+0x18a383c]        # 3b12930 <vtable for GameCore::Definition::StartingBoostedCivic+0xeb148>
    0x226f0f4: add    rax,0x10
    0x226f0f8: mov    QWORD PTR [rbx],rax
    0x226f0fb: lea    r14,[rbx+0x18]
    0x226f0ff: mov    rdi,r14
    0x226f102: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f107: lea    rdi,[rbx+0x20]
    0x226f10b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x226f110: pop    rbx
    0x226f111: pop    r14
    0x226f113: pop    r15
    0x226f115: ret
    0x226f116: mov    r15,rax
    0x226f119: mov    rdi,r14
    0x226f11c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x226f121: jmp    226f126
    0x226f123: mov    r15,rax
    0x226f126: mov    rdi,rbx
    0x226f129: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x226f12e: mov    rdi,r15
    0x226f131: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x226f0e0);
}

// XP2 pending 0x226f140
void StartingBoostedCivic::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x226f140: mov    DWORD PTR [rdi+0x10],esi
    0x226f143: ret
    */
    xp2::unimplemented(0x226f140);
}

// XP2 pending 0x2280630
// XP2 pending 0x2280660
StartingBoostedCivic::~StartingBoostedCivic() {
    /* XP2 assembly
    0x2280630: push   rbx
    0x2280631: mov    rbx,rdi
    0x2280634: mov    rax,QWORD PTR [rip+0x18922f5]        # 3b12930 <vtable for GameCore::Definition::StartingBoostedCivic+0xeb148>
    0x228063b: add    rax,0x10
    0x228063f: mov    QWORD PTR [rbx],rax
    0x2280642: lea    rdi,[rbx+0x20]
    0x2280646: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x228064b: lea    rdi,[rbx+0x18]
    0x228064f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280654: mov    rdi,rbx
    0x2280657: pop    rbx
    0x2280658: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2280660: push   rbx
    0x2280661: mov    rbx,rdi
    0x2280664: call   1eb2b60 <GameCore::Definition::StartingBoostedCivic::~StartingBoostedCivic()@plt>
    0x2280669: mov    rdi,rbx
    0x228066c: pop    rbx
    0x228066d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2280630);
}

// XP2 pending 0x2291740
int32_t StartingBoostedCivic::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2291740: mov    eax,DWORD PTR [rdi+0x10]
    0x2291743: ret
    */
    xp2::unimplemented(0x2291740);
}

// XP2 pending 0x2307630
void StartingBoostedCivic::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x2307630: mov    DWORD PTR [rdi+0x14],esi
    0x2307633: ret
    */
    xp2::unimplemented(0x2307630);
}

// XP2 pending 0x231e620
void StartingBoostedCivic::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231e620: ret
    */
    xp2::unimplemented(0x231e620);
}

// XP2 pending 0x2321110
void StartingBoostedCivic::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x2321110: mov    QWORD PTR [rdi+0x28],rsi
    0x2321114: ret
    */
    xp2::unimplemented(0x2321110);
}

// XP2 pending 0x2321140
void StartingBoostedCivic::SetEraReference(const GameCore::Definition::Era * eraReference) {
    /* XP2 assembly
    0x2321140: mov    QWORD PTR [rdi+0x30],rsi
    0x2321144: ret
    */
    xp2::unimplemented(0x2321140);
}

} // namespace xp2::GameCore::Definition
