#include "GameCore/Definition/district.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21127d0
int32_t District::GetDatabaseRowId() const {
    /* XP2 assembly
    0x21127d0: mov    eax,DWORD PTR [rdi+0x10]
    0x21127d3: ret
    */
    ::xp2::unimplemented(0x21127d0);
}

// XP2 pending 0x21d5920
const GameCore::Definition::District_GreatPersonPointReferenceCollection & District::GetGreatPersonPointsReference() const {
    /* XP2 assembly
    0x21d5920: lea    rax,[rdi+0x190]
    0x21d5927: ret
    */
    ::xp2::unimplemented(0x21d5920);
}

// XP2 pending 0x21d5a50
const GameCore::Definition::ProjectReferenceCollection & District::GetProjectCollection() const {
    /* XP2 assembly
    0x21d5a50: lea    rax,[rdi+0x1d0]
    0x21d5a57: ret
    */
    ::xp2::unimplemented(0x21d5a50);
}

// XP2 pending 0x21f4860
void District::SetAdvisorType(const char * advisorType) {
    /* XP2 assembly
    0x21f4860: push   r14
    0x21f4862: push   rbx
    0x21f4863: push   rax
    0x21f4864: mov    rbx,rdi
    0x21f4867: test   rsi,rsi
    0x21f486a: je     21f4899
    0x21f486c: mov    r14,rsp
    0x21f486f: mov    rdi,r14
    0x21f4872: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4877: add    rbx,0x90
    0x21f487e: mov    rdi,rbx
    0x21f4881: mov    rsi,r14
    0x21f4884: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4889: mov    rdi,rsp
    0x21f488c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4891: add    rsp,0x8
    0x21f4895: pop    rbx
    0x21f4896: pop    r14
    0x21f4898: ret
    0x21f4899: add    rbx,0x90
    0x21f48a0: mov    rdi,rbx
    0x21f48a3: add    rsp,0x8
    0x21f48a7: pop    rbx
    0x21f48a8: pop    r14
    0x21f48aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f48af: mov    rbx,rax
    0x21f48b2: mov    rdi,rsp
    0x21f48b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f48ba: mov    rdi,rbx
    0x21f48bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f4860);
}

// XP2 pending 0x21f48d0
void District::SetCostProgressionModel(const char * costProgressionModel) {
    /* XP2 assembly
    0x21f48d0: push   r14
    0x21f48d2: push   rbx
    0x21f48d3: push   rax
    0x21f48d4: mov    rbx,rsi
    0x21f48d7: mov    r14,rdi
    0x21f48da: lea    rdi,[r14+0x68]
    0x21f48de: test   rbx,rbx
    0x21f48e1: je     21f48f5
    0x21f48e3: mov    rsi,rbx
    0x21f48e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f48eb: mov    rdi,rbx
    0x21f48ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f48f3: jmp    21f48fc
    0x21f48f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f48fa: xor    eax,eax
    0x21f48fc: mov    DWORD PTR [r14+0x18],eax
    0x21f4900: add    rsp,0x8
    0x21f4904: pop    rbx
    0x21f4905: pop    r14
    0x21f4907: ret
    */
    ::xp2::unimplemented(0x21f48d0);
}

// XP2 pending 0x21f4910
void District::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f4910: push   r14
    0x21f4912: push   rbx
    0x21f4913: push   rax
    0x21f4914: mov    rbx,rdi
    0x21f4917: test   rsi,rsi
    0x21f491a: je     21f4949
    0x21f491c: mov    r14,rsp
    0x21f491f: mov    rdi,r14
    0x21f4922: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4927: add    rbx,0xa0
    0x21f492e: mov    rdi,rbx
    0x21f4931: mov    rsi,r14
    0x21f4934: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4939: mov    rdi,rsp
    0x21f493c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4941: add    rsp,0x8
    0x21f4945: pop    rbx
    0x21f4946: pop    r14
    0x21f4948: ret
    0x21f4949: add    rbx,0xa0
    0x21f4950: mov    rdi,rbx
    0x21f4953: add    rsp,0x8
    0x21f4957: pop    rbx
    0x21f4958: pop    r14
    0x21f495a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f495f: mov    rbx,rax
    0x21f4962: mov    rdi,rsp
    0x21f4965: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f496a: mov    rdi,rbx
    0x21f496d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f4910);
}

// XP2 pending 0x21f4980
void District::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21f4980: push   r14
    0x21f4982: push   rbx
    0x21f4983: push   rax
    0x21f4984: mov    rbx,rsi
    0x21f4987: mov    r14,rdi
    0x21f498a: lea    rdi,[r14+0x70]
    0x21f498e: test   rbx,rbx
    0x21f4991: je     21f49a5
    0x21f4993: mov    rsi,rbx
    0x21f4996: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f499b: mov    rdi,rbx
    0x21f499e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f49a3: jmp    21f49ac
    0x21f49a5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f49aa: xor    eax,eax
    0x21f49ac: mov    DWORD PTR [r14+0x1c],eax
    0x21f49b0: add    rsp,0x8
    0x21f49b4: pop    rbx
    0x21f49b5: pop    r14
    0x21f49b7: ret
    */
    ::xp2::unimplemented(0x21f4980);
}

