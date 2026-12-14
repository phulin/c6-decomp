#include "GameCore/Definition/era.hpp"

namespace GameCore::Definition {

// XP2 pending 0x21e3c50
const char * Era::GetEraType() const {
    /* XP2 assembly
    0x21e3c50: add    rdi,0x40
    0x21e3c54: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x21e3c50);
}

// XP2 pending 0x21f7a10
void Era::SetDescription(const char * description) {
    /* XP2 assembly
    0x21f7a10: push   r14
    0x21f7a12: push   rbx
    0x21f7a13: push   rax
    0x21f7a14: mov    rbx,rdi
    0x21f7a17: test   rsi,rsi
    0x21f7a1a: je     21f7a46
    0x21f7a1c: mov    r14,rsp
    0x21f7a1f: mov    rdi,r14
    0x21f7a22: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7a27: add    rbx,0x50
    0x21f7a2b: mov    rdi,rbx
    0x21f7a2e: mov    rsi,r14
    0x21f7a31: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7a36: mov    rdi,rsp
    0x21f7a39: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7a3e: add    rsp,0x8
    0x21f7a42: pop    rbx
    0x21f7a43: pop    r14
    0x21f7a45: ret
    0x21f7a46: add    rbx,0x50
    0x21f7a4a: mov    rdi,rbx
    0x21f7a4d: add    rsp,0x8
    0x21f7a51: pop    rbx
    0x21f7a52: pop    r14
    0x21f7a54: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7a59: mov    rbx,rax
    0x21f7a5c: mov    rdi,rsp
    0x21f7a5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7a64: mov    rdi,rbx
    0x21f7a67: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f7a10);
}

// XP2 pending 0x21f7a70
void Era::SetEraCivicBackgroundTexture(const char * eraCivicBackgroundTexture) {
    /* XP2 assembly
    0x21f7a70: push   r14
    0x21f7a72: push   rbx
    0x21f7a73: push   rax
    0x21f7a74: mov    rbx,rdi
    0x21f7a77: test   rsi,rsi
    0x21f7a7a: je     21f7aa6
    0x21f7a7c: mov    r14,rsp
    0x21f7a7f: mov    rdi,r14
    0x21f7a82: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7a87: add    rbx,0x60
    0x21f7a8b: mov    rdi,rbx
    0x21f7a8e: mov    rsi,r14
    0x21f7a91: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7a96: mov    rdi,rsp
    0x21f7a99: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7a9e: add    rsp,0x8
    0x21f7aa2: pop    rbx
    0x21f7aa3: pop    r14
    0x21f7aa5: ret
    0x21f7aa6: add    rbx,0x60
    0x21f7aaa: mov    rdi,rbx
    0x21f7aad: add    rsp,0x8
    0x21f7ab1: pop    rbx
    0x21f7ab2: pop    r14
    0x21f7ab4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7ab9: mov    rbx,rax
    0x21f7abc: mov    rdi,rsp
    0x21f7abf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7ac4: mov    rdi,rbx
    0x21f7ac7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f7a70);
}

// XP2 pending 0x21f7ad0
void Era::SetEraTechBackgroundTexture(const char * eraTechBackgroundTexture) {
    /* XP2 assembly
    0x21f7ad0: push   r14
    0x21f7ad2: push   rbx
    0x21f7ad3: push   rax
    0x21f7ad4: mov    rbx,rdi
    0x21f7ad7: test   rsi,rsi
    0x21f7ada: je     21f7b06
    0x21f7adc: mov    r14,rsp
    0x21f7adf: mov    rdi,r14
    0x21f7ae2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7ae7: add    rbx,0x70
    0x21f7aeb: mov    rdi,rbx
    0x21f7aee: mov    rsi,r14
    0x21f7af1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7af6: mov    rdi,rsp
    0x21f7af9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7afe: add    rsp,0x8
    0x21f7b02: pop    rbx
    0x21f7b03: pop    r14
    0x21f7b05: ret
    0x21f7b06: add    rbx,0x70
    0x21f7b0a: mov    rdi,rbx
    0x21f7b0d: add    rsp,0x8
    0x21f7b11: pop    rbx
    0x21f7b12: pop    r14
    0x21f7b14: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7b19: mov    rbx,rax
    0x21f7b1c: mov    rdi,rsp
    0x21f7b1f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7b24: mov    rdi,rbx
    0x21f7b27: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f7ad0);
}

// XP2 pending 0x21f7b30
void Era::SetEraType(const char * eraType) {
    /* XP2 assembly
    0x21f7b30: push   r14
    0x21f7b32: push   rbx
    0x21f7b33: push   rax
    0x21f7b34: mov    rbx,rsi
    0x21f7b37: mov    r14,rdi
    0x21f7b3a: lea    rdi,[r14+0x40]
    0x21f7b3e: test   rbx,rbx
    0x21f7b41: je     21f7b55
    0x21f7b43: mov    rsi,rbx
    0x21f7b46: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f7b4b: mov    rdi,rbx
    0x21f7b4e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x21f7b53: jmp    21f7b5c
    0x21f7b55: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x21f7b5a: xor    eax,eax
    0x21f7b5c: mov    DWORD PTR [r14+0x18],eax
    0x21f7b60: add    rsp,0x8
    0x21f7b64: pop    rbx
    0x21f7b65: pop    r14
    0x21f7b67: ret
    */
    ::xp2::unimplemented(0x21f7b30);
}

// XP2 pending 0x21f7b70
void Era::SetName(const char * name) {
    /* XP2 assembly
    0x21f7b70: add    rdi,0x48
    0x21f7b74: test   rsi,rsi
    0x21f7b77: je     21f7b7e
    0x21f7b79: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21f7b7e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x21f7b70);
}

// XP2 pending 0x21f7b90
void Era::SetWarmongerLevelDescription(const char * warmongerLevelDescription) {
    /* XP2 assembly
    0x21f7b90: push   r14
    0x21f7b92: push   rbx
    0x21f7b93: push   rax
    0x21f7b94: mov    rbx,rdi
    0x21f7b97: test   rsi,rsi
    0x21f7b9a: je     21f7bc6
    0x21f7b9c: mov    r14,rsp
    0x21f7b9f: mov    rdi,r14
    0x21f7ba2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21f7ba7: sub    rbx,0xffffffffffffff80
    0x21f7bab: mov    rdi,rbx
    0x21f7bae: mov    rsi,r14
    0x21f7bb1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21f7bb6: mov    rdi,rsp
    0x21f7bb9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7bbe: add    rsp,0x8
    0x21f7bc2: pop    rbx
    0x21f7bc3: pop    r14
    0x21f7bc5: ret
    0x21f7bc6: sub    rbx,0xffffffffffffff80
    0x21f7bca: mov    rdi,rbx
    0x21f7bcd: add    rsp,0x8
    0x21f7bd1: pop    rbx
    0x21f7bd2: pop    r14
    0x21f7bd4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21f7bd9: mov    rbx,rax
    0x21f7bdc: mov    rdi,rsp
    0x21f7bdf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21f7be4: mov    rdi,rbx
    0x21f7be7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x21f7b90);
}

// XP2 pending 0x22320c0
void Era::Construct() {
    /* XP2 assembly
    0x22320c0: push   rbp
    0x22320c1: push   r15
    0x22320c3: push   r14
    0x22320c5: push   r13
    0x22320c7: push   r12
    0x22320c9: push   rbx
    0x22320ca: push   rax
    0x22320cb: mov    rbx,rdi
    0x22320ce: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x22320d3: mov    rax,QWORD PTR [rip+0x18de57e]        # 3b10658 <vtable for GameCore::Definition::Era+0xeba30>
    0x22320da: add    rax,0x10
    0x22320de: mov    QWORD PTR [rbx],rax
    0x22320e1: lea    rdi,[rbx+0x34]
    0x22320e5: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x22320ea: lea    r14,[rbx+0x40]
    0x22320ee: mov    rdi,r14
    0x22320f1: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x22320f6: lea    r15,[rbx+0x48]
    0x22320fa: mov    rdi,r15
    0x22320fd: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2232102: lea    r12,[rbx+0x50]
    0x2232106: mov    rdi,r12
    0x2232109: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223210e: lea    rbp,[rbx+0x60]
    0x2232112: mov    rdi,rbp
    0x2232115: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223211a: lea    r13,[rbx+0x70]
    0x223211e: mov    rdi,r13
    0x2232121: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2232126: mov    rdi,rbx
    0x2232129: sub    rdi,0xffffffffffffff80
    0x223212d: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2232132: lea    rdi,[rbx+0x90]
    0x2232139: call   1f68fe0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x223213e: lea    rdi,[rbx+0xa8]
    0x2232145: call   1ea1550 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::DefinitionReferenceCollection()@plt>
    0x223214a: lea    rdi,[rbx+0xc0]
    0x2232151: call   1e65030 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::DefinitionReferenceCollection()@plt>
    0x2232156: lea    rdi,[rbx+0xd8]
    0x223215d: call   1f3dfd0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::DefinitionReferenceCollection()@plt>
    0x2232162: lea    rdi,[rbx+0xf0]
    0x2232169: call   1f45e80 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::DefinitionReferenceCollection()@plt>
    0x223216e: lea    rdi,[rbx+0x108]
    0x2232175: call   1dff0d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::DefinitionReferenceCollection()@plt>
    0x223217a: lea    rdi,[rbx+0x120]
    0x2232181: call   1ec8ea0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::DefinitionReferenceCollection()@plt>
    0x2232186: lea    rdi,[rbx+0x138]
    0x223218d: call   1f12270 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::DefinitionReferenceCollection()@plt>
    0x2232192: lea    rdi,[rbx+0x150]
    0x2232199: call   1ebc380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::DefinitionReferenceCollection()@plt>
    0x223219e: add    rbx,0x168
    0x22321a5: mov    rdi,rbx
    0x22321a8: add    rsp,0x8
    0x22321ac: pop    rbx
    0x22321ad: pop    r12
    0x22321af: pop    r13
    0x22321b1: pop    r14
    0x22321b3: pop    r15
    0x22321b5: pop    rbp
    0x22321b6: jmp    1e467e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::DefinitionReferenceCollection()@plt>
    0x22321bb: mov    QWORD PTR [rsp],rax
    0x22321bf: mov    rdi,r13
    0x22321c2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22321c7: jmp    22321cd
    0x22321c9: mov    QWORD PTR [rsp],rax
    0x22321cd: mov    rdi,rbp
    0x22321d0: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22321d5: jmp    22321db
    0x22321d7: mov    QWORD PTR [rsp],rax
    0x22321db: mov    rdi,r12
    0x22321de: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22321e3: jmp    22321e9
    0x22321e5: mov    QWORD PTR [rsp],rax
    0x22321e9: mov    rdi,r15
    0x22321ec: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22321f1: jmp    22321f7
    0x22321f3: mov    QWORD PTR [rsp],rax
    0x22321f7: mov    rdi,r14
    0x22321fa: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22321ff: mov    rdi,rbx
    0x2232202: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2232207: mov    rdi,QWORD PTR [rsp]
    0x223220b: call   1f76d40 <_Unwind_Resume@plt>
    0x2232210: mov    QWORD PTR [rsp],rax
    0x2232214: jmp    22321ff
    */
    ::xp2::unimplemented(0x22320c0);
}

// XP2 pending 0x2232220
void Era::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x2232220: mov    DWORD PTR [rdi+0x10],esi
    0x2232223: ret
    */
    ::xp2::unimplemented(0x2232220);
}

