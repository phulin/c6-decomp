#include "xp2/GameCore/GameEras/Reflection/PlayerScores1.hpp"

namespace xp2::GameCore::GameEras::Reflection {

// XP2 pending 0x274c3f0
PlayerScores1::PlayerScores1() {
    /* XP2 assembly
    0x274c3f0: jmp    1f57a50 <eastl::vector<int, eastl::allocator>::vector()@plt>
    */
    xp2::unimplemented(0x274c3f0);
}

// XP2 pending 0x274c420
GameCore::GameEras::Reflection::PlayerScores1 & PlayerScores1::operator=(const GameCore::GameEras::Reflection::PlayerScores1 &) {
    /* XP2 assembly
    0x274c420: push   r14
    0x274c422: push   rbx
    0x274c423: push   rax
    0x274c424: mov    r14,rsi
    0x274c427: mov    rbx,rdi
    0x274c42a: call   1ea69b0 <eastl::vector<int, eastl::allocator>::operator=(eastl::vector<int, eastl::allocator> const&)@plt>
    0x274c42f: movups xmm0,XMMWORD PTR [r14+0x20]
    0x274c434: movups xmm1,XMMWORD PTR [r14+0x30]
    0x274c439: movups xmm2,XMMWORD PTR [r14+0x40]
    0x274c43e: movups xmm3,XMMWORD PTR [r14+0x50]
    0x274c443: movups XMMWORD PTR [rbx+0x20],xmm0
    0x274c447: movups XMMWORD PTR [rbx+0x30],xmm1
    0x274c44b: movups XMMWORD PTR [rbx+0x40],xmm2
    0x274c44f: movups XMMWORD PTR [rbx+0x50],xmm3
    0x274c453: movups xmm0,XMMWORD PTR [r14+0x60]
    0x274c458: movups XMMWORD PTR [rbx+0x60],xmm0
    0x274c45c: mov    eax,DWORD PTR [r14+0x70]
    0x274c460: mov    DWORD PTR [rbx+0x70],eax
    0x274c463: mov    rax,rbx
    0x274c466: add    rsp,0x8
    0x274c46a: pop    rbx
    0x274c46b: pop    r14
    0x274c46d: ret
    */
    xp2::unimplemented(0x274c420);
}

// XP2 pending 0x274c470
PlayerScores1::~PlayerScores1() {
    /* XP2 assembly
    0x274c470: jmp    1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    */
    xp2::unimplemented(0x274c470);
}

// XP2 pending 0x274c600
bool PlayerScores1::operator!=(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const {
    /* XP2 assembly
    0x274c600: push   rax
    0x274c601: call   1f90fd0 <GameCore::GameEras::Reflection::PlayerScores1::operator==(GameCore::GameEras::Reflection::PlayerScores1 const&) const@plt>
    0x274c606: xor    al,0x1
    0x274c608: pop    rcx
    0x274c609: ret
    */
    xp2::unimplemented(0x274c600);
}

// XP2 pending 0x274c630
bool PlayerScores1::operator==(const GameCore::GameEras::Reflection::PlayerScores1 & rhs) const {
    /* XP2 assembly
    0x274c630: push   rbp
    0x274c631: push   r15
    0x274c633: push   r14
    0x274c635: push   rbx
    0x274c636: push   rax
    0x274c637: mov    r14,rsi
    0x274c63a: mov    r15,rdi
    0x274c63d: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c642: mov    ebp,eax
    0x274c644: mov    rdi,r14
    0x274c647: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c64c: cmp    ebp,eax
    0x274c64e: jne    274c792
    0x274c654: mov    rdi,r15
    0x274c657: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c65c: test   eax,eax
    0x274c65e: je     274c69d
    0x274c660: xor    ebp,ebp
    0x274c662: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x274c670: mov    rdi,r15
    0x274c673: mov    esi,ebp
    0x274c675: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274c67a: mov    ebx,DWORD PTR [rax]
    0x274c67c: mov    rdi,r14
    0x274c67f: mov    esi,ebp
    0x274c681: call   1ec5cc0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int) const@plt>
    0x274c686: cmp    ebx,DWORD PTR [rax]
    0x274c688: jne    274c792
    0x274c68e: add    ebp,0x1
    0x274c691: mov    rdi,r15
    0x274c694: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x274c699: cmp    ebp,eax
    0x274c69b: jb     274c670
    0x274c69d: mov    eax,DWORD PTR [r15+0x20]
    0x274c6a1: cmp    eax,DWORD PTR [r14+0x20]
    0x274c6a5: jne    274c792
    0x274c6ab: mov    eax,DWORD PTR [r15+0x24]
    0x274c6af: cmp    eax,DWORD PTR [r14+0x24]
    0x274c6b3: jne    274c792
    0x274c6b9: mov    eax,DWORD PTR [r15+0x30]
    0x274c6bd: cmp    eax,DWORD PTR [r14+0x30]
    0x274c6c1: jne    274c792
    0x274c6c7: mov    eax,DWORD PTR [r15+0x34]
    0x274c6cb: cmp    eax,DWORD PTR [r14+0x34]
    0x274c6cf: jne    274c792
    0x274c6d5: mov    eax,DWORD PTR [r15+0x38]
    0x274c6d9: cmp    eax,DWORD PTR [r14+0x38]
    0x274c6dd: jne    274c792
    0x274c6e3: mov    eax,DWORD PTR [r15+0x3c]
    0x274c6e7: cmp    eax,DWORD PTR [r14+0x3c]
    0x274c6eb: jne    274c792
    0x274c6f1: mov    eax,DWORD PTR [r15+0x40]
    0x274c6f5: cmp    eax,DWORD PTR [r14+0x40]
    0x274c6f9: jne    274c792
    0x274c6ff: mov    eax,DWORD PTR [r15+0x44]
    0x274c703: cmp    eax,DWORD PTR [r14+0x44]
    0x274c707: jne    274c792
    0x274c70d: mov    eax,DWORD PTR [r15+0x48]
    0x274c711: cmp    eax,DWORD PTR [r14+0x48]
    0x274c715: jne    274c792
    0x274c717: mov    eax,DWORD PTR [r15+0x4c]
    0x274c71b: cmp    eax,DWORD PTR [r14+0x4c]
    0x274c71f: jne    274c792
    0x274c721: mov    eax,DWORD PTR [r15+0x50]
    0x274c725: cmp    eax,DWORD PTR [r14+0x50]
    0x274c729: jne    274c792
    0x274c72b: mov    eax,DWORD PTR [r15+0x54]
    0x274c72f: cmp    eax,DWORD PTR [r14+0x54]
    0x274c733: jne    274c792
    0x274c735: mov    eax,DWORD PTR [r15+0x58]
    0x274c739: cmp    eax,DWORD PTR [r14+0x58]
    0x274c73d: jne    274c792
    0x274c73f: mov    eax,DWORD PTR [r15+0x5c]
    0x274c743: cmp    eax,DWORD PTR [r14+0x5c]
    0x274c747: jne    274c792
    0x274c749: mov    eax,DWORD PTR [r15+0x60]
    0x274c74d: cmp    eax,DWORD PTR [r14+0x60]
    0x274c751: jne    274c792
    0x274c753: mov    eax,DWORD PTR [r15+0x64]
    0x274c757: cmp    eax,DWORD PTR [r14+0x64]
    0x274c75b: jne    274c792
    0x274c75d: mov    eax,DWORD PTR [r15+0x68]
    0x274c761: cmp    eax,DWORD PTR [r14+0x68]
    0x274c765: jne    274c792
    0x274c767: mov    eax,DWORD PTR [r15+0x6c]
    0x274c76b: cmp    eax,DWORD PTR [r14+0x6c]
    0x274c76f: jne    274c792
    0x274c771: mov    eax,DWORD PTR [r15+0x28]
    0x274c775: cmp    eax,DWORD PTR [r14+0x28]
    0x274c779: jne    274c792
    0x274c77b: mov    eax,DWORD PTR [r15+0x2c]
    0x274c77f: cmp    eax,DWORD PTR [r14+0x2c]
    0x274c783: jne    274c792
    0x274c785: mov    eax,DWORD PTR [r15+0x70]
    0x274c789: cmp    eax,DWORD PTR [r14+0x70]
    0x274c78d: sete   al
    0x274c790: jmp    274c794
    0x274c792: xor    eax,eax
    0x274c794: add    rsp,0x8
    0x274c798: pop    rbx
    0x274c799: pop    r14
    0x274c79b: pop    r15
    0x274c79d: pop    rbp
    0x274c79e: ret
    */
    xp2::unimplemented(0x274c630);
}

} // namespace xp2::GameCore::GameEras::Reflection
