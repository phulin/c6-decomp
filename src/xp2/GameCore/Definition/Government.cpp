#include "xp2/GameCore/Definition/Government.hpp"

namespace xp2::GameCore::Definition {

// XP2 pending 0x21fa980
void Government::SetAccumulatedBonusDesc(const char * accumulatedBonusDesc) {
    /* XP2 assembly
    0x21fa980: add    rdi,0x30
    0x21fa984: test   rsi,rsi
    0x21fa987: je     21fa98e
    0x21fa989: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa98e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fa980);
}

// XP2 pending 0x21fa9a0
void Government::SetAccumulatedBonusShortDesc(const char * accumulatedBonusShortDesc) {
    /* XP2 assembly
    0x21fa9a0: add    rdi,0x38
    0x21fa9a4: test   rsi,rsi
    0x21fa9a7: je     21fa9ae
    0x21fa9a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa9ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fa9a0);
}

// XP2 pending 0x21fa9c0
void Government::SetBonusType(const char * bonusType) {
    /* XP2 assembly
    0x21fa9c0: add    rdi,0x40
    0x21fa9c4: test   rsi,rsi
    0x21fa9c7: je     21fa9ce
    0x21fa9c9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa9ce: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21fa9c0);
}

// XP2 pending 0x21fa9e0
void Government::SetGovernmentType(const char * governmentType) {
    /* XP2 assembly
    0x21fa9e0: push   r14
    0x21fa9e2: push   rbx
    0x21fa9e3: push   rax
    0x21fa9e4: mov    rbx,rsi
    0x21fa9e7: mov    r14,rdi
    0x21fa9ea: lea    rdi,[r14+0x48]
    0x21fa9ee: test   rbx,rbx
    0x21fa9f1: je     21faa05
    0x21fa9f3: mov    rsi,rbx
    0x21fa9f6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21fa9fb: mov    rdi,rbx
    0x21fa9fe: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21faa03: jmp    21faa0c
    0x21faa05: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21faa0a: xor    eax,eax
    0x21faa0c: mov    DWORD PTR [r14+0x18],eax
    0x21faa10: add    rsp,0x8
    0x21faa14: pop    rbx
    0x21faa15: pop    r14
    0x21faa17: ret
    */
    xp2::unimplemented(0x21fa9e0);
}

// XP2 pending 0x21faa20
void Government::SetInherentBonusDesc(const char * inherentBonusDesc) {
    /* XP2 assembly
    0x21faa20: add    rdi,0x50
    0x21faa24: test   rsi,rsi
    0x21faa27: je     21faa2e
    0x21faa29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21faa2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21faa20);
}

// XP2 pending 0x21faa40
void Government::SetName(const char * name) {
    /* XP2 assembly
    0x21faa40: add    rdi,0x58
    0x21faa44: test   rsi,rsi
    0x21faa47: je     21faa4e
    0x21faa49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21faa4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    xp2::unimplemented(0x21faa40);
}

// XP2 pending 0x21faa60
void Government::SetPolicyToUnlock(const char * policyToUnlock) {
    /* XP2 assembly
    0x21faa60: push   r14
    0x21faa62: push   rbx
    0x21faa63: push   rax
    0x21faa64: mov    rbx,rdi
    0x21faa67: test   rsi,rsi
    0x21faa6a: je     21faa96
    0x21faa6c: mov    r14,rsp
    0x21faa6f: mov    rdi,r14
    0x21faa72: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21faa77: add    rbx,0x60
    0x21faa7b: mov    rdi,rbx
    0x21faa7e: mov    rsi,r14
    0x21faa81: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21faa86: mov    rdi,rsp
    0x21faa89: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21faa8e: add    rsp,0x8
    0x21faa92: pop    rbx
    0x21faa93: pop    r14
    0x21faa95: ret
    0x21faa96: add    rbx,0x60
    0x21faa9a: mov    rdi,rbx
    0x21faa9d: add    rsp,0x8
    0x21faaa1: pop    rbx
    0x21faaa2: pop    r14
    0x21faaa4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21faaa9: mov    rbx,rax
    0x21faaac: mov    rdi,rsp
    0x21faaaf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21faab4: mov    rdi,rbx
    0x21faab7: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21faa60);
}

// XP2 pending 0x21faac0
void Government::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x21faac0: push   r14
    0x21faac2: push   rbx
    0x21faac3: push   rax
    0x21faac4: mov    rbx,rdi
    0x21faac7: test   rsi,rsi
    0x21faaca: je     21faaf6
    0x21faacc: mov    r14,rsp
    0x21faacf: mov    rdi,r14
    0x21faad2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21faad7: add    rbx,0x70
    0x21faadb: mov    rdi,rbx
    0x21faade: mov    rsi,r14
    0x21faae1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21faae6: mov    rdi,rsp
    0x21faae9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21faaee: add    rsp,0x8
    0x21faaf2: pop    rbx
    0x21faaf3: pop    r14
    0x21faaf5: ret
    0x21faaf6: add    rbx,0x70
    0x21faafa: mov    rdi,rbx
    0x21faafd: add    rsp,0x8
    0x21fab01: pop    rbx
    0x21fab02: pop    r14
    0x21fab04: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fab09: mov    rbx,rax
    0x21fab0c: mov    rdi,rsp
    0x21fab0f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fab14: mov    rdi,rbx
    0x21fab17: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21faac0);
}

// XP2 pending 0x21fab20
void Government::SetTier(const char * tier) {
    /* XP2 assembly
    0x21fab20: push   r14
    0x21fab22: push   rbx
    0x21fab23: push   rax
    0x21fab24: mov    rbx,rdi
    0x21fab27: test   rsi,rsi
    0x21fab2a: je     21fab56
    0x21fab2c: mov    r14,rsp
    0x21fab2f: mov    rdi,r14
    0x21fab32: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21fab37: sub    rbx,0xffffffffffffff80
    0x21fab3b: mov    rdi,rbx
    0x21fab3e: mov    rsi,r14
    0x21fab41: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21fab46: mov    rdi,rsp
    0x21fab49: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fab4e: add    rsp,0x8
    0x21fab52: pop    rbx
    0x21fab53: pop    r14
    0x21fab55: ret
    0x21fab56: sub    rbx,0xffffffffffffff80
    0x21fab5a: mov    rdi,rbx
    0x21fab5d: add    rsp,0x8
    0x21fab61: pop    rbx
    0x21fab62: pop    r14
    0x21fab64: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21fab69: mov    rbx,rax
    0x21fab6c: mov    rdi,rsp
    0x21fab6f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21fab74: mov    rdi,rbx
    0x21fab77: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x21fab20);
}

// XP2 pending 0x2235cf0
Government::Government() {
    /* XP2 assembly
    0x2235cf0: push   rbp
    0x2235cf1: push   r15
    0x2235cf3: push   r14
    0x2235cf5: push   r13
    0x2235cf7: push   r12
    0x2235cf9: push   rbx
    0x2235cfa: sub    rsp,0x28
    0x2235cfe: mov    rbx,rdi
    0x2235d01: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2235d06: mov    rax,QWORD PTR [rip+0x18df643]        # 3b15350 <vtable for GameCore::Definition::Government+0xf0128>
    0x2235d0d: add    rax,0x10
    0x2235d11: mov    QWORD PTR [rbx],rax
    0x2235d14: lea    r14,[rbx+0x30]
    0x2235d18: mov    rdi,r14
    0x2235d1b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d20: lea    rbp,[rbx+0x38]
    0x2235d24: mov    rdi,rbp
    0x2235d27: mov    QWORD PTR [rsp+0x20],r14
    0x2235d2c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d31: lea    r15,[rbx+0x40]
    0x2235d35: mov    rdi,r15
    0x2235d38: mov    QWORD PTR [rsp+0x18],rbp
    0x2235d3d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d42: lea    r13,[rbx+0x48]
    0x2235d46: mov    rdi,r13
    0x2235d49: mov    QWORD PTR [rsp+0x10],r15
    0x2235d4e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d53: lea    rbp,[rbx+0x50]
    0x2235d57: mov    rdi,rbp
    0x2235d5a: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d5f: lea    r14,[rbx+0x58]
    0x2235d63: mov    rdi,r14
    0x2235d66: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2235d6b: lea    r15,[rbx+0x60]
    0x2235d6f: mov    rdi,r15
    0x2235d72: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235d77: lea    r12,[rbx+0x70]
    0x2235d7b: mov    rdi,r12
    0x2235d7e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235d83: mov    rdi,rbx
    0x2235d86: sub    rdi,0xffffffffffffff80
    0x2235d8a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2235d8f: lea    rdi,[rbx+0x90]
    0x2235d96: call   1f8d4a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::DefinitionReferenceCollection()@plt>
    0x2235d9b: add    rbx,0xb8
    0x2235da2: mov    rdi,rbx
    0x2235da5: add    rsp,0x28
    0x2235da9: pop    rbx
    0x2235daa: pop    r12
    0x2235dac: pop    r13
    0x2235dae: pop    r14
    0x2235db0: pop    r15
    0x2235db2: pop    rbp
    0x2235db3: jmp    1f12270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::DefinitionReferenceCollection()@plt>
    0x2235db8: mov    QWORD PTR [rsp+0x8],rax
    0x2235dbd: mov    rdi,r12
    0x2235dc0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2235dc5: jmp    2235dcc
    0x2235dc7: mov    QWORD PTR [rsp+0x8],rax
    0x2235dcc: mov    rdi,r15
    0x2235dcf: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2235dd4: jmp    2235ddb
    0x2235dd6: mov    QWORD PTR [rsp+0x8],rax
    0x2235ddb: mov    rdi,r14
    0x2235dde: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235de3: jmp    2235dea
    0x2235de5: mov    QWORD PTR [rsp+0x8],rax
    0x2235dea: mov    rdi,rbp
    0x2235ded: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235df2: jmp    2235df9
    0x2235df4: mov    QWORD PTR [rsp+0x8],rax
    0x2235df9: mov    rdi,r13
    0x2235dfc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235e01: mov    rdi,QWORD PTR [rsp+0x10]
    0x2235e06: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235e0b: mov    rdi,QWORD PTR [rsp+0x18]
    0x2235e10: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235e15: mov    rdi,QWORD PTR [rsp+0x20]
    0x2235e1a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2235e1f: mov    rdi,rbx
    0x2235e22: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2235e27: mov    rdi,QWORD PTR [rsp+0x8]
    0x2235e2c: call   1f76d40 <_Unwind_Resume@plt>
    0x2235e31: mov    QWORD PTR [rsp+0x8],rax
    0x2235e36: jmp    2235e01
    0x2235e38: mov    QWORD PTR [rsp+0x8],rax
    0x2235e3d: jmp    2235e0b
    0x2235e3f: mov    QWORD PTR [rsp+0x8],rax
    0x2235e44: jmp    2235e15
    0x2235e46: mov    QWORD PTR [rsp+0x8],rax
    0x2235e4b: jmp    2235e1f
    */
    xp2::unimplemented(0x2235cf0);
}

// XP2 pending 0x2235e50
void Government::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2235e50: mov    DWORD PTR [rdi+0x10],esi
    0x2235e53: ret
    */
    xp2::unimplemented(0x2235e50);
}

