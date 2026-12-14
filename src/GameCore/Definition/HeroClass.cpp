#include "GameCore/Definition/HeroClass.hpp"

namespace GameCore::Definition {

// XP2 pending 0x20e32e0
const char * HeroClass::GetTypeName() const {
    /* XP2 assembly
    0x20e32e0: add    rdi,0x38
    0x20e32e4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x20e32e0);
}

// XP2 pending 0x20e32f0
uint32_t HeroClass::GetCollectionIndex() const {
    /* XP2 assembly
    0x20e32f0: mov    eax,DWORD PTR [rdi+0x14]
    0x20e32f3: ret
    */
    xp2::unimplemented(0x20e32f0);
}

// XP2 pending 0x21fe780
void HeroClass::SetArtifactGreatWorkType(const char * artifactGreatWorkType) {
    /* XP2 assembly
    0x21fe780: push   r15
    0x21fe782: push   r14
    0x21fe784: push   rbx
    0x21fe785: sub    rsp,0x10
    0x21fe789: mov    rbx,rsi
    0x21fe78c: mov    r14,rdi
    0x21fe78f: test   rbx,rbx
    0x21fe792: je     21fe7c4
    0x21fe794: lea    r15,[rsp+0x8]
    0x21fe799: mov    rdi,r15
    0x21fe79c: mov    rsi,rbx
    0x21fe79f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fe7a4: lea    rdi,[r14+0x48]
    0x21fe7a8: mov    rsi,r15
    0x21fe7ab: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fe7b0: lea    rdi,[rsp+0x8]
    0x21fe7b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe7ba: mov    rdi,rbx
    0x21fe7bd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe7c2: jmp    21fe7cf
    0x21fe7c4: lea    rdi,[r14+0x48]
    0x21fe7c8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fe7cd: xor    eax,eax
    0x21fe7cf: mov    DWORD PTR [r14+0x24],eax
    0x21fe7d3: add    rsp,0x10
    0x21fe7d7: pop    rbx
    0x21fe7d8: pop    r14
    0x21fe7da: pop    r15
    0x21fe7dc: ret
    0x21fe7dd: mov    rbx,rax
    0x21fe7e0: lea    rdi,[rsp+0x8]
    0x21fe7e5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe7ea: mov    rdi,rbx
    0x21fe7ed: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fe780);
}

// XP2 pending 0x21fe800
void HeroClass::SetCreationProjectType(const char * creationProjectType) {
    /* XP2 assembly
    0x21fe800: push   r14
    0x21fe802: push   rbx
    0x21fe803: push   rax
    0x21fe804: mov    rbx,rsi
    0x21fe807: mov    r14,rdi
    0x21fe80a: lea    rdi,[r14+0x30]
    0x21fe80e: test   rbx,rbx
    0x21fe811: je     21fe825
    0x21fe813: mov    rsi,rbx
    0x21fe816: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe81b: mov    rdi,rbx
    0x21fe81e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe823: jmp    21fe82c
    0x21fe825: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe82a: xor    eax,eax
    0x21fe82c: mov    DWORD PTR [r14+0x18],eax
    0x21fe830: add    rsp,0x8
    0x21fe834: pop    rbx
    0x21fe835: pop    r14
    0x21fe837: ret
    */
    xp2::unimplemented(0x21fe800);
}

// XP2 pending 0x21fe840
void HeroClass::SetDescription(const char * description) {
    /* XP2 assembly
    0x21fe840: add    rdi,0x78
    0x21fe844: test   rsi,rsi
    0x21fe847: je     21fe84e
    0x21fe849: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe84e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fe840);
}

// XP2 pending 0x21fe860
void HeroClass::SetDiscoveryMinEraType(const char * discoveryMinEraType) {
    /* XP2 assembly
    0x21fe860: push   r15
    0x21fe862: push   r14
    0x21fe864: push   rbx
    0x21fe865: sub    rsp,0x10
    0x21fe869: mov    rbx,rsi
    0x21fe86c: mov    r14,rdi
    0x21fe86f: test   rbx,rbx
    0x21fe872: je     21fe8a4
    0x21fe874: lea    r15,[rsp+0x8]
    0x21fe879: mov    rdi,r15
    0x21fe87c: mov    rsi,rbx
    0x21fe87f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fe884: lea    rdi,[r14+0x58]
    0x21fe888: mov    rsi,r15
    0x21fe88b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fe890: lea    rdi,[rsp+0x8]
    0x21fe895: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe89a: mov    rdi,rbx
    0x21fe89d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe8a2: jmp    21fe8af
    0x21fe8a4: lea    rdi,[r14+0x58]
    0x21fe8a8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fe8ad: xor    eax,eax
    0x21fe8af: mov    DWORD PTR [r14+0x28],eax
    0x21fe8b3: add    rsp,0x10
    0x21fe8b7: pop    rbx
    0x21fe8b8: pop    r14
    0x21fe8ba: pop    r15
    0x21fe8bc: ret
    0x21fe8bd: mov    rbx,rax
    0x21fe8c0: lea    rdi,[rsp+0x8]
    0x21fe8c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe8ca: mov    rdi,rbx
    0x21fe8cd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fe860);
}

// XP2 pending 0x21fe8e0
void HeroClass::SetEpicGreatWorkType(const char * epicGreatWorkType) {
    /* XP2 assembly
    0x21fe8e0: push   r15
    0x21fe8e2: push   r14
    0x21fe8e4: push   rbx
    0x21fe8e5: sub    rsp,0x10
    0x21fe8e9: mov    rbx,rsi
    0x21fe8ec: mov    r14,rdi
    0x21fe8ef: test   rbx,rbx
    0x21fe8f2: je     21fe924
    0x21fe8f4: lea    r15,[rsp+0x8]
    0x21fe8f9: mov    rdi,r15
    0x21fe8fc: mov    rsi,rbx
    0x21fe8ff: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fe904: lea    rdi,[r14+0x68]
    0x21fe908: mov    rsi,r15
    0x21fe90b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fe910: lea    rdi,[rsp+0x8]
    0x21fe915: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe91a: mov    rdi,rbx
    0x21fe91d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe922: jmp    21fe92f
    0x21fe924: lea    rdi,[r14+0x68]
    0x21fe928: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fe92d: xor    eax,eax
    0x21fe92f: mov    DWORD PTR [r14+0x2c],eax
    0x21fe933: add    rsp,0x10
    0x21fe937: pop    rbx
    0x21fe938: pop    r14
    0x21fe93a: pop    r15
    0x21fe93c: ret
    0x21fe93d: mov    rbx,rax
    0x21fe940: lea    rdi,[rsp+0x8]
    0x21fe945: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fe94a: mov    rdi,rbx
    0x21fe94d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fe8e0);
}

// XP2 pending 0x21fe960
void HeroClass::SetHeroClassType(const char * heroClassType) {
    /* XP2 assembly
    0x21fe960: push   r14
    0x21fe962: push   rbx
    0x21fe963: push   rax
    0x21fe964: mov    rbx,rsi
    0x21fe967: mov    r14,rdi
    0x21fe96a: lea    rdi,[r14+0x38]
    0x21fe96e: test   rbx,rbx
    0x21fe971: je     21fe985
    0x21fe973: mov    rsi,rbx
    0x21fe976: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe97b: mov    rdi,rbx
    0x21fe97e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe983: jmp    21fe98c
    0x21fe985: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe98a: xor    eax,eax
    0x21fe98c: mov    DWORD PTR [r14+0x1c],eax
    0x21fe990: add    rsp,0x8
    0x21fe994: pop    rbx
    0x21fe995: pop    r14
    0x21fe997: ret
    */
    xp2::unimplemented(0x21fe960);
}

// XP2 pending 0x21fe9a0
void HeroClass::SetName(const char * name) {
    /* XP2 assembly
    0x21fe9a0: sub    rdi,0xffffffffffffff80
    0x21fe9a4: test   rsi,rsi
    0x21fe9a7: je     21fe9ae
    0x21fe9a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe9ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fe9a0);
}

// XP2 pending 0x21fe9c0
void HeroClass::SetUnitType(const char * unitType) {
    /* XP2 assembly
    0x21fe9c0: push   r14
    0x21fe9c2: push   rbx
    0x21fe9c3: push   rax
    0x21fe9c4: mov    rbx,rsi
    0x21fe9c7: mov    r14,rdi
    0x21fe9ca: lea    rdi,[r14+0x40]
    0x21fe9ce: test   rbx,rbx
    0x21fe9d1: je     21fe9e5
    0x21fe9d3: mov    rsi,rbx
    0x21fe9d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fe9db: mov    rdi,rbx
    0x21fe9de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21fe9e3: jmp    21fe9ec
    0x21fe9e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21fe9ea: xor    eax,eax
    0x21fe9ec: mov    DWORD PTR [r14+0x20],eax
    0x21fe9f0: add    rsp,0x8
    0x21fe9f4: pop    rbx
    0x21fe9f5: pop    r14
    0x21fe9f7: ret
    */
    xp2::unimplemented(0x21fe9c0);
}

// Linux XP2 RVA 0x2239920
HeroClass::HeroClass() = default;

// XP2 pending 0x2239a40
void HeroClass::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2239a40: mov    DWORD PTR [rdi+0x10],esi
    0x2239a43: ret
    */
    xp2::unimplemented(0x2239a40);
}