// XP2 pending 0x2232230
void Era::SetChronologyIndex(int32_t chronologyIndex) {
    /* XP2 assembly
    0x2232230: mov    DWORD PTR [rdi+0x1c],esi
    0x2232233: ret
    */
    ::xp2::unimplemented(0x2232230);
}

// XP2 pending 0x2232240
void Era::SetEmbarkedUnitStrength(int32_t embarkedUnitStrength) {
    /* XP2 assembly
    0x2232240: mov    DWORD PTR [rdi+0x20],esi
    0x2232243: ret
    */
    ::xp2::unimplemented(0x2232240);
}

// XP2 pending 0x2232250
void Era::SetEraCivicBackgroundTextureOffsetX(int32_t eraCivicBackgroundTextureOffsetX) {
    /* XP2 assembly
    0x2232250: mov    DWORD PTR [rdi+0x24],esi
    0x2232253: ret
    */
    ::xp2::unimplemented(0x2232250);
}

// XP2 pending 0x2232260
void Era::SetEraTechBackgroundTextureOffsetX(int32_t eraTechBackgroundTextureOffsetX) {
    /* XP2 assembly
    0x2232260: mov    DWORD PTR [rdi+0x28],esi
    0x2232263: ret
    */
    ::xp2::unimplemented(0x2232260);
}