// XP2 pending 0x2235e60
void Government::SetInfluencePointsPerTurn(int32_t influencePointsPerTurn) {
    /* XP2 assembly
    0x2235e60: mov    DWORD PTR [rdi+0x1c],esi
    0x2235e63: ret
    */
    xp2::unimplemented(0x2235e60);
}

// XP2 pending 0x2235e70
void Government::SetInfluencePointsThreshold(int32_t influencePointsThreshold) {
    /* XP2 assembly
    0x2235e70: mov    DWORD PTR [rdi+0x20],esi
    0x2235e73: ret
    */
    xp2::unimplemented(0x2235e70);
}

// XP2 pending 0x2235e80
void Government::SetInfluenceTokensPerThreshold(int32_t influenceTokensPerThreshold) {
    /* XP2 assembly
    0x2235e80: mov    DWORD PTR [rdi+0x24],esi
    0x2235e83: ret
    */
    xp2::unimplemented(0x2235e80);
}

// XP2 pending 0x2235e90
void Government::SetOtherGovernmentIntolerance(int32_t otherGovernmentIntolerance) {
    /* XP2 assembly
    0x2235e90: mov    DWORD PTR [rdi+0x28],esi
    0x2235e93: ret
    */
    xp2::unimplemented(0x2235e90);
}

