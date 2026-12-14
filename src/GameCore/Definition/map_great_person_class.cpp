#include "GameCore/Definition/map_great_person_class.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2202420
void Map_GreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    /* XP2 assembly
    0x2202420: add    rdi,0x20
    0x2202424: test   rsi,rsi
    0x2202427: je     220242e
    0x2202429: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220242e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2202420);
}

// XP2 pending 0x2202440
void Map_GreatPersonClass::SetMapSizeType(const char * mapSizeType) {
    /* XP2 assembly
    0x2202440: add    rdi,0x28
    0x2202444: test   rsi,rsi
    0x2202447: je     220244e
    0x2202449: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220244e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2202440);
}

// XP2 pending 0x223e990
void Map_GreatPersonClass::Construct() {
    /* XP2 assembly
    0x223e990: push   r15
    0x223e992: push   r14
    0x223e994: push   rbx
    0x223e995: mov    rbx,rdi
    0x223e998: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223e99d: mov    rax,QWORD PTR [rip+0x18cb7ec]        # 3b0a190 <vtable for GameCore::Definition::Map_GreatPersonClass+0xe41e8>
    0x223e9a4: add    rax,0x10
    0x223e9a8: mov    QWORD PTR [rbx],rax
    0x223e9ab: lea    rdi,[rbx+0x18]
    0x223e9af: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223e9b4: lea    r14,[rbx+0x20]
    0x223e9b8: mov    rdi,r14
    0x223e9bb: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e9c0: lea    rdi,[rbx+0x28]
    0x223e9c4: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223e9c9: pop    rbx
    0x223e9ca: pop    r14
    0x223e9cc: pop    r15
    0x223e9ce: ret
    0x223e9cf: mov    r15,rax
    0x223e9d2: mov    rdi,r14
    0x223e9d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223e9da: jmp    223e9df
    0x223e9dc: mov    r15,rax
    0x223e9df: mov    rdi,rbx
    0x223e9e2: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223e9e7: mov    rdi,r15
    0x223e9ea: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223e990);
}

// XP2 pending 0x227de90
// XP2 pending 0x227dec0
void Map_GreatPersonClass::Destruct() {
    /* XP2 assembly
    0x227de90: push   rbx
    0x227de91: mov    rbx,rdi
    0x227de94: mov    rax,QWORD PTR [rip+0x188c2f5]        # 3b0a190 <vtable for GameCore::Definition::Map_GreatPersonClass+0xe41e8>
    0x227de9b: add    rax,0x10
    0x227de9f: mov    QWORD PTR [rbx],rax
    0x227dea2: lea    rdi,[rbx+0x28]
    0x227dea6: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227deab: lea    rdi,[rbx+0x20]
    0x227deaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227deb4: mov    rdi,rbx
    0x227deb7: pop    rbx
    0x227deb8: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227dec0: push   rbx
    0x227dec1: mov    rbx,rdi
    0x227dec4: call   1f824b0 <GameCore::Definition::Map_GreatPersonClass::~Map_GreatPersonClass()@plt>
    0x227dec9: mov    rdi,rbx
    0x227decc: pop    rbx
    0x227decd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227de90);
}

// XP2 pending 0x231ce10
void Map_GreatPersonClass::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ce10: ret
    */
    ::xp2::unimplemented(0x231ce10);
}

} // namespace GameCore::Definition
