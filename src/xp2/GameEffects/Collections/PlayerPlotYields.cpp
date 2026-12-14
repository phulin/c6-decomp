#include "xp2/GameEffects/Collections/PlayerPlotYields.hpp"

namespace xp2::GameEffects::Collections {

// XP2 pending 0x2341d50
// XP2 pending 0x2341db0
PlayerPlotYields::~PlayerPlotYields() {
    /* XP2 assembly
    0x2341d50: push   r15
    0x2341d52: push   r14
    0x2341d54: push   rbx
    0x2341d55: mov    rbx,rdi
    0x2341d58: mov    rax,QWORD PTR [rip+0x17db1d9]        # 3b1cf38 <vtable for GameEffects::Collections::PlayerPlotYields+0xf3980>
    0x2341d5f: add    rax,0x10
    0x2341d63: mov    QWORD PTR [rbx],rax
    0x2341d66: lea    r14,[rbx+0x68]
    0x2341d6a: mov    rdi,r14
    0x2341d6d: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2341d72: mov    rdi,r14
    0x2341d75: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341d7a: mov    rdi,rbx
    0x2341d7d: pop    rbx
    0x2341d7e: pop    r14
    0x2341d80: pop    r15
    0x2341d82: jmp    1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2341d87: mov    r15,rax
    0x2341d8a: mov    rdi,r14
    0x2341d8d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2341d92: mov    rdi,rbx
    0x2341d95: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x2341d9a: mov    rdi,r15
    0x2341d9d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2341db0: push   rbx
    0x2341db1: mov    rbx,rdi
    0x2341db4: call   1f8f9b0 <GameEffects::Collections::PlayerPlotYields::~PlayerPlotYields()@plt>
    0x2341db9: mov    rdi,rbx
    0x2341dbc: pop    rbx
    0x2341dbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2341d50);
}

// XP2 pending 0x2341dd0
const char * PlayerPlotYields::GetTypeName() {
    /* XP2 assembly
    0x2341dd0: lea    rax,[rip+0xad2003]        # 2e13dda <typeinfo name for std::__1::__function::__base<void (GameCore::Trade::Route const&)>+0x232a>
    0x2341dd7: ret
    */
    xp2::unimplemented(0x2341dd0);
}

// XP2 pending 0x2341de0
void PlayerPlotYields::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2341de0: ret
    */
    xp2::unimplemented(0x2341de0);
}

// XP2 pending 0x24640b0
PlayerPlotYields::PlayerPlotYields() {
    /* XP2 assembly
    0x24640b0: push   r14
    0x24640b2: push   rbx
    0x24640b3: push   rax
    0x24640b4: mov    rbx,rdi
    0x24640b7: call   1ecd0e0 <GameEffects::Collections::SimpleCollection::SimpleCollection()@plt>
    0x24640bc: mov    rax,QWORD PTR [rip+0x16b8e75]        # 3b1cf38 <vtable for GameEffects::Collections::PlayerPlotYields+0xf3980>
    0x24640c3: add    rax,0x10
    0x24640c7: mov    QWORD PTR [rbx],rax
    0x24640ca: lea    rdi,[rbx+0x68]
    0x24640ce: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x24640d3: add    rsp,0x8
    0x24640d7: pop    rbx
    0x24640d8: pop    r14
    0x24640da: ret
    0x24640db: mov    r14,rax
    0x24640de: mov    rdi,rbx
    0x24640e1: call   1f5f680 <GameEffects::Collections::SimpleCollection::~SimpleCollection()@plt>
    0x24640e6: mov    rdi,r14
    0x24640e9: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x24640b0);
}

} // namespace xp2::GameEffects::Collections
