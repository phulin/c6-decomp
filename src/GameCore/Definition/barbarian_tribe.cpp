#include "GameCore/Definition/barbarian_tribe.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21e9990
void BarbarianTribe::SetCityAttackOperation(const char * cityAttackOperation) {
    /* XP2 assembly
    0x21e9990: add    rdi,0x30
    0x21e9994: test   rsi,rsi
    0x21e9997: je     21e999e
    0x21e9999: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e999e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e9990);
}

// XP2 pending 0x21e99b0
void BarbarianTribe::SetDefenderTag(const char * defenderTag) {
    /* XP2 assembly
    0x21e99b0: add    rdi,0x38
    0x21e99b4: test   rsi,rsi
    0x21e99b7: je     21e99be
    0x21e99b9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e99be: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e99b0);
}

// XP2 pending 0x21e99d0
void BarbarianTribe::SetMeleeTag(const char * meleeTag) {
    /* XP2 assembly
    0x21e99d0: add    rdi,0x40
    0x21e99d4: test   rsi,rsi
    0x21e99d7: je     21e99de
    0x21e99d9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e99de: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e99d0);
}

// XP2 pending 0x21e99f0
void BarbarianTribe::SetName(const char * name) {
    /* XP2 assembly
    0x21e99f0: push   r14
    0x21e99f2: push   rbx
    0x21e99f3: push   rax
    0x21e99f4: mov    rbx,rdi
    0x21e99f7: test   rsi,rsi
    0x21e99fa: je     21e9a26
    0x21e99fc: mov    r14,rsp
    0x21e99ff: mov    rdi,r14
    0x21e9a02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9a07: add    rbx,0x78
    0x21e9a0b: mov    rdi,rbx
    0x21e9a0e: mov    rsi,r14
    0x21e9a11: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9a16: mov    rdi,rsp
    0x21e9a19: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9a1e: add    rsp,0x8
    0x21e9a22: pop    rbx
    0x21e9a23: pop    r14
    0x21e9a25: ret
    0x21e9a26: add    rbx,0x78
    0x21e9a2a: mov    rdi,rbx
    0x21e9a2d: add    rsp,0x8
    0x21e9a31: pop    rbx
    0x21e9a32: pop    r14
    0x21e9a34: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9a39: mov    rbx,rax
    0x21e9a3c: mov    rdi,rsp
    0x21e9a3f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9a44: mov    rdi,rbx
    0x21e9a47: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21e99f0);
}

// XP2 pending 0x21e9a50
void BarbarianTribe::SetRaidingBehaviorTree(const char * raidingBehaviorTree) {
    /* XP2 assembly
    0x21e9a50: add    rdi,0x48
    0x21e9a54: test   rsi,rsi
    0x21e9a57: je     21e9a5e
    0x21e9a59: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9a5e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e9a50);
}

// XP2 pending 0x21e9a70
void BarbarianTribe::SetRangedTag(const char * rangedTag) {
    /* XP2 assembly
    0x21e9a70: add    rdi,0x50
    0x21e9a74: test   rsi,rsi
    0x21e9a77: je     21e9a7e
    0x21e9a79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9a7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e9a70);
}

// XP2 pending 0x21e9a90
void BarbarianTribe::SetRequiredResource(const char * requiredResource) {
    /* XP2 assembly
    0x21e9a90: push   r14
    0x21e9a92: push   rbx
    0x21e9a93: push   rax
    0x21e9a94: mov    rbx,rdi
    0x21e9a97: test   rsi,rsi
    0x21e9a9a: je     21e9ac9
    0x21e9a9c: mov    r14,rsp
    0x21e9a9f: mov    rdi,r14
    0x21e9aa2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9aa7: add    rbx,0x88
    0x21e9aae: mov    rdi,rbx
    0x21e9ab1: mov    rsi,r14
    0x21e9ab4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9ab9: mov    rdi,rsp
    0x21e9abc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9ac1: add    rsp,0x8
    0x21e9ac5: pop    rbx
    0x21e9ac6: pop    r14
    0x21e9ac8: ret
    0x21e9ac9: add    rbx,0x88
    0x21e9ad0: mov    rdi,rbx
    0x21e9ad3: add    rsp,0x8
    0x21e9ad7: pop    rbx
    0x21e9ad8: pop    r14
    0x21e9ada: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9adf: mov    rbx,rax
    0x21e9ae2: mov    rdi,rsp
    0x21e9ae5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9aea: mov    rdi,rbx
    0x21e9aed: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21e9a90);
}

// XP2 pending 0x21e9b00
void BarbarianTribe::SetScoutingBehaviorTree(const char * scoutingBehaviorTree) {
    /* XP2 assembly
    0x21e9b00: add    rdi,0x58
    0x21e9b04: test   rsi,rsi
    0x21e9b07: je     21e9b0e
    0x21e9b09: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9b0e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e9b00);
}

// XP2 pending 0x21e9b20
void BarbarianTribe::SetScoutTag(const char * scoutTag) {
    /* XP2 assembly
    0x21e9b20: add    rdi,0x60
    0x21e9b24: test   rsi,rsi
    0x21e9b27: je     21e9b2e
    0x21e9b29: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9b2e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e9b20);
}

// XP2 pending 0x21e9b40
void BarbarianTribe::SetSiegeTag(const char * siegeTag) {
    /* XP2 assembly
    0x21e9b40: add    rdi,0x68
    0x21e9b44: test   rsi,rsi
    0x21e9b47: je     21e9b4e
    0x21e9b49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9b4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21e9b40);
}

// XP2 pending 0x21e9b60
void BarbarianTribe::SetSupportTag(const char * supportTag) {
    /* XP2 assembly
    0x21e9b60: push   r14
    0x21e9b62: push   rbx
    0x21e9b63: push   rax
    0x21e9b64: mov    rbx,rdi
    0x21e9b67: test   rsi,rsi
    0x21e9b6a: je     21e9b99
    0x21e9b6c: mov    r14,rsp
    0x21e9b6f: mov    rdi,r14
    0x21e9b72: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21e9b77: add    rbx,0x98
    0x21e9b7e: mov    rdi,rbx
    0x21e9b81: mov    rsi,r14
    0x21e9b84: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21e9b89: mov    rdi,rsp
    0x21e9b8c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9b91: add    rsp,0x8
    0x21e9b95: pop    rbx
    0x21e9b96: pop    r14
    0x21e9b98: ret
    0x21e9b99: add    rbx,0x98
    0x21e9ba0: mov    rdi,rbx
    0x21e9ba3: add    rsp,0x8
    0x21e9ba7: pop    rbx
    0x21e9ba8: pop    r14
    0x21e9baa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21e9baf: mov    rbx,rax
    0x21e9bb2: mov    rdi,rsp
    0x21e9bb5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21e9bba: mov    rdi,rbx
    0x21e9bbd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21e9b60);
}

// XP2 pending 0x21e9bd0
void BarbarianTribe::SetTribeType(const char * tribeType) {
    /* XP2 assembly
    0x21e9bd0: push   r14
    0x21e9bd2: push   rbx
    0x21e9bd3: push   rax
    0x21e9bd4: mov    rbx,rsi
    0x21e9bd7: mov    r14,rdi
    0x21e9bda: lea    rdi,[r14+0x70]
    0x21e9bde: test   rbx,rbx
    0x21e9be1: je     21e9bf5
    0x21e9be3: mov    rsi,rbx
    0x21e9be6: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21e9beb: mov    rdi,rbx
    0x21e9bee: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21e9bf3: jmp    21e9bfc
    0x21e9bf5: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21e9bfa: xor    eax,eax
    0x21e9bfc: mov    DWORD PTR [r14+0x18],eax
    0x21e9c00: add    rsp,0x8
    0x21e9c04: pop    rbx
    0x21e9c05: pop    r14
    0x21e9c07: ret
    */
    ::xp2::unimplemented(0x21e9bd0);
}