// Linux XP2 RVA 0x227d1a0
// Linux XP2 RVA 0x227d210
HeroClass::~HeroClass() = default;

// XP2 pending 0x2296a70
int32_t HeroClass::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2296a70: mov    eax,DWORD PTR [rdi+0x10]
    0x2296a73: ret
    */
    xp2::unimplemented(0x2296a70);
}

// XP2 pending 0x2296a90
void HeroClass::SetDiscoveryMinEraReference(const GameCore::Definition::Era * discoveryMinEraReference) {
    /* XP2 assembly
    0x2296a90: mov    QWORD PTR [rdi+0x88],rsi
    0x2296a97: ret
    */
    xp2::unimplemented(0x2296a90);
}

// XP2 pending 0x2296ac0
void HeroClass::SetUnitReference(const GameCore::Definition::Unit * unitReference) {
    /* XP2 assembly
    0x2296ac0: mov    QWORD PTR [rdi+0x90],rsi
    0x2296ac7: ret
    */
    xp2::unimplemented(0x2296ac0);
}

// XP2 pending 0x22dca70
void HeroClass::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22dca70: mov    DWORD PTR [rdi+0x14],esi
    0x22dca73: ret
    */
    xp2::unimplemented(0x22dca70);
}

// XP2 pending 0x22dcfa0
uint32_t HeroClass::GetTypeHash() const {
    /* XP2 assembly
    0x22dcfa0: mov    eax,DWORD PTR [rdi+0x1c]
    0x22dcfa3: ret
    */
    xp2::unimplemented(0x22dcfa0);
}

