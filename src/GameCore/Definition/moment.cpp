#include "GameCore/Definition/moment.hpp"

namespace GameCore::Definition {

// XP2 pending 0x2202860
void Moment::SetBackgroundTexture(const char * backgroundTexture) {
    /* XP2 assembly
    0x2202860: push   r14
    0x2202862: push   rbx
    0x2202863: push   rax
    0x2202864: mov    rbx,rdi
    0x2202867: test   rsi,rsi
    0x220286a: je     2202896
    0x220286c: mov    r14,rsp
    0x220286f: mov    rdi,r14
    0x2202872: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202877: add    rbx,0x38
    0x220287b: mov    rdi,rbx
    0x220287e: mov    rsi,r14
    0x2202881: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202886: mov    rdi,rsp
    0x2202889: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220288e: add    rsp,0x8
    0x2202892: pop    rbx
    0x2202893: pop    r14
    0x2202895: ret
    0x2202896: add    rbx,0x38
    0x220289a: mov    rdi,rbx
    0x220289d: add    rsp,0x8
    0x22028a1: pop    rbx
    0x22028a2: pop    r14
    0x22028a4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22028a9: mov    rbx,rax
    0x22028ac: mov    rdi,rsp
    0x22028af: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22028b4: mov    rdi,rbx
    0x22028b7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2202860);
}

// XP2 pending 0x22028c0
void Moment::SetCommemorationType(const char * commemorationType) {
    /* XP2 assembly
    0x22028c0: push   r14
    0x22028c2: push   rbx
    0x22028c3: push   rax
    0x22028c4: mov    rbx,rdi
    0x22028c7: test   rsi,rsi
    0x22028ca: je     22028f6
    0x22028cc: mov    r14,rsp
    0x22028cf: mov    rdi,r14
    0x22028d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22028d7: add    rbx,0x48
    0x22028db: mov    rdi,rbx
    0x22028de: mov    rsi,r14
    0x22028e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22028e6: mov    rdi,rsp
    0x22028e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22028ee: add    rsp,0x8
    0x22028f2: pop    rbx
    0x22028f3: pop    r14
    0x22028f5: ret
    0x22028f6: add    rbx,0x48
    0x22028fa: mov    rdi,rbx
    0x22028fd: add    rsp,0x8
    0x2202901: pop    rbx
    0x2202902: pop    r14
    0x2202904: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202909: mov    rbx,rax
    0x220290c: mov    rdi,rsp
    0x220290f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202914: mov    rdi,rbx
    0x2202917: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22028c0);
}

// XP2 pending 0x2202920
void Moment::SetDescription(const char * description) {
    /* XP2 assembly
    0x2202920: add    rdi,0xa8
    0x2202927: test   rsi,rsi
    0x220292a: je     2202931
    0x220292c: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2202931: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2202920);
}

// XP2 pending 0x2202940
void Moment::SetIconTexture(const char * iconTexture) {
    /* XP2 assembly
    0x2202940: push   r14
    0x2202942: push   rbx
    0x2202943: push   rax
    0x2202944: mov    rbx,rdi
    0x2202947: test   rsi,rsi
    0x220294a: je     2202976
    0x220294c: mov    r14,rsp
    0x220294f: mov    rdi,r14
    0x2202952: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202957: add    rbx,0x58
    0x220295b: mov    rdi,rbx
    0x220295e: mov    rsi,r14
    0x2202961: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202966: mov    rdi,rsp
    0x2202969: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x220296e: add    rsp,0x8
    0x2202972: pop    rbx
    0x2202973: pop    r14
    0x2202975: ret
    0x2202976: add    rbx,0x58
    0x220297a: mov    rdi,rbx
    0x220297d: add    rsp,0x8
    0x2202981: pop    rbx
    0x2202982: pop    r14
    0x2202984: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202989: mov    rbx,rax
    0x220298c: mov    rdi,rsp
    0x220298f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202994: mov    rdi,rbx
    0x2202997: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2202940);
}

// XP2 pending 0x22029a0
void Moment::SetInstanceDescription(const char * instanceDescription) {
    /* XP2 assembly
    0x22029a0: push   r14
    0x22029a2: push   rbx
    0x22029a3: push   rax
    0x22029a4: mov    rbx,rdi
    0x22029a7: test   rsi,rsi
    0x22029aa: je     22029d9
    0x22029ac: mov    r14,rsp
    0x22029af: mov    rdi,r14
    0x22029b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x22029b7: add    rbx,0xb8
    0x22029be: mov    rdi,rbx
    0x22029c1: mov    rsi,r14
    0x22029c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x22029c9: mov    rdi,rsp
    0x22029cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22029d1: add    rsp,0x8
    0x22029d5: pop    rbx
    0x22029d6: pop    r14
    0x22029d8: ret
    0x22029d9: add    rbx,0xb8
    0x22029e0: mov    rdi,rbx
    0x22029e3: add    rsp,0x8
    0x22029e7: pop    rbx
    0x22029e8: pop    r14
    0x22029ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x22029ef: mov    rbx,rax
    0x22029f2: mov    rdi,rsp
    0x22029f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22029fa: mov    rdi,rbx
    0x22029fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x22029a0);
}

// XP2 pending 0x2202a10
void Moment::SetMaximumGameEra(const char * maximumGameEra) {
    /* XP2 assembly
    0x2202a10: push   r14
    0x2202a12: push   rbx
    0x2202a13: push   rax
    0x2202a14: mov    rbx,rdi
    0x2202a17: test   rsi,rsi
    0x2202a1a: je     2202a46
    0x2202a1c: mov    r14,rsp
    0x2202a1f: mov    rdi,r14
    0x2202a22: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202a27: add    rbx,0x68
    0x2202a2b: mov    rdi,rbx
    0x2202a2e: mov    rsi,r14
    0x2202a31: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202a36: mov    rdi,rsp
    0x2202a39: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202a3e: add    rsp,0x8
    0x2202a42: pop    rbx
    0x2202a43: pop    r14
    0x2202a45: ret
    0x2202a46: add    rbx,0x68
    0x2202a4a: mov    rdi,rbx
    0x2202a4d: add    rsp,0x8
    0x2202a51: pop    rbx
    0x2202a52: pop    r14
    0x2202a54: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202a59: mov    rbx,rax
    0x2202a5c: mov    rdi,rsp
    0x2202a5f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202a64: mov    rdi,rbx
    0x2202a67: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2202a10);
}

// XP2 pending 0x2202a70
void Moment::SetMinimumGameEra(const char * minimumGameEra) {
    /* XP2 assembly
    0x2202a70: push   r14
    0x2202a72: push   rbx
    0x2202a73: push   rax
    0x2202a74: mov    rbx,rdi
    0x2202a77: test   rsi,rsi
    0x2202a7a: je     2202aa6
    0x2202a7c: mov    r14,rsp
    0x2202a7f: mov    rdi,r14
    0x2202a82: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202a87: add    rbx,0x78
    0x2202a8b: mov    rdi,rbx
    0x2202a8e: mov    rsi,r14
    0x2202a91: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202a96: mov    rdi,rsp
    0x2202a99: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202a9e: add    rsp,0x8
    0x2202aa2: pop    rbx
    0x2202aa3: pop    r14
    0x2202aa5: ret
    0x2202aa6: add    rbx,0x78
    0x2202aaa: mov    rdi,rbx
    0x2202aad: add    rsp,0x8
    0x2202ab1: pop    rbx
    0x2202ab2: pop    r14
    0x2202ab4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202ab9: mov    rbx,rax
    0x2202abc: mov    rdi,rsp
    0x2202abf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202ac4: mov    rdi,rbx
    0x2202ac7: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2202a70);
}

// XP2 pending 0x2202ad0
void Moment::SetMomentIllustrationType(const char * momentIllustrationType) {
    /* XP2 assembly
    0x2202ad0: push   r14
    0x2202ad2: push   rbx
    0x2202ad3: push   rax
    0x2202ad4: mov    rbx,rdi
    0x2202ad7: test   rsi,rsi
    0x2202ada: je     2202b09
    0x2202adc: mov    r14,rsp
    0x2202adf: mov    rdi,r14
    0x2202ae2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202ae7: add    rbx,0x88
    0x2202aee: mov    rdi,rbx
    0x2202af1: mov    rsi,r14
    0x2202af4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202af9: mov    rdi,rsp
    0x2202afc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202b01: add    rsp,0x8
    0x2202b05: pop    rbx
    0x2202b06: pop    r14
    0x2202b08: ret
    0x2202b09: add    rbx,0x88
    0x2202b10: mov    rdi,rbx
    0x2202b13: add    rsp,0x8
    0x2202b17: pop    rbx
    0x2202b18: pop    r14
    0x2202b1a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202b1f: mov    rbx,rax
    0x2202b22: mov    rdi,rsp
    0x2202b25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202b2a: mov    rdi,rbx
    0x2202b2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2202ad0);
}

// XP2 pending 0x2202b40
void Moment::SetMomentType(const char * momentType) {
    /* XP2 assembly
    0x2202b40: push   r14
    0x2202b42: push   rbx
    0x2202b43: push   rax
    0x2202b44: mov    rbx,rsi
    0x2202b47: mov    r14,rdi
    0x2202b4a: lea    rdi,[r14+0x30]
    0x2202b4e: test   rbx,rbx
    0x2202b51: je     2202b65
    0x2202b53: mov    rsi,rbx
    0x2202b56: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2202b5b: mov    rdi,rbx
    0x2202b5e: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2202b63: jmp    2202b6c
    0x2202b65: call   1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    0x2202b6a: xor    eax,eax
    0x2202b6c: mov    DWORD PTR [r14+0x18],eax
    0x2202b70: add    rsp,0x8
    0x2202b74: pop    rbx
    0x2202b75: pop    r14
    0x2202b77: ret
    */
    ::xp2::unimplemented(0x2202b40);
}

// XP2 pending 0x2202b80
void Moment::SetName(const char * name) {
    /* XP2 assembly
    0x2202b80: add    rdi,0xb0
    0x2202b87: test   rsi,rsi
    0x2202b8a: je     2202b91
    0x2202b8c: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2202b91: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    ::xp2::unimplemented(0x2202b80);
}

// XP2 pending 0x2202ba0
void Moment::SetObsoleteEra(const char * obsoleteEra) {
    /* XP2 assembly
    0x2202ba0: push   r14
    0x2202ba2: push   rbx
    0x2202ba3: push   rax
    0x2202ba4: mov    rbx,rdi
    0x2202ba7: test   rsi,rsi
    0x2202baa: je     2202bd9
    0x2202bac: mov    r14,rsp
    0x2202baf: mov    rdi,r14
    0x2202bb2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2202bb7: add    rbx,0x98
    0x2202bbe: mov    rdi,rbx
    0x2202bc1: mov    rsi,r14
    0x2202bc4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2202bc9: mov    rdi,rsp
    0x2202bcc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202bd1: add    rsp,0x8
    0x2202bd5: pop    rbx
    0x2202bd6: pop    r14
    0x2202bd8: ret
    0x2202bd9: add    rbx,0x98
    0x2202be0: mov    rdi,rbx
    0x2202be3: add    rsp,0x8
    0x2202be7: pop    rbx
    0x2202be8: pop    r14
    0x2202bea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x2202bef: mov    rbx,rax
    0x2202bf2: mov    rdi,rsp
    0x2202bf5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2202bfa: mov    rdi,rbx
    0x2202bfd: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2202ba0);
}

// XP2 pending 0x223ed30
void Moment::Construct() {
    /* XP2 assembly
    0x223ed30: push   rbp
    0x223ed31: push   r15
    0x223ed33: push   r14
    0x223ed35: push   r13
    0x223ed37: push   r12
    0x223ed39: push   rbx
    0x223ed3a: sub    rsp,0x38
    0x223ed3e: mov    rbx,rdi
    0x223ed41: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x223ed46: mov    rax,QWORD PTR [rip+0x18ded2b]        # 3b1da78 <vtable for GameCore::Definition::Moment+0xf7a10>
    0x223ed4d: add    rax,0x10
    0x223ed51: mov    QWORD PTR [rbx],rax
    0x223ed54: lea    rdi,[rbx+0x20]
    0x223ed58: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223ed5d: lea    rdi,[rbx+0x28]
    0x223ed61: call   1f3cd60 <GameCore::Optional<int>::Optional()@plt>
    0x223ed66: lea    r14,[rbx+0x30]
    0x223ed6a: mov    rdi,r14
    0x223ed6d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ed72: lea    rbp,[rbx+0x38]
    0x223ed76: mov    rdi,rbp
    0x223ed79: mov    QWORD PTR [rsp+0x30],r14
    0x223ed7e: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ed83: lea    r15,[rbx+0x48]
    0x223ed87: mov    rdi,r15
    0x223ed8a: mov    QWORD PTR [rsp+0x28],rbp
    0x223ed8f: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ed94: lea    r12,[rbx+0x58]
    0x223ed98: mov    rdi,r12
    0x223ed9b: mov    QWORD PTR [rsp+0x20],r15
    0x223eda0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223eda5: lea    rbp,[rbx+0x68]
    0x223eda9: mov    rdi,rbp
    0x223edac: mov    QWORD PTR [rsp+0x18],r12
    0x223edb1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223edb6: lea    r14,[rbx+0x78]
    0x223edba: mov    rdi,r14
    0x223edbd: mov    QWORD PTR [rsp+0x10],rbp
    0x223edc2: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223edc7: lea    r15,[rbx+0x88]
    0x223edce: mov    rdi,r15
    0x223edd1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223edd6: lea    r12,[rbx+0x98]
    0x223eddd: mov    rdi,r12
    0x223ede0: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ede5: lea    r13,[rbx+0xa8]
    0x223edec: mov    rdi,r13
    0x223edef: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223edf4: lea    rbp,[rbx+0xb0]
    0x223edfb: mov    rdi,rbp
    0x223edfe: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x223ee03: lea    rdi,[rbx+0xb8]
    0x223ee0a: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x223ee0f: add    rsp,0x38
    0x223ee13: pop    rbx
    0x223ee14: pop    r12
    0x223ee16: pop    r13
    0x223ee18: pop    r14
    0x223ee1a: pop    r15
    0x223ee1c: pop    rbp
    0x223ee1d: ret
    0x223ee1e: mov    QWORD PTR [rsp+0x8],rax
    0x223ee23: mov    rdi,rbp
    0x223ee26: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ee2b: jmp    223ee32
    0x223ee2d: mov    QWORD PTR [rsp+0x8],rax
    0x223ee32: mov    rdi,r13
    0x223ee35: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ee3a: jmp    223ee41
    0x223ee3c: mov    QWORD PTR [rsp+0x8],rax
    0x223ee41: mov    rdi,r12
    0x223ee44: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee49: jmp    223ee50
    0x223ee4b: mov    QWORD PTR [rsp+0x8],rax
    0x223ee50: mov    rdi,r15
    0x223ee53: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee58: jmp    223ee5f
    0x223ee5a: mov    QWORD PTR [rsp+0x8],rax
    0x223ee5f: mov    rdi,r14
    0x223ee62: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee67: mov    rdi,QWORD PTR [rsp+0x10]
    0x223ee6c: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee71: mov    rdi,QWORD PTR [rsp+0x18]
    0x223ee76: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee7b: mov    rdi,QWORD PTR [rsp+0x20]
    0x223ee80: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee85: mov    rdi,QWORD PTR [rsp+0x28]
    0x223ee8a: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x223ee8f: mov    rdi,QWORD PTR [rsp+0x30]
    0x223ee94: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x223ee99: mov    rdi,rbx
    0x223ee9c: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x223eea1: mov    rdi,QWORD PTR [rsp+0x8]
    0x223eea6: call   1f76d40 <_Unwind_Resume@plt>
    0x223eeab: mov    QWORD PTR [rsp+0x8],rax
    0x223eeb0: jmp    223ee67
    0x223eeb2: mov    QWORD PTR [rsp+0x8],rax
    0x223eeb7: jmp    223ee71
    0x223eeb9: mov    QWORD PTR [rsp+0x8],rax
    0x223eebe: jmp    223ee7b
    0x223eec0: mov    QWORD PTR [rsp+0x8],rax
    0x223eec5: jmp    223ee85
    0x223eec7: mov    QWORD PTR [rsp+0x8],rax
    0x223eecc: jmp    223ee8f
    0x223eece: mov    QWORD PTR [rsp+0x8],rax
    0x223eed3: jmp    223ee99
    */
    ::xp2::unimplemented(0x223ed30);
}

// XP2 pending 0x223eee0
void Moment::SetDatabaseRowId(int32_t rowId) {
    /* XP2 assembly
    0x223eee0: mov    DWORD PTR [rdi+0x10],esi
    0x223eee3: ret
    */
    ::xp2::unimplemented(0x223eee0);
}

// XP2 pending 0x223eef0
void Moment::SetEraScore(const ::xp2::Type<"GameCore::Optional<int>"> & eraScore) {
    /* XP2 assembly
    0x223eef0: add    rdi,0x20
    0x223eef4: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x223eef0);
}

// XP2 pending 0x223ef00
void Moment::SetInterestLevel(int32_t interestLevel) {
    /* XP2 assembly
    0x223ef00: mov    DWORD PTR [rdi+0x1c],esi
    0x223ef03: ret
    */
    ::xp2::unimplemented(0x223ef00);
}

// XP2 pending 0x223ef10
void Moment::SetRepeatTurnCooldown(const ::xp2::Type<"GameCore::Optional<int>"> & repeatTurnCooldown) {
    /* XP2 assembly
    0x223ef10: add    rdi,0x28
    0x223ef14: jmp    1faccc0 <GameCore::Optional<int>::operator=(GameCore::Optional<int> const&)@plt>
    */
    ::xp2::unimplemented(0x223ef10);
}

// XP2 pending 0x227df80
// XP2 pending 0x227e010
void Moment::Destruct() {
    /* XP2 assembly
    0x227df80: push   rbx
    0x227df81: mov    rbx,rdi
    0x227df84: mov    rax,QWORD PTR [rip+0x189faed]        # 3b1da78 <vtable for GameCore::Definition::Moment+0xf7a10>
    0x227df8b: add    rax,0x10
    0x227df8f: mov    QWORD PTR [rbx],rax
    0x227df92: lea    rdi,[rbx+0xb8]
    0x227df99: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227df9e: lea    rdi,[rbx+0xb0]
    0x227dfa5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dfaa: lea    rdi,[rbx+0xa8]
    0x227dfb1: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227dfb6: lea    rdi,[rbx+0x98]
    0x227dfbd: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfc2: lea    rdi,[rbx+0x88]
    0x227dfc9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfce: lea    rdi,[rbx+0x78]
    0x227dfd2: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfd7: lea    rdi,[rbx+0x68]
    0x227dfdb: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfe0: lea    rdi,[rbx+0x58]
    0x227dfe4: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dfe9: lea    rdi,[rbx+0x48]
    0x227dfed: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dff2: lea    rdi,[rbx+0x38]
    0x227dff6: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x227dffb: lea    rdi,[rbx+0x30]
    0x227dfff: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x227e004: mov    rdi,rbx
    0x227e007: pop    rbx
    0x227e008: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x227e010: push   rbx
    0x227e011: mov    rbx,rdi
    0x227e014: call   1f0a0e0 <GameCore::Definition::Moment::~Moment()@plt>
    0x227e019: mov    rdi,rbx
    0x227e01c: pop    rbx
    0x227e01d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x227df80);
}

// XP2 pending 0x2299d30
int32_t Moment::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2299d30: mov    eax,DWORD PTR [rdi+0x10]
    0x2299d33: ret
    */
    ::xp2::unimplemented(0x2299d30);
}

// XP2 pending 0x2299d50
void Moment::SetCommemorationReference(const GameCore::Definition::CommemorationType * commemorationReference) {
    /* XP2 assembly
    0x2299d50: mov    QWORD PTR [rdi+0xc8],rsi
    0x2299d57: ret
    */
    ::xp2::unimplemented(0x2299d50);
}

// XP2 pending 0x2299d80
void Moment::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) {
    /* XP2 assembly
    0x2299d80: mov    QWORD PTR [rdi+0xd0],rsi
    0x2299d87: ret
    */
    ::xp2::unimplemented(0x2299d80);
}

