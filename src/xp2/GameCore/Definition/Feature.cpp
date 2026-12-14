#include "xp2/GameCore/Definition/Feature.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21f8940
void Feature::SetAddCivic(const char * addCivic) {
    /* XP2 assembly
    0x21f8940: push   r15
    0x21f8942: push   r14
    0x21f8944: push   rbx
    0x21f8945: sub    rsp,0x10
    0x21f8949: mov    rbx,rsi
    0x21f894c: mov    r14,rdi
    0x21f894f: test   rbx,rbx
    0x21f8952: je     21f8984
    0x21f8954: lea    r15,[rsp+0x8]
    0x21f8959: mov    rdi,r15
    0x21f895c: mov    rsi,rbx
    0x21f895f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f8964: lea    rdi,[r14+0x60]
    0x21f8968: mov    rsi,r15
    0x21f896b: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f8970: lea    rdi,[rsp+0x8]
    0x21f8975: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f897a: mov    rdi,rbx
    0x21f897d: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f8982: jmp    21f898f
    0x21f8984: lea    rdi,[r14+0x60]
    0x21f8988: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f898d: xor    eax,eax
    0x21f898f: mov    DWORD PTR [r14+0x1c],eax
    0x21f8993: add    rsp,0x10
    0x21f8997: pop    rbx
    0x21f8998: pop    r14
    0x21f899a: pop    r15
    0x21f899c: ret
    0x21f899d: mov    rbx,rax
    0x21f89a0: lea    rdi,[rsp+0x8]
    0x21f89a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f89aa: mov    rdi,rbx
    0x21f89ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8940);
}

// XP2 pending 0x21f89c0
void Feature::SetCustomPlacement(const char * customPlacement) {
    /* XP2 assembly
    0x21f89c0: push   r14
    0x21f89c2: push   rbx
    0x21f89c3: push   rax
    0x21f89c4: mov    rbx,rdi
    0x21f89c7: test   rsi,rsi
    0x21f89ca: je     21f89f6
    0x21f89cc: mov    r14,rsp
    0x21f89cf: mov    rdi,r14
    0x21f89d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f89d7: add    rbx,0x70
    0x21f89db: mov    rdi,rbx
    0x21f89de: mov    rsi,r14
    0x21f89e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f89e6: mov    rdi,rsp
    0x21f89e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f89ee: add    rsp,0x8
    0x21f89f2: pop    rbx
    0x21f89f3: pop    r14
    0x21f89f5: ret
    0x21f89f6: add    rbx,0x70
    0x21f89fa: mov    rdi,rbx
    0x21f89fd: add    rsp,0x8
    0x21f8a01: pop    rbx
    0x21f8a02: pop    r14
    0x21f8a04: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f8a09: mov    rbx,rax
    0x21f8a0c: mov    rdi,rsp
    0x21f8a0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8a14: mov    rdi,rbx
    0x21f8a17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f89c0);
}

// XP2 pending 0x21f8a20
void Feature::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f8a20: push   r14
    0x21f8a22: push   rbx
    0x21f8a23: push   rax
    0x21f8a24: mov    rbx,rdi
    0x21f8a27: test   rsi,rsi
    0x21f8a2a: je     21f8a56
    0x21f8a2c: mov    r14,rsp
    0x21f8a2f: mov    rdi,r14
    0x21f8a32: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f8a37: sub    rbx,0xffffffffffffff80
    0x21f8a3b: mov    rdi,rbx
    0x21f8a3e: mov    rsi,r14
    0x21f8a41: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f8a46: mov    rdi,rsp
    0x21f8a49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8a4e: add    rsp,0x8
    0x21f8a52: pop    rbx
    0x21f8a53: pop    r14
    0x21f8a55: ret
    0x21f8a56: sub    rbx,0xffffffffffffff80
    0x21f8a5a: mov    rdi,rbx
    0x21f8a5d: add    rsp,0x8
    0x21f8a61: pop    rbx
    0x21f8a62: pop    r14
    0x21f8a64: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f8a69: mov    rbx,rax
    0x21f8a6c: mov    rdi,rsp
    0x21f8a6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8a74: mov    rdi,rbx
    0x21f8a77: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8a20);
}

// XP2 pending 0x21f8ac0
void Feature::SetName(const char * name) {
    /* XP2 assembly
    0x21f8ac0: add    rdi,0x58
    0x21f8ac4: test   rsi,rsi
    0x21f8ac7: je     21f8ace
    0x21f8ac9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f8ace: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21f8ac0);
}

// XP2 pending 0x21f8ae0
void Feature::SetQuote(const char * quote) {
    /* XP2 assembly
    0x21f8ae0: push   r14
    0x21f8ae2: push   rbx
    0x21f8ae3: push   rax
    0x21f8ae4: mov    rbx,rdi
    0x21f8ae7: test   rsi,rsi
    0x21f8aea: je     21f8b19
    0x21f8aec: mov    r14,rsp
    0x21f8aef: mov    rdi,r14
    0x21f8af2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f8af7: add    rbx,0x90
    0x21f8afe: mov    rdi,rbx
    0x21f8b01: mov    rsi,r14
    0x21f8b04: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f8b09: mov    rdi,rsp
    0x21f8b0c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8b11: add    rsp,0x8
    0x21f8b15: pop    rbx
    0x21f8b16: pop    r14
    0x21f8b18: ret
    0x21f8b19: add    rbx,0x90
    0x21f8b20: mov    rdi,rbx
    0x21f8b23: add    rsp,0x8
    0x21f8b27: pop    rbx
    0x21f8b28: pop    r14
    0x21f8b2a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f8b2f: mov    rbx,rax
    0x21f8b32: mov    rdi,rsp
    0x21f8b35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8b3a: mov    rdi,rbx
    0x21f8b3d: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8ae0);
}

// XP2 pending 0x21f8b50
void Feature::SetQuoteAudio(const char * quoteAudio) {
    /* XP2 assembly
    0x21f8b50: push   r14
    0x21f8b52: push   rbx
    0x21f8b53: push   rax
    0x21f8b54: mov    rbx,rdi
    0x21f8b57: test   rsi,rsi
    0x21f8b5a: je     21f8b89
    0x21f8b5c: mov    r14,rsp
    0x21f8b5f: mov    rdi,r14
    0x21f8b62: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f8b67: add    rbx,0xa0
    0x21f8b6e: mov    rdi,rbx
    0x21f8b71: mov    rsi,r14
    0x21f8b74: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f8b79: mov    rdi,rsp
    0x21f8b7c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8b81: add    rsp,0x8
    0x21f8b85: pop    rbx
    0x21f8b86: pop    r14
    0x21f8b88: ret
    0x21f8b89: add    rbx,0xa0
    0x21f8b90: mov    rdi,rbx
    0x21f8b93: add    rsp,0x8
    0x21f8b97: pop    rbx
    0x21f8b98: pop    r14
    0x21f8b9a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f8b9f: mov    rbx,rax
    0x21f8ba2: mov    rdi,rsp
    0x21f8ba5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8baa: mov    rdi,rbx
    0x21f8bad: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8b50);
}

// XP2 pending 0x21f8bc0
void Feature::SetRemoveTech(const char * removeTech) {
    /* XP2 assembly
    0x21f8bc0: push   r15
    0x21f8bc2: push   r14
    0x21f8bc4: push   rbx
    0x21f8bc5: sub    rsp,0x10
    0x21f8bc9: mov    rbx,rsi
    0x21f8bcc: mov    r14,rdi
    0x21f8bcf: test   rbx,rbx
    0x21f8bd2: je     21f8c07
    0x21f8bd4: lea    r15,[rsp+0x8]
    0x21f8bd9: mov    rdi,r15
    0x21f8bdc: mov    rsi,rbx
    0x21f8bdf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f8be4: lea    rdi,[r14+0xb0]
    0x21f8beb: mov    rsi,r15
    0x21f8bee: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f8bf3: lea    rdi,[rsp+0x8]
    0x21f8bf8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8bfd: mov    rdi,rbx
    0x21f8c00: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f8c05: jmp    21f8c15
    0x21f8c07: lea    rdi,[r14+0xb0]
    0x21f8c0e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f8c13: xor    eax,eax
    0x21f8c15: mov    DWORD PTR [r14+0x20],eax
    0x21f8c19: add    rsp,0x10
    0x21f8c1d: pop    rbx
    0x21f8c1e: pop    r14
    0x21f8c20: pop    r15
    0x21f8c22: ret
    0x21f8c23: mov    rbx,rax
    0x21f8c26: lea    rdi,[rsp+0x8]
    0x21f8c2b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f8c30: mov    rdi,rbx
    0x21f8c33: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21f8bc0);
}

// XP2 pending 0x2233700
Feature::Feature() {
    /* XP2 assembly
    0x2233700: push   rbp
    0x2233701: push   r15
    0x2233703: push   r14
    0x2233705: push   r13
    0x2233707: push   r12
    0x2233709: push   rbx
    0x223370a: sub    rsp,0x18
    0x223370e: mov    rbx,rdi
    0x2233711: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2233716: mov    rax,QWORD PTR [rip+0x18d64fb]        # 3b09c18 <vtable for GameCore::Definition::Feature+0xe4df0>
    0x223371d: add    rax,0x10
    0x2233721: mov    QWORD PTR [rbx],rax
    0x2233724: lea    r14,[rbx+0x50]
    0x2233728: mov    rdi,r14
    0x223372b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233730: lea    rbp,[rbx+0x58]
    0x2233734: mov    rdi,rbp
    0x2233737: mov    QWORD PTR [rsp+0x10],r14
    0x223373c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2233741: lea    r12,[rbx+0x60]
    0x2233745: mov    rdi,r12
    0x2233748: mov    QWORD PTR [rsp+0x8],rbp
    0x223374d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2233752: lea    r13,[rbx+0x70]
    0x2233756: mov    rdi,r13
    0x2233759: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223375e: mov    rbp,rbx
    0x2233761: sub    rbp,0xffffffffffffff80
    0x2233765: mov    rdi,rbp
    0x2233768: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223376d: lea    r14,[rbx+0x90]
    0x2233774: mov    rdi,r14
    0x2233777: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223377c: lea    r15,[rbx+0xa0]
    0x2233783: mov    rdi,r15
    0x2233786: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223378b: lea    rdi,[rbx+0xb0]
    0x2233792: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2233797: lea    rdi,[rbx+0xd0]
    0x223379e: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x22337a3: lea    rdi,[rbx+0xe8]
    0x22337aa: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x22337af: lea    rdi,[rbx+0x100]
    0x22337b6: call   1ee9340 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::DefinitionReferenceCollection()@plt>
    0x22337bb: lea    rdi,[rbx+0x118]
    0x22337c2: call   1e686b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::DefinitionReferenceCollection()@plt>
    0x22337c7: lea    rdi,[rbx+0x130]
    0x22337ce: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x22337d3: lea    rdi,[rbx+0x148]
    0x22337da: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x22337df: lea    rdi,[rbx+0x168]
    0x22337e6: call   1f79930 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::DefinitionReferenceCollection()@plt>
    0x22337eb: lea    rdi,[rbx+0x180]
    0x22337f2: call   1ed8870 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::DefinitionReferenceCollection()@plt>
    0x22337f7: lea    rdi,[rbx+0x198]
    0x22337fe: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x2233803: add    rbx,0x1b0
    0x223380a: mov    rdi,rbx
    0x223380d: add    rsp,0x18
    0x2233811: pop    rbx
    0x2233812: pop    r12
    0x2233814: pop    r13
    0x2233816: pop    r14
    0x2233818: pop    r15
    0x223381a: pop    rbp
    0x223381b: jmp    1f8e990 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::DefinitionReferenceCollection()@plt>
    0x2233820: mov    QWORD PTR [rsp],rax
    0x2233824: mov    rdi,r15
    0x2233827: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223382c: jmp    2233832
    0x223382e: mov    QWORD PTR [rsp],rax
    0x2233832: mov    rdi,r14
    0x2233835: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223383a: jmp    2233840
    0x223383c: mov    QWORD PTR [rsp],rax
    0x2233840: mov    rdi,rbp
    0x2233843: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2233848: jmp    223384e
    0x223384a: mov    QWORD PTR [rsp],rax
    0x223384e: mov    rdi,r13
    0x2233851: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2233856: jmp    223385c
    0x2233858: mov    QWORD PTR [rsp],rax
    0x223385c: mov    rdi,r12
    0x223385f: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2233864: mov    rdi,QWORD PTR [rsp+0x8]
    0x2233869: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223386e: mov    rdi,QWORD PTR [rsp+0x10]
    0x2233873: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2233878: mov    rdi,rbx
    0x223387b: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2233880: mov    rdi,QWORD PTR [rsp]
    0x2233884: call   1f76d40 <_Unwind_Resume@plt>
    0x2233889: mov    QWORD PTR [rsp],rax
    0x223388d: jmp    2233864
    0x223388f: mov    QWORD PTR [rsp],rax
    0x2233893: jmp    223386e
    0x2233895: mov    QWORD PTR [rsp],rax
    0x2233899: jmp    2233878
    */
    xp2::unimplemented(0x2233700);
}

