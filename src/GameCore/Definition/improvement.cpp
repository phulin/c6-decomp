#include "GameCore/Definition/improvement.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21d5e30
const GameCore::Definition::Improvement_TourismReferenceCollection & Improvement::GetTourismCollection() const {
    /* XP2 assembly
    0x21d5e30: lea    rax,[rdi+0x168]
    0x21d5e37: ret
    */
    ::xp2::unimplemented(0x21d5e30);
}

// XP2 pending 0x21ff060
void Improvement::SetDescription(const char * description) {
    /* XP2 assembly
    0x21ff060: push   r14
    0x21ff062: push   rbx
    0x21ff063: push   rax
    0x21ff064: mov    rbx,rdi
    0x21ff067: test   rsi,rsi
    0x21ff06a: je     21ff099
    0x21ff06c: mov    r14,rsp
    0x21ff06f: mov    rdi,r14
    0x21ff072: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff077: add    rbx,0xa8
    0x21ff07e: mov    rdi,rbx
    0x21ff081: mov    rsi,r14
    0x21ff084: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff089: mov    rdi,rsp
    0x21ff08c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff091: add    rsp,0x8
    0x21ff095: pop    rbx
    0x21ff096: pop    r14
    0x21ff098: ret
    0x21ff099: add    rbx,0xa8
    0x21ff0a0: mov    rdi,rbx
    0x21ff0a3: add    rsp,0x8
    0x21ff0a7: pop    rbx
    0x21ff0a8: pop    r14
    0x21ff0aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff0af: mov    rbx,rax
    0x21ff0b2: mov    rdi,rsp
    0x21ff0b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff0ba: mov    rdi,rbx
    0x21ff0bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ff060);
}

// XP2 pending 0x21ff0d0
void Improvement::SetDomain(const char * domain) {
    /* XP2 assembly
    0x21ff0d0: push   r14
    0x21ff0d2: push   rbx
    0x21ff0d3: push   rax
    0x21ff0d4: mov    rbx,rsi
    0x21ff0d7: mov    r14,rdi
    0x21ff0da: sub    rdi,0xffffffffffffff80
    0x21ff0de: test   rbx,rbx
    0x21ff0e1: je     21ff0f5
    0x21ff0e3: mov    rsi,rbx
    0x21ff0e6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff0eb: mov    rdi,rbx
    0x21ff0ee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff0f3: jmp    21ff0fc
    0x21ff0f5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ff0fa: xor    eax,eax
    0x21ff0fc: mov    DWORD PTR [r14+0x18],eax
    0x21ff100: add    rsp,0x8
    0x21ff104: pop    rbx
    0x21ff105: pop    r14
    0x21ff107: ret
    */
    ::xp2::unimplemented(0x21ff0d0);
}

// XP2 pending 0x21ff110
void Improvement::SetIcon(const char * icon) {
    /* XP2 assembly
    0x21ff110: add    rdi,0x88
    0x21ff117: test   rsi,rsi
    0x21ff11a: je     21ff121
    0x21ff11c: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff121: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21ff110);
}

// XP2 pending 0x21ff130
void Improvement::SetImprovementOnRemove(const char * improvementOnRemove) {
    /* XP2 assembly
    0x21ff130: push   r15
    0x21ff132: push   r14
    0x21ff134: push   rbx
    0x21ff135: sub    rsp,0x10
    0x21ff139: mov    rbx,rsi
    0x21ff13c: mov    r14,rdi
    0x21ff13f: test   rbx,rbx
    0x21ff142: je     21ff177
    0x21ff144: lea    r15,[rsp+0x8]
    0x21ff149: mov    rdi,r15
    0x21ff14c: mov    rsi,rbx
    0x21ff14f: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff154: lea    rdi,[r14+0xb8]
    0x21ff15b: mov    rsi,r15
    0x21ff15e: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff163: lea    rdi,[rsp+0x8]
    0x21ff168: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff16d: mov    rdi,rbx
    0x21ff170: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff175: jmp    21ff185
    0x21ff177: lea    rdi,[r14+0xb8]
    0x21ff17e: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff183: xor    eax,eax
    0x21ff185: mov    DWORD PTR [r14+0x24],eax
    0x21ff189: add    rsp,0x10
    0x21ff18d: pop    rbx
    0x21ff18e: pop    r14
    0x21ff190: pop    r15
    0x21ff192: ret
    0x21ff193: mov    rbx,rax
    0x21ff196: lea    rdi,[rsp+0x8]
    0x21ff19b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff1a0: mov    rdi,rbx
    0x21ff1a3: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ff130);
}

// XP2 pending 0x21ff1b0
void Improvement::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x21ff1b0: push   r14
    0x21ff1b2: push   rbx
    0x21ff1b3: push   rax
    0x21ff1b4: mov    rbx,rsi
    0x21ff1b7: mov    r14,rdi
    0x21ff1ba: lea    rdi,[r14+0x90]
    0x21ff1c1: test   rbx,rbx
    0x21ff1c4: je     21ff1d8
    0x21ff1c6: mov    rsi,rbx
    0x21ff1c9: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff1ce: mov    rdi,rbx
    0x21ff1d1: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff1d6: jmp    21ff1df
    0x21ff1d8: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ff1dd: xor    eax,eax
    0x21ff1df: mov    DWORD PTR [r14+0x1c],eax
    0x21ff1e3: add    rsp,0x8
    0x21ff1e7: pop    rbx
    0x21ff1e8: pop    r14
    0x21ff1ea: ret
    */
    ::xp2::unimplemented(0x21ff1b0);
}