// XP2 pending 0x21f49c0
void District::SetMilitaryDomain(const char * militaryDomain) {
    /* XP2 assembly
    0x21f49c0: push   r14
    0x21f49c2: push   rbx
    0x21f49c3: push   rax
    0x21f49c4: mov    rbx,rsi
    0x21f49c7: mov    r14,rdi
    0x21f49ca: lea    rdi,[r14+0x78]
    0x21f49ce: test   rbx,rbx
    0x21f49d1: je     21f49e5
    0x21f49d3: mov    rsi,rbx
    0x21f49d6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f49db: mov    rdi,rbx
    0x21f49de: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f49e3: jmp    21f49ec
    0x21f49e5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f49ea: xor    eax,eax
    0x21f49ec: mov    DWORD PTR [r14+0x20],eax
    0x21f49f0: add    rsp,0x8
    0x21f49f4: pop    rbx
    0x21f49f5: pop    r14
    0x21f49f7: ret
    */
    ::xp2::unimplemented(0x21f49c0);
}

// XP2 pending 0x21f4a00
void District::SetName(const char * name) {
    /* XP2 assembly
    0x21f4a00: sub    rdi,0xffffffffffffff80
    0x21f4a04: test   rsi,rsi
    0x21f4a07: je     21f4a0e
    0x21f4a09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f4a0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f4a00);
}

// XP2 pending 0x21f4a20
void District::SetPlunderType(const char * plunderType) {
    /* XP2 assembly
    0x21f4a20: push   r14
    0x21f4a22: push   rbx
    0x21f4a23: push   rax
    0x21f4a24: mov    rbx,rsi
    0x21f4a27: mov    r14,rdi
    0x21f4a2a: lea    rdi,[r14+0x88]
    0x21f4a31: test   rbx,rbx
    0x21f4a34: je     21f4a48
    0x21f4a36: mov    rsi,rbx
    0x21f4a39: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f4a3e: mov    rdi,rbx
    0x21f4a41: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f4a46: jmp    21f4a4f
    0x21f4a48: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f4a4d: xor    eax,eax
    0x21f4a4f: mov    DWORD PTR [r14+0x24],eax
    0x21f4a53: add    rsp,0x8
    0x21f4a57: pop    rbx
    0x21f4a58: pop    r14
    0x21f4a5a: ret
    */
    ::xp2::unimplemented(0x21f4a20);
}

// XP2 pending 0x21f4a60
void District::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x21f4a60: push   r14
    0x21f4a62: push   rbx
    0x21f4a63: push   rax
    0x21f4a64: mov    rbx,rdi
    0x21f4a67: test   rsi,rsi
    0x21f4a6a: je     21f4a99
    0x21f4a6c: mov    r14,rsp
    0x21f4a6f: mov    rdi,r14
    0x21f4a72: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4a77: add    rbx,0xb0
    0x21f4a7e: mov    rdi,rbx
    0x21f4a81: mov    rsi,r14
    0x21f4a84: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4a89: mov    rdi,rsp
    0x21f4a8c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4a91: add    rsp,0x8
    0x21f4a95: pop    rbx
    0x21f4a96: pop    r14
    0x21f4a98: ret
    0x21f4a99: add    rbx,0xb0
    0x21f4aa0: mov    rdi,rbx
    0x21f4aa3: add    rsp,0x8
    0x21f4aa7: pop    rbx
    0x21f4aa8: pop    r14
    0x21f4aaa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f4aaf: mov    rbx,rax
    0x21f4ab2: mov    rdi,rsp
    0x21f4ab5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4aba: mov    rdi,rbx
    0x21f4abd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f4a60);
}

// XP2 pending 0x21f4ad0
void District::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x21f4ad0: push   r14
    0x21f4ad2: push   rbx
    0x21f4ad3: push   rax
    0x21f4ad4: mov    rbx,rdi
    0x21f4ad7: test   rsi,rsi
    0x21f4ada: je     21f4b09
    0x21f4adc: mov    r14,rsp
    0x21f4adf: mov    rdi,r14
    0x21f4ae2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4ae7: add    rbx,0xc0
    0x21f4aee: mov    rdi,rbx
    0x21f4af1: mov    rsi,r14
    0x21f4af4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4af9: mov    rdi,rsp
    0x21f4afc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4b01: add    rsp,0x8
    0x21f4b05: pop    rbx
    0x21f4b06: pop    r14
    0x21f4b08: ret
    0x21f4b09: add    rbx,0xc0
    0x21f4b10: mov    rdi,rbx
    0x21f4b13: add    rsp,0x8
    0x21f4b17: pop    rbx
    0x21f4b18: pop    r14
    0x21f4b1a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f4b1f: mov    rbx,rax
    0x21f4b22: mov    rdi,rsp
    0x21f4b25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4b2a: mov    rdi,rbx
    0x21f4b2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f4ad0);
}

