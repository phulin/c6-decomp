#include "GameCore/Definition/CityName.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21eee20
void CityName::SetCityName(const char * cityName) {
    /* XP2 assembly
    0x21eee20: add    rdi,0x28
    0x21eee24: test   rsi,rsi
    0x21eee27: je     21eee2e
    0x21eee29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eee2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21eee20);
}

// XP2 pending 0x21eee40
void CityName::SetCivilizationType(const char * civilizationType) {
    /* XP2 assembly
    0x21eee40: push   r14
    0x21eee42: push   rbx
    0x21eee43: push   rax
    0x21eee44: mov    rbx,rdi
    0x21eee47: test   rsi,rsi
    0x21eee4a: je     21eee76
    0x21eee4c: mov    r14,rsp
    0x21eee4f: mov    rdi,r14
    0x21eee52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eee57: add    rbx,0x30
    0x21eee5b: mov    rdi,rbx
    0x21eee5e: mov    rsi,r14
    0x21eee61: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eee66: mov    rdi,rsp
    0x21eee69: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eee6e: add    rsp,0x8
    0x21eee72: pop    rbx
    0x21eee73: pop    r14
    0x21eee75: ret
    0x21eee76: add    rbx,0x30
    0x21eee7a: mov    rdi,rbx
    0x21eee7d: add    rsp,0x8
    0x21eee81: pop    rbx
    0x21eee82: pop    r14
    0x21eee84: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eee89: mov    rbx,rax
    0x21eee8c: mov    rdi,rsp
    0x21eee8f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eee94: mov    rdi,rbx
    0x21eee97: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eee40);
}

// XP2 pending 0x21eeea0
void CityName::SetContinentType(const char * continentType) {
    /* XP2 assembly
    0x21eeea0: push   r14
    0x21eeea2: push   rbx
    0x21eeea3: push   rax
    0x21eeea4: mov    rbx,rdi
    0x21eeea7: test   rsi,rsi
    0x21eeeaa: je     21eeed6
    0x21eeeac: mov    r14,rsp
    0x21eeeaf: mov    rdi,r14
    0x21eeeb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eeeb7: add    rbx,0x40
    0x21eeebb: mov    rdi,rbx
    0x21eeebe: mov    rsi,r14
    0x21eeec1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eeec6: mov    rdi,rsp
    0x21eeec9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eeece: add    rsp,0x8
    0x21eeed2: pop    rbx
    0x21eeed3: pop    r14
    0x21eeed5: ret
    0x21eeed6: add    rbx,0x40
    0x21eeeda: mov    rdi,rbx
    0x21eeedd: add    rsp,0x8
    0x21eeee1: pop    rbx
    0x21eeee2: pop    r14
    0x21eeee4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eeee9: mov    rbx,rax
    0x21eeeec: mov    rdi,rsp
    0x21eeeef: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eeef4: mov    rdi,rbx
    0x21eeef7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eeea0);
}

// XP2 pending 0x21eef00
void CityName::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x21eef00: push   r14
    0x21eef02: push   rbx
    0x21eef03: push   rax
    0x21eef04: mov    rbx,rdi
    0x21eef07: test   rsi,rsi
    0x21eef0a: je     21eef36
    0x21eef0c: mov    r14,rsp
    0x21eef0f: mov    rdi,r14
    0x21eef12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eef17: add    rbx,0x50
    0x21eef1b: mov    rdi,rbx
    0x21eef1e: mov    rsi,r14
    0x21eef21: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eef26: mov    rdi,rsp
    0x21eef29: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eef2e: add    rsp,0x8
    0x21eef32: pop    rbx
    0x21eef33: pop    r14
    0x21eef35: ret
    0x21eef36: add    rbx,0x50
    0x21eef3a: mov    rdi,rbx
    0x21eef3d: add    rsp,0x8
    0x21eef41: pop    rbx
    0x21eef42: pop    r14
    0x21eef44: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eef49: mov    rbx,rax
    0x21eef4c: mov    rdi,rsp
    0x21eef4f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eef54: mov    rdi,rbx
    0x21eef57: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eef00);
}

// Linux XP2 RVA 0x2228470
CityName::CityName() = default;

// XP2 pending 0x2228510
void CityName::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2228510: mov    DWORD PTR [rdi+0x10],esi
    0x2228513: ret
    */
    xp2::unimplemented(0x2228510);
}

// XP2 pending 0x2228520
void CityName::SetID(const xp2::Type<"GameCore::Optional<int>"> & iD) {
    /* XP2 assembly
    0x2228520: add    rdi,0x1c
    0x2228524: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    xp2::unimplemented(0x2228520);
}

// XP2 pending 0x2228530
void CityName::SetSortIndex(int32_t sortIndex) {
    /* XP2 assembly
    0x2228530: mov    DWORD PTR [rdi+0x18],esi
    0x2228533: ret
    */
    xp2::unimplemented(0x2228530);
}

// Linux XP2 RVA 0x2279910
// Linux XP2 RVA 0x2279950
CityName::~CityName() = default;

// XP2 pending 0x2289b20
int32_t CityName::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2289b20: mov    eax,DWORD PTR [rdi+0x10]
    0x2289b23: ret
    */
    xp2::unimplemented(0x2289b20);
}

// XP2 pending 0x22b5ba0
void CityName::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22b5ba0: mov    DWORD PTR [rdi+0x14],esi
    0x22b5ba3: ret
    */
    xp2::unimplemented(0x22b5ba0);
}

// XP2 pending 0x231b260
void CityName::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231b260: ret
    */
    xp2::unimplemented(0x231b260);
}

} // namespace GameCore::Definition