// XP2 pending 0x22338a0
void Feature::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x22338a0: mov    DWORD PTR [rdi+0x10],esi
    0x22338a3: ret
    */
    xp2::unimplemented(0x22338a0);
}

// XP2 pending 0x22338b0
void Feature::SetIsAddsFreshWater(bool addsFreshWater) {
    /* XP2 assembly
    0x22338b0: mov    eax,DWORD PTR [rdi+0xc0]
    0x22338b6: and    eax,0xfffffffe
    0x22338b9: or     eax,esi
    0x22338bb: mov    DWORD PTR [rdi+0xc0],eax
    0x22338c1: ret
    */
    xp2::unimplemented(0x22338b0);
}

// XP2 pending 0x22338d0
void Feature::SetIsAdjacent(bool adjacent) {
    /* XP2 assembly
    0x22338d0: mov    eax,DWORD PTR [rdi+0xc0]
    0x22338d6: and    eax,0xfffffffd
    0x22338d9: lea    eax,[rax+rsi*2]
    0x22338dc: mov    DWORD PTR [rdi+0xc0],eax
    0x22338e2: ret
    */
    xp2::unimplemented(0x22338d0);
}

// XP2 pending 0x22338f0
void Feature::SetAntiquityPriority(int32_t antiquityPriority) {
    /* XP2 assembly
    0x22338f0: mov    DWORD PTR [rdi+0x24],esi
    0x22338f3: ret
    */
    xp2::unimplemented(0x22338f0);
}