// XP2 pending 0x2221f40
void BarbarianTribe::Construct() {
    /* XP2 assembly
    0x2221f40: push   rbp
    0x2221f41: push   r15
    0x2221f43: push   r14
    0x2221f45: push   r13
    0x2221f47: push   r12
    0x2221f49: push   rbx
    0x2221f4a: sub    rsp,0x38
    0x2221f4e: mov    rbx,rdi
    0x2221f51: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2221f56: mov    rax,QWORD PTR [rip+0x18f729b]        # 3b191f8 <vtable for GameCore::Definition::BarbarianTribe+0xf5a50>
    0x2221f5d: add    rax,0x10
    0x2221f61: mov    QWORD PTR [rbx],rax
    0x2221f64: lea    rbp,[rbx+0x30]
    0x2221f68: mov    rdi,rbp
    0x2221f6b: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221f70: lea    r15,[rbx+0x38]
    0x2221f74: mov    rdi,r15
    0x2221f77: mov    QWORD PTR [rsp+0x30],rbp
    0x2221f7c: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221f81: lea    r12,[rbx+0x40]
    0x2221f85: mov    rdi,r12
    0x2221f88: mov    QWORD PTR [rsp+0x28],r15
    0x2221f8d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221f92: lea    r14,[rbx+0x48]
    0x2221f96: mov    rdi,r14
    0x2221f99: mov    QWORD PTR [rsp+0x20],r12
    0x2221f9e: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fa3: lea    r13,[rbx+0x50]
    0x2221fa7: mov    rdi,r13
    0x2221faa: mov    QWORD PTR [rsp+0x18],r14
    0x2221faf: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fb4: lea    rbp,[rbx+0x58]
    0x2221fb8: mov    rdi,rbp
    0x2221fbb: mov    QWORD PTR [rsp+0x10],r13
    0x2221fc0: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fc5: mov    QWORD PTR [rsp+0x8],rbp
    0x2221fca: lea    rbp,[rbx+0x60]
    0x2221fce: mov    rdi,rbp
    0x2221fd1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fd6: lea    r12,[rbx+0x68]
    0x2221fda: mov    rdi,r12
    0x2221fdd: mov    QWORD PTR [rsp],rbp
    0x2221fe1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221fe6: lea    r13,[rbx+0x70]
    0x2221fea: mov    rdi,r13
    0x2221fed: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2221ff2: lea    rbp,[rbx+0x78]
    0x2221ff6: mov    rdi,rbp
    0x2221ff9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2221ffe: lea    r14,[rbx+0x88]
    0x2222005: mov    rdi,r14
    0x2222008: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222200d: lea    rdi,[rbx+0x98]
    0x2222014: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2222019: lea    rdi,[rbx+0xb0]
    0x2222020: call   1eb5fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::DefinitionReferenceCollection()@plt>
    0x2222025: add    rbx,0xd0
    0x222202c: mov    rdi,rbx
    0x222202f: add    rsp,0x38
    0x2222033: pop    rbx
    0x2222034: pop    r12
    0x2222036: pop    r13
    0x2222038: pop    r14
    0x222203a: pop    r15
    0x222203c: pop    rbp
    0x222203d: jmp    1e6c470 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::DefinitionReferenceCollection()@plt>
    0x2222042: mov    r15,rax
    0x2222045: mov    rdi,r14
    0x2222048: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222204d: jmp    2222052
    0x222204f: mov    r15,rax
    0x2222052: mov    rdi,rbp
    0x2222055: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222205a: jmp    222205f
    0x222205c: mov    r15,rax
    0x222205f: mov    rdi,r13
    0x2222062: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222067: jmp    222206c
    0x2222069: mov    r15,rax
    0x222206c: mov    rdi,r12
    0x222206f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222074: jmp    2222079
    0x2222076: mov    r15,rax
    0x2222079: mov    rdi,QWORD PTR [rsp]
    0x222207d: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222082: mov    rdi,QWORD PTR [rsp+0x8]
    0x2222087: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222208c: mov    rdi,QWORD PTR [rsp+0x10]
    0x2222091: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2222096: mov    rdi,QWORD PTR [rsp+0x18]
    0x222209b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220a0: mov    rdi,QWORD PTR [rsp+0x20]
    0x22220a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220aa: mov    rdi,QWORD PTR [rsp+0x28]
    0x22220af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220b4: mov    rdi,QWORD PTR [rsp+0x30]
    0x22220b9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22220be: mov    rdi,rbx
    0x22220c1: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x22220c6: mov    rdi,r15
    0x22220c9: call   1f76d40 <_Unwind_Resume@plt>
    0x22220ce: mov    r15,rax
    0x22220d1: jmp    2222082
    0x22220d3: mov    r15,rax
    0x22220d6: jmp    222208c
    0x22220d8: mov    r15,rax
    0x22220db: jmp    2222096
    0x22220dd: mov    r15,rax
    0x22220e0: jmp    22220a0
    0x22220e2: mov    r15,rax
    0x22220e5: jmp    22220aa
    0x22220e7: mov    r15,rax
    0x22220ea: jmp    22220b4
    0x22220ec: mov    r15,rax
    0x22220ef: jmp    22220be
    */
    ::xp2::unimplemented(0x2221f40);
}