// XP2 pending 0x21f4b40
void District::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21f4b40: push   r14
    0x21f4b42: push   rbx
    0x21f4b43: push   rax
    0x21f4b44: mov    rbx,rdi
    0x21f4b47: test   rsi,rsi
    0x21f4b4a: je     21f4b79
    0x21f4b4c: mov    r14,rsp
    0x21f4b4f: mov    rdi,r14
    0x21f4b52: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f4b57: add    rbx,0xd0
    0x21f4b5e: mov    rdi,rbx
    0x21f4b61: mov    rsi,r14
    0x21f4b64: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f4b69: mov    rdi,rsp
    0x21f4b6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4b71: add    rsp,0x8
    0x21f4b75: pop    rbx
    0x21f4b76: pop    r14
    0x21f4b78: ret
    0x21f4b79: add    rbx,0xd0
    0x21f4b80: mov    rdi,rbx
    0x21f4b83: add    rsp,0x8
    0x21f4b87: pop    rbx
    0x21f4b88: pop    r14
    0x21f4b8a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f4b8f: mov    rbx,rax
    0x21f4b92: mov    rdi,rsp
    0x21f4b95: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f4b9a: mov    rdi,rbx
    0x21f4b9d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f4b40);
}

// XP2 pending 0x222e470
void District::Construct() {
    /* XP2 assembly
    0x222e470: push   rbp
    0x222e471: push   r15
    0x222e473: push   r14
    0x222e475: push   r13
    0x222e477: push   r12
    0x222e479: push   rbx
    0x222e47a: sub    rsp,0x28
    0x222e47e: mov    rbx,rdi
    0x222e481: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x222e486: mov    rax,QWORD PTR [rip+0x18f27bb]        # 3b20c48 <vtable for GameCore::Definition::District+0xfc420>
    0x222e48d: add    rax,0x10
    0x222e491: mov    QWORD PTR [rbx],rax
    0x222e494: lea    rdi,[rbx+0x50]
    0x222e498: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222e49d: lea    rdi,[rbx+0x58]
    0x222e4a1: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x222e4a6: lea    r14,[rbx+0x68]
    0x222e4aa: mov    rdi,r14
    0x222e4ad: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4b2: lea    rbp,[rbx+0x70]
    0x222e4b6: mov    rdi,rbp
    0x222e4b9: mov    QWORD PTR [rsp+0x20],r14
    0x222e4be: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4c3: lea    r15,[rbx+0x78]
    0x222e4c7: mov    rdi,r15
    0x222e4ca: mov    QWORD PTR [rsp+0x18],rbp
    0x222e4cf: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4d4: mov    r13,rbx
    0x222e4d7: sub    r13,0xffffffffffffff80
    0x222e4db: mov    rdi,r13
    0x222e4de: mov    QWORD PTR [rsp+0x10],r15
    0x222e4e3: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4e8: lea    rbp,[rbx+0x88]
    0x222e4ef: mov    rdi,rbp
    0x222e4f2: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x222e4f7: lea    r14,[rbx+0x90]
    0x222e4fe: mov    rdi,r14
    0x222e501: mov    QWORD PTR [rsp+0x8],rbp
    0x222e506: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e50b: lea    r15,[rbx+0xa0]
    0x222e512: mov    rdi,r15
    0x222e515: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e51a: lea    r12,[rbx+0xb0]
    0x222e521: mov    rdi,r12
    0x222e524: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e529: lea    rbp,[rbx+0xc0]
    0x222e530: mov    rdi,rbp
    0x222e533: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e538: lea    rdi,[rbx+0xd0]
    0x222e53f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222e544: lea    rdi,[rbx+0xe2]
    0x222e54b: call   1ea2c90 <GameCore::Optional<bool>::Optional()@plt>
    0x222e550: lea    rdi,[rbx+0xe8]
    0x222e557: call   1f94290 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::DefinitionReferenceCollection()@plt>
    0x222e55c: lea    rdi,[rbx+0x100]
    0x222e563: call   1f492a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::DefinitionReferenceCollection()@plt>
    0x222e568: lea    rdi,[rbx+0x118]
    0x222e56f: call   1e7fb10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::DefinitionReferenceCollection()@plt>
    0x222e574: lea    rdi,[rbx+0x130]
    0x222e57b: call   1ea83e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::DefinitionReferenceCollection()@plt>
    0x222e580: lea    rdi,[rbx+0x148]
    0x222e587: call   1e4f6b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x222e58c: lea    rdi,[rbx+0x160]
    0x222e593: call   1ef3a50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::DefinitionReferenceCollection()@plt>
    0x222e598: lea    rdi,[rbx+0x178]
    0x222e59f: call   1fb6210 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::DefinitionReferenceCollection()@plt>
    0x222e5a4: lea    rdi,[rbx+0x190]
    0x222e5ab: call   1f30ee0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::DefinitionReferenceCollection()@plt>
    0x222e5b0: lea    rdi,[rbx+0x1a8]
    0x222e5b7: call   1f46d40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::DefinitionReferenceCollection()@plt>
    0x222e5bc: lea    rdi,[rbx+0x1d0]
    0x222e5c3: call   1f35480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::DefinitionReferenceCollection()@plt>
    0x222e5c8: lea    rdi,[rbx+0x1e8]
    0x222e5cf: call   1fa6a30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::DefinitionReferenceCollection()@plt>
    0x222e5d4: lea    rdi,[rbx+0x200]
    0x222e5db: call   1fa6a30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::DefinitionReferenceCollection()@plt>
    0x222e5e0: lea    rdi,[rbx+0x218]
    0x222e5e7: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x222e5ec: lea    rdi,[rbx+0x230]
    0x222e5f3: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x222e5f8: lea    rdi,[rbx+0x248]
    0x222e5ff: call   1e848e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>::DefinitionReferenceCollection()@plt>
    0x222e604: add    rbx,0x268
    0x222e60b: mov    rdi,rbx
    0x222e60e: add    rsp,0x28
    0x222e612: pop    rbx
    0x222e613: pop    r12
    0x222e615: pop    r13
    0x222e617: pop    r14
    0x222e619: pop    r15
    0x222e61b: pop    rbp
    0x222e61c: jmp    1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x222e621: mov    QWORD PTR [rsp],rax
    0x222e625: mov    rdi,rbp
    0x222e628: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222e62d: jmp    222e633
    0x222e62f: mov    QWORD PTR [rsp],rax
    0x222e633: mov    rdi,r12
    0x222e636: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222e63b: jmp    222e641
    0x222e63d: mov    QWORD PTR [rsp],rax
    0x222e641: mov    rdi,r15
    0x222e644: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222e649: jmp    222e64f
    0x222e64b: mov    QWORD PTR [rsp],rax
    0x222e64f: mov    rdi,r14
    0x222e652: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222e657: jmp    222e65d
    0x222e659: mov    QWORD PTR [rsp],rax
    0x222e65d: mov    rdi,QWORD PTR [rsp+0x8]
    0x222e662: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e667: mov    rdi,r13
    0x222e66a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e66f: mov    rdi,QWORD PTR [rsp+0x10]
    0x222e674: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e679: mov    rdi,QWORD PTR [rsp+0x18]
    0x222e67e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e683: mov    rdi,QWORD PTR [rsp+0x20]
    0x222e688: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222e68d: mov    rdi,rbx
    0x222e690: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x222e695: mov    rdi,QWORD PTR [rsp]
    0x222e699: call   1f76d40 <_Unwind_Resume@plt>
    0x222e69e: mov    QWORD PTR [rsp],rax
    0x222e6a2: jmp    222e667
    0x222e6a4: mov    QWORD PTR [rsp],rax
    0x222e6a8: jmp    222e66f
    0x222e6aa: mov    QWORD PTR [rsp],rax
    0x222e6ae: jmp    222e679
    0x222e6b0: mov    QWORD PTR [rsp],rax
    0x222e6b4: jmp    222e683
    0x222e6b6: mov    QWORD PTR [rsp],rax
    0x222e6ba: jmp    222e68d
    */
    ::xp2::unimplemented(0x222e470);
}