// XP2 pending 0x2233900
void Feature::SetAppeal(int32_t appeal) {
    /* XP2 assembly
    0x2233900: mov    DWORD PTR [rdi+0x28],esi
    0x2233903: ret
    */
    xp2::unimplemented(0x2233900);
}

// XP2 pending 0x2233910
void Feature::SetIsCoast(bool coast) {
    /* XP2 assembly
    0x2233910: mov    eax,DWORD PTR [rdi+0xc0]
    0x2233916: and    eax,0xfffffffb
    0x2233919: lea    eax,[rax+rsi*4]
    0x223391c: mov    DWORD PTR [rdi+0xc0],eax
    0x2233922: ret
    */
    xp2::unimplemented(0x2233910);
}

// XP2 pending 0x2233930
void Feature::SetDangerValue(int32_t dangerValue) {
    /* XP2 assembly
    0x2233930: mov    DWORD PTR [rdi+0x2c],esi
    0x2233933: ret
    */
    xp2::unimplemented(0x2233930);
}

// XP2 pending 0x2233940
void Feature::SetDefenseModifier(int32_t defenseModifier) {
    /* XP2 assembly
    0x2233940: mov    DWORD PTR [rdi+0x30],esi
    0x2233943: ret
    */
    xp2::unimplemented(0x2233940);
}