// XP2 pending 0x2222100
void BarbarianTribe::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2222100: mov    DWORD PTR [rdi+0x10],esi
    0x2222103: ret
    */
    ::xp2::unimplemented(0x2222100);
}

// XP2 pending 0x2222110
void BarbarianTribe::SetCityAttackBoldness(int32_t cityAttackBoldness) {
    /* XP2 assembly
    0x2222110: mov    DWORD PTR [rdi+0x1c],esi
    0x2222113: ret
    */
    ::xp2::unimplemented(0x2222110);
}

// XP2 pending 0x2222120
void BarbarianTribe::SetIsIsCoastal(bool isCoastal) {
    /* XP2 assembly
    0x2222120: mov    al,BYTE PTR [rdi+0xa8]
    0x2222126: and    al,0xfe
    0x2222128: or     al,sil
    0x222212b: mov    BYTE PTR [rdi+0xa8],al
    0x2222131: ret
    */
    ::xp2::unimplemented(0x2222120);
}

// XP2 pending 0x2222140
void BarbarianTribe::SetPercentRangedUnits(int32_t percentRangedUnits) {
    /* XP2 assembly
    0x2222140: mov    DWORD PTR [rdi+0x20],esi
    0x2222143: ret
    */
    ::xp2::unimplemented(0x2222140);
}