// XP2 pending 0x227c4d0
// XP2 pending 0x227c560
Government::~Government() {
    /* XP2 assembly
    0x227c4d0: push   rbx
    0x227c4d1: mov    rbx,rdi
    0x227c4d4: mov    rax,QWORD PTR [rip+0x1898e75]        # 3b15350 <vtable for GameCore::Definition::Government+0xf0128>
    0x227c4db: add    rax,0x10
    0x227c4df: mov    QWORD PTR [rbx],rax
    0x227c4e2: lea    rdi,[rbx+0xb8]
    0x227c4e9: call   1faf8f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::~DefinitionReferenceCollection()@plt>
    0x227c4ee: lea    rdi,[rbx+0x90]
    0x227c4f5: call   1f20470 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::~DefinitionReferenceCollection()@plt>
    0x227c4fa: mov    rdi,rbx
    0x227c4fd: sub    rdi,0xffffffffffffff80
    0x227c501: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c506: lea    rdi,[rbx+0x70]
    0x227c50a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c50f: lea    rdi,[rbx+0x60]
    0x227c513: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227c518: lea    rdi,[rbx+0x58]
    0x227c51c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c521: lea    rdi,[rbx+0x50]
    0x227c525: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c52a: lea    rdi,[rbx+0x48]
    0x227c52e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c533: lea    rdi,[rbx+0x40]
    0x227c537: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c53c: lea    rdi,[rbx+0x38]
    0x227c540: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c545: lea    rdi,[rbx+0x30]
    0x227c549: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227c54e: mov    rdi,rbx
    0x227c551: pop    rbx
    0x227c552: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227c560: push   rbx
    0x227c561: mov    rbx,rdi
    0x227c564: call   1e1b190 <GameCore::Definition::Government::~Government()@plt>
    0x227c569: mov    rdi,rbx
    0x227c56c: pop    rbx
    0x227c56d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x227c4d0);
}

// XP2 pending 0x22884e0
int32_t Government::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22884e0: mov    eax,DWORD PTR [rdi+0x10]
    0x22884e3: ret
    */
    xp2::unimplemented(0x22884e0);
}