// XP2 pending 0x2233970
void Feature::SetIsFollowRulesInWB(bool followRulesInWB) {
    /* XP2 assembly
    0x2233970: mov    eax,DWORD PTR [rdi+0xc0]
    0x2233976: shl    esi,0x4
    0x2233979: and    eax,0xffffffef
    0x223397c: or     eax,esi
    0x223397e: mov    DWORD PTR [rdi+0xc0],eax
    0x2233984: ret
    */
    xp2::unimplemented(0x2233970);
}

// XP2 pending 0x2233990
void Feature::SetIsForest(bool forest) {
    /* XP2 assembly
    0x2233990: mov    eax,DWORD PTR [rdi+0xc0]
    0x2233996: shl    esi,0x5
    0x2233999: and    eax,0xffffffdf
    0x223399c: or     eax,esi
    0x223399e: mov    DWORD PTR [rdi+0xc0],eax
    0x22339a4: ret
    */
    xp2::unimplemented(0x2233990);
}

// XP2 pending 0x22339b0
void Feature::SetIsImpassable(bool impassable) {
    /* XP2 assembly
    0x22339b0: mov    eax,DWORD PTR [rdi+0xc0]
    0x22339b6: shl    esi,0x6
    0x22339b9: and    eax,0xffffffbf
    0x22339bc: or     eax,esi
    0x22339be: mov    DWORD PTR [rdi+0xc0],eax
    0x22339c4: ret
    */
    xp2::unimplemented(0x22339b0);
}