// XP2 pending 0x222e6c0
void District::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x222e6c0: mov    DWORD PTR [rdi+0x10],esi
    0x222e6c3: ret
    */
    ::xp2::unimplemented(0x222e6c0);
}

// XP2 pending 0x222e6d0
void District::SetIsAdjacentToLand(bool adjacentToLand) {
    /* XP2 assembly
    0x222e6d0: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e6d7: and    eax,0xfffe
    0x222e6dc: or     eax,esi
    0x222e6de: mov    WORD PTR [rdi+0xe0],ax
    0x222e6e5: ret
    */
    ::xp2::unimplemented(0x222e6d0);
}

// XP2 pending 0x222e6f0
void District::SetAirSlots(int32_t airSlots) {
    /* XP2 assembly
    0x222e6f0: mov    DWORD PTR [rdi+0x28],esi
    0x222e6f3: ret
    */
    ::xp2::unimplemented(0x222e6f0);
}

// XP2 pending 0x222e700
void District::SetIsAllowsHolyCity(bool allowsHolyCity) {
    /* XP2 assembly
    0x222e700: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e707: and    eax,0xfffd
    0x222e70c: lea    eax,[rax+rsi*2]
    0x222e70f: mov    WORD PTR [rdi+0xe0],ax
    0x222e716: ret
    */
    ::xp2::unimplemented(0x222e700);
}

// XP2 pending 0x222e720
void District::SetAppeal(int32_t appeal) {
    /* XP2 assembly
    0x222e720: mov    DWORD PTR [rdi+0x2c],esi
    0x222e723: ret
    */
    ::xp2::unimplemented(0x222e720);
}

// XP2 pending 0x222e730
void District::SetIsAqueduct(bool aqueduct) {
    /* XP2 assembly
    0x222e730: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e737: and    eax,0xfffb
    0x222e73c: lea    eax,[rax+rsi*4]
    0x222e73f: mov    WORD PTR [rdi+0xe0],ax
    0x222e746: ret
    */
    ::xp2::unimplemented(0x222e730);
}

// XP2 pending 0x222e750
void District::SetIsCanAttack(bool canAttack) {
    /* XP2 assembly
    0x222e750: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e757: and    eax,0xfff7
    0x222e75c: lea    eax,[rax+rsi*8]
    0x222e75f: mov    WORD PTR [rdi+0xe0],ax
    0x222e766: ret
    */
    ::xp2::unimplemented(0x222e750);
}

// XP2 pending 0x222e770
void District::SetIsCaptureRemovesBuildings(bool captureRemovesBuildings) {
    /* XP2 assembly
    0x222e770: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e777: shl    esi,0x4
    0x222e77a: and    eax,0xffef
    0x222e77f: or     eax,esi
    0x222e781: mov    WORD PTR [rdi+0xe0],ax
    0x222e788: ret
    */
    ::xp2::unimplemented(0x222e770);
}