// XP2 pending 0x21ff1f0
void Improvement::SetName(const char * name) {
    /* XP2 assembly
    0x21ff1f0: add    rdi,0x98
    0x21ff1f7: test   rsi,rsi
    0x21ff1fa: je     21ff201
    0x21ff1fc: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff201: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21ff1f0);
}

// XP2 pending 0x21ff210
void Improvement::SetPlunderType(const char * plunderType) {
    /* XP2 assembly
    0x21ff210: push   r14
    0x21ff212: push   rbx
    0x21ff213: push   rax
    0x21ff214: mov    rbx,rsi
    0x21ff217: mov    r14,rdi
    0x21ff21a: lea    rdi,[r14+0xa0]
    0x21ff221: test   rbx,rbx
    0x21ff224: je     21ff238
    0x21ff226: mov    rsi,rbx
    0x21ff229: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21ff22e: mov    rdi,rbx
    0x21ff231: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff236: jmp    21ff23f
    0x21ff238: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21ff23d: xor    eax,eax
    0x21ff23f: mov    DWORD PTR [r14+0x20],eax
    0x21ff243: add    rsp,0x8
    0x21ff247: pop    rbx
    0x21ff248: pop    r14
    0x21ff24a: ret
    */
    ::xp2::unimplemented(0x21ff210);
}