// XP2 pending 0x22339d0
void Feature::SetIsLake(bool lake) {
    /* XP2 assembly
    0x22339d0: mov    eax,0xffffff7f
    0x22339d5: and    eax,DWORD PTR [rdi+0xc0]
    0x22339db: shl    esi,0x7
    0x22339de: or     eax,esi
    0x22339e0: mov    DWORD PTR [rdi+0xc0],eax
    0x22339e6: ret
    */
    xp2::unimplemented(0x22339d0);
}

// XP2 pending 0x22339f0
void Feature::SetMaxDistanceLand(int32_t maxDistanceLand) {
    /* XP2 assembly
    0x22339f0: mov    DWORD PTR [rdi+0x34],esi
    0x22339f3: ret
    */
    xp2::unimplemented(0x22339f0);
}

// XP2 pending 0x2233a00
void Feature::SetMinDistanceLand(int32_t minDistanceLand) {
    /* XP2 assembly
    0x2233a00: mov    DWORD PTR [rdi+0x38],esi
    0x2233a03: ret
    */
    xp2::unimplemented(0x2233a00);
}

// XP2 pending 0x2233a10
void Feature::SetMinDistanceNW(int32_t minDistanceNW) {
    /* XP2 assembly
    0x2233a10: mov    DWORD PTR [rdi+0x3c],esi
    0x2233a13: ret
    */
    xp2::unimplemented(0x2233a10);
}

// XP2 pending 0x2233a20
void Feature::SetMovementChange(int32_t movementChange) {
    /* XP2 assembly
    0x2233a20: mov    DWORD PTR [rdi+0x40],esi
    0x2233a23: ret
    */
    xp2::unimplemented(0x2233a20);
}

// XP2 pending 0x2233a50
void Feature::SetIsNoAdjacentFeatures(bool noAdjacentFeatures) {
    /* XP2 assembly
    0x2233a50: mov    eax,0xfffffdff
    0x2233a55: and    eax,DWORD PTR [rdi+0xc0]
    0x2233a5b: shl    esi,0x9
    0x2233a5e: or     eax,esi
    0x2233a60: mov    DWORD PTR [rdi+0xc0],eax
    0x2233a66: ret
    */
    xp2::unimplemented(0x2233a50);
}

// XP2 pending 0x2233a70
void Feature::SetIsNoCoast(bool noCoast) {
    /* XP2 assembly
    0x2233a70: mov    eax,0xfffffbff
    0x2233a75: and    eax,DWORD PTR [rdi+0xc0]
    0x2233a7b: shl    esi,0xa
    0x2233a7e: or     eax,esi
    0x2233a80: mov    DWORD PTR [rdi+0xc0],eax
    0x2233a86: ret
    */
    xp2::unimplemented(0x2233a70);
}

