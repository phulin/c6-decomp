#include "GameCore/Definition/leader.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2104020
bool Leader::IsIsBarbarianLeader() const {
    /* XP2 assembly
    0x2104020: mov    al,BYTE PTR [rdi+0x60]
    0x2104023: and    al,0x1
    0x2104025: ret
    */
    ::xp2::unimplemented(0x2104020);
}

// XP2 pending 0x214f660
const char * Leader::GetOperationList() const {
    /* XP2 assembly
    0x214f660: push   rbx
    0x214f661: mov    rbx,rdi
    0x214f664: add    rbx,0x50
    0x214f668: mov    rdi,rbx
    0x214f66b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x214f670: test   al,al
    0x214f672: je     214f685
    0x214f674: mov    rdi,rbx
    0x214f677: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x214f67c: mov    rdi,rax
    0x214f67f: pop    rbx
    0x214f680: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x214f685: xor    eax,eax
    0x214f687: pop    rbx
    0x214f688: ret
    */
    ::xp2::unimplemented(0x214f660);
}

// XP2 pending 0x217a460
const GameCore::Definition::ReligionReferenceCollection & Leader::GetReligionCollection() const {
    /* XP2 assembly
    0x217a460: lea    rax,[rdi+0xa0]
    0x217a467: ret
    */
    ::xp2::unimplemented(0x217a460);
}

// XP2 pending 0x2201350
void Leader::SetInheritFrom(const char * inheritFrom) {
    /* XP2 assembly
    0x2201350: push   r14
    0x2201352: push   rbx
    0x2201353: push   rax
    0x2201354: mov    rbx,rdi
    0x2201357: test   rsi,rsi
    0x220135a: je     2201386
    0x220135c: mov    r14,rsp
    0x220135f: mov    rdi,r14
    0x2201362: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2201367: add    rbx,0x40
    0x220136b: mov    rdi,rbx
    0x220136e: mov    rsi,r14
    0x2201371: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2201376: mov    rdi,rsp
    0x2201379: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220137e: add    rsp,0x8
    0x2201382: pop    rbx
    0x2201383: pop    r14
    0x2201385: ret
    0x2201386: add    rbx,0x40
    0x220138a: mov    rdi,rbx
    0x220138d: add    rsp,0x8
    0x2201391: pop    rbx
    0x2201392: pop    r14
    0x2201394: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2201399: mov    rbx,rax
    0x220139c: mov    rdi,rsp
    0x220139f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22013a4: mov    rdi,rbx
    0x22013a7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2201350);
}

// XP2 pending 0x22013b0
void Leader::SetLeaderType(const char * leaderType) {
    /* XP2 assembly
    0x22013b0: push   r14
    0x22013b2: push   rbx
    0x22013b3: push   rax
    0x22013b4: mov    rbx,rsi
    0x22013b7: mov    r14,rdi
    0x22013ba: lea    rdi,[r14+0x28]
    0x22013be: test   rbx,rbx
    0x22013c1: je     22013d5
    0x22013c3: mov    rsi,rbx
    0x22013c6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22013cb: mov    rdi,rbx
    0x22013ce: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x22013d3: jmp    22013dc
    0x22013d5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x22013da: xor    eax,eax
    0x22013dc: mov    DWORD PTR [r14+0x18],eax
    0x22013e0: add    rsp,0x8
    0x22013e4: pop    rbx
    0x22013e5: pop    r14
    0x22013e7: ret
    */
    ::xp2::unimplemented(0x22013b0);
}

