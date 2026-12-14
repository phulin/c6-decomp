#include "xp2/GameEffects/Collections/AllianceTradeRoutes.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x239a210
// XP2 pending 0x239a300
AllianceTradeRoutes::~AllianceTradeRoutes() {
    /* XP2 assembly
    0x239a210: push   rbp
    0x239a211: push   r15
    0x239a213: push   r14
    0x239a215: push   r13
    0x239a217: push   r12
    0x239a219: push   rbx
    0x239a21a: push   rax
    0x239a21b: mov    rbx,rdi
    0x239a21e: mov    rax,QWORD PTR [rip+0x1774d33]        # 3b0ef58 <vtable for GameEffects::Collections::AllianceTradeRoutes+0xde598>
    0x239a225: add    rax,0x10
    0x239a229: mov    QWORD PTR [rbx],rax
    0x239a22c: lea    r14,[rbx+0x58]
    0x239a230: mov    rdi,r14
    0x239a233: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a238: lea    r15,[rbx+0x78]
    0x239a23c: mov    rdi,r15
    0x239a23f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a244: lea    r12,[rbx+0x68]
    0x239a248: mov    rdi,r12
    0x239a24b: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a250: lea    r13,[rbx+0x88]
    0x239a257: mov    rdi,r13
    0x239a25a: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a25f: lea    rbp,[rbx+0x98]
    0x239a266: mov    rdi,rbp
    0x239a269: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x239a26e: mov    rdi,rbp
    0x239a271: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a276: mov    rdi,r13
    0x239a279: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a27e: mov    rdi,r15
    0x239a281: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a286: mov    rdi,r12
    0x239a289: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a28e: mov    rdi,r14
    0x239a291: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a296: mov    rdi,rbx
    0x239a299: add    rsp,0x8
    0x239a29d: pop    rbx
    0x239a29e: pop    r12
    0x239a2a0: pop    r13
    0x239a2a2: pop    r14
    0x239a2a4: pop    r15
    0x239a2a6: pop    rbp
    0x239a2a7: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239a2ac: mov    rbp,rax
    0x239a2af: lea    rdi,[rbx+0x98]
    0x239a2b6: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2bb: lea    rdi,[rbx+0x88]
    0x239a2c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2c7: lea    rdi,[rbx+0x78]
    0x239a2cb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2d0: lea    rdi,[rbx+0x68]
    0x239a2d4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2d9: mov    rdi,r14
    0x239a2dc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x239a2e1: mov    rdi,rbx
    0x239a2e4: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x239a2e9: mov    rdi,rbp
    0x239a2ec: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x239a300: push   rbx
    0x239a301: mov    rbx,rdi
    0x239a304: call   1eb1530 <GameEffects::Collections::AllianceTradeRoutes::~AllianceTradeRoutes()@plt>
    0x239a309: mov    rdi,rbx
    0x239a30c: pop    rbx
    0x239a30d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x239a210);
}

// XP2 pending 0x239a330
void AllianceTradeRoutes::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x239a330: ret
    */
    xp2::unimplemented(0x239a330);
}

// XP2 pending 0x25642e0
AllianceTradeRoutes::AllianceTradeRoutes() {
    /* XP2 assembly
    0x25642e0: push   rbp
    0x25642e1: push   r15
    0x25642e3: push   r14
    0x25642e5: push   r13
    0x25642e7: push   r12
    0x25642e9: push   rbx
    0x25642ea: push   rax
    0x25642eb: mov    rbx,rdi
    0x25642ee: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x25642f3: mov    rax,QWORD PTR [rip+0x15aac5e]        # 3b0ef58 <vtable for GameEffects::Collections::AllianceTradeRoutes+0xde598>
    0x25642fa: add    rax,0x10
    0x25642fe: mov    QWORD PTR [rbx],rax
    0x2564301: lea    r14,[rbx+0x58]
    0x2564305: mov    rdi,r14
    0x2564308: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x256430d: lea    r15,[rbx+0x68]
    0x2564311: mov    rdi,r15
    0x2564314: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564319: lea    r13,[rbx+0x78]
    0x256431d: mov    rdi,r13
    0x2564320: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564325: lea    rbp,[rbx+0x88]
    0x256432c: mov    rdi,rbp
    0x256432f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564334: lea    rdi,[rbx+0x98]
    0x256433b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2564340: add    rsp,0x8
    0x2564344: pop    rbx
    0x2564345: pop    r12
    0x2564347: pop    r13
    0x2564349: pop    r14
    0x256434b: pop    r15
    0x256434d: pop    rbp
    0x256434e: ret
    0x256434f: mov    r12,rax
    0x2564352: mov    rdi,rbp
    0x2564355: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x256435a: jmp    256435f
    0x256435c: mov    r12,rax
    0x256435f: mov    rdi,r13
    0x2564362: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2564367: jmp    256436c
    0x2564369: mov    r12,rax
    0x256436c: mov    rdi,r15
    0x256436f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2564374: jmp    2564379
    0x2564376: mov    r12,rax
    0x2564379: mov    rdi,r14
    0x256437c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2564381: jmp    2564386
    0x2564383: mov    r12,rax
    0x2564386: mov    rdi,rbx
    0x2564389: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x256438e: mov    rdi,r12
    0x2564391: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x25642e0);
}

} // namespace xp2::GameEffects::Collections