// XP2 pending 0x222e790
void District::SetIsCaptureRemovesCityDefenses(bool captureRemovesCityDefenses) {
    /* XP2 assembly
    0x222e790: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e797: shl    esi,0x5
    0x222e79a: and    eax,0xffdf
    0x222e79f: or     eax,esi
    0x222e7a1: mov    WORD PTR [rdi+0xe0],ax
    0x222e7a8: ret
    */
    ::xp2::unimplemented(0x222e790);
}

// XP2 pending 0x222e7b0
void District::SetIsCaptureRemovesDistrict(bool captureRemovesDistrict) {
    /* XP2 assembly
    0x222e7b0: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e7b7: shl    esi,0x6
    0x222e7ba: and    eax,0xffbf
    0x222e7bf: or     eax,esi
    0x222e7c1: mov    WORD PTR [rdi+0xe0],ax
    0x222e7c8: ret
    */
    ::xp2::unimplemented(0x222e7b0);
}

// XP2 pending 0x222e7d0
void District::SetCitizenSlots(const ::xp2::Type<"GameCore::Optional<int>"> & citizenSlots) {
    /* XP2 assembly
    0x222e7d0: add    rdi,0x50
    0x222e7d4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x222e7d0);
}

// XP2 pending 0x222e7e0
void District::SetIsCityCenter(bool cityCenter) {
    /* XP2 assembly
    0x222e7e0: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e7e7: shl    esi,0x7
    0x222e7ea: and    eax,0xff7f
    0x222e7ef: or     eax,esi
    0x222e7f1: mov    WORD PTR [rdi+0xe0],ax
    0x222e7f8: ret
    */
    ::xp2::unimplemented(0x222e7e0);
}

// XP2 pending 0x222e800
void District::SetCityStrengthModifier(int32_t cityStrengthModifier) {
    /* XP2 assembly
    0x222e800: mov    DWORD PTR [rdi+0x30],esi
    0x222e803: ret
    */
    ::xp2::unimplemented(0x222e800);
}

// XP2 pending 0x222e810
void District::SetIsCoast(bool coast) {
    /* XP2 assembly
    0x222e810: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e817: shl    esi,0x8
    0x222e81a: and    eax,0xfeff
    0x222e81f: or     eax,esi
    0x222e821: mov    WORD PTR [rdi+0xe0],ax
    0x222e828: ret
    */
    ::xp2::unimplemented(0x222e810);
}

// XP2 pending 0x222e830
void District::SetCost(int32_t cost) {
    /* XP2 assembly
    0x222e830: mov    DWORD PTR [rdi+0x34],esi
    0x222e833: ret
    */
    ::xp2::unimplemented(0x222e830);
}

// XP2 pending 0x222e840
void District::SetCostProgressionParam1(int32_t costProgressionParam1) {
    /* XP2 assembly
    0x222e840: mov    DWORD PTR [rdi+0x38],esi
    0x222e843: ret
    */
    ::xp2::unimplemented(0x222e840);
}

// XP2 pending 0x222e850
void District::SetEntertainment(int32_t entertainment) {
    /* XP2 assembly
    0x222e850: mov    DWORD PTR [rdi+0x3c],esi
    0x222e853: ret
    */
    ::xp2::unimplemented(0x222e850);
}

// XP2 pending 0x222e860
void District::SetIsFreeEmbark(bool freeEmbark) {
    /* XP2 assembly
    0x222e860: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e867: shl    esi,0x9
    0x222e86a: and    eax,0xfdff
    0x222e86f: or     eax,esi
    0x222e871: mov    WORD PTR [rdi+0xe0],ax
    0x222e878: ret
    */
    ::xp2::unimplemented(0x222e860);
}

// XP2 pending 0x222e880
void District::SetHitPoints(const ::xp2::Type<"GameCore::Optional<int>"> & hitPoints) {
    /* XP2 assembly
    0x222e880: add    rdi,0x58
    0x222e884: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x222e880);
}

// XP2 pending 0x222e890
void District::SetHousing(int32_t housing) {
    /* XP2 assembly
    0x222e890: mov    DWORD PTR [rdi+0x40],esi
    0x222e893: ret
    */
    ::xp2::unimplemented(0x222e890);
}

// XP2 pending 0x222e8a0
void District::SetIsInternalOnly(bool internalOnly) {
    /* XP2 assembly
    0x222e8a0: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e8a7: shl    esi,0xa
    0x222e8aa: and    eax,0xfbff
    0x222e8af: or     eax,esi
    0x222e8b1: mov    WORD PTR [rdi+0xe0],ax
    0x222e8b8: ret
    */
    ::xp2::unimplemented(0x222e8a0);
}

// XP2 pending 0x222e8c0
void District::SetMaintenance(int32_t maintenance) {
    /* XP2 assembly
    0x222e8c0: mov    DWORD PTR [rdi+0x44],esi
    0x222e8c3: ret
    */
    ::xp2::unimplemented(0x222e8c0);
}

// XP2 pending 0x222e8d0
void District::SetMaxPerPlayer(float maxPerPlayer) {
    /* XP2 assembly
    0x222e8d0: movss  DWORD PTR [rdi+0x60],xmm0
    0x222e8d5: ret
    */
    ::xp2::unimplemented(0x222e8d0);
}