// XP2 pending 0x22013f0
void Leader::SetName(const char * name) {
    /* XP2 assembly
    0x22013f0: add    rdi,0x30
    0x22013f4: test   rsi,rsi
    0x22013f7: je     22013fe
    0x22013f9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x22013fe: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x22013f0);
}

// XP2 pending 0x2201410
void Leader::SetOperationList(const char * operationList) {
    /* XP2 assembly
    0x2201410: push   r14
    0x2201412: push   rbx
    0x2201413: push   rax
    0x2201414: mov    rbx,rdi
    0x2201417: test   rsi,rsi
    0x220141a: je     2201446
    0x220141c: mov    r14,rsp
    0x220141f: mov    rdi,r14
    0x2201422: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2201427: add    rbx,0x50
    0x220142b: mov    rdi,rbx
    0x220142e: mov    rsi,r14
    0x2201431: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2201436: mov    rdi,rsp
    0x2201439: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220143e: add    rsp,0x8
    0x2201442: pop    rbx
    0x2201443: pop    r14
    0x2201445: ret
    0x2201446: add    rbx,0x50
    0x220144a: mov    rdi,rbx
    0x220144d: add    rsp,0x8
    0x2201451: pop    rbx
    0x2201452: pop    r14
    0x2201454: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2201459: mov    rbx,rax
    0x220145c: mov    rdi,rsp
    0x220145f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2201464: mov    rdi,rbx
    0x2201467: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2201410);
}

// XP2 pending 0x2201470
void Leader::SetSex(const char * sex) {
    /* XP2 assembly
    0x2201470: add    rdi,0x38
    0x2201474: test   rsi,rsi
    0x2201477: je     220147e
    0x2201479: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x220147e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2201470);
}

// XP2 pending 0x223d960
void Leader::Construct() {
    /* XP2 assembly
    0x223d960: push   rbp
    0x223d961: push   r15
    0x223d963: push   r14
    0x223d965: push   r13
    0x223d967: push   r12
    0x223d969: push   rbx
    0x223d96a: push   rax
    0x223d96b: mov    rbx,rdi
    0x223d96e: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223d973: mov    rax,QWORD PTR [rip+0x18cf6b6]        # 3b0d030 <vtable for GameCore::Definition::Leader+0xe7248>
    0x223d97a: add    rax,0x10
    0x223d97e: mov    QWORD PTR [rbx],rax
    0x223d981: lea    r14,[rbx+0x28]
    0x223d985: mov    rdi,r14
    0x223d988: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d98d: lea    r15,[rbx+0x30]
    0x223d991: mov    rdi,r15
    0x223d994: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d999: lea    r13,[rbx+0x38]
    0x223d99d: mov    rdi,r13
    0x223d9a0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223d9a5: lea    rbp,[rbx+0x40]
    0x223d9a9: mov    rdi,rbp
    0x223d9ac: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223d9b1: lea    rdi,[rbx+0x50]
    0x223d9b5: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223d9ba: lea    rdi,[rbx+0x68]
    0x223d9be: call   1e71a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::DefinitionReferenceCollection()@plt>
    0x223d9c3: lea    rdi,[rbx+0x88]
    0x223d9ca: call   1fa5c20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::DefinitionReferenceCollection()@plt>
    0x223d9cf: lea    rdi,[rbx+0xa0]
    0x223d9d6: call   1e829c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::DefinitionReferenceCollection()@plt>
    0x223d9db: add    rbx,0xb8
    0x223d9e2: mov    rdi,rbx
    0x223d9e5: add    rsp,0x8
    0x223d9e9: pop    rbx
    0x223d9ea: pop    r12
    0x223d9ec: pop    r13
    0x223d9ee: pop    r14
    0x223d9f0: pop    r15
    0x223d9f2: pop    rbp
    0x223d9f3: jmp    1e1f280 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::DefinitionReferenceCollection()@plt>
    0x223d9f8: mov    r12,rax
    0x223d9fb: mov    rdi,rbp
    0x223d9fe: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223da03: jmp    223da08
    0x223da05: mov    r12,rax
    0x223da08: mov    rdi,r13
    0x223da0b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223da10: jmp    223da15
    0x223da12: mov    r12,rax
    0x223da15: mov    rdi,r15
    0x223da18: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223da1d: jmp    223da22
    0x223da1f: mov    r12,rax
    0x223da22: mov    rdi,r14
    0x223da25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223da2a: jmp    223da2f
    0x223da2c: mov    r12,rax
    0x223da2f: mov    rdi,rbx
    0x223da32: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223da37: mov    rdi,r12
    0x223da3a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x223d960);
}

// XP2 pending 0x223da40
void Leader::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223da40: mov    DWORD PTR [rdi+0x10],esi
    0x223da43: ret
    */
    ::xp2::unimplemented(0x223da40);
}

// XP2 pending 0x223da50
void Leader::SetIsIsBarbarianLeader(bool isBarbarianLeader) {
    /* XP2 assembly
    0x223da50: mov    al,BYTE PTR [rdi+0x60]
    0x223da53: and    al,0xfe
    0x223da55: or     al,sil
    0x223da58: mov    BYTE PTR [rdi+0x60],al
    0x223da5b: ret
    */
    ::xp2::unimplemented(0x223da50);
}

// XP2 pending 0x223da60
void Leader::SetSameSexPercentage(int32_t sameSexPercentage) {
    /* XP2 assembly
    0x223da60: mov    DWORD PTR [rdi+0x1c],esi
    0x223da63: ret
    */
    ::xp2::unimplemented(0x223da60);
}

// XP2 pending 0x223da70
void Leader::SetSceneLayers(int32_t sceneLayers) {
    /* XP2 assembly
    0x223da70: mov    DWORD PTR [rdi+0x20],esi
    0x223da73: ret
    */
    ::xp2::unimplemented(0x223da70);
}