// XP2 pending 0x2299db0
void Moment::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) {
    /* XP2 assembly
    0x2299db0: mov    QWORD PTR [rdi+0xd8],rsi
    0x2299db7: ret
    */
    ::xp2::unimplemented(0x2299db0);
}

// XP2 pending 0x2299de0
void Moment::SetObsoleteEraReference(const GameCore::Definition::Era * obsoleteEraReference) {
    /* XP2 assembly
    0x2299de0: mov    QWORD PTR [rdi+0xe0],rsi
    0x2299de7: ret
    */
    ::xp2::unimplemented(0x2299de0);
}

// XP2 pending 0x22e6490
void Moment::SetCollectionIndex(uint32_t index) {
    /* XP2 assembly
    0x22e6490: mov    DWORD PTR [rdi+0x14],esi
    0x22e6493: ret
    */
    ::xp2::unimplemented(0x22e6490);
}

// XP2 pending 0x231cf40
void Moment::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231cf40: push   r14
    0x231cf42: push   rbx
    0x231cf43: push   rax
    0x231cf44: mov    r14,rsi
    0x231cf47: mov    rbx,rdi
    0x231cf4a: call   1eaf450 <GameCore::Definition::Moment::GetTypeName() const@plt>
    0x231cf4f: mov    rdi,rbx
    0x231cf52: mov    rsi,r14
    0x231cf55: mov    rdx,rax
    0x231cf58: add    rsp,0x8
    0x231cf5c: pop    rbx
    0x231cf5d: pop    r14
    0x231cf5f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    ::xp2::unimplemented(0x231cf40);
}