// XP2 pending 0x2233a90
void Feature::SetIsNoResource(bool noResource) {
    /* XP2 assembly
    0x2233a90: mov    eax,0xfffff7ff
    0x2233a95: and    eax,DWORD PTR [rdi+0xc0]
    0x2233a9b: shl    esi,0xb
    0x2233a9e: or     eax,esi
    0x2233aa0: mov    DWORD PTR [rdi+0xc0],eax
    0x2233aa6: ret
    */
    xp2::unimplemented(0x2233a90);
}

// XP2 pending 0x2233ab0
void Feature::SetIsNoRiver(bool noRiver) {
    /* XP2 assembly
    0x2233ab0: mov    eax,0xffffefff
    0x2233ab5: and    eax,DWORD PTR [rdi+0xc0]
    0x2233abb: shl    esi,0xc
    0x2233abe: or     eax,esi
    0x2233ac0: mov    DWORD PTR [rdi+0xc0],eax
    0x2233ac6: ret
    */
    xp2::unimplemented(0x2233ab0);
}

// XP2 pending 0x2233ad0
void Feature::SetIsNotCliff(bool notCliff) {
    /* XP2 assembly
    0x2233ad0: mov    eax,0xffffdfff
    0x2233ad5: and    eax,DWORD PTR [rdi+0xc0]
    0x2233adb: shl    esi,0xd
    0x2233ade: or     eax,esi
    0x2233ae0: mov    DWORD PTR [rdi+0xc0],eax
    0x2233ae6: ret
    */
    xp2::unimplemented(0x2233ad0);
}

// XP2 pending 0x2233af0
void Feature::SetIsNotNearFeature(bool notNearFeature) {
    /* XP2 assembly
    0x2233af0: mov    eax,0xffffbfff
    0x2233af5: and    eax,DWORD PTR [rdi+0xc0]
    0x2233afb: shl    esi,0xe
    0x2233afe: or     eax,esi
    0x2233b00: mov    DWORD PTR [rdi+0xc0],eax
    0x2233b06: ret
    */
    xp2::unimplemented(0x2233af0);
}

// XP2 pending 0x2233b10
void Feature::SetIsRemovable(bool removable) {
    /* XP2 assembly
    0x2233b10: mov    eax,0xffff7fff
    0x2233b15: and    eax,DWORD PTR [rdi+0xc0]
    0x2233b1b: shl    esi,0xf
    0x2233b1e: or     eax,esi
    0x2233b20: mov    DWORD PTR [rdi+0xc0],eax
    0x2233b26: ret
    */
    xp2::unimplemented(0x2233b10);
}

// XP2 pending 0x2233b30
void Feature::SetIsRequiresRiver(bool requiresRiver) {
    /* XP2 assembly
    0x2233b30: mov    eax,0xfffeffff
    0x2233b35: and    eax,DWORD PTR [rdi+0xc0]
    0x2233b3b: shl    esi,0x10
    0x2233b3e: or     eax,esi
    0x2233b40: mov    DWORD PTR [rdi+0xc0],eax
    0x2233b46: ret
    */
    xp2::unimplemented(0x2233b30);
}

// XP2 pending 0x2233b50
void Feature::SetIsSettlement(bool settlement) {
    /* XP2 assembly
    0x2233b50: mov    eax,0xfffdffff
    0x2233b55: and    eax,DWORD PTR [rdi+0xc0]
    0x2233b5b: shl    esi,0x11
    0x2233b5e: or     eax,esi
    0x2233b60: mov    DWORD PTR [rdi+0xc0],eax
    0x2233b66: ret
    */
    xp2::unimplemented(0x2233b50);
}

// XP2 pending 0x2233b70
void Feature::SetSightThroughModifier(int32_t sightThroughModifier) {
    /* XP2 assembly
    0x2233b70: mov    DWORD PTR [rdi+0x44],esi
    0x2233b73: ret
    */
    xp2::unimplemented(0x2233b70);
}