// XP2 pending 0x2232270
void Era::SetGreatPersonBaseCost(int32_t greatPersonBaseCost) {
    /* XP2 assembly
    0x2232270: mov    DWORD PTR [rdi+0x2c],esi
    0x2232273: ret
    */
    ::xp2::unimplemented(0x2232270);
}

// XP2 pending 0x2232280
void Era::SetTechTreeLayoutMethod(const ::xp2::Type<"GameCore::Optional<int>"> & techTreeLayoutMethod) {
    /* XP2 assembly
    0x2232280: add    rdi,0x34
    0x2232284: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x2232280);
}

// XP2 pending 0x2232290
void Era::SetWarmongerPoints(int32_t warmongerPoints) {
    /* XP2 assembly
    0x2232290: mov    DWORD PTR [rdi+0x30],esi
    0x2232293: ret
    */
    ::xp2::unimplemented(0x2232290);
}

// XP2 pending 0x227b7f0
// XP2 pending 0x227b8c0
void Era::Destruct() {
    /* XP2 assembly
    0x227b7f0: push   rbx
    0x227b7f1: mov    rbx,rdi
    0x227b7f4: mov    rax,QWORD PTR [rip+0x1894e5d]        # 3b10658 <vtable for GameCore::Definition::Era+0xeba30>
    0x227b7fb: add    rax,0x10
    0x227b7ff: mov    QWORD PTR [rbx],rax
    0x227b802: lea    rdi,[rbx+0x168]
    0x227b809: call   1f6cab0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::~DefinitionReferenceCollection()@plt>
    0x227b80e: lea    rdi,[rbx+0x150]
    0x227b815: call   1f27350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::~DefinitionReferenceCollection()@plt>
    0x227b81a: lea    rdi,[rbx+0x138]
    0x227b821: call   1faf8f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::~DefinitionReferenceCollection()@plt>
    0x227b826: lea    rdi,[rbx+0x120]
    0x227b82d: call   1e1b940 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::~DefinitionReferenceCollection()@plt>
    0x227b832: lea    rdi,[rbx+0x108]
    0x227b839: call   1f92f00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::~DefinitionReferenceCollection()@plt>
    0x227b83e: lea    rdi,[rbx+0xf0]
    0x227b845: call   1e788a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::~DefinitionReferenceCollection()@plt>
    0x227b84a: lea    rdi,[rbx+0xd8]
    0x227b851: call   1eb9380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::~DefinitionReferenceCollection()@plt>
    0x227b856: lea    rdi,[rbx+0xc0]
    0x227b85d: call   1f2e5d0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x227b862: lea    rdi,[rbx+0xa8]
    0x227b869: call   1f7d3f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::~DefinitionReferenceCollection()@plt>
    0x227b86e: lea    rdi,[rbx+0x90]
    0x227b875: call   1e7e760 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::~DefinitionReferenceCollection()@plt>
    0x227b87a: mov    rdi,rbx
    0x227b87d: sub    rdi,0xffffffffffffff80
    0x227b881: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b886: lea    rdi,[rbx+0x70]
    0x227b88a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b88f: lea    rdi,[rbx+0x60]
    0x227b893: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b898: lea    rdi,[rbx+0x50]
    0x227b89c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227b8a1: lea    rdi,[rbx+0x48]
    0x227b8a5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b8aa: lea    rdi,[rbx+0x40]
    0x227b8ae: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227b8b3: mov    rdi,rbx
    0x227b8b6: pop    rbx
    0x227b8b7: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227b8c0: push   rbx
    0x227b8c1: mov    rbx,rdi
    0x227b8c4: call   1f588d0 <GameCore::Definition::Era::~Era()@plt>
    0x227b8c9: mov    rdi,rbx
    0x227b8cc: pop    rbx
    0x227b8cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227b7f0);
}

// XP2 pending 0x22841e0
int32_t Era::GetDatabaseRowId() const {
    /* XP2 assembly
    0x22841e0: mov    eax,DWORD PTR [rdi+0x10]
    0x22841e3: ret
    */
    ::xp2::unimplemented(0x22841e0);
}