// XP2 pending 0x231cf70
const char * Moment::GetTypeName() const {
    /* XP2 assembly
    0x231cf70: add    rdi,0x30
    0x231cf74: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x231cf70);
}

// XP2 pending 0x242fb40
const char * Moment::GetCommemorationType() const {
    /* XP2 assembly
    0x242fb40: push   rbx
    0x242fb41: mov    rbx,rdi
    0x242fb44: add    rbx,0x48
    0x242fb48: mov    rdi,rbx
    0x242fb4b: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x242fb50: test   al,al
    0x242fb52: je     242fb65
    0x242fb54: mov    rdi,rbx
    0x242fb57: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x242fb5c: mov    rdi,rax
    0x242fb5f: pop    rbx
    0x242fb60: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x242fb65: xor    eax,eax
    0x242fb67: pop    rbx
    0x242fb68: ret
    */
    ::xp2::unimplemented(0x242fb40);
}

// XP2 pending 0x2792100
int32_t Moment::GetInterestLevel() const {
    /* XP2 assembly
    0x2792100: mov    eax,DWORD PTR [rdi+0x1c]
    0x2792103: ret
    */
    ::xp2::unimplemented(0x2792100);
}

// XP2 pending 0x2792530
const char * Moment::GetMomentType() const {
    /* XP2 assembly
    0x2792530: add    rdi,0x30
    0x2792534: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    ::xp2::unimplemented(0x2792530);
}

// XP2 pending 0x295be90
uint32_t Moment::GetCollectionIndex() const {
    /* XP2 assembly
    0x295be90: mov    eax,DWORD PTR [rdi+0x14]
    0x295be93: ret
    */
    ::xp2::unimplemented(0x295be90);
}

} // namespace GameCore::Definition