// XP2 pending 0x21ff250
void Improvement::SetPrereqCivic(const char * prereqCivic) {
    /* XP2 assembly
    0x21ff250: push   r14
    0x21ff252: push   rbx
    0x21ff253: push   rax
    0x21ff254: mov    rbx,rdi
    0x21ff257: test   rsi,rsi
    0x21ff25a: je     21ff289
    0x21ff25c: mov    r14,rsp
    0x21ff25f: mov    rdi,r14
    0x21ff262: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff267: add    rbx,0xc8
    0x21ff26e: mov    rdi,rbx
    0x21ff271: mov    rsi,r14
    0x21ff274: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff279: mov    rdi,rsp
    0x21ff27c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff281: add    rsp,0x8
    0x21ff285: pop    rbx
    0x21ff286: pop    r14
    0x21ff288: ret
    0x21ff289: add    rbx,0xc8
    0x21ff290: mov    rdi,rbx
    0x21ff293: add    rsp,0x8
    0x21ff297: pop    rbx
    0x21ff298: pop    r14
    0x21ff29a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff29f: mov    rbx,rax
    0x21ff2a2: mov    rdi,rsp
    0x21ff2a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff2aa: mov    rdi,rbx
    0x21ff2ad: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ff250);
}

// XP2 pending 0x21ff2c0
void Improvement::SetPrereqTech(const char * prereqTech) {
    /* XP2 assembly
    0x21ff2c0: push   r14
    0x21ff2c2: push   rbx
    0x21ff2c3: push   rax
    0x21ff2c4: mov    rbx,rdi
    0x21ff2c7: test   rsi,rsi
    0x21ff2ca: je     21ff2f9
    0x21ff2cc: mov    r14,rsp
    0x21ff2cf: mov    rdi,r14
    0x21ff2d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff2d7: add    rbx,0xd8
    0x21ff2de: mov    rdi,rbx
    0x21ff2e1: mov    rsi,r14
    0x21ff2e4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff2e9: mov    rdi,rsp
    0x21ff2ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff2f1: add    rsp,0x8
    0x21ff2f5: pop    rbx
    0x21ff2f6: pop    r14
    0x21ff2f8: ret
    0x21ff2f9: add    rbx,0xd8
    0x21ff300: mov    rdi,rbx
    0x21ff303: add    rsp,0x8
    0x21ff307: pop    rbx
    0x21ff308: pop    r14
    0x21ff30a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff30f: mov    rbx,rax
    0x21ff312: mov    rdi,rsp
    0x21ff315: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff31a: mov    rdi,rbx
    0x21ff31d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ff2c0);
}

// XP2 pending 0x21ff330
void Improvement::SetTraitType(const char * traitType) {
    /* XP2 assembly
    0x21ff330: push   r14
    0x21ff332: push   rbx
    0x21ff333: push   rax
    0x21ff334: mov    rbx,rdi
    0x21ff337: test   rsi,rsi
    0x21ff33a: je     21ff369
    0x21ff33c: mov    r14,rsp
    0x21ff33f: mov    rdi,r14
    0x21ff342: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff347: add    rbx,0xe8
    0x21ff34e: mov    rdi,rbx
    0x21ff351: mov    rsi,r14
    0x21ff354: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff359: mov    rdi,rsp
    0x21ff35c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff361: add    rsp,0x8
    0x21ff365: pop    rbx
    0x21ff366: pop    r14
    0x21ff368: ret
    0x21ff369: add    rbx,0xe8
    0x21ff370: mov    rdi,rbx
    0x21ff373: add    rsp,0x8
    0x21ff377: pop    rbx
    0x21ff378: pop    r14
    0x21ff37a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff37f: mov    rbx,rax
    0x21ff382: mov    rdi,rsp
    0x21ff385: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff38a: mov    rdi,rbx
    0x21ff38d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ff330);
}

// XP2 pending 0x21ff3a0
void Improvement::SetYieldFromAppeal(const char * yieldFromAppeal) {
    /* XP2 assembly
    0x21ff3a0: push   r15
    0x21ff3a2: push   r14
    0x21ff3a4: push   rbx
    0x21ff3a5: sub    rsp,0x10
    0x21ff3a9: mov    rbx,rsi
    0x21ff3ac: mov    r14,rdi
    0x21ff3af: test   rbx,rbx
    0x21ff3b2: je     21ff3e7
    0x21ff3b4: lea    r15,[rsp+0x8]
    0x21ff3b9: mov    rdi,r15
    0x21ff3bc: mov    rsi,rbx
    0x21ff3bf: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ff3c4: lea    rdi,[r14+0xf8]
    0x21ff3cb: mov    rsi,r15
    0x21ff3ce: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ff3d3: lea    rdi,[rsp+0x8]
    0x21ff3d8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff3dd: mov    rdi,rbx
    0x21ff3e0: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21ff3e5: jmp    21ff3f5
    0x21ff3e7: lea    rdi,[r14+0xf8]
    0x21ff3ee: call   1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ff3f3: xor    eax,eax
    0x21ff3f5: mov    DWORD PTR [r14+0x28],eax
    0x21ff3f9: add    rsp,0x10
    0x21ff3fd: pop    rbx
    0x21ff3fe: pop    r14
    0x21ff400: pop    r15
    0x21ff402: ret
    0x21ff403: mov    rbx,rax
    0x21ff406: lea    rdi,[rsp+0x8]
    0x21ff40b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ff410: mov    rdi,rbx
    0x21ff413: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21ff3a0);
}

// XP2 pending 0x223a0a0
void Improvement::Construct() {
    /* XP2 assembly
    0x223a0a0: push   rbp
    0x223a0a1: push   r15
    0x223a0a3: push   r14
    0x223a0a5: push   r13
    0x223a0a7: push   r12
    0x223a0a9: push   rbx
    0x223a0aa: sub    rsp,0x38
    0x223a0ae: mov    rbx,rdi
    0x223a0b1: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223a0b6: mov    rax,QWORD PTR [rip+0x18cc2db]        # 3b06398 <vtable for GameCore::Definition::Improvement+0xe09b0>
    0x223a0bd: add    rax,0x10
    0x223a0c1: mov    QWORD PTR [rbx],rax
    0x223a0c4: lea    rdi,[rbx+0x64]
    0x223a0c8: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223a0cd: lea    rdi,[rbx+0x6c]
    0x223a0d1: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223a0d6: lea    rdi,[rbx+0x74]
    0x223a0da: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223a0df: mov    rbp,rbx
    0x223a0e2: sub    rbp,0xffffffffffffff80
    0x223a0e6: mov    rdi,rbp
    0x223a0e9: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a0ee: mov    QWORD PTR [rsp+0x30],rbp
    0x223a0f3: lea    r15,[rbx+0x88]
    0x223a0fa: mov    rdi,r15
    0x223a0fd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a102: lea    r14,[rbx+0x90]
    0x223a109: mov    rdi,r14
    0x223a10c: mov    QWORD PTR [rsp+0x28],r15
    0x223a111: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a116: lea    r12,[rbx+0x98]
    0x223a11d: mov    rdi,r12
    0x223a120: mov    QWORD PTR [rsp+0x20],r14
    0x223a125: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a12a: lea    rbp,[rbx+0xa0]
    0x223a131: mov    rdi,rbp
    0x223a134: mov    QWORD PTR [rsp+0x18],r12
    0x223a139: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223a13e: mov    QWORD PTR [rsp+0x10],rbp
    0x223a143: lea    rbp,[rbx+0xa8]
    0x223a14a: mov    rdi,rbp
    0x223a14d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a152: mov    QWORD PTR [rsp+0x8],rbp
    0x223a157: lea    r12,[rbx+0xb8]
    0x223a15e: mov    rdi,r12
    0x223a161: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a166: lea    r13,[rbx+0xc8]
    0x223a16d: mov    rdi,r13
    0x223a170: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a175: lea    rbp,[rbx+0xd8]
    0x223a17c: mov    rdi,rbp
    0x223a17f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a184: lea    r15,[rbx+0xe8]
    0x223a18b: mov    rdi,r15
    0x223a18e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a193: lea    rdi,[rbx+0xf8]
    0x223a19a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223a19f: lea    rdi,[rbx+0x110]
    0x223a1a6: call   1f8e7a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::DefinitionReferenceCollection()@plt>
    0x223a1ab: lea    rdi,[rbx+0x128]
    0x223a1b2: call   1f89f40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::DefinitionReferenceCollection()@plt>
    0x223a1b7: lea    rdi,[rbx+0x140]
    0x223a1be: call   1e05270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::DefinitionReferenceCollection()@plt>
    0x223a1c3: lea    rdi,[rbx+0x168]
    0x223a1ca: call   1ea21f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::DefinitionReferenceCollection()@plt>
    0x223a1cf: lea    rdi,[rbx+0x188]
    0x223a1d6: call   1f35970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::DefinitionReferenceCollection()@plt>
    0x223a1db: lea    rdi,[rbx+0x1a0]
    0x223a1e2: call   1e7eb80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::DefinitionReferenceCollection()@plt>
    0x223a1e7: lea    rdi,[rbx+0x1b8]
    0x223a1ee: call   1e3a580 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::DefinitionReferenceCollection()@plt>
    0x223a1f3: lea    rdi,[rbx+0x1d0]
    0x223a1fa: call   1ee2050 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::DefinitionReferenceCollection()@plt>
    0x223a1ff: lea    rdi,[rbx+0x1e8]
    0x223a206: call   1f3e900 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::DefinitionReferenceCollection()@plt>
    0x223a20b: lea    rdi,[rbx+0x200]
    0x223a212: call   1fa5ce0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::DefinitionReferenceCollection()@plt>
    0x223a217: add    rbx,0x218
    0x223a21e: mov    rdi,rbx
    0x223a221: add    rsp,0x38
    0x223a225: pop    rbx
    0x223a226: pop    r12
    0x223a228: pop    r13
    0x223a22a: pop    r14
    0x223a22c: pop    r15
    0x223a22e: pop    rbp
    0x223a22f: jmp    1f15960 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::DefinitionReferenceCollection()@plt>
    0x223a234: mov    r14,rax
    0x223a237: mov    rdi,r15
    0x223a23a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a23f: jmp    223a244
    0x223a241: mov    r14,rax
    0x223a244: mov    rdi,rbp
    0x223a247: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a24c: jmp    223a251
    0x223a24e: mov    r14,rax
    0x223a251: mov    rdi,r13
    0x223a254: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a259: jmp    223a25e
    0x223a25b: mov    r14,rax
    0x223a25e: mov    rdi,r12
    0x223a261: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a266: jmp    223a26b
    0x223a268: mov    r14,rax
    0x223a26b: mov    rdi,QWORD PTR [rsp+0x8]
    0x223a270: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223a275: mov    rdi,QWORD PTR [rsp+0x10]
    0x223a27a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a27f: mov    rdi,QWORD PTR [rsp+0x18]
    0x223a284: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a289: mov    rdi,QWORD PTR [rsp+0x20]
    0x223a28e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a293: mov    rdi,QWORD PTR [rsp+0x28]
    0x223a298: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a29d: mov    rdi,QWORD PTR [rsp+0x30]
    0x223a2a2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223a2a7: mov    rdi,rbx
    0x223a2aa: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223a2af: mov    rdi,r14
    0x223a2b2: call   1f76d40 <_Unwind_Resume@plt>
    0x223a2b7: mov    r14,rax
    0x223a2ba: jmp    223a275
    0x223a2bc: mov    r14,rax
    0x223a2bf: jmp    223a27f
    0x223a2c1: mov    r14,rax
    0x223a2c4: jmp    223a289
    0x223a2c6: mov    r14,rax
    0x223a2c9: jmp    223a293
    0x223a2cb: mov    r14,rax
    0x223a2ce: jmp    223a29d
    0x223a2d0: mov    r14,rax
    0x223a2d3: jmp    223a2a7
    */
    ::xp2::unimplemented(0x223a0a0);
}

