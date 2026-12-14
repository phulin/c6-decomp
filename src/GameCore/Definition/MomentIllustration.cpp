#include "GameCore/Definition/MomentIllustration.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2203180
void MomentIllustration::SetGameDataType(const char * gameDataType) {
    /* XP2 assembly
    0x2203180: add    rdi,0x18
    0x2203184: test   rsi,rsi
    0x2203187: je     220318e
    0x2203189: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220318e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x2203180);
}

// XP2 pending 0x22031a0
void MomentIllustration::SetMomentDataType(const char * momentDataType) {
    /* XP2 assembly
    0x22031a0: add    rdi,0x20
    0x22031a4: test   rsi,rsi
    0x22031a7: je     22031ae
    0x22031a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22031ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22031a0);
}

// XP2 pending 0x22031c0
void MomentIllustration::SetMomentIllustrationType(const char * momentIllustrationType) {
    /* XP2 assembly
    0x22031c0: add    rdi,0x28
    0x22031c4: test   rsi,rsi
    0x22031c7: je     22031ce
    0x22031c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22031ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22031c0);
}

// XP2 pending 0x22031e0
void MomentIllustration::SetTexture(const char * texture) {
    /* XP2 assembly
    0x22031e0: add    rdi,0x30
    0x22031e4: test   rsi,rsi
    0x22031e7: je     22031ee
    0x22031e9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22031ee: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x22031e0);
}

// Linux XP2 RVA 0x223f390
MomentIllustration::MomentIllustration() = default;

// XP2 pending 0x223f420
void MomentIllustration::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223f420: mov    DWORD PTR [rdi+0x10],esi
    0x223f423: ret
    */
    xp2::unimplemented(0x223f420);
}

// Linux XP2 RVA 0x227e080
// Linux XP2 RVA 0x227e0c0
MomentIllustration::~MomentIllustration() = default;

// XP2 pending 0x22e74d0
void MomentIllustration::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e74d0: mov    DWORD PTR [rdi+0x14],esi
    0x22e74d3: ret
    */
    xp2::unimplemented(0x22e74d0);
}

// XP2 pending 0x231d000
void MomentIllustration::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231d000: ret
    */
    xp2::unimplemented(0x231d000);
}

} // namespace GameCore::Definition
