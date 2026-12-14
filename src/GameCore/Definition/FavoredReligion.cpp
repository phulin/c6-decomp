#include "GameCore/Definition/FavoredReligion.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21f8740
void FavoredReligion::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21f8740: push   r14
    0x21f8742: push   rbx
    0x21f8743: push   rax
    0x21f8744: mov    rbx,rdi
    0x21f8747: test   rsi,rsi
    0x21f874a: je     21f8776
    0x21f874c: mov    r14,rsp
    0x21f874f: mov    rdi,r14
    0x21f8752: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f8757: add    rbx,0x20
    0x21f875b: mov    rdi,rbx
    0x21f875e: mov    rsi,r14
    0x21f8761: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f8766: mov    rdi,rsp
    0x21f8769: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f876e: add    rsp,0x8
    0x21f8772: pop    rbx
    0x21f8773: pop    r14
    0x21f8775: ret
    0x21f8776: add    rbx,0x20
    0x21f877a: mov    rdi,rbx
    0x21f877d: add    rsp,0x8
    0x21f8781: pop    rbx
    0x21f8782: pop    r14
    0x21f8784: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f8789: mov    rbx,rax
    0x21f878c: mov    rdi,rsp
    0x21f878f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8794: mov    rdi,rbx
    0x21f8797: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8740);
}

// XP2 pending 0x21f87a0
void FavoredReligion::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21f87a0: push   r14
    0x21f87a2: push   rbx
    0x21f87a3: push   rax
    0x21f87a4: mov    rbx,rdi
    0x21f87a7: test   rsi,rsi
    0x21f87aa: je     21f87d6
    0x21f87ac: mov    r14,rsp
    0x21f87af: mov    rdi,r14
    0x21f87b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f87b7: add    rbx,0x30
    0x21f87bb: mov    rdi,rbx
    0x21f87be: mov    rsi,r14
    0x21f87c1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f87c6: mov    rdi,rsp
    0x21f87c9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f87ce: add    rsp,0x8
    0x21f87d2: pop    rbx
    0x21f87d3: pop    r14
    0x21f87d5: ret
    0x21f87d6: add    rbx,0x30
    0x21f87da: mov    rdi,rbx
    0x21f87dd: add    rsp,0x8
    0x21f87e1: pop    rbx
    0x21f87e2: pop    r14
    0x21f87e4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f87e9: mov    rbx,rax
    0x21f87ec: mov    rdi,rsp
    0x21f87ef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f87f4: mov    rdi,rbx
    0x21f87f7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f87a0);
}

// XP2 pending 0x21f8800
void FavoredReligion::SetReligionType(const char * religionType) {
    /* XP2 assembly
    0x21f8800: add    rdi,0x18
    0x21f8804: test   rsi,rsi
    0x21f8807: je     21f880e
    0x21f8809: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f880e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f8800);
}

// Linux XP2 RVA 0x2233670
FavoredReligion::FavoredReligion() = default;

// XP2 pending 0x22336f0
void FavoredReligion::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22336f0: mov    DWORD PTR [rdi+0x10],esi
    0x22336f3: ret
    */
    xp2::unimplemented(0x22336f0);
}

// Linux XP2 RVA 0x227bc40
// Linux XP2 RVA 0x227bc80
FavoredReligion::~FavoredReligion() = default;

// XP2 pending 0x22ca8e0
void FavoredReligion::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ca8e0: mov    DWORD PTR [rdi+0x14],esi
    0x22ca8e3: ret
    */
    xp2::unimplemented(0x22ca8e0);
}

// XP2 pending 0x231bef0
void FavoredReligion::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231bef0: ret
    */
    xp2::unimplemented(0x231bef0);
}

} // namespace GameCore::Definition