// XP2 pending 0x223a2e0
void Improvement::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223a2e0: mov    DWORD PTR [rdi+0x10],esi
    0x223a2e3: ret
    */
    ::xp2::unimplemented(0x223a2e0);
}

// XP2 pending 0x223a2f0
void Improvement::SetIsAdjacentSeaResource(bool adjacentSeaResource) {
    /* XP2 assembly
    0x223a2f0: mov    eax,DWORD PTR [rdi+0x108]
    0x223a2f6: and    eax,0xfffffffe
    0x223a2f9: or     eax,esi
    0x223a2fb: mov    DWORD PTR [rdi+0x108],eax
    0x223a301: ret
    */
    ::xp2::unimplemented(0x223a2f0);
}

// XP2 pending 0x223a310
void Improvement::SetIsAdjacentToLand(bool adjacentToLand) {
    /* XP2 assembly
    0x223a310: mov    eax,DWORD PTR [rdi+0x108]
    0x223a316: and    eax,0xfffffffd
    0x223a319: lea    eax,[rax+rsi*2]
    0x223a31c: mov    DWORD PTR [rdi+0x108],eax
    0x223a322: ret
    */
    ::xp2::unimplemented(0x223a310);
}

// XP2 pending 0x223a330
void Improvement::SetAirSlots(int32_t airSlots) {
    /* XP2 assembly
    0x223a330: mov    DWORD PTR [rdi+0x2c],esi
    0x223a333: ret
    */
    ::xp2::unimplemented(0x223a330);
}

// XP2 pending 0x223a340
void Improvement::SetAppeal(int32_t appeal) {
    /* XP2 assembly
    0x223a340: mov    DWORD PTR [rdi+0x30],esi
    0x223a343: ret
    */
    ::xp2::unimplemented(0x223a340);
}

// XP2 pending 0x223a350
void Improvement::SetIsBarbarianCamp(bool barbarianCamp) {
    /* XP2 assembly
    0x223a350: mov    eax,DWORD PTR [rdi+0x108]
    0x223a356: and    eax,0xfffffffb
    0x223a359: lea    eax,[rax+rsi*4]
    0x223a35c: mov    DWORD PTR [rdi+0x108],eax
    0x223a362: ret
    */
    ::xp2::unimplemented(0x223a350);
}

// XP2 pending 0x223a370
void Improvement::SetIsBuildable(bool buildable) {
    /* XP2 assembly
    0x223a370: mov    eax,DWORD PTR [rdi+0x108]
    0x223a376: and    eax,0xfffffff7
    0x223a379: lea    eax,[rax+rsi*8]
    0x223a37c: mov    DWORD PTR [rdi+0x108],eax
    0x223a382: ret
    */
    ::xp2::unimplemented(0x223a370);
}

// XP2 pending 0x223a390
void Improvement::SetIsBuildInLine(bool buildInLine) {
    /* XP2 assembly
    0x223a390: mov    eax,DWORD PTR [rdi+0x108]
    0x223a396: shl    esi,0x4
    0x223a399: and    eax,0xffffffef
    0x223a39c: or     eax,esi
    0x223a39e: mov    DWORD PTR [rdi+0x108],eax
    0x223a3a4: ret
    */
    ::xp2::unimplemented(0x223a390);
}

// XP2 pending 0x223a3b0
void Improvement::SetIsBuildOnFrontier(bool buildOnFrontier) {
    /* XP2 assembly
    0x223a3b0: mov    eax,DWORD PTR [rdi+0x108]
    0x223a3b6: shl    esi,0x5
    0x223a3b9: and    eax,0xffffffdf
    0x223a3bc: or     eax,esi
    0x223a3be: mov    DWORD PTR [rdi+0x108],eax
    0x223a3c4: ret
    */
    ::xp2::unimplemented(0x223a3b0);
}