// XP2 pending 0x2290f30
void Era::SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    /* XP2 assembly
    0x2290f30: add    rdi,0x90
    0x2290f37: jmp    1e08820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit>&&)@plt>
    */
    ::xp2::unimplemented(0x2290f30);
}

// XP2 pending 0x2291250
void Era::SetCivicCollectionReference(GameCore::Definition::CivicReferenceCollection && civicCollectionReference) {
    /* XP2 assembly
    0x2291250: add    rdi,0xa8
    0x2291257: jmp    1f6d920 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Civic>&&)@plt>
    */
    ::xp2::unimplemented(0x2291250);
}

// XP2 pending 0x22915d0
void Era::SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    /* XP2 assembly
    0x22915d0: add    rdi,0xc0
    0x22915d7: jmp    1e07380 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit>&&)@plt>
    */
    ::xp2::unimplemented(0x22915d0);
}

// XP2 pending 0x2291690
void Era::SetStartingBuildingCollection(GameCore::Definition::StartingBuildingReferenceCollection && startingBuildingCollection) {
    /* XP2 assembly
    0x2291690: add    rdi,0xd8
    0x2291697: jmp    1e3d260 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBuilding>&&)@plt>
    */
    ::xp2::unimplemented(0x2291690);
}

// XP2 pending 0x2291980
void Era::SetStartingCivicBoostedCollection(GameCore::Definition::StartingBoostedCivicReferenceCollection && startingCivicBoostedCollection) {
    /* XP2 assembly
    0x2291980: add    rdi,0xf0
    0x2291987: jmp    1ed63e0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedCivic>&&)@plt>
    */
    ::xp2::unimplemented(0x2291980);
}

