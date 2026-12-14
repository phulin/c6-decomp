#include "xp2/GameCore/GameEras/Reflection/Variants1.hpp"

namespace xp2::GameCore::GameEras::Reflection {

// XP2 pending 0x274bc90
bool Variants1::operator==(const GameCore::GameEras::Reflection::Variants1 & rhs) const {
    /* XP2 assembly
    0x274bc90: push   rbp
    0x274bc91: push   r15
    0x274bc93: push   r14
    0x274bc95: push   r13
    0x274bc97: push   r12
    0x274bc99: push   rbx
    0x274bc9a: sub    rsp,0x88
    0x274bca1: mov    r14,rsi
    0x274bca4: mov    rbx,rdi
    0x274bca7: mov    eax,DWORD PTR [rbx]
    0x274bca9: cmp    eax,DWORD PTR [r14]
    0x274bcac: jne    274c1f8
    0x274bcb2: mov    eax,DWORD PTR [rbx+0x4]
    0x274bcb5: cmp    eax,DWORD PTR [r14+0x4]
    0x274bcb9: jne    274c1f8
    0x274bcbf: mov    eax,DWORD PTR [rbx+0x8]
    0x274bcc2: cmp    eax,DWORD PTR [r14+0x8]
    0x274bcc6: jne    274c1f8
    0x274bccc: mov    eax,DWORD PTR [rbx+0xc]
    0x274bccf: cmp    eax,DWORD PTR [r14+0xc]
    0x274bcd3: jne    274c1f8
    0x274bcd9: mov    eax,DWORD PTR [rbx+0x10]
    0x274bcdc: cmp    eax,DWORD PTR [r14+0x10]
    0x274bce0: jne    274c1f8
    0x274bce6: mov    eax,DWORD PTR [rbx+0x14]
    0x274bce9: cmp    eax,DWORD PTR [r14+0x14]
    0x274bced: jne    274c1f8
    0x274bcf3: mov    eax,DWORD PTR [rbx+0x18]
    0x274bcf6: cmp    eax,DWORD PTR [r14+0x18]
    0x274bcfa: jne    274c1f8
    0x274bd00: mov    eax,DWORD PTR [rbx+0x1c]
    0x274bd03: cmp    eax,DWORD PTR [r14+0x1c]
    0x274bd07: jne    274c1f8
    0x274bd0d: lea    r12,[rbx+0x20]
    0x274bd11: mov    rdi,r12
    0x274bd14: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd19: mov    ebp,eax
    0x274bd1b: lea    r15,[r14+0x20]
    0x274bd1f: mov    rdi,r15
    0x274bd22: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd27: cmp    ebp,eax
    0x274bd29: jne    274c1f8
    0x274bd2f: lea    rbp,[rbx+0x60]
    0x274bd33: mov    rdi,rbp
    0x274bd36: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd3b: mov    r13d,eax
    0x274bd3e: lea    rdi,[r14+0x60]
    0x274bd42: mov    QWORD PTR [rsp+0x80],rdi
    0x274bd4a: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd4f: cmp    r13d,eax
    0x274bd52: jne    274c1f8
    0x274bd58: mov    QWORD PTR [rsp+0x40],rbp
    0x274bd5d: lea    rbp,[rbx+0xa0]
    0x274bd64: mov    rdi,rbp
    0x274bd67: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd6c: mov    r13d,eax
    0x274bd6f: lea    rdi,[r14+0xa0]
    0x274bd76: mov    QWORD PTR [rsp+0x78],rdi
    0x274bd7b: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd80: cmp    r13d,eax
    0x274bd83: jne    274c1f8
    0x274bd89: mov    QWORD PTR [rsp+0x38],rbp
    0x274bd8e: lea    rbp,[rbx+0xe0]
    0x274bd95: mov    rdi,rbp
    0x274bd98: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bd9d: mov    r13d,eax
    0x274bda0: lea    rdi,[r14+0xe0]
    0x274bda7: mov    QWORD PTR [rsp+0x70],rdi
    0x274bdac: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bdb1: cmp    r13d,eax
    0x274bdb4: jne    274c1f8
    0x274bdba: mov    QWORD PTR [rsp+0x30],rbp
    0x274bdbf: lea    rbp,[rbx+0x120]
    0x274bdc6: mov    rdi,rbp
    0x274bdc9: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274bdce: mov    r13d,eax
    0x274bdd1: lea    rdi,[r14+0x120]
    0x274bdd8: mov    QWORD PTR [rsp+0x68],rdi
    0x274bddd: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274bde2: cmp    r13d,eax
    0x274bde5: jne    274c1f8
    0x274bdeb: mov    QWORD PTR [rsp+0x28],rbp
    0x274bdf0: lea    rdi,[rbx+0x1f20]
    0x274bdf7: mov    QWORD PTR [rsp+0x20],rdi
    0x274bdfc: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274be01: mov    ebp,eax
    0x274be03: lea    rdi,[r14+0x1f20]
    0x274be0a: mov    QWORD PTR [rsp+0x60],rdi
    0x274be0f: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274be14: cmp    ebp,eax
    0x274be16: jne    274c1f8
    0x274be1c: lea    rdi,[rbx+0x3d20]
    0x274be23: mov    QWORD PTR [rsp+0x18],rdi
    0x274be28: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274be2d: mov    ebp,eax
    0x274be2f: lea    rdi,[r14+0x3d20]
    0x274be36: mov    QWORD PTR [rsp+0x58],rdi
    0x274be3b: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274be40: cmp    ebp,eax
    0x274be42: jne    274c1f8
    0x274be48: lea    rdi,[rbx+0x5b20]
    0x274be4f: mov    QWORD PTR [rsp+0x10],rdi
    0x274be54: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274be59: mov    ebp,eax
    0x274be5b: lea    rdi,[r14+0x5b20]
    0x274be62: mov    QWORD PTR [rsp+0x50],rdi
    0x274be67: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274be6c: cmp    ebp,eax
    0x274be6e: jne    274c1f8
    0x274be74: lea    rdi,[rbx+0x7520]
    0x274be7b: mov    QWORD PTR [rsp+0x8],rdi
    0x274be80: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274be85: mov    ebp,eax
    0x274be87: lea    rdi,[r14+0x7520]
    0x274be8e: mov    QWORD PTR [rsp+0x48],rdi
    0x274be93: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274be98: cmp    ebp,eax
    0x274be9a: jne    274c1f8
    0x274bea0: add    rbx,0x8320
    0x274bea7: mov    rdi,rbx
    0x274beaa: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274beaf: mov    ebp,eax
    0x274beb1: add    r14,0x8320
    0x274beb8: mov    rdi,r14
    0x274bebb: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274bec0: cmp    ebp,eax
    0x274bec2: jne    274c1f8
    0x274bec8: mov    rdi,r12
    0x274becb: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bed0: test   eax,eax
    0x274bed2: je     274bf1d
    0x274bed4: xor    r13d,r13d
    0x274bed7: mov    rdi,r12
    0x274beda: mov    rbp,r13
    0x274bedd: mov    rsi,rbp
    0x274bee0: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bee5: movzx  eax,BYTE PTR [rax]
    0x274bee8: mov    BYTE PTR [rsp+0x7],al
    0x274beec: mov    rdi,r15
    0x274beef: mov    rsi,rbp
    0x274bef2: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bef7: movzx  ecx,BYTE PTR [rsp+0x7]
    0x274befc: cmp    cl,BYTE PTR [rax]
    0x274befe: jne    274c1f8
    0x274bf04: mov    rbp,r13
    0x274bf07: add    rbp,0x1
    0x274bf0b: mov    rdi,r12
    0x274bf0e: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bf13: mov    eax,eax
    0x274bf15: mov    r13,rbp
    0x274bf18: cmp    rbp,rax
    0x274bf1b: jb     274bed7
    0x274bf1d: mov    rdi,QWORD PTR [rsp+0x40]
    0x274bf22: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bf27: test   eax,eax
    0x274bf29: je     274bf6c
    0x274bf2b: xor    r15d,r15d
    0x274bf2e: mov    rdi,QWORD PTR [rsp+0x40]
    0x274bf33: mov    rsi,r15
    0x274bf36: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bf3b: movzx  ebp,BYTE PTR [rax]
    0x274bf3e: mov    rdi,QWORD PTR [rsp+0x80]
    0x274bf46: mov    rsi,r15
    0x274bf49: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bf4e: cmp    bpl,BYTE PTR [rax]
    0x274bf51: jne    274c1f8
    0x274bf57: add    r15,0x1
    0x274bf5b: mov    rdi,QWORD PTR [rsp+0x40]
    0x274bf60: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bf65: mov    eax,eax
    0x274bf67: cmp    r15,rax
    0x274bf6a: jb     274bf2e
    0x274bf6c: mov    rdi,QWORD PTR [rsp+0x38]
    0x274bf71: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bf76: test   eax,eax
    0x274bf78: je     274bfb8
    0x274bf7a: xor    ebp,ebp
    0x274bf7c: mov    rdi,QWORD PTR [rsp+0x38]
    0x274bf81: mov    rsi,rbp
    0x274bf84: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bf89: movzx  r15d,BYTE PTR [rax]
    0x274bf8d: mov    rdi,QWORD PTR [rsp+0x78]
    0x274bf92: mov    rsi,rbp
    0x274bf95: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bf9a: cmp    r15b,BYTE PTR [rax]
    0x274bf9d: jne    274c1f8
    0x274bfa3: add    rbp,0x1
    0x274bfa7: mov    rdi,QWORD PTR [rsp+0x38]
    0x274bfac: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bfb1: mov    eax,eax
    0x274bfb3: cmp    rbp,rax
    0x274bfb6: jb     274bf7c
    0x274bfb8: mov    rdi,QWORD PTR [rsp+0x30]
    0x274bfbd: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bfc2: test   eax,eax
    0x274bfc4: je     274c004
    0x274bfc6: xor    ebp,ebp
    0x274bfc8: mov    rdi,QWORD PTR [rsp+0x30]
    0x274bfcd: mov    rsi,rbp
    0x274bfd0: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bfd5: movzx  r15d,BYTE PTR [rax]
    0x274bfd9: mov    rdi,QWORD PTR [rsp+0x70]
    0x274bfde: mov    rsi,rbp
    0x274bfe1: call   1fb47b0 <Types::StaticArray<bool, 64ul>::operator[](unsigned long) const@plt>
    0x274bfe6: cmp    r15b,BYTE PTR [rax]
    0x274bfe9: jne    274c1f8
    0x274bfef: add    rbp,0x1
    0x274bff3: mov    rdi,QWORD PTR [rsp+0x30]
    0x274bff8: call   1eb20a0 <Types::StaticArray<bool, 64ul>::size() const@plt>
    0x274bffd: mov    eax,eax
    0x274bfff: cmp    rbp,rax
    0x274c002: jb     274bfc8
    0x274c004: mov    rdi,QWORD PTR [rsp+0x28]
    0x274c009: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c00e: test   eax,eax
    0x274c010: je     274c059
    0x274c012: xor    ebp,ebp
    0x274c014: mov    rdi,QWORD PTR [rsp+0x28]
    0x274c019: mov    rsi,rbp
    0x274c01c: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c021: mov    r15,rax
    0x274c024: mov    rdi,QWORD PTR [rsp+0x68]
    0x274c029: mov    rsi,rbp
    0x274c02c: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c031: mov    rdi,r15
    0x274c034: mov    rsi,rax
    0x274c037: call   1f98b40 <GameCore::GameEras::Reflection::PlayerScores1::operator!=(GameCore::GameEras::Reflection::PlayerScores1 const&) const@plt>
    0x274c03c: test   al,al
    0x274c03e: jne    274c1f8
    0x274c044: add    rbp,0x1
    0x274c048: mov    rdi,QWORD PTR [rsp+0x28]
    0x274c04d: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c052: mov    eax,eax
    0x274c054: cmp    rbp,rax
    0x274c057: jb     274c014
    0x274c059: mov    rdi,QWORD PTR [rsp+0x20]
    0x274c05e: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c063: test   eax,eax
    0x274c065: je     274c0ae
    0x274c067: xor    ebp,ebp
    0x274c069: mov    rdi,QWORD PTR [rsp+0x20]
    0x274c06e: mov    rsi,rbp
    0x274c071: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c076: mov    r15,rax
    0x274c079: mov    rdi,QWORD PTR [rsp+0x60]
    0x274c07e: mov    rsi,rbp
    0x274c081: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c086: mov    rdi,r15
    0x274c089: mov    rsi,rax
    0x274c08c: call   1f98b40 <GameCore::GameEras::Reflection::PlayerScores1::operator!=(GameCore::GameEras::Reflection::PlayerScores1 const&) const@plt>
    0x274c091: test   al,al
    0x274c093: jne    274c1f8
    0x274c099: add    rbp,0x1
    0x274c09d: mov    rdi,QWORD PTR [rsp+0x20]
    0x274c0a2: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c0a7: mov    eax,eax
    0x274c0a9: cmp    rbp,rax
    0x274c0ac: jb     274c069
    0x274c0ae: mov    rdi,QWORD PTR [rsp+0x18]
    0x274c0b3: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c0b8: test   eax,eax
    0x274c0ba: je     274c103
    0x274c0bc: xor    ebp,ebp
    0x274c0be: mov    rdi,QWORD PTR [rsp+0x18]
    0x274c0c3: mov    rsi,rbp
    0x274c0c6: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c0cb: mov    r15,rax
    0x274c0ce: mov    rdi,QWORD PTR [rsp+0x58]
    0x274c0d3: mov    rsi,rbp
    0x274c0d6: call   1fa59f0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator[](unsigned long) const@plt>
    0x274c0db: mov    rdi,r15
    0x274c0de: mov    rsi,rax
    0x274c0e1: call   1f98b40 <GameCore::GameEras::Reflection::PlayerScores1::operator!=(GameCore::GameEras::Reflection::PlayerScores1 const&) const@plt>
    0x274c0e6: test   al,al
    0x274c0e8: jne    274c1f8
    0x274c0ee: add    rbp,0x1
    0x274c0f2: mov    rdi,QWORD PTR [rsp+0x18]
    0x274c0f7: call   1e330b0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::size() const@plt>
    0x274c0fc: mov    eax,eax
    0x274c0fe: cmp    rbp,rax
    0x274c101: jb     274c0be
    0x274c103: mov    rdi,QWORD PTR [rsp+0x10]
    0x274c108: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274c10d: test   eax,eax
    0x274c10f: je     274c158
    0x274c111: xor    ebp,ebp
    0x274c113: mov    rdi,QWORD PTR [rsp+0x10]
    0x274c118: mov    rsi,rbp
    0x274c11b: call   1f8b940 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator[](unsigned long) const@plt>
    0x274c120: mov    r15,rax
    0x274c123: mov    rdi,QWORD PTR [rsp+0x50]
    0x274c128: mov    rsi,rbp
    0x274c12b: call   1f8b940 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator[](unsigned long) const@plt>
    0x274c130: mov    rdi,r15
    0x274c133: mov    rsi,rax
    0x274c136: call   1ed7b20 <GameCore::GameEras::Reflection::PlayerChoices1::operator!=(GameCore::GameEras::Reflection::PlayerChoices1 const&) const@plt>
    0x274c13b: test   al,al
    0x274c13d: jne    274c1f8
    0x274c143: add    rbp,0x1
    0x274c147: mov    rdi,QWORD PTR [rsp+0x10]
    0x274c14c: call   1e47130 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::size() const@plt>
    0x274c151: mov    eax,eax
    0x274c153: cmp    rbp,rax
    0x274c156: jb     274c113
    0x274c158: mov    rdi,QWORD PTR [rsp+0x8]
    0x274c15d: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274c162: test   eax,eax
    0x274c164: je     274c1a9
    0x274c166: xor    ebp,ebp
    0x274c168: mov    rdi,QWORD PTR [rsp+0x8]
    0x274c16d: mov    rsi,rbp
    0x274c170: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274c175: mov    r15,rax
    0x274c178: mov    rdi,QWORD PTR [rsp+0x48]
    0x274c17d: mov    rsi,rbp
    0x274c180: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274c185: mov    rdi,r15
    0x274c188: mov    rsi,rax
    0x274c18b: call   1f663c0 <GameCore::GameEras::Reflection::PlayerThresholds1::operator!=(GameCore::GameEras::Reflection::PlayerThresholds1 const&) const@plt>
    0x274c190: test   al,al
    0x274c192: jne    274c1f8
    0x274c194: add    rbp,0x1
    0x274c198: mov    rdi,QWORD PTR [rsp+0x8]
    0x274c19d: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274c1a2: mov    eax,eax
    0x274c1a4: cmp    rbp,rax
    0x274c1a7: jb     274c168
    0x274c1a9: mov    rdi,rbx
    0x274c1ac: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274c1b1: mov    bpl,0x1
    0x274c1b4: test   eax,eax
    0x274c1b6: je     274c1fa
    0x274c1b8: xor    r15d,r15d
    0x274c1bb: mov    rdi,rbx
    0x274c1be: mov    rsi,r15
    0x274c1c1: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274c1c6: mov    r12,rax
    0x274c1c9: mov    rdi,r14
    0x274c1cc: mov    rsi,r15
    0x274c1cf: call   1ed9520 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator[](unsigned long) const@plt>
    0x274c1d4: mov    rdi,r12
    0x274c1d7: mov    rsi,rax
    0x274c1da: call   1f663c0 <GameCore::GameEras::Reflection::PlayerThresholds1::operator!=(GameCore::GameEras::Reflection::PlayerThresholds1 const&) const@plt>
    0x274c1df: test   al,al
    0x274c1e1: jne    274c1f8
    0x274c1e3: add    r15,0x1
    0x274c1e7: mov    rdi,rbx
    0x274c1ea: call   1ea83a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::size() const@plt>
    0x274c1ef: mov    eax,eax
    0x274c1f1: cmp    r15,rax
    0x274c1f4: jb     274c1bb
    0x274c1f6: jmp    274c1fa
    0x274c1f8: xor    ebp,ebp
    0x274c1fa: mov    eax,ebp
    0x274c1fc: add    rsp,0x88
    0x274c203: pop    rbx
    0x274c204: pop    r12
    0x274c206: pop    r13
    0x274c208: pop    r14
    0x274c20a: pop    r15
    0x274c20c: pop    rbp
    0x274c20d: ret
    */
    xp2::unimplemented(0x274bc90);
}

// XP2 pending 0x274c9f0
Variants1::Variants1() {
    /* XP2 assembly
    0x274c9f0: push   rbp
    0x274c9f1: push   r15
    0x274c9f3: push   r14
    0x274c9f5: push   r13
    0x274c9f7: push   r12
    0x274c9f9: push   rbx
    0x274c9fa: push   rax
    0x274c9fb: mov    rbx,rdi
    0x274c9fe: lea    r14,[rbx+0x120]
    0x274ca05: mov    rdi,r14
    0x274ca08: call   1e83d60 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::StaticArray()@plt>
    0x274ca0d: lea    r15,[rbx+0x1f20]
    0x274ca14: mov    rdi,r15
    0x274ca17: call   1e83d60 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::StaticArray()@plt>
    0x274ca1c: lea    r13,[rbx+0x3d20]
    0x274ca23: mov    rdi,r13
    0x274ca26: call   1e83d60 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::StaticArray()@plt>
    0x274ca2b: lea    rbp,[rbx+0x5b20]
    0x274ca32: mov    rdi,rbp
    0x274ca35: call   1e1caa0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::StaticArray()@plt>
    0x274ca3a: lea    r12,[rbx+0x7520]
    0x274ca41: mov    rdi,r12
    0x274ca44: call   1e56340 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::StaticArray()@plt>
    0x274ca49: add    rbx,0x8320
    0x274ca50: mov    rdi,rbx
    0x274ca53: call   1e56340 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::StaticArray()@plt>
    0x274ca58: add    rsp,0x8
    0x274ca5c: pop    rbx
    0x274ca5d: pop    r12
    0x274ca5f: pop    r13
    0x274ca61: pop    r14
    0x274ca63: pop    r15
    0x274ca65: pop    rbp
    0x274ca66: ret
    0x274ca67: mov    rbx,rax
    0x274ca6a: mov    rdi,r12
    0x274ca6d: call   1e1b7d0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::~StaticArray()@plt>
    0x274ca72: jmp    274ca77
    0x274ca74: mov    rbx,rax
    0x274ca77: mov    rdi,rbp
    0x274ca7a: call   1e136a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::~StaticArray()@plt>
    0x274ca7f: jmp    274ca84
    0x274ca81: mov    rbx,rax
    0x274ca84: mov    rdi,r13
    0x274ca87: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274ca8c: jmp    274ca91
    0x274ca8e: mov    rbx,rax
    0x274ca91: mov    rdi,r15
    0x274ca94: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274ca99: jmp    274ca9e
    0x274ca9b: mov    rbx,rax
    0x274ca9e: mov    rdi,r14
    0x274caa1: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274caa6: mov    rdi,rbx
    0x274caa9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x274c9f0);
}

// XP2 pending 0x274cc90
Variants1::~Variants1() {
    /* XP2 assembly
    0x274cc90: push   rbx
    0x274cc91: mov    rbx,rdi
    0x274cc94: lea    rdi,[rbx+0x8320]
    0x274cc9b: call   1e1b7d0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::~StaticArray()@plt>
    0x274cca0: lea    rdi,[rbx+0x7520]
    0x274cca7: call   1e1b7d0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::~StaticArray()@plt>
    0x274ccac: lea    rdi,[rbx+0x5b20]
    0x274ccb3: call   1e136a0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::~StaticArray()@plt>
    0x274ccb8: lea    rdi,[rbx+0x3d20]
    0x274ccbf: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274ccc4: lea    rdi,[rbx+0x1f20]
    0x274cccb: call   1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    0x274ccd0: add    rbx,0x120
    0x274ccd7: mov    rdi,rbx
    0x274ccda: pop    rbx
    0x274ccdb: jmp    1ea7280 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::~StaticArray()@plt>
    */
    xp2::unimplemented(0x274cc90);
}

// XP2 pending 0x274cce0
GameCore::GameEras::Reflection::Variants1 & Variants1::operator=(const GameCore::GameEras::Reflection::Variants1 &) {
    /* XP2 assembly
    0x274cce0: push   r14
    0x274cce2: push   rbx
    0x274cce3: push   rax
    0x274cce4: mov    rbx,rsi
    0x274cce7: mov    r14,rdi
    0x274ccea: mov    edx,0x120
    0x274ccef: call   1e25e30 <memcpy@plt>
    0x274ccf4: lea    rdi,[r14+0x120]
    0x274ccfb: lea    rsi,[rbx+0x120]
    0x274cd02: call   1ecbde0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul> const&)@plt>
    0x274cd07: lea    rdi,[r14+0x1f20]
    0x274cd0e: lea    rsi,[rbx+0x1f20]
    0x274cd15: call   1ecbde0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul> const&)@plt>
    0x274cd1a: lea    rdi,[r14+0x3d20]
    0x274cd21: lea    rsi,[rbx+0x3d20]
    0x274cd28: call   1ecbde0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerScores1, 64ul> const&)@plt>
    0x274cd2d: lea    rdi,[r14+0x5b20]
    0x274cd34: lea    rsi,[rbx+0x5b20]
    0x274cd3b: call   1e5c990 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerChoices1, 64ul> const&)@plt>
    0x274cd40: lea    rdi,[r14+0x7520]
    0x274cd47: lea    rsi,[rbx+0x7520]
    0x274cd4e: call   1e475c0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul> const&)@plt>
    0x274cd53: lea    rdi,[r14+0x8320]
    0x274cd5a: add    rbx,0x8320
    0x274cd61: mov    rsi,rbx
    0x274cd64: call   1e475c0 <Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul>::operator=(Types::StaticArray<GameCore::GameEras::Reflection::PlayerThresholds1, 64ul> const&)@plt>
    0x274cd69: mov    rax,r14
    0x274cd6c: add    rsp,0x8
    0x274cd70: pop    rbx
    0x274cd71: pop    r14
    0x274cd73: ret
    */
    xp2::unimplemented(0x274cce0);
}

} // namespace xp2::GameCore::GameEras::Reflection