// XP2 pending 0x227db30
// XP2 pending 0x227dbb0
void Leader::Destruct() {
    /* XP2 assembly
    0x227db30: push   rbx
    0x227db31: mov    rbx,rdi
    0x227db34: mov    rax,QWORD PTR [rip+0x188f4f5]        # 3b0d030 <vtable for GameCore::Definition::Leader+0xe7248>
    0x227db3b: add    rax,0x10
    0x227db3f: mov    QWORD PTR [rbx],rax
    0x227db42: lea    rdi,[rbx+0xb8]
    0x227db49: call   1f6a3a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::~DefinitionReferenceCollection()@plt>
    0x227db4e: lea    rdi,[rbx+0xa0]
    0x227db55: call   1ea7960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::~DefinitionReferenceCollection()@plt>
    0x227db5a: lea    rdi,[rbx+0x88]
    0x227db61: call   1e0d5c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::~DefinitionReferenceCollection()@plt>
    0x227db66: lea    rdi,[rbx+0x68]
    0x227db6a: call   1eb4a40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::~DefinitionReferenceCollection()@plt>
    0x227db6f: lea    rdi,[rbx+0x50]
    0x227db73: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227db78: lea    rdi,[rbx+0x40]
    0x227db7c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227db81: lea    rdi,[rbx+0x38]
    0x227db85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227db8a: lea    rdi,[rbx+0x30]
    0x227db8e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227db93: lea    rdi,[rbx+0x28]
    0x227db97: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227db9c: mov    rdi,rbx
    0x227db9f: pop    rbx
    0x227dba0: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227dbb0: push   rbx
    0x227dbb1: mov    rbx,rdi
    0x227dbb4: call   1f99a30 <GameCore::Definition::Leader::~Leader()@plt>
    0x227dbb9: mov    rdi,rbx
    0x227dbbc: pop    rbx
    0x227dbbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227db30);
}

// XP2 pending 0x2282d80
int32_t Leader::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282d80: mov    eax,DWORD PTR [rdi+0x10]
    0x2282d83: ret
    */
    ::xp2::unimplemented(0x2282d80);
}

// XP2 pending 0x2299330
void Leader::SetCivilizationCollection(GameCore::Definition::CivilizationReferenceCollection && civilizationCollection) {
    /* XP2 assembly
    0x2299330: add    rdi,0x68
    0x2299334: jmp    1ee3520 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civilization>&&)@plt>
    */
    ::xp2::unimplemented(0x2299330);
}

// XP2 pending 0x22993f0
void Leader::SetInheritLeaderReference(const GameCore::Definition::Leader * inheritLeaderReference) {
    /* XP2 assembly
    0x22993f0: mov    QWORD PTR [rdi+0x80],rsi
    0x22993f7: ret
    */
    ::xp2::unimplemented(0x22993f0);
}

// XP2 pending 0x22996d0
void Leader::SetPreferredAgendaCollection(GameCore::Definition::AgendaPreferredLeaderReferenceCollection && preferredAgendaCollection) {
    /* XP2 assembly
    0x22996d0: add    rdi,0x88
    0x22996d7: jmp    1eb6710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AgendaPreferredLeader>&&)@plt>
    */
    ::xp2::unimplemented(0x22996d0);
}

// XP2 pending 0x2299790
void Leader::SetReligionCollection(GameCore::Definition::ReligionReferenceCollection && religionCollection) {
    /* XP2 assembly
    0x2299790: add    rdi,0xa0
    0x2299797: jmp    1f03ae0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>&&)@plt>
    */
    ::xp2::unimplemented(0x2299790);
}

// XP2 pending 0x22997c0
void Leader::SetTraitCollection(GameCore::Definition::TraitReferenceCollection && traitCollection) {
    /* XP2 assembly
    0x22997c0: add    rdi,0xb8
    0x22997c7: jmp    1f4deb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait>&&)@plt>
    */
    ::xp2::unimplemented(0x22997c0);
}

// XP2 pending 0x22e2270
void Leader::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e2270: mov    DWORD PTR [rdi+0x14],esi
    0x22e2273: ret
    */
    ::xp2::unimplemented(0x22e2270);
}

// XP2 pending 0x231cc90
void Leader::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cc90: push   r14
    0x231cc92: push   rbx
    0x231cc93: push   rax
    0x231cc94: mov    r14,rsi
    0x231cc97: mov    rbx,rdi
    0x231cc9a: call   1e3cbc0 <GameCore::Definition::Leader::GetTypeName() const@plt>
    0x231cc9f: mov    rdi,rbx
    0x231cca2: mov    rsi,r14
    0x231cca5: mov    rdx,rax
    0x231cca8: add    rsp,0x8
    0x231ccac: pop    rbx
    0x231ccad: pop    r14
    0x231ccaf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cc90);
}

} // namespace GameCore::Definition