// XP2 pending 0x223a3d0
void Improvement::SetIsCanBuildOutsideTerritory(bool canBuildOutsideTerritory) {
    /* XP2 assembly
    0x223a3d0: mov    eax,DWORD PTR [rdi+0x108]
    0x223a3d6: shl    esi,0x6
    0x223a3d9: and    eax,0xffffffbf
    0x223a3dc: or     eax,esi
    0x223a3de: mov    DWORD PTR [rdi+0x108],eax
    0x223a3e4: ret
    */
    ::xp2::unimplemented(0x223a3d0);
}

// XP2 pending 0x223a3f0
void Improvement::SetIsCapturable(bool capturable) {
    /* XP2 assembly
    0x223a3f0: mov    eax,0xffffff7f
    0x223a3f5: and    eax,DWORD PTR [rdi+0x108]
    0x223a3fb: shl    esi,0x7
    0x223a3fe: or     eax,esi
    0x223a400: mov    DWORD PTR [rdi+0x108],eax
    0x223a406: ret
    */
    ::xp2::unimplemented(0x223a3f0);
}

// XP2 pending 0x223a410
void Improvement::SetIsCoast(bool coast) {
    /* XP2 assembly
    0x223a410: mov    eax,0xfffffeff
    0x223a415: and    eax,DWORD PTR [rdi+0x108]
    0x223a41b: shl    esi,0x8
    0x223a41e: or     eax,esi
    0x223a420: mov    DWORD PTR [rdi+0x108],eax
    0x223a426: ret
    */
    ::xp2::unimplemented(0x223a410);
}

// XP2 pending 0x223a430
void Improvement::SetDefenseModifier(int32_t defenseModifier) {
    /* XP2 assembly
    0x223a430: mov    DWORD PTR [rdi+0x34],esi
    0x223a433: ret
    */
    ::xp2::unimplemented(0x223a430);
}

// XP2 pending 0x223a440
void Improvement::SetDispersalGold(int32_t dispersalGold) {
    /* XP2 assembly
    0x223a440: mov    DWORD PTR [rdi+0x38],esi
    0x223a443: ret
    */
    ::xp2::unimplemented(0x223a440);
}

// XP2 pending 0x223a450
void Improvement::SetIsEnforceTerrain(bool enforceTerrain) {
    /* XP2 assembly
    0x223a450: mov    eax,0xfffffdff
    0x223a455: and    eax,DWORD PTR [rdi+0x108]
    0x223a45b: shl    esi,0x9
    0x223a45e: or     eax,esi
    0x223a460: mov    DWORD PTR [rdi+0x108],eax
    0x223a466: ret
    */
    ::xp2::unimplemented(0x223a450);
}

// XP2 pending 0x223a470
void Improvement::SetIsGoody(bool goody) {
    /* XP2 assembly
    0x223a470: mov    eax,0xfffffbff
    0x223a475: and    eax,DWORD PTR [rdi+0x108]
    0x223a47b: shl    esi,0xa
    0x223a47e: or     eax,esi
    0x223a480: mov    DWORD PTR [rdi+0x108],eax
    0x223a486: ret
    */
    ::xp2::unimplemented(0x223a470);
}

// XP2 pending 0x223a490
void Improvement::SetIsGoodyNotify(bool goodyNotify) {
    /* XP2 assembly
    0x223a490: mov    eax,0xfffff7ff
    0x223a495: and    eax,DWORD PTR [rdi+0x108]
    0x223a49b: shl    esi,0xb
    0x223a49e: or     eax,esi
    0x223a4a0: mov    DWORD PTR [rdi+0x108],eax
    0x223a4a6: ret
    */
    ::xp2::unimplemented(0x223a490);
}

// XP2 pending 0x223a4b0
void Improvement::SetGoodyRange(const ::xp2::Type<"GameCore::Optional<int>"> & goodyRange) {
    /* XP2 assembly
    0x223a4b0: add    rdi,0x64
    0x223a4b4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x223a4b0);
}

// XP2 pending 0x223a4c0
void Improvement::SetGrantFortification(int32_t grantFortification) {
    /* XP2 assembly
    0x223a4c0: mov    DWORD PTR [rdi+0x3c],esi
    0x223a4c3: ret
    */
    ::xp2::unimplemented(0x223a4c0);
}

// XP2 pending 0x223a4d0
void Improvement::SetHousing(int32_t housing) {
    /* XP2 assembly
    0x223a4d0: mov    DWORD PTR [rdi+0x40],esi
    0x223a4d3: ret
    */
    ::xp2::unimplemented(0x223a4d0);
}

// XP2 pending 0x223a4e0
void Improvement::SetMinimumAppeal(const ::xp2::Type<"GameCore::Optional<int>"> & minimumAppeal) {
    /* XP2 assembly
    0x223a4e0: add    rdi,0x6c
    0x223a4e4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x223a4e0);
}

// XP2 pending 0x223a4f0
void Improvement::SetMovementChange(int32_t movementChange) {
    /* XP2 assembly
    0x223a4f0: mov    DWORD PTR [rdi+0x44],esi
    0x223a4f3: ret
    */
    ::xp2::unimplemented(0x223a4f0);
}

// XP2 pending 0x223a500
void Improvement::SetIsNoAdjacentSpecialtyDistrict(bool noAdjacentSpecialtyDistrict) {
    /* XP2 assembly
    0x223a500: mov    eax,0xffffefff
    0x223a505: and    eax,DWORD PTR [rdi+0x108]
    0x223a50b: shl    esi,0xc
    0x223a50e: or     eax,esi
    0x223a510: mov    DWORD PTR [rdi+0x108],eax
    0x223a516: ret
    */
    ::xp2::unimplemented(0x223a500);
}

