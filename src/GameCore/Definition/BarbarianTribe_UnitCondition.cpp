#include "GameCore/Definition/BarbarianTribe_UnitCondition.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21eacd0
void BarbarianTribe_UnitCondition::SetReplacesUnitType(const char * replacesUnitType) {
    /* XP2 assembly
    0x21eacd0: push   r15
    0x21eacd2: push   r14
    0x21eacd4: push   rbx
    0x21eacd5: sub    rsp,0x10
    0x21eacd9: mov    rbx,rsi
    0x21eacdc: mov    r14,rdi
    0x21eacdf: test   rbx,rbx
    0x21eace2: je     21ead14
    0x21eace4: lea    r15,[rsp+0x8]
    0x21eace9: mov    rdi,r15
    0x21eacec: mov    rsi,rbx
    0x21eacef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eacf4: lea    rdi,[r14+0x38]
    0x21eacf8: mov    rsi,r15
    0x21eacfb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ead00: lea    rdi,[rsp+0x8]
    0x21ead05: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ead0a: mov    rdi,rbx
    0x21ead0d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ead12: jmp    21ead1f
    0x21ead14: lea    rdi,[r14+0x38]
    0x21ead18: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ead1d: xor    eax,eax
    0x21ead1f: mov    DWORD PTR [r14+0x20],eax
    0x21ead23: add    rsp,0x10
    0x21ead27: pop    rbx
    0x21ead28: pop    r14
    0x21ead2a: pop    r15
    0x21ead2c: ret
    0x21ead2d: mov    rbx,rax
    0x21ead30: lea    rdi,[rsp+0x8]
    0x21ead35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ead3a: mov    rdi,rbx
    0x21ead3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21eacd0);
}

// XP2 pending 0x21ead50
void BarbarianTribe_UnitCondition::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21ead50: push   r14
    0x21ead52: push   rbx
    0x21ead53: push   rax
    0x21ead54: mov    rbx,rsi
    0x21ead57: mov    r14,rdi
    0x21ead5a: lea    rdi,[r14+0x28]
    0x21ead5e: test   rbx,rbx
    0x21ead61: je     21ead75
    0x21ead63: mov    rsi,rbx
    0x21ead66: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ead6b: mov    rdi,rbx
    0x21ead6e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ead73: jmp    21ead7c
    0x21ead75: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ead7a: xor    eax,eax
    0x21ead7c: mov    DWORD PTR [r14+0x18],eax
    0x21ead80: add    rsp,0x8
    0x21ead84: pop    rbx
    0x21ead85: pop    r14
    0x21ead87: ret
    */
    xp2::unimplemented(0x21ead50);
}

// XP2 pending 0x21ead90
void BarbarianTribe_UnitCondition::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21ead90: push   r14
    0x21ead92: push   rbx
    0x21ead93: push   rax
    0x21ead94: mov    rbx,rsi
    0x21ead97: mov    r14,rdi
    0x21ead9a: lea    rdi,[r14+0x30]
    0x21ead9e: test   rbx,rbx
    0x21eada1: je     21eadb5
    0x21eada3: mov    rsi,rbx
    0x21eada6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eadab: mov    rdi,rbx
    0x21eadae: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21eadb3: jmp    21eadbc
    0x21eadb5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21eadba: xor    eax,eax
    0x21eadbc: mov    DWORD PTR [r14+0x1c],eax
    0x21eadc0: add    rsp,0x8
    0x21eadc4: pop    rbx
    0x21eadc5: pop    r14
    0x21eadc7: ret
    */
    xp2::unimplemented(0x21ead90);
}

// Linux XP2 RVA 0x2222cf0
BarbarianTribe_UnitCondition::BarbarianTribe_UnitCondition() = default;

// XP2 pending 0x2222d70
void BarbarianTribe_UnitCondition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2222d70: mov    DWORD PTR [rdi+0x10],esi
    0x2222d73: ret
    */
    xp2::unimplemented(0x2222d70);
}

// XP2 pending 0x2222d80
void BarbarianTribe_UnitCondition::SetMaxPerTribe(int32_t maxPerTribe) {
    /* XP2 assembly
    0x2222d80: mov    DWORD PTR [rdi+0x24],esi
    0x2222d83: ret
    */
    xp2::unimplemented(0x2222d80);
}

// Linux XP2 RVA 0x2278ad0
// Linux XP2 RVA 0x2278b10
BarbarianTribe_UnitCondition::~BarbarianTribe_UnitCondition() = default;

// XP2 pending 0x22ad730
void BarbarianTribe_UnitCondition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ad730: mov    DWORD PTR [rdi+0x14],esi
    0x22ad733: ret
    */
    xp2::unimplemented(0x22ad730);
}

// XP2 pending 0x231ade0
void BarbarianTribe_UnitCondition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ade0: ret
    */
    xp2::unimplemented(0x231ade0);
}

// XP2 pending 0x263d530
uint32_t BarbarianTribe_UnitCondition::GetTribeTypeHash() const {
    /* XP2 assembly
    0x263d530: mov    eax,DWORD PTR [rdi+0x18]
    0x263d533: ret
    */
    xp2::unimplemented(0x263d530);
}

// XP2 pending 0x263d540
uint32_t BarbarianTribe_UnitCondition::GetUnitTypeHash() const {
    /* XP2 assembly
    0x263d540: mov    eax,DWORD PTR [rdi+0x1c]
    0x263d543: ret
    */
    xp2::unimplemented(0x263d540);
}

// XP2 pending 0x263d550
const char * BarbarianTribe_UnitCondition::GetReplacesUnitType() const {
    /* XP2 assembly
    0x263d550: push   rbx
    0x263d551: mov    rbx,rdi
    0x263d554: add    rbx,0x38
    0x263d558: mov    rdi,rbx
    0x263d55b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x263d560: test   al,al
    0x263d562: je     263d575
    0x263d564: mov    rdi,rbx
    0x263d567: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x263d56c: mov    rdi,rax
    0x263d56f: pop    rbx
    0x263d570: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263d575: xor    eax,eax
    0x263d577: pop    rbx
    0x263d578: ret
    */
    xp2::unimplemented(0x263d550);
}

// XP2 pending 0x263d580
uint32_t BarbarianTribe_UnitCondition::GetReplacesUnitTypeHash() const {
    /* XP2 assembly
    0x263d580: mov    eax,DWORD PTR [rdi+0x20]
    0x263d583: ret
    */
    xp2::unimplemented(0x263d580);
}

// XP2 pending 0x263d610
int32_t BarbarianTribe_UnitCondition::GetMaxPerTribe() const {
    /* XP2 assembly
    0x263d610: mov    eax,DWORD PTR [rdi+0x24]
    0x263d613: ret
    */
    xp2::unimplemented(0x263d610);
}

} // namespace GameCore::Definition
