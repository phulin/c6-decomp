#include "xp2/GameCore/Rules/Espionage/Instance.hpp"

namespace xp2::GameCore::Rules::Espionage {

// XP2 pending 0x2be6280
bool Instance::IsKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be6280: mov    al,0x1
    0x2be6282: test   esi,esi
    0x2be6284: je     2be628e
    0x2be6286: cmp    esi,0x34668093
    0x2be628c: jne    2be628f
    0x2be628e: ret
    0x2be628f: xor    eax,eax
    0x2be6291: ret
    */
    xp2::unimplemented(0x2be6280);
}

// XP2 pending 0x2be62a0
bool Instance::IsFinalKindOf(unsigned int uiType) const {
    /* XP2 assembly
    0x2be62a0: cmp    esi,0x34668093
    0x2be62a6: sete   al
    0x2be62a9: ret
    */
    xp2::unimplemented(0x2be62a0);
}

// XP2 pending 0x2be62b0
Instance::Instance() {
    /* XP2 assembly
    0x2be62b0: push   rbx
    0x2be62b1: mov    rbx,rdi
    0x2be62b4: call   1f16b10 <GameCore::Rules::Espionage::Shared::Instance::Instance()@plt>
    0x2be62b9: mov    rdi,rbx
    0x2be62bc: call   1ec32e0 <GameCore::Rules::IInstance::IInstance()@plt>
    0x2be62c1: mov    rax,QWORD PTR [rip+0xf228f8]        # 3b08bc0 <vtable for GameCore::Rules::Espionage::Instance+0x25640>
    0x2be62c8: add    rax,0x10
    0x2be62cc: mov    QWORD PTR [rbx],rax
    0x2be62cf: mov    DWORD PTR [rbx+0x8],0x0
    0x2be62d6: pop    rbx
    0x2be62d7: ret
    */
    xp2::unimplemented(0x2be62b0);
}

// XP2 pending 0x2be62e0
void Instance::Read(Serialization::IStream & stream) {
    /* XP2 assembly
    0x2be62e0: lea    rax,[rdi+0x8]
    0x2be62e4: mov    rdi,rsi
    0x2be62e7: mov    rsi,rax
    0x2be62ea: jmp    1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    */
    xp2::unimplemented(0x2be62e0);
}

// XP2 pending 0x2be62f0
void Instance::Write(Serialization::OStream & stream) {
    /* XP2 assembly
    0x2be62f0: ret
    */
    xp2::unimplemented(0x2be62f0);
}

// XP2 pending 0x2be6320
void Instance::Uninitialize() {
    /* XP2 assembly
    0x2be6320: mov    rdi,QWORD PTR [rip+0x1020461]        # 3c06788 <GameCore::Rules::Espionage::ms_pkInstance>
    0x2be6327: test   rdi,rdi
    0x2be632a: je     2be6337
    0x2be632c: push   rax
    0x2be632d: mov    rax,QWORD PTR [rdi]
    0x2be6330: call   QWORD PTR [rax+0x8]
    0x2be6333: add    rsp,0x8
    0x2be6337: mov    QWORD PTR [rip+0x1020446],0x0        # 3c06788 <GameCore::Rules::Espionage::ms_pkInstance>
    0x2be6342: ret
    */
    xp2::unimplemented(0x2be6320);
}

