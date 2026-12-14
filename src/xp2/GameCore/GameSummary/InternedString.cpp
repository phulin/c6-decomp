#include "xp2/GameCore/GameSummary/InternedString.hpp"

namespace xp2::GameCore::GameSummary {

// XP2 pending 0x2d35560
InternedString::InternedString() {
    /* XP2 assembly
    0x2d35560: mov    QWORD PTR [rdi],0x0
    0x2d35567: ret
    */
    xp2::unimplemented(0x2d35560);
}

// XP2 pending 0x2d35570
InternedString::InternedString(const char * szString) {
    /* XP2 assembly
    0x2d35570: mov    QWORD PTR [rdi],0x0
    0x2d35577: test   rsi,rsi
    0x2d3557a: je     2d35584
    0x2d3557c: cmp    BYTE PTR [rsi],0x0
    0x2d3557f: je     2d35584
    0x2d35581: mov    QWORD PTR [rdi],rsi
    0x2d35584: ret
    */
    xp2::unimplemented(0x2d35570);
}

// XP2 pending 0x2d35590
const char * InternedString::c_str() const {
    /* XP2 assembly
    0x2d35590: mov    rax,QWORD PTR [rdi]
    0x2d35593: ret
    */
    xp2::unimplemented(0x2d35590);
}

// XP2 pending 0x2d355a0
bool InternedString::empty() const {
    /* XP2 assembly
    0x2d355a0: cmp    QWORD PTR [rdi],0x0
    0x2d355a4: sete   al
    0x2d355a7: ret
    */
    xp2::unimplemented(0x2d355a0);
}

// XP2 pending 0x2d355b0
bool InternedString::matches(const char * szOther) const {
    /* XP2 assembly
    0x2d355b0: push   rax
    0x2d355b1: test   rsi,rsi
    0x2d355b4: je     2d355dc
    0x2d355b6: mov    cl,BYTE PTR [rsi]
    0x2d355b8: cmp    cl,0x0
    0x2d355bb: sete   dl
    0x2d355be: mov    rdi,QWORD PTR [rdi]
    0x2d355c1: test   rdi,rdi
    0x2d355c4: sete   al
    0x2d355c7: and    al,dl
    0x2d355c9: cmp    cl,0x0
    0x2d355cc: je     2d355e3
    0x2d355ce: test   rdi,rdi
    0x2d355d1: je     2d355e3
    0x2d355d3: call   1e838c0 <Platform::strcmp(char const*, char const*)@plt>
    0x2d355d8: test   eax,eax
    0x2d355da: jmp    2d355e0
    0x2d355dc: cmp    QWORD PTR [rdi],0x0
    0x2d355e0: sete   al
    0x2d355e3: pop    rcx
    0x2d355e4: ret
    */
    xp2::unimplemented(0x2d355b0);
}

} // namespace xp2::GameCore::GameSummary