// XP2 pending 0x222e8e0
void District::SetIsNoAdjacentCity(bool noAdjacentCity) {
    /* XP2 assembly
    0x222e8e0: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e8e7: shl    esi,0xb
    0x222e8ea: and    eax,0xf7ff
    0x222e8ef: or     eax,esi
    0x222e8f1: mov    WORD PTR [rdi+0xe0],ax
    0x222e8f8: ret
    */
    ::xp2::unimplemented(0x222e8e0);
}

// XP2 pending 0x222e900
void District::SetIsOnePerCity(bool onePerCity) {
    /* XP2 assembly
    0x222e900: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e907: shl    esi,0xc
    0x222e90a: and    eax,0xefff
    0x222e90f: or     eax,esi
    0x222e911: mov    WORD PTR [rdi+0xe0],ax
    0x222e918: ret
    */
    ::xp2::unimplemented(0x222e900);
}

// XP2 pending 0x222e920
void District::SetPlunderAmount(int32_t plunderAmount) {
    /* XP2 assembly
    0x222e920: mov    DWORD PTR [rdi+0x48],esi
    0x222e923: ret
    */
    ::xp2::unimplemented(0x222e920);
}

// XP2 pending 0x222e930
void District::SetIsRequiresPlacement(bool requiresPlacement) {
    /* XP2 assembly
    0x222e930: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e937: shl    esi,0xd
    0x222e93a: and    eax,0xdfff
    0x222e93f: or     eax,esi
    0x222e941: mov    WORD PTR [rdi+0xe0],ax
    0x222e948: ret
    */
    ::xp2::unimplemented(0x222e930);
}

// XP2 pending 0x222e950
void District::SetIsRequiresPopulation(bool requiresPopulation) {
    /* XP2 assembly
    0x222e950: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e957: shl    esi,0xe
    0x222e95a: and    eax,0xbfff
    0x222e95f: or     eax,esi
    0x222e961: mov    WORD PTR [rdi+0xe0],ax
    0x222e968: ret
    */
    ::xp2::unimplemented(0x222e950);
}

// XP2 pending 0x222e970
void District::SetIsTradeEmbark(bool tradeEmbark) {
    /* XP2 assembly
    0x222e970: movzx  eax,WORD PTR [rdi+0xe0]
    0x222e977: shl    esi,0xf
    0x222e97a: and    eax,0x7fff
    0x222e97f: or     eax,esi
    0x222e981: mov    WORD PTR [rdi+0xe0],ax
    0x222e988: ret
    */
    ::xp2::unimplemented(0x222e970);
}

// XP2 pending 0x222e990
void District::SetTravelTime(int32_t travelTime) {
    /* XP2 assembly
    0x222e990: mov    DWORD PTR [rdi+0x4c],esi
    0x222e993: ret
    */
    ::xp2::unimplemented(0x222e990);
}

// XP2 pending 0x222e9a0
void District::SetIsZOC(const ::xp2::Type<"GameCore::Optional<bool>"> & zOC) {
    /* XP2 assembly
    0x222e9a0: add    rdi,0xe2
    0x222e9a7: jmp    1eedc50 <GameCore::Optional<bool>::operator=(GameCore::Optional<bool> const&)@plt>
    */
    ::xp2::unimplemented(0x222e9a0);
}