// XP2 pending 0x2233b80
void Feature::SetTiles(int32_t tiles) {
    /* XP2 assembly
    0x2233b80: mov    DWORD PTR [rdi+0x48],esi
    0x2233b83: ret
    */
    xp2::unimplemented(0x2233b80);
}

// XP2 pending 0x227bce0
// XP2 pending 0x227bdd0
Feature::~Feature() {
    /* XP2 assembly
    0x227bce0: push   rbx
    0x227bce1: mov    rbx,rdi
    0x227bce4: mov    rax,QWORD PTR [rip+0x188df2d]        # 3b09c18 <vtable for GameCore::Definition::Feature+0xe4df0>
    0x227bceb: add    rax,0x10
    0x227bcef: mov    QWORD PTR [rbx],rax
    0x227bcf2: lea    rdi,[rbx+0x1b0]
    0x227bcf9: call   1e58ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x227bcfe: lea    rdi,[rbx+0x198]
    0x227bd05: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227bd0a: lea    rdi,[rbx+0x180]
    0x227bd11: call   1f06a00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::~DefinitionReferenceCollection()@plt>
    0x227bd16: lea    rdi,[rbx+0x168]
    0x227bd1d: call   1f48770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::~DefinitionReferenceCollection()@plt>
    0x227bd22: lea    rdi,[rbx+0x148]
    0x227bd29: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x227bd2e: lea    rdi,[rbx+0x130]
    0x227bd35: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227bd3a: lea    rdi,[rbx+0x118]
    0x227bd41: call   1f98d60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::~DefinitionReferenceCollection()@plt>
    0x227bd46: lea    rdi,[rbx+0x100]
    0x227bd4d: call   1e4d250 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::~DefinitionReferenceCollection()@plt>
    0x227bd52: lea    rdi,[rbx+0xe8]
    0x227bd59: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227bd5e: lea    rdi,[rbx+0xd0]
    0x227bd65: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x227bd6a: lea    rdi,[rbx+0xb0]
    0x227bd71: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bd76: lea    rdi,[rbx+0xa0]
    0x227bd7d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bd82: lea    rdi,[rbx+0x90]
    0x227bd89: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bd8e: mov    rdi,rbx
    0x227bd91: sub    rdi,0xffffffffffffff80
    0x227bd95: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bd9a: lea    rdi,[rbx+0x70]
    0x227bd9e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bda3: lea    rdi,[rbx+0x60]
    0x227bda7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227bdac: lea    rdi,[rbx+0x58]
    0x227bdb0: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bdb5: lea    rdi,[rbx+0x50]
    0x227bdb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227bdbe: mov    rdi,rbx
    0x227bdc1: pop    rbx
    0x227bdc2: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227bdd0: push   rbx
    0x227bdd1: mov    rbx,rdi
    0x227bdd4: call   1f58ed0 <GameCore::Definition::Feature::~Feature()@plt>
    0x227bdd9: mov    rdi,rbx
    0x227bddc: pop    rbx
    0x227bddd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227bce0);
}

// XP2 pending 0x2281fe0
int32_t Feature::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2281fe0: mov    eax,DWORD PTR [rdi+0x10]
    0x2281fe3: ret
    */
    xp2::unimplemented(0x2281fe0);
}

// XP2 pending 0x22929d0
void Feature::SetAddCivicReference(const GameCore::Definition::Civic * addCivicReference) {
    /* XP2 assembly
    0x22929d0: mov    QWORD PTR [rdi+0xc8],rsi
    0x22929d7: ret
    */
    xp2::unimplemented(0x22929d0);
}

// XP2 pending 0x2292a00
void Feature::SetAdjacentFeatures(GameCore::Definition::FeatureReferenceCollection && adjacentFeatures) {
    /* XP2 assembly
    0x2292a00: add    rdi,0xd0
    0x2292a07: jmp    1ef0860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    xp2::unimplemented(0x2292a00);
}

// XP2 pending 0x2292a30
void Feature::SetAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && adjacentTerrains) {
    /* XP2 assembly
    0x2292a30: add    rdi,0xe8
    0x2292a37: jmp    1f3af90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x2292a30);
}

// XP2 pending 0x2292d20
void Feature::SetAdjacentYields(GameCore::Definition::Feature_AdjacentYieldReferenceCollection && adjacentYields) {
    /* XP2 assembly
    0x2292d20: add    rdi,0x100
    0x2292d27: jmp    1eb8d30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_AdjacentYield>&&)@plt>
    */
    xp2::unimplemented(0x2292d20);
}

