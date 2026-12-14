#include "xp2/GameCore/Definition/BarbarianTribe_MapCondition.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21ea790
void BarbarianTribe_MapCondition::SetFeatureType(const char * featureType) {
    /* XP2 assembly
    0x21ea790: push   r15
    0x21ea792: push   r14
    0x21ea794: push   rbx
    0x21ea795: sub    rsp,0x10
    0x21ea799: mov    rbx,rsi
    0x21ea79c: mov    r14,rdi
    0x21ea79f: test   rbx,rbx
    0x21ea7a2: je     21ea7d4
    0x21ea7a4: lea    r15,[rsp+0x8]
    0x21ea7a9: mov    rdi,r15
    0x21ea7ac: mov    rsi,rbx
    0x21ea7af: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ea7b4: lea    rdi,[r14+0x38]
    0x21ea7b8: mov    rsi,r15
    0x21ea7bb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ea7c0: lea    rdi,[rsp+0x8]
    0x21ea7c5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea7ca: mov    rdi,rbx
    0x21ea7cd: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ea7d2: jmp    21ea7df
    0x21ea7d4: lea    rdi,[r14+0x38]
    0x21ea7d8: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ea7dd: xor    eax,eax
    0x21ea7df: mov    DWORD PTR [r14+0x1c],eax
    0x21ea7e3: add    rsp,0x10
    0x21ea7e7: pop    rbx
    0x21ea7e8: pop    r14
    0x21ea7ea: pop    r15
    0x21ea7ec: ret
    0x21ea7ed: mov    rbx,rax
    0x21ea7f0: lea    rdi,[rsp+0x8]
    0x21ea7f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea7fa: mov    rdi,rbx
    0x21ea7fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ea790);
}

// XP2 pending 0x21ea810
void BarbarianTribe_MapCondition::SetMapConditionSetType(const char * mapConditionSetType) {
    /* XP2 assembly
    0x21ea810: push   r14
    0x21ea812: push   rbx
    0x21ea813: push   rax
    0x21ea814: mov    rbx,rsi
    0x21ea817: mov    r14,rdi
    0x21ea81a: lea    rdi,[r14+0x30]
    0x21ea81e: test   rbx,rbx
    0x21ea821: je     21ea835
    0x21ea823: mov    rsi,rbx
    0x21ea826: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ea82b: mov    rdi,rbx
    0x21ea82e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ea833: jmp    21ea83c
    0x21ea835: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ea83a: xor    eax,eax
    0x21ea83c: mov    DWORD PTR [r14+0x18],eax
    0x21ea840: add    rsp,0x8
    0x21ea844: pop    rbx
    0x21ea845: pop    r14
    0x21ea847: ret
    */
    xp2::unimplemented(0x21ea810);
}

// XP2 pending 0x21ea850
void BarbarianTribe_MapCondition::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x21ea850: push   r15
    0x21ea852: push   r14
    0x21ea854: push   rbx
    0x21ea855: sub    rsp,0x10
    0x21ea859: mov    rbx,rsi
    0x21ea85c: mov    r14,rdi
    0x21ea85f: test   rbx,rbx
    0x21ea862: je     21ea894
    0x21ea864: lea    r15,[rsp+0x8]
    0x21ea869: mov    rdi,r15
    0x21ea86c: mov    rsi,rbx
    0x21ea86f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ea874: lea    rdi,[r14+0x48]
    0x21ea878: mov    rsi,r15
    0x21ea87b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ea880: lea    rdi,[rsp+0x8]
    0x21ea885: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea88a: mov    rdi,rbx
    0x21ea88d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ea892: jmp    21ea89f
    0x21ea894: lea    rdi,[r14+0x48]
    0x21ea898: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ea89d: xor    eax,eax
    0x21ea89f: mov    DWORD PTR [r14+0x20],eax
    0x21ea8a3: add    rsp,0x10
    0x21ea8a7: pop    rbx
    0x21ea8a8: pop    r14
    0x21ea8aa: pop    r15
    0x21ea8ac: ret
    0x21ea8ad: mov    rbx,rax
    0x21ea8b0: lea    rdi,[rsp+0x8]
    0x21ea8b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea8ba: mov    rdi,rbx
    0x21ea8bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ea850);
}