// XP2 pending 0x2222150
void BarbarianTribe::SetRaidingBoldness(int32_t raidingBoldness) {
    /* XP2 assembly
    0x2222150: mov    DWORD PTR [rdi+0x24],esi
    0x2222153: ret
    */
    ::xp2::unimplemented(0x2222150);
}

// XP2 pending 0x2222160
void BarbarianTribe::SetResourceRange(int32_t resourceRange) {
    /* XP2 assembly
    0x2222160: mov    DWORD PTR [rdi+0x28],esi
    0x2222163: ret
    */
    ::xp2::unimplemented(0x2222160);
}

// XP2 pending 0x2222170
void BarbarianTribe::SetTurnsToWarriorSpawn(int32_t turnsToWarriorSpawn) {
    /* XP2 assembly
    0x2222170: mov    DWORD PTR [rdi+0x2c],esi
    0x2222173: ret
    */
    ::xp2::unimplemented(0x2222170);
}

// XP2 pending 0x2278790
// XP2 pending 0x2278840
void BarbarianTribe::Destruct() {
    /* XP2 assembly
    0x2278790: push   rbx
    0x2278791: mov    rbx,rdi
    0x2278794: mov    rax,QWORD PTR [rip+0x18a0a5d]        # 3b191f8 <vtable for GameCore::Definition::BarbarianTribe+0xf5a50>
    0x227879b: add    rax,0x10
    0x227879f: mov    QWORD PTR [rbx],rax
    0x22787a2: lea    rdi,[rbx+0xd0]
    0x22787a9: call   1fa1cc0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::~DefinitionReferenceCollection()@plt>
    0x22787ae: lea    rdi,[rbx+0xb0]
    0x22787b5: call   1f4f480 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::~DefinitionReferenceCollection()@plt>
    0x22787ba: lea    rdi,[rbx+0x98]
    0x22787c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22787c6: lea    rdi,[rbx+0x88]
    0x22787cd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22787d2: lea    rdi,[rbx+0x78]
    0x22787d6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22787db: lea    rdi,[rbx+0x70]
    0x22787df: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787e4: lea    rdi,[rbx+0x68]
    0x22787e8: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787ed: lea    rdi,[rbx+0x60]
    0x22787f1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787f6: lea    rdi,[rbx+0x58]
    0x22787fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22787ff: lea    rdi,[rbx+0x50]
    0x2278803: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278808: lea    rdi,[rbx+0x48]
    0x227880c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278811: lea    rdi,[rbx+0x40]
    0x2278815: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227881a: lea    rdi,[rbx+0x38]
    0x227881e: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278823: lea    rdi,[rbx+0x30]
    0x2278827: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227882c: mov    rdi,rbx
    0x227882f: pop    rbx
    0x2278830: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2278840: push   rbx
    0x2278841: mov    rbx,rdi
    0x2278844: call   1e745c0 <GameCore::Definition::BarbarianTribe::~BarbarianTribe()@plt>
    0x2278849: mov    rdi,rbx
    0x227884c: pop    rbx
    0x227884d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278790);
}

// XP2 pending 0x22833a0
int32_t BarbarianTribe::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22833a0: mov    eax,DWORD PTR [rdi+0x10]
    0x22833a3: ret
    */
    ::xp2::unimplemented(0x22833a0);
}