// XP2 pending 0x2be6a80
xp2::Type<"Localization::String"> Instance::BuildOperationConfirmationText(GameCore::UnitOperationTypes eOperation, GameCore::Unit::Instance * pkSpy, xp2::Type<"Localization::String"> szRewardText) {
    /* XP2 assembly
    0x2be6a80: push   rbp
    0x2be6a81: push   r15
    0x2be6a83: push   r14
    0x2be6a85: push   r13
    0x2be6a87: push   r12
    0x2be6a89: push   rbx
    0x2be6a8a: sub    rsp,0xab8
    0x2be6a91: mov    QWORD PTR [rsp+0xb0],r8
    0x2be6a99: mov    r14,rcx
    0x2be6a9c: mov    ebp,edx
    0x2be6a9e: mov    r13,rsi
    0x2be6aa1: mov    r15,rdi
    0x2be6aa4: call   1ebfbe0 <GameCore::Definitions::GetUnitOperationDefinitions()@plt>
    0x2be6aa9: mov    rbx,rax
    0x2be6aac: mov    rdi,r15
    0x2be6aaf: call   1eeb740 <Localization::String::String()@plt>
    0x2be6ab4: mov    rdi,rbx
    0x2be6ab7: mov    esi,ebp
    0x2be6ab9: call   1e67090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitOperation>::Find(unsigned int) const@plt>
    0x2be6abe: mov    r12,rax
    0x2be6ac1: test   r12,r12
    0x2be6ac4: je     2be7195
    0x2be6aca: lea    rdi,[rsp+0xb8]
    0x2be6ad2: mov    QWORD PTR [rsp+0x8],r15
    0x2be6ad7: call   1eeb740 <Localization::String::String()@plt>
    0x2be6adc: lea    rdi,[rsp+0x438]
    0x2be6ae4: call   1eeb740 <Localization::String::String()@plt>
    0x2be6ae9: lea    rdi,[rsp+0x4b8]
    0x2be6af1: call   1eeb740 <Localization::String::String()@plt>
    0x2be6af6: lea    rdi,[rsp+0x3b8]
    0x2be6afe: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b03: lea    rdi,[rsp+0x338]
    0x2be6b0b: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b10: lea    rdi,[rsp+0x2b8]
    0x2be6b18: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b1d: lea    rdi,[rsp+0x238]
    0x2be6b25: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b2a: lea    rdi,[rsp+0x1b8]
    0x2be6b32: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b37: lea    rdi,[rsp+0x138]
    0x2be6b3f: call   1eeb740 <Localization::String::String()@plt>
    0x2be6b44: mov    esi,ebp
    0x2be6b46: mov    rdx,r14
    0x2be6b49: call   1f71080 <GameCore::Rules::Espionage::Instance::GetTimeToComplete(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*)@plt>
    0x2be6b4e: mov    r15d,eax
    0x2be6b51: mov    rdi,r14
    0x2be6b54: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2be6b59: lea    rdi,[rsp+0x10]
    0x2be6b5e: mov    rsi,rax
    0x2be6b61: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2be6b66: lea    rdi,[rsp+0x90]
    0x2be6b6e: lea    r9,[rsp+0x10]
    0x2be6b73: xor    r8d,r8d
    0x2be6b76: mov    rsi,r13
    0x2be6b79: mov    edx,ebp
    0x2be6b7b: mov    rcx,r14
    0x2be6b7e: call   1e25210 <GameCore::Rules::Espionage::Instance::GetResultsArray(GameCore::UnitOperationTypes, GameCore::Unit::Instance const*, GameCore::Unit::Instance const*, GameCore::PlotCoord const&)@plt>
    0x2be6b83: lea    rsi,[rip+0x386a06]        # 2f6d590 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x90>
    0x2be6b8a: lea    rdi,[rsp+0x10]
    0x2be6b8f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6b94: lea    rdi,[rsp+0xb8]
    0x2be6b9c: lea    rsi,[rsp+0x10]
    0x2be6ba1: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6ba6: lea    rdi,[rsp+0x10]
    0x2be6bab: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6bb0: mov    rdi,r12
    0x2be6bb3: call   1ee2310 <GameCore::Definition::UnitOperation::GetDescription() const@plt>
    0x2be6bb8: lea    rdi,[rsp+0xa38]
    0x2be6bc0: mov    rsi,rax
    0x2be6bc3: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6bc8: lea    rdi,[rsp+0xb8]
    0x2be6bd0: lea    rsi,[rsp+0xa38]
    0x2be6bd8: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6bdd: lea    rdi,[rsp+0xa38]
    0x2be6be5: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6bea: lea    rdi,[rsp+0xb8]
    0x2be6bf2: mov    esi,r15d
    0x2be6bf5: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6bfa: lea    rsi,[rip+0x3869ac]        # 2f6d5ad <typeinfo name for GameCore::Rules::Era::Shared::Instance+0xad>
    0x2be6c01: lea    rdi,[rsp+0x10]
    0x2be6c06: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6c0b: lea    rdi,[rsp+0x438]
    0x2be6c13: lea    rsi,[rsp+0x10]
    0x2be6c18: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6c1d: lea    rdi,[rsp+0x10]
    0x2be6c22: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6c27: lea    rdi,[rsp+0x9b8]
    0x2be6c2f: mov    rsi,QWORD PTR [rsp+0xb0]
    0x2be6c37: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6c3c: lea    rdi,[rsp+0x438]
    0x2be6c44: lea    rsi,[rsp+0x9b8]
    0x2be6c4c: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6c51: lea    rdi,[rsp+0x9b8]
    0x2be6c59: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6c5e: lea    rsi,[rip+0x386966]        # 2f6d5cb <typeinfo name for GameCore::Rules::Era::Shared::Instance+0xcb>
    0x2be6c65: lea    rdi,[rsp+0x10]
    0x2be6c6a: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6c6f: lea    rdi,[rsp+0x4b8]
    0x2be6c77: lea    rsi,[rsp+0x10]
    0x2be6c7c: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6c81: lea    rdi,[rsp+0x10]
    0x2be6c86: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6c8b: lea    rdi,[rsp+0x90]
    0x2be6c93: mov    esi,0x5
    0x2be6c98: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6c9d: imul   ebx,DWORD PTR [rax],0x64
    0x2be6ca0: lea    rsi,[rip+0x386944]        # 2f6d5eb <typeinfo name for GameCore::Rules::Era::Shared::Instance+0xeb>
    0x2be6ca7: lea    rdi,[rsp+0x10]
    0x2be6cac: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6cb1: lea    rdi,[rsp+0x3b8]
    0x2be6cb9: lea    rsi,[rsp+0x10]
    0x2be6cbe: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6cc3: add    ebx,0x6c
    0x2be6cc6: movsxd rax,ebx
    0x2be6cc9: imul   rbx,rax,0x4bda12f7
    0x2be6cd0: mov    rax,rbx
    0x2be6cd3: shr    rax,0x3f
    0x2be6cd7: sar    rbx,0x26
    0x2be6cdb: add    ebx,eax
    0x2be6cdd: lea    rdi,[rsp+0x10]
    0x2be6ce2: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6ce7: lea    rdi,[rsp+0x3b8]
    0x2be6cef: mov    esi,ebx
    0x2be6cf1: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6cf6: lea    rdi,[rsp+0x90]
    0x2be6cfe: mov    esi,0x4
    0x2be6d03: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6d08: imul   ebx,DWORD PTR [rax],0x64
    0x2be6d0b: lea    rsi,[rip+0x3868ef]        # 2f6d601 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x101>
    0x2be6d12: lea    rdi,[rsp+0x10]
    0x2be6d17: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6d1c: lea    rdi,[rsp+0x338]
    0x2be6d24: lea    rsi,[rsp+0x10]
    0x2be6d29: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6d2e: add    ebx,0x6c
    0x2be6d31: movsxd rax,ebx
    0x2be6d34: imul   rbx,rax,0x4bda12f7
    0x2be6d3b: mov    rax,rbx
    0x2be6d3e: shr    rax,0x3f
    0x2be6d42: sar    rbx,0x26
    0x2be6d46: add    ebx,eax
    0x2be6d48: lea    rdi,[rsp+0x10]
    0x2be6d4d: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6d52: lea    rdi,[rsp+0x338]
    0x2be6d5a: mov    esi,ebx
    0x2be6d5c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6d61: lea    rdi,[rsp+0x90]
    0x2be6d69: mov    esi,0x3
    0x2be6d6e: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6d73: imul   ebx,DWORD PTR [rax],0x64
    0x2be6d76: lea    rsi,[rip+0x3868a1]        # 2f6d61e <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x11e>
    0x2be6d7d: lea    rdi,[rsp+0x10]
    0x2be6d82: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6d87: lea    rdi,[rsp+0x2b8]
    0x2be6d8f: lea    rsi,[rsp+0x10]
    0x2be6d94: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6d99: add    ebx,0x6c
    0x2be6d9c: movsxd rax,ebx
    0x2be6d9f: imul   rbx,rax,0x4bda12f7
    0x2be6da6: mov    rax,rbx
    0x2be6da9: shr    rax,0x3f
    0x2be6dad: sar    rbx,0x26
    0x2be6db1: add    ebx,eax
    0x2be6db3: lea    rdi,[rsp+0x10]
    0x2be6db8: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6dbd: lea    rdi,[rsp+0x2b8]
    0x2be6dc5: mov    esi,ebx
    0x2be6dc7: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6dcc: lea    rdi,[rsp+0x90]
    0x2be6dd4: mov    esi,0x2
    0x2be6dd9: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6dde: imul   ebx,DWORD PTR [rax],0x64
    0x2be6de1: lea    rsi,[rip+0x38684c]        # 2f6d634 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x134>
    0x2be6de8: lea    rdi,[rsp+0x10]
    0x2be6ded: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6df2: lea    rdi,[rsp+0x238]
    0x2be6dfa: lea    rsi,[rsp+0x10]
    0x2be6dff: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6e04: add    ebx,0x6c
    0x2be6e07: movsxd rax,ebx
    0x2be6e0a: imul   rbx,rax,0x4bda12f7
    0x2be6e11: mov    rax,rbx
    0x2be6e14: shr    rax,0x3f
    0x2be6e18: sar    rbx,0x26
    0x2be6e1c: add    ebx,eax
    0x2be6e1e: lea    rdi,[rsp+0x10]
    0x2be6e23: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6e28: lea    rdi,[rsp+0x238]
    0x2be6e30: mov    esi,ebx
    0x2be6e32: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6e37: lea    rdi,[rsp+0x90]
    0x2be6e3f: mov    esi,0x1
    0x2be6e44: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6e49: imul   ebx,DWORD PTR [rax],0x64
    0x2be6e4c: lea    rsi,[rip+0x3867fe]        # 2f6d651 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x151>
    0x2be6e53: lea    rdi,[rsp+0x10]
    0x2be6e58: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6e5d: lea    rdi,[rsp+0x1b8]
    0x2be6e65: lea    rsi,[rsp+0x10]
    0x2be6e6a: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6e6f: add    ebx,0x6c
    0x2be6e72: movsxd rax,ebx
    0x2be6e75: imul   rbx,rax,0x4bda12f7
    0x2be6e7c: mov    rax,rbx
    0x2be6e7f: shr    rax,0x3f
    0x2be6e83: sar    rbx,0x26
    0x2be6e87: add    ebx,eax
    0x2be6e89: lea    rdi,[rsp+0x10]
    0x2be6e8e: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6e93: lea    rdi,[rsp+0x1b8]
    0x2be6e9b: mov    esi,ebx
    0x2be6e9d: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6ea2: lea    rdi,[rsp+0x90]
    0x2be6eaa: xor    esi,esi
    0x2be6eac: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2be6eb1: imul   ebx,DWORD PTR [rax],0x64
    0x2be6eb4: lea    rsi,[rip+0x3867ad]        # 2f6d668 <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x168>
    0x2be6ebb: lea    rdi,[rsp+0x10]
    0x2be6ec0: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6ec5: lea    rdi,[rsp+0x138]
    0x2be6ecd: lea    rsi,[rsp+0x10]
    0x2be6ed2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6ed7: add    ebx,0x6c
    0x2be6eda: movsxd rax,ebx
    0x2be6edd: imul   rbx,rax,0x4bda12f7
    0x2be6ee4: mov    rax,rbx
    0x2be6ee7: shr    rax,0x3f
    0x2be6eeb: sar    rbx,0x26
    0x2be6eef: add    ebx,eax
    0x2be6ef1: lea    rdi,[rsp+0x10]
    0x2be6ef6: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6efb: lea    rdi,[rsp+0x138]
    0x2be6f03: mov    esi,ebx
    0x2be6f05: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2be6f0a: lea    rsi,[rip+0x38676c]        # 2f6d67d <typeinfo name for GameCore::Rules::Era::Shared::Instance+0x17d>
    0x2be6f11: lea    rdi,[rsp+0x10]
    0x2be6f16: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2be6f1b: lea    rsi,[rsp+0x10]
    0x2be6f20: mov    rdi,QWORD PTR [rsp+0x8]
    0x2be6f25: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2be6f2a: lea    rdi,[rsp+0x10]
    0x2be6f2f: call   1e2f960 <Localization::String::~String()@plt>
    0x2be6f34: lea    rdi,[rsp+0x938]
    0x2be6f3c: lea    rsi,[rsp+0xb8]
    0x2be6f44: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6f49: lea    rsi,[rsp+0x938]
    0x2be6f51: mov    r15,QWORD PTR [rsp+0x8]
    0x2be6f56: mov    rdi,r15
    0x2be6f59: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6f5e: mov    rbx,rax
    0x2be6f61: lea    rdi,[rsp+0x8b8]
    0x2be6f69: lea    rsi,[rsp+0x438]
    0x2be6f71: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6f76: lea    rsi,[rsp+0x8b8]
    0x2be6f7e: mov    rdi,rbx
    0x2be6f81: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6f86: mov    rbx,rax
    0x2be6f89: lea    rdi,[rsp+0x838]
    0x2be6f91: lea    rsi,[rsp+0x4b8]
    0x2be6f99: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6f9e: lea    rsi,[rsp+0x838]
    0x2be6fa6: mov    rdi,rbx
    0x2be6fa9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6fae: mov    rbx,rax
    0x2be6fb1: lea    rdi,[rsp+0x7b8]
    0x2be6fb9: lea    rsi,[rsp+0x3b8]
    0x2be6fc1: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6fc6: lea    rsi,[rsp+0x7b8]
    0x2be6fce: mov    rdi,rbx
    0x2be6fd1: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6fd6: mov    rbx,rax
    0x2be6fd9: lea    rdi,[rsp+0x738]
    0x2be6fe1: lea    rsi,[rsp+0x338]
    0x2be6fe9: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be6fee: lea    rsi,[rsp+0x738]
    0x2be6ff6: mov    rdi,rbx
    0x2be6ff9: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be6ffe: mov    rbx,rax
    0x2be7001: lea    rdi,[rsp+0x6b8]
    0x2be7009: lea    rsi,[rsp+0x2b8]
    0x2be7011: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be7016: lea    rsi,[rsp+0x6b8]
    0x2be701e: mov    rdi,rbx
    0x2be7021: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be7026: mov    rbx,rax
    0x2be7029: lea    rdi,[rsp+0x638]
    0x2be7031: lea    rsi,[rsp+0x238]
    0x2be7039: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be703e: lea    rsi,[rsp+0x638]
    0x2be7046: mov    rdi,rbx
    0x2be7049: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be704e: mov    rbx,rax
    0x2be7051: lea    rdi,[rsp+0x5b8]
    0x2be7059: lea    rsi,[rsp+0x1b8]
    0x2be7061: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be7066: lea    rsi,[rsp+0x5b8]
    0x2be706e: mov    rdi,rbx
    0x2be7071: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be7076: mov    rbx,rax
    0x2be7079: lea    rdi,[rsp+0x538]
    0x2be7081: lea    rsi,[rsp+0x138]
    0x2be7089: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2be708e: lea    rsi,[rsp+0x538]
    0x2be7096: mov    rdi,rbx
    0x2be7099: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2be709e: lea    rdi,[rsp+0x538]
    0x2be70a6: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70ab: lea    rdi,[rsp+0x5b8]
    0x2be70b3: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70b8: lea    rdi,[rsp+0x638]
    0x2be70c0: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70c5: lea    rdi,[rsp+0x6b8]
    0x2be70cd: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70d2: lea    rdi,[rsp+0x738]
    0x2be70da: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70df: lea    rdi,[rsp+0x7b8]
    0x2be70e7: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70ec: lea    rdi,[rsp+0x838]
    0x2be70f4: call   1e2f960 <Localization::String::~String()@plt>
    0x2be70f9: lea    rdi,[rsp+0x8b8]
    0x2be7101: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7106: lea    rdi,[rsp+0x938]
    0x2be710e: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7113: lea    rdi,[rsp+0x90]
    0x2be711b: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2be7120: lea    rdi,[rsp+0x138]
    0x2be7128: call   1e2f960 <Localization::String::~String()@plt>
    0x2be712d: lea    rdi,[rsp+0x1b8]
    0x2be7135: call   1e2f960 <Localization::String::~String()@plt>
    0x2be713a: lea    rdi,[rsp+0x238]
    0x2be7142: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7147: lea    rdi,[rsp+0x2b8]
    0x2be714f: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7154: lea    rdi,[rsp+0x338]
    0x2be715c: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7161: lea    rdi,[rsp+0x3b8]
    0x2be7169: call   1e2f960 <Localization::String::~String()@plt>
    0x2be716e: lea    rdi,[rsp+0x4b8]
    0x2be7176: call   1e2f960 <Localization::String::~String()@plt>
    0x2be717b: lea    rdi,[rsp+0x438]
    0x2be7183: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7188: lea    rdi,[rsp+0xb8]
    0x2be7190: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7195: mov    rax,r15
    0x2be7198: add    rsp,0xab8
    0x2be719f: pop    rbx
    0x2be71a0: pop    r12
    0x2be71a2: pop    r13
    0x2be71a4: pop    r14
    0x2be71a6: pop    r15
    0x2be71a8: pop    rbp
    0x2be71a9: ret
    0x2be71aa: mov    r14,rax
    0x2be71ad: lea    rdi,[rsp+0x538]
    0x2be71b5: call   1e2f960 <Localization::String::~String()@plt>
    0x2be71ba: jmp    2be7290
    0x2be71bf: jmp    2be721e
    0x2be71c1: jmp    2be7322
    0x2be71c6: jmp    2be721e
    0x2be71c8: jmp    2be7322
    0x2be71cd: jmp    2be721e
    0x2be71cf: jmp    2be7322
    0x2be71d4: jmp    2be721e
    0x2be71d6: jmp    2be7322
    0x2be71db: jmp    2be721e
    0x2be71dd: jmp    2be7322
    0x2be71e2: jmp    2be721e
    0x2be71e4: jmp    2be7322
    0x2be71e9: jmp    2be721e
    0x2be71eb: jmp    2be7322
    0x2be71f0: jmp    2be721e
    0x2be71f2: jmp    2be7322
    0x2be71f7: mov    r14,rax
    0x2be71fa: lea    rdi,[rsp+0x9b8]
    0x2be7202: jmp    2be7302
    0x2be7207: jmp    2be721e
    0x2be7209: jmp    2be7322
    0x2be720e: mov    r14,rax
    0x2be7211: lea    rdi,[rsp+0xa38]
    0x2be7219: jmp    2be7302
    0x2be721e: mov    r14,rax
    0x2be7221: lea    rdi,[rsp+0x10]
    0x2be7226: jmp    2be7302
    0x2be722b: jmp    2be7322
    0x2be7230: mov    r14,rax
    0x2be7233: jmp    2be7332
    0x2be7238: mov    r14,rax
    0x2be723b: jmp    2be733f
    0x2be7240: mov    r14,rax
    0x2be7243: jmp    2be734c
    0x2be7248: mov    r14,rax
    0x2be724b: jmp    2be7359
    0x2be7250: mov    r14,rax
    0x2be7253: jmp    2be7366
    0x2be7258: mov    r14,rax
    0x2be725b: jmp    2be7373
    0x2be7260: mov    r14,rax
    0x2be7263: jmp    2be7380
    0x2be7268: mov    r14,rax
    0x2be726b: jmp    2be738d
    0x2be7270: mov    r14,rax
    0x2be7273: jmp    2be739a
    0x2be7278: mov    r14,rax
    0x2be727b: jmp    2be73a7
    0x2be7280: mov    QWORD PTR [rsp+0x8],r15
    0x2be7285: mov    r14,rax
    0x2be7288: jmp    2be73a7
    0x2be728d: mov    r14,rax
    0x2be7290: lea    rdi,[rsp+0x5b8]
    0x2be7298: call   1e2f960 <Localization::String::~String()@plt>
    0x2be729d: jmp    2be72a2
    0x2be729f: mov    r14,rax
    0x2be72a2: lea    rdi,[rsp+0x638]
    0x2be72aa: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72af: jmp    2be72b4
    0x2be72b1: mov    r14,rax
    0x2be72b4: lea    rdi,[rsp+0x6b8]
    0x2be72bc: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72c1: jmp    2be72c6
    0x2be72c3: mov    r14,rax
    0x2be72c6: lea    rdi,[rsp+0x738]
    0x2be72ce: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72d3: lea    rdi,[rsp+0x7b8]
    0x2be72db: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72e0: lea    rdi,[rsp+0x838]
    0x2be72e8: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72ed: lea    rdi,[rsp+0x8b8]
    0x2be72f5: call   1e2f960 <Localization::String::~String()@plt>
    0x2be72fa: lea    rdi,[rsp+0x938]
    0x2be7302: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7307: jmp    2be7325
    0x2be7309: mov    r14,rax
    0x2be730c: jmp    2be72d3
    0x2be730e: mov    r14,rax
    0x2be7311: jmp    2be72e0
    0x2be7313: mov    r14,rax
    0x2be7316: jmp    2be72ed
    0x2be7318: mov    r14,rax
    0x2be731b: jmp    2be72fa
    0x2be731d: mov    r14,rax
    0x2be7320: jmp    2be7332
    0x2be7322: mov    r14,rax
    0x2be7325: lea    rdi,[rsp+0x90]
    0x2be732d: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2be7332: lea    rdi,[rsp+0x138]
    0x2be733a: call   1e2f960 <Localization::String::~String()@plt>
    0x2be733f: lea    rdi,[rsp+0x1b8]
    0x2be7347: call   1e2f960 <Localization::String::~String()@plt>
    0x2be734c: lea    rdi,[rsp+0x238]
    0x2be7354: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7359: lea    rdi,[rsp+0x2b8]
    0x2be7361: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7366: lea    rdi,[rsp+0x338]
    0x2be736e: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7373: lea    rdi,[rsp+0x3b8]
    0x2be737b: call   1e2f960 <Localization::String::~String()@plt>
    0x2be7380: lea    rdi,[rsp+0x4b8]
    0x2be7388: call   1e2f960 <Localization::String::~String()@plt>
    0x2be738d: lea    rdi,[rsp+0x438]
    0x2be7395: call   1e2f960 <Localization::String::~String()@plt>
    0x2be739a: lea    rdi,[rsp+0xb8]
    0x2be73a2: call   1e2f960 <Localization::String::~String()@plt>
    0x2be73a7: mov    rdi,QWORD PTR [rsp+0x8]
    0x2be73ac: call   1e2f960 <Localization::String::~String()@plt>
    0x2be73b1: mov    rdi,r14
    0x2be73b4: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2be6a80);
}

// XP2 pending 0x2bea4f0
Instance::~Instance() {
    /* XP2 assembly
    0x2bea4f0: push   rbx
    0x2bea4f1: mov    rbx,rdi
    0x2bea4f4: call   1ef9c30 <GameCore::Interfaces::ICore::~ICore()@plt>
    0x2bea4f9: mov    rdi,rbx
    0x2bea4fc: pop    rbx
    0x2bea4fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2bea4f0);
}

} // namespace xp2::GameCore::Rules::Espionage