// XP2 pending 0x21ea8d0
void BarbarianTribe_MapCondition::SetTerrainType(const char * terrainType) {
    /* XP2 assembly
    0x21ea8d0: push   r15
    0x21ea8d2: push   r14
    0x21ea8d4: push   rbx
    0x21ea8d5: sub    rsp,0x10
    0x21ea8d9: mov    rbx,rsi
    0x21ea8dc: mov    r14,rdi
    0x21ea8df: test   rbx,rbx
    0x21ea8e2: je     21ea914
    0x21ea8e4: lea    r15,[rsp+0x8]
    0x21ea8e9: mov    rdi,r15
    0x21ea8ec: mov    rsi,rbx
    0x21ea8ef: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ea8f4: lea    rdi,[r14+0x58]
    0x21ea8f8: mov    rsi,r15
    0x21ea8fb: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ea900: lea    rdi,[rsp+0x8]
    0x21ea905: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea90a: mov    rdi,rbx
    0x21ea90d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ea912: jmp    21ea91f
    0x21ea914: lea    rdi,[r14+0x58]
    0x21ea918: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ea91d: xor    eax,eax
    0x21ea91f: mov    DWORD PTR [r14+0x24],eax
    0x21ea923: add    rsp,0x10
    0x21ea927: pop    rbx
    0x21ea928: pop    r14
    0x21ea92a: pop    r15
    0x21ea92c: ret
    0x21ea92d: mov    rbx,rax
    0x21ea930: lea    rdi,[rsp+0x8]
    0x21ea935: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ea93a: mov    rdi,rbx
    0x21ea93d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21ea8d0);
}

// XP2 pending 0x2222990
BarbarianTribe_MapCondition::BarbarianTribe_MapCondition() {
    /* XP2 assembly
    0x2222990: push   r15
    0x2222992: push   r14
    0x2222994: push   r13
    0x2222996: push   r12
    0x2222998: push   rbx
    0x2222999: mov    rbx,rdi
    0x222299c: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22229a1: mov    rax,QWORD PTR [rip+0x18e6c28]        # 3b095d0 <vtable for GameCore::Definition::BarbarianTribe_MapCondition+0xe5d28>
    0x22229a8: add    rax,0x10
    0x22229ac: mov    QWORD PTR [rbx],rax
    0x22229af: lea    r14,[rbx+0x30]
    0x22229b3: mov    rdi,r14
    0x22229b6: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22229bb: lea    r15,[rbx+0x38]
    0x22229bf: mov    rdi,r15
    0x22229c2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22229c7: lea    r13,[rbx+0x48]
    0x22229cb: mov    rdi,r13
    0x22229ce: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22229d3: lea    rdi,[rbx+0x58]
    0x22229d7: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22229dc: pop    rbx
    0x22229dd: pop    r12
    0x22229df: pop    r13
    0x22229e1: pop    r14
    0x22229e3: pop    r15
    0x22229e5: ret
    0x22229e6: mov    r12,rax
    0x22229e9: mov    rdi,r13
    0x22229ec: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22229f1: jmp    22229f6
    0x22229f3: mov    r12,rax
    0x22229f6: mov    rdi,r15
    0x22229f9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22229fe: jmp    2222a03
    0x2222a00: mov    r12,rax
    0x2222a03: mov    rdi,r14
    0x2222a06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222a0b: jmp    2222a10
    0x2222a0d: mov    r12,rax
    0x2222a10: mov    rdi,rbx
    0x2222a13: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2222a18: mov    rdi,r12
    0x2222a1b: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2222990);
}

// XP2 pending 0x2222a20
void BarbarianTribe_MapCondition::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2222a20: mov    DWORD PTR [rdi+0x10],esi
    0x2222a23: ret
    */
    xp2::unimplemented(0x2222a20);
}

// XP2 pending 0x2222a30
void BarbarianTribe_MapCondition::SetIsInvert(bool invert) {
    /* XP2 assembly
    0x2222a30: mov    al,BYTE PTR [rdi+0x68]
    0x2222a33: and    al,0xfe
    0x2222a35: or     al,sil
    0x2222a38: mov    BYTE PTR [rdi+0x68],al
    0x2222a3b: ret
    */
    xp2::unimplemented(0x2222a30);
}

// XP2 pending 0x2222a40
void BarbarianTribe_MapCondition::SetRange(int32_t range) {
    /* XP2 assembly
    0x2222a40: mov    DWORD PTR [rdi+0x28],esi
    0x2222a43: ret
    */
    xp2::unimplemented(0x2222a40);
}

// XP2 pending 0x2278a10
// XP2 pending 0x2278a50
BarbarianTribe_MapCondition::~BarbarianTribe_MapCondition() {
    /* XP2 assembly
    0x2278a10: push   rbx
    0x2278a11: mov    rbx,rdi
    0x2278a14: mov    rax,QWORD PTR [rip+0x1890bb5]        # 3b095d0 <vtable for GameCore::Definition::BarbarianTribe_MapCondition+0xe5d28>
    0x2278a1b: add    rax,0x10
    0x2278a1f: mov    QWORD PTR [rbx],rax
    0x2278a22: lea    rdi,[rbx+0x58]
    0x2278a26: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278a2b: lea    rdi,[rbx+0x48]
    0x2278a2f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278a34: lea    rdi,[rbx+0x38]
    0x2278a38: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278a3d: lea    rdi,[rbx+0x30]
    0x2278a41: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278a46: mov    rdi,rbx
    0x2278a49: pop    rbx
    0x2278a4a: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278a50: push   rbx
    0x2278a51: mov    rbx,rdi
    0x2278a54: call   1f5f6f0 <GameCore::Definition::BarbarianTribe_MapCondition::~BarbarianTribe_MapCondition()@plt>
    0x2278a59: mov    rdi,rbx
    0x2278a5c: pop    rbx
    0x2278a5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2278a10);
}

// XP2 pending 0x2283c20
int32_t BarbarianTribe_MapCondition::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2283c20: mov    eax,DWORD PTR [rdi+0x10]
    0x2283c23: ret
    */
    xp2::unimplemented(0x2283c20);
}

