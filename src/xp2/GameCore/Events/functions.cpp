#include "xp2/GameCore/Events/functions.hpp"

namespace xp2::GameCore::Events {

// XP2 pending 0x293b000
void Register() {
    /* XP2 assembly
    0x293b000: push   rbx
    0x293b001: call   1f310a0 <GameCore::Context::Globals::GetEngineUtility()@plt>
    0x293b006: mov    rbx,rax
    0x293b009: mov    rax,QWORD PTR [rbx]
    0x293b00c: mov    esi,0xc1300ee7
    0x293b011: mov    edx,0xf0548bb7
    0x293b016: mov    ecx,0x1
    0x293b01b: mov    rdi,rbx
    0x293b01e: call   QWORD PTR [rax+0x98]
    0x293b024: mov    rax,QWORD PTR [rbx]
    0x293b027: mov    esi,0xa60328c5
    0x293b02c: mov    edx,0xf0548bb7
    0x293b031: mov    ecx,0x1
    0x293b036: mov    rdi,rbx
    0x293b039: call   QWORD PTR [rax+0x98]
    0x293b03f: mov    rax,QWORD PTR [rbx]
    0x293b042: mov    esi,0xe23b112d
    0x293b047: mov    edx,0xf0548bb7
    0x293b04c: mov    ecx,0x1
    0x293b051: mov    rdi,rbx
    0x293b054: call   QWORD PTR [rax+0x98]
    0x293b05a: mov    rax,QWORD PTR [rbx]
    0x293b05d: mov    esi,0xc50d66d6
    0x293b062: mov    edx,0xf0548bb7
    0x293b067: mov    ecx,0x1
    0x293b06c: mov    rdi,rbx
    0x293b06f: call   QWORD PTR [rax+0x98]
    0x293b075: mov    rax,QWORD PTR [rbx]
    0x293b078: mov    esi,0xe992f3cd
    0x293b07d: mov    edx,0xf0548bb7
    0x293b082: mov    ecx,0x1
    0x293b087: mov    rdi,rbx
    0x293b08a: call   QWORD PTR [rax+0x98]
    0x293b090: mov    rax,QWORD PTR [rbx]
    0x293b093: mov    esi,0x6e8a2f93
    0x293b098: mov    edx,0xf0548bb7
    0x293b09d: mov    ecx,0x1
    0x293b0a2: mov    rdi,rbx
    0x293b0a5: call   QWORD PTR [rax+0x98]
    0x293b0ab: mov    rax,QWORD PTR [rbx]
    0x293b0ae: mov    esi,0x1d355e83
    0x293b0b3: mov    edx,0x23739f42
    0x293b0b8: mov    ecx,0x1
    0x293b0bd: mov    rdi,rbx
    0x293b0c0: call   QWORD PTR [rax+0x98]
    0x293b0c6: mov    rax,QWORD PTR [rbx]
    0x293b0c9: mov    esi,0x2842ce14
    0x293b0ce: mov    edx,0x23739f42
    0x293b0d3: mov    ecx,0x1
    0x293b0d8: mov    rdi,rbx
    0x293b0db: call   QWORD PTR [rax+0x98]
    0x293b0e1: mov    rax,QWORD PTR [rbx]
    0x293b0e4: mov    esi,0x4d2a6519
    0x293b0e9: mov    edx,0x23739f42
    0x293b0ee: mov    ecx,0x1
    0x293b0f3: mov    rdi,rbx
    0x293b0f6: call   QWORD PTR [rax+0x98]
    0x293b0fc: mov    rax,QWORD PTR [rbx]
    0x293b0ff: mov    esi,0x3182bc8e
    0x293b104: mov    edx,0x23739f42
    0x293b109: mov    ecx,0x1
    0x293b10e: mov    rdi,rbx
    0x293b111: call   QWORD PTR [rax+0x98]
    0x293b117: mov    rax,QWORD PTR [rbx]
    0x293b11a: mov    esi,0x10419f1f
    0x293b11f: mov    edx,0x23739f42
    0x293b124: mov    ecx,0x1
    0x293b129: mov    rdi,rbx
    0x293b12c: call   QWORD PTR [rax+0x98]
    0x293b132: mov    rax,QWORD PTR [rbx]
    0x293b135: mov    esi,0x51c84cba
    0x293b13a: mov    edx,0x23739f42
    0x293b13f: mov    ecx,0x1
    0x293b144: mov    rdi,rbx
    0x293b147: call   QWORD PTR [rax+0x98]
    0x293b14d: mov    rax,QWORD PTR [rbx]
    0x293b150: mov    esi,0x99e85ec6
    0x293b155: mov    edx,0x23739f42
    0x293b15a: mov    ecx,0x1
    0x293b15f: mov    rdi,rbx
    0x293b162: call   QWORD PTR [rax+0x98]
    0x293b168: mov    rax,QWORD PTR [rbx]
    0x293b16b: mov    esi,0x418bc436
    0x293b170: mov    edx,0x23739f42
    0x293b175: mov    ecx,0x1
    0x293b17a: mov    rdi,rbx
    0x293b17d: call   QWORD PTR [rax+0x98]
    0x293b183: mov    rax,QWORD PTR [rbx]
    0x293b186: mov    esi,0xc2f385c0
    0x293b18b: mov    edx,0x23739f42
    0x293b190: mov    ecx,0x1
    0x293b195: mov    rdi,rbx
    0x293b198: call   QWORD PTR [rax+0x98]
    0x293b19e: mov    rax,QWORD PTR [rbx]
    0x293b1a1: mov    rax,QWORD PTR [rax+0x98]
    0x293b1a8: mov    esi,0xf74afc79
    0x293b1ad: mov    edx,0xf343dc5a
    0x293b1b2: mov    ecx,0x1
    0x293b1b7: mov    rdi,rbx
    0x293b1ba: pop    rbx
    0x293b1bb: jmp    rax
    */
    xp2::unimplemented(0x293b000);
}

} // namespace xp2::GameCore::Events