// XP2 pending 0x231c9e0
void HeroClass::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c9e0: push   r14
    0x231c9e2: push   rbx
    0x231c9e3: push   rax
    0x231c9e4: mov    r14,rsi
    0x231c9e7: mov    rbx,rdi
    0x231c9ea: call   1ec2300 <GameCore::Definition::HeroClass::GetTypeName() const@plt>
    0x231c9ef: mov    rdi,rbx
    0x231c9f2: mov    rsi,r14
    0x231c9f5: mov    rdx,rax
    0x231c9f8: add    rsp,0x8
    0x231c9fc: pop    rbx
    0x231c9fd: pop    r14
    0x231c9ff: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c9e0);
}

// XP2 pending 0x265a6a0
const GameCore::Definition::Unit * HeroClass::GetUnitReference() const {
    /* XP2 assembly
    0x265a6a0: mov    rax,QWORD PTR [rdi+0x90]
    0x265a6a7: ret
    */
    xp2::unimplemented(0x265a6a0);
}

// XP2 pending 0x265a750
const char * HeroClass::GetName() const {
    /* XP2 assembly
    0x265a750: sub    rdi,0xffffffffffffff80
    0x265a754: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x265a750);
}

// XP2 pending 0x265b000
uint32_t HeroClass::GetArtifactGreatWorkTypeHash() const {
    /* XP2 assembly
    0x265b000: mov    eax,DWORD PTR [rdi+0x24]
    0x265b003: ret
    */
    xp2::unimplemented(0x265b000);
}

// XP2 pending 0x265b140
uint32_t HeroClass::GetCreationProjectTypeHash() const {
    /* XP2 assembly
    0x265b140: mov    eax,DWORD PTR [rdi+0x18]
    0x265b143: ret
    */
    xp2::unimplemented(0x265b140);
}

// XP2 pending 0x265b1e0
const char * HeroClass::GetEpicGreatWorkType() const {
    /* XP2 assembly
    0x265b1e0: push   rbx
    0x265b1e1: mov    rbx,rdi
    0x265b1e4: add    rbx,0x68
    0x265b1e8: mov    rdi,rbx
    0x265b1eb: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x265b1f0: test   al,al
    0x265b1f2: je     265b205
    0x265b1f4: mov    rdi,rbx
    0x265b1f7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x265b1fc: mov    rdi,rax
    0x265b1ff: pop    rbx
    0x265b200: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x265b205: xor    eax,eax
    0x265b207: pop    rbx
    0x265b208: ret
    */
    xp2::unimplemented(0x265b1e0);
}

// XP2 pending 0x265b280
uint32_t HeroClass::GetEpicGreatWorkTypeHash() const {
    /* XP2 assembly
    0x265b280: mov    eax,DWORD PTR [rdi+0x2c]
    0x265b283: ret
    */
    xp2::unimplemented(0x265b280);
}

// XP2 pending 0x265b290
const char * HeroClass::GetArtifactGreatWorkType() const {
    /* XP2 assembly
    0x265b290: push   rbx
    0x265b291: mov    rbx,rdi
    0x265b294: add    rbx,0x48
    0x265b298: mov    rdi,rbx
    0x265b29b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x265b2a0: test   al,al
    0x265b2a2: je     265b2b5
    0x265b2a4: mov    rdi,rbx
    0x265b2a7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x265b2ac: mov    rdi,rax
    0x265b2af: pop    rbx
    0x265b2b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x265b2b5: xor    eax,eax
    0x265b2b7: pop    rbx
    0x265b2b8: ret
    */
    xp2::unimplemented(0x265b290);
}

// XP2 pending 0x269ed80
const GameCore::Definition::Era * HeroClass::GetDiscoveryMinEraReference() const {
    /* XP2 assembly
    0x269ed80: mov    rax,QWORD PTR [rdi+0x88]
    0x269ed87: ret
    */
    xp2::unimplemented(0x269ed80);
}

// XP2 pending 0x2c2c140
uint32_t HeroClass::GetUnitTypeHash() const {
    /* XP2 assembly
    0x2c2c140: mov    eax,DWORD PTR [rdi+0x20]
    0x2c2c143: ret
    */
    xp2::unimplemented(0x2c2c140);
}

} // namespace GameCore::Definition
