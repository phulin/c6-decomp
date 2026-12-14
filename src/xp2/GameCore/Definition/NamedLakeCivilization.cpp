#include "xp2/GameCore/Definition/NamedLakeCivilization.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x2203ad0
void NamedLakeCivilization::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x2203ad0: add    rdi,0x18
    0x2203ad4: test   rsi,rsi
    0x2203ad7: je     2203ade
    0x2203ad9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203ade: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203ad0);
}

// XP2 pending 0x2203af0
void NamedLakeCivilization::SetNamedLakeType(const char * namedLakeType) {
    /* XP2 assembly
    0x2203af0: add    rdi,0x20
    0x2203af4: test   rsi,rsi
    0x2203af7: je     2203afe
    0x2203af9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2203afe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203af0);
}

// XP2 pending 0x223fea0
NamedLakeCivilization::NamedLakeCivilization() {
    /* XP2 assembly
    0x223fea0: push   r15
    0x223fea2: push   r14
    0x223fea4: push   rbx
    0x223fea5: mov    rbx,rdi
    0x223fea8: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223fead: mov    rax,QWORD PTR [rip+0x18d7fbc]        # 3b17e70 <vtable for GameCore::Definition::NamedLakeCivilization+0xf1b88>
    0x223feb4: add    rax,0x10
    0x223feb8: mov    QWORD PTR [rbx],rax
    0x223febb: lea    r14,[rbx+0x18]
    0x223febf: mov    rdi,r14
    0x223fec2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fec7: lea    rdi,[rbx+0x20]
    0x223fecb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223fed0: pop    rbx
    0x223fed1: pop    r14
    0x223fed3: pop    r15
    0x223fed5: ret
    0x223fed6: mov    r15,rax
    0x223fed9: mov    rdi,r14
    0x223fedc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223fee1: jmp    223fee6
    0x223fee3: mov    r15,rax
    0x223fee6: mov    rdi,rbx
    0x223fee9: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223feee: mov    rdi,r15
    0x223fef1: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x223fea0);
}

// XP2 pending 0x223ff00
void NamedLakeCivilization::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223ff00: mov    DWORD PTR [rdi+0x10],esi
    0x223ff03: ret
    */
    xp2::unimplemented(0x223ff00);
}

// XP2 pending 0x227e330
// XP2 pending 0x227e360
NamedLakeCivilization::~NamedLakeCivilization() {
    /* XP2 assembly
    0x227e330: push   rbx
    0x227e331: mov    rbx,rdi
    0x227e334: mov    rax,QWORD PTR [rip+0x1899b35]        # 3b17e70 <vtable for GameCore::Definition::NamedLakeCivilization+0xf1b88>
    0x227e33b: add    rax,0x10
    0x227e33f: mov    QWORD PTR [rbx],rax
    0x227e342: lea    rdi,[rbx+0x20]
    0x227e346: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e34b: lea    rdi,[rbx+0x18]
    0x227e34f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e354: mov    rdi,rbx
    0x227e357: pop    rbx
    0x227e358: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e360: push   rbx
    0x227e361: mov    rbx,rdi
    0x227e364: call   1e563a0 <GameCore::Definition::NamedLakeCivilization::~NamedLakeCivilization()@plt>
    0x227e369: mov    rdi,rbx
    0x227e36c: pop    rbx
    0x227e36d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227e330);
}

// XP2 pending 0x229a090
int32_t NamedLakeCivilization::GetDatabaseRowId() const {
    /* XP2 assembly
    0x229a090: mov    eax,DWORD PTR [rdi+0x10]
    0x229a093: ret
    */
    xp2::unimplemented(0x229a090);
}

// XP2 pending 0x229a100
void NamedLakeCivilization::SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference) {
    /* XP2 assembly
    0x229a100: mov    QWORD PTR [rdi+0x28],rsi
    0x229a104: ret
    */
    xp2::unimplemented(0x229a100);
}

// XP2 pending 0x22ea190
void NamedLakeCivilization::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ea190: mov    DWORD PTR [rdi+0x14],esi
    0x22ea193: ret
    */
    xp2::unimplemented(0x22ea190);
}

// XP2 pending 0x231d180
void NamedLakeCivilization::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d180: ret
    */
    xp2::unimplemented(0x231d180);
}

} // namespace xp2::GameCore::Definition