// XP2 pending 0x223a520
void Improvement::SetIsOnePerCity(bool onePerCity) {
    /* XP2 assembly
    0x223a520: mov    eax,0xffffdfff
    0x223a525: and    eax,DWORD PTR [rdi+0x108]
    0x223a52b: shl    esi,0xd
    0x223a52e: or     eax,esi
    0x223a530: mov    DWORD PTR [rdi+0x108],eax
    0x223a536: ret
    */
    ::xp2::unimplemented(0x223a520);
}

// XP2 pending 0x223a540
void Improvement::SetIsOnlyOpenBorders(bool onlyOpenBorders) {
    /* XP2 assembly
    0x223a540: mov    eax,0xffffbfff
    0x223a545: and    eax,DWORD PTR [rdi+0x108]
    0x223a54b: shl    esi,0xe
    0x223a54e: or     eax,esi
    0x223a550: mov    DWORD PTR [rdi+0x108],eax
    0x223a556: ret
    */
    ::xp2::unimplemented(0x223a540);
}

// XP2 pending 0x223a560
void Improvement::SetPlunderAmount(int32_t plunderAmount) {
    /* XP2 assembly
    0x223a560: mov    DWORD PTR [rdi+0x48],esi
    0x223a563: ret
    */
    ::xp2::unimplemented(0x223a560);
}

// XP2 pending 0x223a570
void Improvement::SetReligiousUnitHealRate(int32_t religiousUnitHealRate) {
    /* XP2 assembly
    0x223a570: mov    DWORD PTR [rdi+0x4c],esi
    0x223a573: ret
    */
    ::xp2::unimplemented(0x223a570);
}

// XP2 pending 0x223a580
void Improvement::SetIsRemovable(bool removable) {
    /* XP2 assembly
    0x223a580: mov    eax,0xffff7fff
    0x223a585: and    eax,DWORD PTR [rdi+0x108]
    0x223a58b: shl    esi,0xf
    0x223a58e: or     eax,esi
    0x223a590: mov    DWORD PTR [rdi+0x108],eax
    0x223a596: ret
    */
    ::xp2::unimplemented(0x223a580);
}

// XP2 pending 0x223a5a0
void Improvement::SetIsRemoveOnEntry(bool removeOnEntry) {
    /* XP2 assembly
    0x223a5a0: mov    eax,0xfffeffff
    0x223a5a5: and    eax,DWORD PTR [rdi+0x108]
    0x223a5ab: shl    esi,0x10
    0x223a5ae: or     eax,esi
    0x223a5b0: mov    DWORD PTR [rdi+0x108],eax
    0x223a5b6: ret
    */
    ::xp2::unimplemented(0x223a5a0);
}

// XP2 pending 0x223a5c0
void Improvement::SetIsRequiresAdjacentBonusOrLuxury(bool requiresAdjacentBonusOrLuxury) {
    /* XP2 assembly
    0x223a5c0: mov    eax,0xfffdffff
    0x223a5c5: and    eax,DWORD PTR [rdi+0x108]
    0x223a5cb: shl    esi,0x11
    0x223a5ce: or     eax,esi
    0x223a5d0: mov    DWORD PTR [rdi+0x108],eax
    0x223a5d6: ret
    */
    ::xp2::unimplemented(0x223a5c0);
}

// XP2 pending 0x223a5e0
void Improvement::SetIsRequiresAdjacentLuxury(bool requiresAdjacentLuxury) {
    /* XP2 assembly
    0x223a5e0: mov    eax,0xfffbffff
    0x223a5e5: and    eax,DWORD PTR [rdi+0x108]
    0x223a5eb: shl    esi,0x12
    0x223a5ee: or     eax,esi
    0x223a5f0: mov    DWORD PTR [rdi+0x108],eax
    0x223a5f6: ret
    */
    ::xp2::unimplemented(0x223a5e0);
}

// XP2 pending 0x223a600
void Improvement::SetRequiresRiver(int32_t requiresRiver) {
    /* XP2 assembly
    0x223a600: mov    DWORD PTR [rdi+0x50],esi
    0x223a603: ret
    */
    ::xp2::unimplemented(0x223a600);
}

// XP2 pending 0x223a610
void Improvement::SetIsSameAdjacentValid(bool sameAdjacentValid) {
    /* XP2 assembly
    0x223a610: mov    eax,0xfff7ffff
    0x223a615: and    eax,DWORD PTR [rdi+0x108]
    0x223a61b: shl    esi,0x13
    0x223a61e: or     eax,esi
    0x223a620: mov    DWORD PTR [rdi+0x108],eax
    0x223a626: ret
    */
    ::xp2::unimplemented(0x223a610);
}

// XP2 pending 0x223a630
void Improvement::SetTilesPerGoody(const ::xp2::Type<"GameCore::Optional<int>"> & tilesPerGoody) {
    /* XP2 assembly
    0x223a630: add    rdi,0x74
    0x223a634: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x223a630);
}

// XP2 pending 0x223a640
void Improvement::SetTilesRequired(int32_t tilesRequired) {
    /* XP2 assembly
    0x223a640: mov    DWORD PTR [rdi+0x54],esi
    0x223a643: ret
    */
    ::xp2::unimplemented(0x223a640);
}

// XP2 pending 0x223a650
void Improvement::SetValidAdjacentTerrainAmount(int32_t validAdjacentTerrainAmount) {
    /* XP2 assembly
    0x223a650: mov    DWORD PTR [rdi+0x58],esi
    0x223a653: ret
    */
    ::xp2::unimplemented(0x223a650);
}