// XP2 pending 0x2283670
void BarbarianTribe::SetAttackCollection(GameCore::Definition::BarbarianAttackForceReferenceCollection && attackCollection) {
    /* XP2 assembly
    0x2283670: add    rdi,0xb0
    0x2283677: jmp    1ebf370 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianAttackForce>&&)@plt>
    */
    ::xp2::unimplemented(0x2283670);
}

// XP2 pending 0x2283790
void BarbarianTribe::SetRequiredResourceReference(const GameCore::Definition::Resource * requiredResourceReference) {
    /* XP2 assembly
    0x2283790: mov    QWORD PTR [rdi+0xc8],rsi
    0x2283797: ret
    */
    ::xp2::unimplemented(0x2283790);
}

// XP2 pending 0x2283a80
void BarbarianTribe::SetTribeNames(GameCore::Definition::BarbarianTribeNameReferenceCollection && tribeNames) {
    /* XP2 assembly
    0x2283a80: add    rdi,0xd0
    0x2283a87: jmp    1fa5890 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BarbarianTribeName>&&)@plt>
    */
    ::xp2::unimplemented(0x2283a80);
}

// XP2 pending 0x22ac0f0
void BarbarianTribe::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22ac0f0: mov    DWORD PTR [rdi+0x14],esi
    0x22ac0f3: ret
    */
    ::xp2::unimplemented(0x22ac0f0);
}

// XP2 pending 0x22ac620
uint32_t BarbarianTribe::GetTypeHash() const {
    /* XP2 assembly
    0x22ac620: mov    eax,DWORD PTR [rdi+0x18]
    0x22ac623: ret
    */
    ::xp2::unimplemented(0x22ac620);
}

// XP2 pending 0x231ad00
void BarbarianTribe::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231ad00: push   r14
    0x231ad02: push   rbx
    0x231ad03: push   rax
    0x231ad04: mov    r14,rsi
    0x231ad07: mov    rbx,rdi
    0x231ad0a: call   1f57140 <GameCore::Definition::BarbarianTribe::GetTypeName() const@plt>
    0x231ad0f: mov    rdi,rbx
    0x231ad12: mov    rsi,r14
    0x231ad15: mov    rdx,rax
    0x231ad18: add    rsp,0x8
    0x231ad1c: pop    rbx
    0x231ad1d: pop    r14
    0x231ad1f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231ad00);
}

// XP2 pending 0x231ad30
const char * BarbarianTribe::GetTypeName() const {
    /* XP2 assembly
    0x231ad30: add    rdi,0x70
    0x231ad34: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231ad30);
}

// XP2 pending 0x2829790
const char * BarbarianTribe::GetScoutingBehaviorTree() const {
    /* XP2 assembly
    0x2829790: add    rdi,0x58
    0x2829794: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2829790);
}

// XP2 pending 0x2829920
const char * BarbarianTribe::GetRaidingBehaviorTree() const {
    /* XP2 assembly
    0x2829920: add    rdi,0x48
    0x2829924: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2829920);
}

// XP2 pending 0x2829940
const char * BarbarianTribe::GetCityAttackOperation() const {
    /* XP2 assembly
    0x2829940: add    rdi,0x30
    0x2829944: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2829940);
}

// XP2 pending 0x28299b0
const GameCore::Definition::BarbarianAttackForceReferenceCollection & BarbarianTribe::GetAttackCollection() const {
    /* XP2 assembly
    0x28299b0: lea    rax,[rdi+0xb0]
    0x28299b7: ret
    */
    ::xp2::unimplemented(0x28299b0);
}

} // namespace GameCore::Definition