// XP2 pending 0x227ad20
// XP2 pending 0x227ae70
void District::Destruct() {
    /* XP2 assembly
    0x227ad20: push   rbx
    0x227ad21: mov    rbx,rdi
    0x227ad24: mov    rax,QWORD PTR [rip+0x18a5f1d]        # 3b20c48 <vtable for GameCore::Definition::District+0xfc420>
    0x227ad2b: add    rax,0x10
    0x227ad2f: mov    QWORD PTR [rbx],rax
    0x227ad32: lea    rdi,[rbx+0x268]
    0x227ad39: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227ad3e: lea    rdi,[rbx+0x248]
    0x227ad45: call   1e80c90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>::~DefinitionReferenceCollection()@plt>
    0x227ad4a: lea    rdi,[rbx+0x230]
    0x227ad51: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x227ad56: lea    rdi,[rbx+0x218]
    0x227ad5d: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x227ad62: lea    rdi,[rbx+0x200]
    0x227ad69: call   1e4bc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::~DefinitionReferenceCollection()@plt>
    0x227ad6e: lea    rdi,[rbx+0x1e8]
    0x227ad75: call   1e4bc90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::~DefinitionReferenceCollection()@plt>
    0x227ad7a: lea    rdi,[rbx+0x1d0]
    0x227ad81: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x227ad86: lea    rdi,[rbx+0x1a8]
    0x227ad8d: call   1f0b370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::~DefinitionReferenceCollection()@plt>
    0x227ad92: lea    rdi,[rbx+0x190]
    0x227ad99: call   1f70660 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227ad9e: lea    rdi,[rbx+0x178]
    0x227ada5: call   1f41050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::~DefinitionReferenceCollection()@plt>
    0x227adaa: lea    rdi,[rbx+0x160]
    0x227adb1: call   1e03f80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::~DefinitionReferenceCollection()@plt>
    0x227adb6: lea    rdi,[rbx+0x148]
    0x227adbd: call   1e9a130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::~DefinitionReferenceCollection()@plt>
    0x227adc2: lea    rdi,[rbx+0x130]
    0x227adc9: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x227adce: lea    rdi,[rbx+0x118]
    0x227add5: call   1f7c5b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::~DefinitionReferenceCollection()@plt>
    0x227adda: lea    rdi,[rbx+0x100]
    0x227ade1: call   1fae5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::~DefinitionReferenceCollection()@plt>
    0x227ade6: lea    rdi,[rbx+0xe8]
    0x227aded: call   1fb79c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::~DefinitionReferenceCollection()@plt>
    0x227adf2: lea    rdi,[rbx+0xd0]
    0x227adf9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227adfe: lea    rdi,[rbx+0xc0]
    0x227ae05: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ae0a: lea    rdi,[rbx+0xb0]
    0x227ae11: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ae16: lea    rdi,[rbx+0xa0]
    0x227ae1d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ae22: lea    rdi,[rbx+0x90]
    0x227ae29: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227ae2e: lea    rdi,[rbx+0x88]
    0x227ae35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae3a: mov    rdi,rbx
    0x227ae3d: sub    rdi,0xffffffffffffff80
    0x227ae41: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae46: lea    rdi,[rbx+0x78]
    0x227ae4a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae4f: lea    rdi,[rbx+0x70]
    0x227ae53: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae58: lea    rdi,[rbx+0x68]
    0x227ae5c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227ae61: mov    rdi,rbx
    0x227ae64: pop    rbx
    0x227ae65: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227ae70: push   rbx
    0x227ae71: mov    rbx,rdi
    0x227ae74: call   1e033e0 <GameCore::Definition::District::~District()@plt>
    0x227ae79: mov    rdi,rbx
    0x227ae7c: pop    rbx
    0x227ae7d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227ad20);
}

// XP2 pending 0x228d4d0
void District::SetAdjacencyAppealYieldChanges(GameCore::Definition::Adjacent_AppealYieldChangeReferenceCollection && adjacencyAppealYieldChanges) {
    /* XP2 assembly
    0x228d4d0: add    rdi,0xe8
    0x228d4d7: jmp    1f15c00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Adjacent_AppealYieldChange>&&)@plt>
    */
    ::xp2::unimplemented(0x228d4d0);
}

// XP2 pending 0x228d850
void District::SetAdjacencyYieldChanges(GameCore::Definition::District_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    /* XP2 assembly
    0x228d850: add    rdi,0x100
    0x228d857: jmp    1f056d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_Adjacency>&&)@plt>
    */
    ::xp2::unimplemented(0x228d850);
}

// XP2 pending 0x228dbd0
void District::SetAppealHousingChangeReference(GameCore::Definition::AppealHousingChangeReferenceCollection && appealHousingChangeReference) {
    /* XP2 assembly
    0x228dbd0: add    rdi,0x118
    0x228dbd7: jmp    1e2f820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::AppealHousingChange>&&)@plt>
    */
    ::xp2::unimplemented(0x228dbd0);
}

// XP2 pending 0x228dc90
void District::SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    /* XP2 assembly
    0x228dc90: add    rdi,0x130
    0x228dc97: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    ::xp2::unimplemented(0x228dc90);
}

// XP2 pending 0x228df80
void District::SetCitizenGreatPersonPointsReference(GameCore::Definition::District_CitizenGreatPersonPointReferenceCollection && citizenGreatPersonPointsReference) {
    /* XP2 assembly
    0x228df80: add    rdi,0x148
    0x228df87: jmp    1f9e3d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenGreatPersonPoint>&&)@plt>
    */
    ::xp2::unimplemented(0x228df80);
}

// XP2 pending 0x228e300
void District::SetCitizenYieldChangesReference(GameCore::Definition::District_CitizenYieldChangeReferenceCollection && citizenYieldChangesReference) {
    /* XP2 assembly
    0x228e300: add    rdi,0x160
    0x228e307: jmp    1e58b10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_CitizenYieldChange>&&)@plt>
    */
    ::xp2::unimplemented(0x228e300);
}

// XP2 pending 0x228e680
void District::SetExclusionReference(GameCore::Definition::ExcludedDistrictReferenceCollection && exclusionReference) {
    /* XP2 assembly
    0x228e680: add    rdi,0x178
    0x228e687: jmp    1e05770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::ExcludedDistrict>&&)@plt>
    */
    ::xp2::unimplemented(0x228e680);
}

// XP2 pending 0x228ea00
void District::SetGreatPersonPointsReference(GameCore::Definition::District_GreatPersonPointReferenceCollection && greatPersonPointsReference) {
    /* XP2 assembly
    0x228ea00: add    rdi,0x190
    0x228ea07: jmp    1e3e710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_GreatPersonPoint>&&)@plt>
    */
    ::xp2::unimplemented(0x228ea00);
}

// XP2 pending 0x228ed80
void District::SetMutuallyExclusiveDistrictReference(GameCore::Definition::MutuallyExclusiveDistrictReferenceCollection && mutuallyExclusiveDistrictReference) {
    /* XP2 assembly
    0x228ed80: add    rdi,0x1a8
    0x228ed87: jmp    1e0e540 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MutuallyExclusiveDistrict>&&)@plt>
    */
    ::xp2::unimplemented(0x228ed80);
}