// XP2 pending 0x2283ca0
void BarbarianTribe_MapCondition::SetMapConditionSetTypeReference(const GameCore::Definition::BarbarianTribe_MapConditionSet * mapConditionSetTypeReference) {
    /* XP2 assembly
    0x2283ca0: mov    QWORD PTR [rdi+0x70],rsi
    0x2283ca4: ret
    */
    xp2::unimplemented(0x2283ca0);
}

// XP2 pending 0x22acc00
void BarbarianTribe_MapCondition::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22acc00: mov    DWORD PTR [rdi+0x14],esi
    0x22acc03: ret
    */
    xp2::unimplemented(0x22acc00);
}

// XP2 pending 0x231ad70
void BarbarianTribe_MapCondition::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231ad70: ret
    */
    xp2::unimplemented(0x231ad70);
}

// XP2 pending 0x263d010
uint32_t BarbarianTribe_MapCondition::GetMapConditionSetTypeHash() const {
    /* XP2 assembly
    0x263d010: mov    eax,DWORD PTR [rdi+0x18]
    0x263d013: ret
    */
    xp2::unimplemented(0x263d010);
}

// XP2 pending 0x263d030
int32_t BarbarianTribe_MapCondition::GetRange() const {
    /* XP2 assembly
    0x263d030: mov    eax,DWORD PTR [rdi+0x28]
    0x263d033: ret
    */
    xp2::unimplemented(0x263d030);
}

// XP2 pending 0x263d040
bool BarbarianTribe_MapCondition::IsInvert() const {
    /* XP2 assembly
    0x263d040: mov    al,BYTE PTR [rdi+0x68]
    0x263d043: and    al,0x1
    0x263d045: ret
    */
    xp2::unimplemented(0x263d040);
}

// XP2 pending 0x263d050
const char * BarbarianTribe_MapCondition::GetTerrainType() const {
    /* XP2 assembly
    0x263d050: push   rbx
    0x263d051: mov    rbx,rdi
    0x263d054: add    rbx,0x58
    0x263d058: mov    rdi,rbx
    0x263d05b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x263d060: test   al,al
    0x263d062: je     263d075
    0x263d064: mov    rdi,rbx
    0x263d067: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x263d06c: mov    rdi,rax
    0x263d06f: pop    rbx
    0x263d070: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263d075: xor    eax,eax
    0x263d077: pop    rbx
    0x263d078: ret
    */
    xp2::unimplemented(0x263d050);
}

// XP2 pending 0x263d080
uint32_t BarbarianTribe_MapCondition::GetTerrainTypeHash() const {
    /* XP2 assembly
    0x263d080: mov    eax,DWORD PTR [rdi+0x24]
    0x263d083: ret
    */
    xp2::unimplemented(0x263d080);
}

// XP2 pending 0x263d090
const char * BarbarianTribe_MapCondition::GetFeatureType() const {
    /* XP2 assembly
    0x263d090: push   rbx
    0x263d091: mov    rbx,rdi
    0x263d094: add    rbx,0x38
    0x263d098: mov    rdi,rbx
    0x263d09b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x263d0a0: test   al,al
    0x263d0a2: je     263d0b5
    0x263d0a4: mov    rdi,rbx
    0x263d0a7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x263d0ac: mov    rdi,rax
    0x263d0af: pop    rbx
    0x263d0b0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263d0b5: xor    eax,eax
    0x263d0b7: pop    rbx
    0x263d0b8: ret
    */
    xp2::unimplemented(0x263d090);
}

// XP2 pending 0x263d0c0
uint32_t BarbarianTribe_MapCondition::GetFeatureTypeHash() const {
    /* XP2 assembly
    0x263d0c0: mov    eax,DWORD PTR [rdi+0x1c]
    0x263d0c3: ret
    */
    xp2::unimplemented(0x263d0c0);
}

// XP2 pending 0x263d0d0
const char * BarbarianTribe_MapCondition::GetResourceType() const {
    /* XP2 assembly
    0x263d0d0: push   rbx
    0x263d0d1: mov    rbx,rdi
    0x263d0d4: add    rbx,0x48
    0x263d0d8: mov    rdi,rbx
    0x263d0db: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x263d0e0: test   al,al
    0x263d0e2: je     263d0f5
    0x263d0e4: mov    rdi,rbx
    0x263d0e7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x263d0ec: mov    rdi,rax
    0x263d0ef: pop    rbx
    0x263d0f0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x263d0f5: xor    eax,eax
    0x263d0f7: pop    rbx
    0x263d0f8: ret
    */
    xp2::unimplemented(0x263d0d0);
}

// XP2 pending 0x263d100
uint32_t BarbarianTribe_MapCondition::GetResourceTypeHash() const {
    /* XP2 assembly
    0x263d100: mov    eax,DWORD PTR [rdi+0x20]
    0x263d103: ret
    */
    xp2::unimplemented(0x263d100);
}

} // namespace xp2::GameCore::Definition