// XP2 pending 0x2294ca0
void Government::SetGovernmentSlotsReference(GameCore::Definition::Government_SlotCountReferenceCollection && governmentSlotsReference) {
    /* XP2 assembly
    0x2294ca0: add    rdi,0x90
    0x2294ca7: jmp    1e41c80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government_SlotCount>&&)@plt>
    */
    xp2::unimplemented(0x2294ca0);
}

// XP2 pending 0x2294d60
void Government::SetPolicyToUnlockReference(const GameCore::Definition::Policy * policyToUnlockReference) {
    /* XP2 assembly
    0x2294d60: mov    QWORD PTR [rdi+0xa8],rsi
    0x2294d67: ret
    */
    xp2::unimplemented(0x2294d60);
}

// XP2 pending 0x2294d90
void Government::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2294d90: mov    QWORD PTR [rdi+0xb0],rsi
    0x2294d97: ret
    */
    xp2::unimplemented(0x2294d90);
}

// XP2 pending 0x2294dc0
void Government::SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    /* XP2 assembly
    0x2294dc0: add    rdi,0xb8
    0x2294dc7: jmp    1ed1bb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>&&)@plt>
    */
    xp2::unimplemented(0x2294dc0);
}

// XP2 pending 0x22d14d0
void Government::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22d14d0: mov    DWORD PTR [rdi+0x14],esi
    0x22d14d3: ret
    */
    xp2::unimplemented(0x22d14d0);
}

// XP2 pending 0x231c300
void Government::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231c300: push   r14
    0x231c302: push   rbx
    0x231c303: push   rax
    0x231c304: mov    r14,rsi
    0x231c307: mov    rbx,rdi
    0x231c30a: call   1f39c40 <GameCore::Definition::Government::GetTypeName() const@plt>
    0x231c30f: mov    rdi,rbx
    0x231c312: mov    rsi,r14
    0x231c315: mov    rdx,rax
    0x231c318: add    rsp,0x8
    0x231c31c: pop    rbx
    0x231c31d: pop    r14
    0x231c31f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    xp2::unimplemented(0x231c300);
}

// XP2 pending 0x2645860
const char * Government::GetName() const {
    /* XP2 assembly
    0x2645860: add    rdi,0x58
    0x2645864: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x2645860);
}

} // namespace xp2::GameCore::Definition