// XP2 pending 0x22930a0
void Feature::SetFeatureRemoveCollection(GameCore::Definition::Feature_RemoveReferenceCollection && featureRemoveCollection) {
    /* XP2 assembly
    0x22930a0: add    rdi,0x118
    0x22930a7: jmp    1e34060 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_Remove>&&)@plt>
    */
    xp2::unimplemented(0x22930a0);
}

// XP2 pending 0x2293160
void Feature::SetNotAdjacentTerrains(GameCore::Definition::TerrainReferenceCollection && notAdjacentTerrains) {
    /* XP2 assembly
    0x2293160: add    rdi,0x130
    0x2293167: jmp    1f3af90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x2293160);
}

// XP2 pending 0x2293190
void Feature::SetNotNearFeatures(GameCore::Definition::FeatureReferenceCollection && notNearFeatures) {
    /* XP2 assembly
    0x2293190: add    rdi,0x148
    0x2293197: jmp    1ef0860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    xp2::unimplemented(0x2293190);
}

// XP2 pending 0x22931c0
void Feature::SetRemoveTechReference(const GameCore::Definition::Technology * removeTechReference) {
    /* XP2 assembly
    0x22931c0: mov    QWORD PTR [rdi+0x160],rsi
    0x22931c7: ret
    */
    xp2::unimplemented(0x22931c0);
}

// XP2 pending 0x22931f0
void Feature::SetStartBiasFeatureCollection(GameCore::Definition::StartBiasFeatureReferenceCollection && startBiasFeatureCollection) {
    /* XP2 assembly
    0x22931f0: add    rdi,0x168
    0x22931f7: jmp    1e31200 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartBiasFeature>&&)@plt>
    */
    xp2::unimplemented(0x22931f0);
}

// XP2 pending 0x22934e0
void Feature::SetUnitMovements(GameCore::Definition::Feature_UnitMovementReferenceCollection && unitMovements) {
    /* XP2 assembly
    0x22934e0: add    rdi,0x180
    0x22934e7: jmp    1f9ac70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_UnitMovement>&&)@plt>
    */
    xp2::unimplemented(0x22934e0);
}

// XP2 pending 0x22935a0
void Feature::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x22935a0: add    rdi,0x198
    0x22935a7: jmp    1f3af90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    xp2::unimplemented(0x22935a0);
}

// XP2 pending 0x2293890
void Feature::SetYieldChanges(GameCore::Definition::Feature_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x2293890: add    rdi,0x1b0
    0x2293897: jmp    1f53750 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature_YieldChange>&&)@plt>
    */
    xp2::unimplemented(0x2293890);
}

// XP2 pending 0x22cac00
void Feature::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22cac00: mov    DWORD PTR [rdi+0x14],esi
    0x22cac03: ret
    */
    xp2::unimplemented(0x22cac00);
}

// XP2 pending 0x231bf00
void Feature::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bf00: push   r14
    0x231bf02: push   rbx
    0x231bf03: push   rax
    0x231bf04: mov    r14,rsi
    0x231bf07: mov    rbx,rdi
    0x231bf0a: call   1e5c220 <GameCore::Definition::Feature::GetTypeName() const@plt>
    0x231bf0f: mov    rdi,rbx
    0x231bf12: mov    rsi,r14
    0x231bf15: mov    rdx,rax
    0x231bf18: add    rsp,0x8
    0x231bf1c: pop    rbx
    0x231bf1d: pop    r14
    0x231bf1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231bf00);
}

// XP2 pending 0x285fc90
const char * Feature::GetName() const {
    /* XP2 assembly
    0x285fc90: add    rdi,0x58
    0x285fc94: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x285fc90);
}

} // namespace xp2::GameCore::Definition