// XP2 pending 0x223a660
void Improvement::SetWeaponSlots(int32_t weaponSlots) {
    /* XP2 assembly
    0x223a660: mov    DWORD PTR [rdi+0x5c],esi
    0x223a663: ret
    */
    ::xp2::unimplemented(0x223a660);
}

// XP2 pending 0x223a670
void Improvement::SetIsWorkable(bool workable) {
    /* XP2 assembly
    0x223a670: mov    eax,0xffefffff
    0x223a675: and    eax,DWORD PTR [rdi+0x108]
    0x223a67b: shl    esi,0x14
    0x223a67e: or     eax,esi
    0x223a680: mov    DWORD PTR [rdi+0x108],eax
    0x223a686: ret
    */
    ::xp2::unimplemented(0x223a670);
}

// XP2 pending 0x223a690
void Improvement::SetYieldFromAppealPercent(int32_t yieldFromAppealPercent) {
    /* XP2 assembly
    0x223a690: mov    DWORD PTR [rdi+0x60],esi
    0x223a693: ret
    */
    ::xp2::unimplemented(0x223a690);
}

// XP2 pending 0x227d350
// XP2 pending 0x227d480
void Improvement::Destruct() {
    /* XP2 assembly
    0x227d350: push   rbx
    0x227d351: mov    rbx,rdi
    0x227d354: mov    rax,QWORD PTR [rip+0x188903d]        # 3b06398 <vtable for GameCore::Definition::Improvement+0xe09b0>
    0x227d35b: add    rax,0x10
    0x227d35f: mov    QWORD PTR [rbx],rax
    0x227d362: lea    rdi,[rbx+0x218]
    0x227d369: call   1f334c0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::~DefinitionReferenceCollection()@plt>
    0x227d36e: lea    rdi,[rbx+0x200]
    0x227d375: call   1e5b120 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::~DefinitionReferenceCollection()@plt>
    0x227d37a: lea    rdi,[rbx+0x1e8]
    0x227d381: call   1e18170 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::~DefinitionReferenceCollection()@plt>
    0x227d386: lea    rdi,[rbx+0x1d0]
    0x227d38d: call   1eaf8d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::~DefinitionReferenceCollection()@plt>
    0x227d392: lea    rdi,[rbx+0x1b8]
    0x227d399: call   1ee7f50 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::~DefinitionReferenceCollection()@plt>
    0x227d39e: lea    rdi,[rbx+0x1a0]
    0x227d3a5: call   1e4ef10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::~DefinitionReferenceCollection()@plt>
    0x227d3aa: lea    rdi,[rbx+0x188]
    0x227d3b1: call   1e3a320 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::~DefinitionReferenceCollection()@plt>
    0x227d3b6: lea    rdi,[rbx+0x168]
    0x227d3bd: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x227d3c2: lea    rdi,[rbx+0x140]
    0x227d3c9: call   1fb0500 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::~DefinitionReferenceCollection()@plt>
    0x227d3ce: lea    rdi,[rbx+0x128]
    0x227d3d5: call   1e0ead0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::~DefinitionReferenceCollection()@plt>
    0x227d3da: lea    rdi,[rbx+0x110]
    0x227d3e1: call   1e465f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::~DefinitionReferenceCollection()@plt>
    0x227d3e6: lea    rdi,[rbx+0xf8]
    0x227d3ed: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d3f2: lea    rdi,[rbx+0xe8]
    0x227d3f9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d3fe: lea    rdi,[rbx+0xd8]
    0x227d405: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d40a: lea    rdi,[rbx+0xc8]
    0x227d411: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d416: lea    rdi,[rbx+0xb8]
    0x227d41d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d422: lea    rdi,[rbx+0xa8]
    0x227d429: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227d42e: lea    rdi,[rbx+0xa0]
    0x227d435: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d43a: lea    rdi,[rbx+0x98]
    0x227d441: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d446: lea    rdi,[rbx+0x90]
    0x227d44d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d452: lea    rdi,[rbx+0x88]
    0x227d459: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d45e: mov    rdi,rbx
    0x227d461: sub    rdi,0xffffffffffffff80
    0x227d465: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227d46a: mov    rdi,rbx
    0x227d46d: pop    rbx
    0x227d46e: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227d480: push   rbx
    0x227d481: mov    rbx,rdi
    0x227d484: call   1e6d770 <GameCore::Definition::Improvement::~Improvement()@plt>
    0x227d489: mov    rdi,rbx
    0x227d48c: pop    rbx
    0x227d48d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227d350);
}

// XP2 pending 0x2282070
int32_t Improvement::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2282070: mov    eax,DWORD PTR [rdi+0x10]
    0x2282073: ret
    */
    ::xp2::unimplemented(0x2282070);
}

// XP2 pending 0x2296f70
void Improvement::SetAdjacencyYieldChanges(GameCore::Definition::Improvement_AdjacencyReferenceCollection && adjacencyYieldChanges) {
    /* XP2 assembly
    0x2296f70: add    rdi,0x110
    0x2296f77: jmp    1f661d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Adjacency>&&)@plt>
    */
    ::xp2::unimplemented(0x2296f70);
}

// XP2 pending 0x22972f0
void Improvement::SetBonusYieldChanges(GameCore::Definition::Improvement_BonusYieldChangeReferenceCollection && bonusYieldChanges) {
    /* XP2 assembly
    0x22972f0: add    rdi,0x128
    0x22972f7: jmp    1eff1a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_BonusYieldChange>&&)@plt>
    */
    ::xp2::unimplemented(0x22972f0);
}