// XP2 pending 0x2291a40
void Era::SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection) {
    /* XP2 assembly
    0x2291a40: add    rdi,0x108
    0x2291a47: jmp    1f6dba0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>&&)@plt>
    */
    ::xp2::unimplemented(0x2291a40);
}

// XP2 pending 0x2291d30
void Era::SetStartingEraCollection(GameCore::Definition::StartEraReferenceCollection && startingEraCollection) {
    /* XP2 assembly
    0x2291d30: add    rdi,0x120
    0x2291d37: jmp    1f95fb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartEra>&&)@plt>
    */
    ::xp2::unimplemented(0x2291d30);
}

// XP2 pending 0x22920b0
void Era::SetStartingGovernmentCollection(GameCore::Definition::StartingGovernmentReferenceCollection && startingGovernmentCollection) {
    /* XP2 assembly
    0x22920b0: add    rdi,0x138
    0x22920b7: jmp    1ed1bb0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingGovernment>&&)@plt>
    */
    ::xp2::unimplemented(0x22920b0);
}

// XP2 pending 0x2292430
void Era::SetStartingTechnologyBoostedCollection(GameCore::Definition::StartingBoostedTechnologyReferenceCollection && startingTechnologyBoostedCollection) {
    /* XP2 assembly
    0x2292430: add    rdi,0x150
    0x2292437: jmp    1e921a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingBoostedTechnology>&&)@plt>
    */
    ::xp2::unimplemented(0x2292430);
}

// XP2 pending 0x2292750
void Era::SetTechCollectionReference(GameCore::Definition::TechnologyReferenceCollection && techCollectionReference) {
    /* XP2 assembly
    0x2292750: add    rdi,0x168
    0x2292757: jmp    1fb13a0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Technology>&&)@plt>
    */
    ::xp2::unimplemented(0x2292750);
}

// XP2 pending 0x22c8490
void Era::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22c8490: mov    DWORD PTR [rdi+0x14],esi
    0x22c8493: ret
    */
    ::xp2::unimplemented(0x22c8490);
}

// XP2 pending 0x231bda0
void Era::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231bda0: push   r14
    0x231bda2: push   rbx
    0x231bda3: push   rax
    0x231bda4: mov    r14,rsi
    0x231bda7: mov    rbx,rdi
    0x231bdaa: call   1f0a1c0 <GameCore::Definition::Era::GetTypeName() const@plt>
    0x231bdaf: mov    rdi,rbx
    0x231bdb2: mov    rsi,r14
    0x231bdb5: mov    rdx,rax
    0x231bdb8: add    rsp,0x8
    0x231bdbc: pop    rbx
    0x231bdbd: pop    r14
    0x231bdbf: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231bda0);
}

// XP2 pending 0x2bf1ea0
const char * Era::GetWarmongerLevelDescription() const {
    /* XP2 assembly
    0x2bf1ea0: push   rbx
    0x2bf1ea1: mov    rbx,rdi
    0x2bf1ea4: sub    rbx,0xffffffffffffff80
    0x2bf1ea8: mov    rdi,rbx
    0x2bf1eab: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2bf1eb0: test   al,al
    0x2bf1eb2: je     2bf1ec5
    0x2bf1eb4: mov    rdi,rbx
    0x2bf1eb7: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2bf1ebc: mov    rdi,rax
    0x2bf1ebf: pop    rbx
    0x2bf1ec0: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2bf1ec5: xor    eax,eax
    0x2bf1ec7: pop    rbx
    0x2bf1ec8: ret
    */
    ::xp2::unimplemented(0x2bf1ea0);
}

} // namespace GameCore::Definition