// XP2 pending 0x228ee40
void District::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x228ee40: mov    QWORD PTR [rdi+0x1c0],rsi
    0x228ee47: ret
    */
    ::xp2::unimplemented(0x228ee40);
}

// XP2 pending 0x228ee70
void District::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x228ee70: mov    QWORD PTR [rdi+0x1c8],rsi
    0x228ee77: ret
    */
    ::xp2::unimplemented(0x228ee70);
}

// XP2 pending 0x228f100
void District::SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection) {
    /* XP2 assembly
    0x228f100: add    rdi,0x1d0
    0x228f107: jmp    1f74000 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    */
    ::xp2::unimplemented(0x228f100);
}

// XP2 pending 0x228f480
void District::SetReplacedByCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacedByCollection) {
    /* XP2 assembly
    0x228f480: add    rdi,0x1e8
    0x228f487: jmp    1f4ede0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>&&)@plt>
    */
    ::xp2::unimplemented(0x228f480);
}

// XP2 pending 0x228f540
void District::SetReplacesCollection(GameCore::Definition::DistrictReplaceReferenceCollection && replacesCollection) {
    /* XP2 assembly
    0x228f540: add    rdi,0x200
    0x228f547: jmp    1f4ede0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::DistrictReplace>&&)@plt>
    */
    ::xp2::unimplemented(0x228f540);
}

// XP2 pending 0x228f570
void District::SetRequiredFeatures(GameCore::Definition::FeatureReferenceCollection && requiredFeatures) {
    /* XP2 assembly
    0x228f570: add    rdi,0x218
    0x228f577: jmp    1ef0860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    ::xp2::unimplemented(0x228f570);
}

// XP2 pending 0x228f5a0
void District::SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection) {
    /* XP2 assembly
    0x228f5a0: add    rdi,0x230
    0x228f5a7: jmp    1e3d260 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    */
    ::xp2::unimplemented(0x228f5a0);
}

// XP2 pending 0x228f890
void District::SetTradeRouteYieldChanges(GameCore::Definition::District_TradeRouteYieldReferenceCollection && tradeRouteYieldChanges) {
    /* XP2 assembly
    0x228f890: add    rdi,0x248
    0x228f897: jmp    1e89610 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District_TradeRouteYield>&&)@plt>
    */
    ::xp2::unimplemented(0x228f890);
}

// XP2 pending 0x228f950
void District::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x228f950: mov    QWORD PTR [rdi+0x260],rsi
    0x228f957: ret
    */
    ::xp2::unimplemented(0x228f950);
}

// XP2 pending 0x228f980
void District::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x228f980: add    rdi,0x268
    0x228f987: jmp    1f3af90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    ::xp2::unimplemented(0x228f980);
}

// XP2 pending 0x22c2b60
void District::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c2b60: mov    DWORD PTR [rdi+0x14],esi
    0x22c2b63: ret
    */
    ::xp2::unimplemented(0x22c2b60);
}

// XP2 pending 0x231ba30
void District::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ba30: push   r14
    0x231ba32: push   rbx
    0x231ba33: push   rax
    0x231ba34: mov    r14,rsi
    0x231ba37: mov    rbx,rdi
    0x231ba3a: call   1efa1c0 <GameCore::Definition::District::GetTypeName() const@plt>
    0x231ba3f: mov    rdi,rbx
    0x231ba42: mov    rsi,r14
    0x231ba45: mov    rdx,rax
    0x231ba48: add    rsp,0x8
    0x231ba4c: pop    rbx
    0x231ba4d: pop    r14
    0x231ba4f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ba30);
}

// XP2 pending 0x26f91a0
::xp2::Type<"GameCore::Optional<bool>"> District::IsZOC() const {
    /* XP2 assembly
    0x26f91a0: push   rbx
    0x26f91a1: mov    rbx,rdi
    0x26f91a4: add    rsi,0xe2
    0x26f91ab: call   1f8b2c0 <GameCore::Optional<bool>::Optional(GameCore::Optional<bool> const&)@plt>
    0x26f91b0: mov    rax,rbx
    0x26f91b3: pop    rbx
    0x26f91b4: ret
    */
    ::xp2::unimplemented(0x26f91a0);
}

// XP2 pending 0x284bfb0
const char * District::GetName() const {
    /* XP2 assembly
    0x284bfb0: sub    rdi,0xffffffffffffff80
    0x284bfb4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x284bfb0);
}

// XP2 pending 0x2a81250
const char * District::GetPrereqCivic() const {
    /* XP2 assembly
    0x2a81250: push   rbx
    0x2a81251: mov    rbx,rdi
    0x2a81254: add    rbx,0xb0
    0x2a8125b: mov    rdi,rbx
    0x2a8125e: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2a81263: test   al,al
    0x2a81265: je     2a81278
    0x2a81267: mov    rdi,rbx
    0x2a8126a: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2a8126f: mov    rdi,rax
    0x2a81272: pop    rbx
    0x2a81273: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a81278: xor    eax,eax
    0x2a8127a: pop    rbx
    0x2a8127b: ret
    */
    ::xp2::unimplemented(0x2a81250);
}

} // namespace GameCore::Definition