// XP2 pending 0x2297670
void Improvement::SetInvalidAdjacentFeature(GameCore::Definition::Improvement_InvalidAdjacentFeatureReferenceCollection && invalidAdjacentFeature) {
    /* XP2 assembly
    0x2297670: add    rdi,0x140
    0x2297677: jmp    1fae080 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_InvalidAdjacentFeature>&&)@plt>
    */
    ::xp2::unimplemented(0x2297670);
}

// XP2 pending 0x2297730
void Improvement::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) {
    /* XP2 assembly
    0x2297730: mov    QWORD PTR [rdi+0x158],rsi
    0x2297737: ret
    */
    ::xp2::unimplemented(0x2297730);
}

// XP2 pending 0x2297760
void Improvement::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) {
    /* XP2 assembly
    0x2297760: mov    QWORD PTR [rdi+0x160],rsi
    0x2297767: ret
    */
    ::xp2::unimplemented(0x2297760);
}

// XP2 pending 0x2297790
void Improvement::SetTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && tourismCollection) {
    /* XP2 assembly
    0x2297790: add    rdi,0x168
    0x2297797: jmp    1f74820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    */
    ::xp2::unimplemented(0x2297790);
}

// XP2 pending 0x22977c0
void Improvement::SetTraitReference(const GameCore::Definition::Trait * traitReference) {
    /* XP2 assembly
    0x22977c0: mov    QWORD PTR [rdi+0x180],rsi
    0x22977c7: ret
    */
    ::xp2::unimplemented(0x22977c0);
}

// XP2 pending 0x2297ab0
void Improvement::SetValidAdjacentResources(GameCore::Definition::Improvement_ValidAdjacentResourceReferenceCollection && validAdjacentResources) {
    /* XP2 assembly
    0x2297ab0: add    rdi,0x188
    0x2297ab7: jmp    1e43a10 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentResource>&&)@plt>
    */
    ::xp2::unimplemented(0x2297ab0);
}

// XP2 pending 0x2297e30
void Improvement::SetValidAdjacentTerrains(GameCore::Definition::Improvement_ValidAdjacentTerrainReferenceCollection && validAdjacentTerrains) {
    /* XP2 assembly
    0x2297e30: add    rdi,0x1a0
    0x2297e37: jmp    1e71770 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidAdjacentTerrain>&&)@plt>
    */
    ::xp2::unimplemented(0x2297e30);
}

// XP2 pending 0x22981b0
void Improvement::SetValidBuildUnits(GameCore::Definition::Improvement_ValidBuildUnitReferenceCollection && validBuildUnits) {
    /* XP2 assembly
    0x22981b0: add    rdi,0x1b8
    0x22981b7: jmp    1e1d550 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidBuildUnit>&&)@plt>
    */
    ::xp2::unimplemented(0x22981b0);
}

// XP2 pending 0x2298270
void Improvement::SetValidFeatures(GameCore::Definition::FeatureReferenceCollection && validFeatures) {
    /* XP2 assembly
    0x2298270: add    rdi,0x1d0
    0x2298277: jmp    1ef0860 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Feature>&&)@plt>
    */
    ::xp2::unimplemented(0x2298270);
}

// XP2 pending 0x2298560
void Improvement::SetValidResources(GameCore::Definition::Improvement_ValidResourceReferenceCollection && validResources) {
    /* XP2 assembly
    0x2298560: add    rdi,0x1e8
    0x2298567: jmp    1ef51a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_ValidResource>&&)@plt>
    */
    ::xp2::unimplemented(0x2298560);
}

// XP2 pending 0x2298620
void Improvement::SetValidTerrains(GameCore::Definition::TerrainReferenceCollection && validTerrains) {
    /* XP2 assembly
    0x2298620: add    rdi,0x200
    0x2298627: jmp    1f3af90 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Terrain>&&)@plt>
    */
    ::xp2::unimplemented(0x2298620);
}

// XP2 pending 0x2298910
void Improvement::SetYieldChanges(GameCore::Definition::Improvement_YieldChangeReferenceCollection && yieldChanges) {
    /* XP2 assembly
    0x2298910: add    rdi,0x218
    0x2298917: jmp    1efc2e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_YieldChange>&&)@plt>
    */
    ::xp2::unimplemented(0x2298910);
}

// XP2 pending 0x22989d0
void Improvement::SetYieldFromAppealReference(const GameCore::Definition::Yield * yieldFromAppealReference) {
    /* XP2 assembly
    0x22989d0: mov    QWORD PTR [rdi+0x230],rsi
    0x22989d7: ret
    */
    ::xp2::unimplemented(0x22989d0);
}

// XP2 pending 0x22dd8a0
void Improvement::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22dd8a0: mov    DWORD PTR [rdi+0x14],esi
    0x22dd8a3: ret
    */
    ::xp2::unimplemented(0x22dd8a0);
}

// XP2 pending 0x231ca30
void Improvement::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ca30: push   r14
    0x231ca32: push   rbx
    0x231ca33: push   rax
    0x231ca34: mov    r14,rsi
    0x231ca37: mov    rbx,rdi
    0x231ca3a: call   1f95a00 <GameCore::Definition::Improvement::GetTypeName() const@plt>
    0x231ca3f: mov    rdi,rbx
    0x231ca42: mov    rsi,r14
    0x231ca45: mov    rdx,rax
    0x231ca48: add    rsp,0x8
    0x231ca4c: pop    rbx
    0x231ca4d: pop    r14
    0x231ca4f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ca30);
}

// XP2 pending 0x281fc20
int32_t Improvement::GetWeaponSlots() const {
    /* XP2 assembly
    0x281fc20: mov    eax,DWORD PTR [rdi+0x5c]
    0x281fc23: ret
    */
    ::xp2::unimplemented(0x281fc20);
}

} // namespace GameCore::Definition
