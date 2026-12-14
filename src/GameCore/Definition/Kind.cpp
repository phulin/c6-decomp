#include "GameCore/Definition/Kind.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2201270
void Kind::SetKind(const char * kind) {
    /* XP2 assembly
    0x2201270: add    rdi,0x20
    0x2201274: test   rsi,rsi
    0x2201277: je     220127e
    0x2201279: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220127e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2201270);
}

// Linux XP2 RVA 0x223d900
Kind::Kind() = default;

// XP2 pending 0x223d940
void Kind::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223d940: mov    DWORD PTR [rdi+0x10],esi
    0x223d943: ret
    */
    xp2::unimplemented(0x223d940);
}

// XP2 pending 0x223d950
void Kind::SetHash(int32_t hash) {
    /* XP2 assembly
    0x223d950: mov    DWORD PTR [rdi+0x18],esi
    0x223d953: ret
    */
    xp2::unimplemented(0x223d950);
}

// Linux XP2 RVA 0x227dac0
// Linux XP2 RVA 0x227daf0
Kind::~Kind() = default;

// XP2 pending 0x22e1f50
void Kind::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e1f50: mov    DWORD PTR [rdi+0x14],esi
    0x22e1f53: ret
    */
    xp2::unimplemented(0x22e1f50);
}

// XP2 pending 0x231cc80
void Kind::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231cc80: ret
    */
    xp2::unimplemented(0x231cc80);
}

} // namespace GameCore::Definition
