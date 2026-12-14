#include "xp2/GameEffects/Requirements/PlotDistrictIsFunctioning.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c5ca0
void PlotDistrictIsFunctioning::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c5ca0: push   rbx
    0x23c5ca1: mov    rbx,rdi
    0x23c5ca4: lea    rsi,[rip+0xadaadd]        # 2ea0788 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb058>
    0x23c5cab: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c5cb0: mov    rdi,rbx
    0x23c5cb3: pop    rbx
    0x23c5cb4: jmp    1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    */
    xp2::unimplemented(0x23c5ca0);
}

// XP2 pending 0x23c5ed0
// XP2 pending 0x23c5fa0
PlotDistrictIsFunctioning::~PlotDistrictIsFunctioning() {
    /* XP2 assembly
    0x23c5ed0: push   r15
    0x23c5ed2: push   r14
    0x23c5ed4: push   r13
    0x23c5ed6: push   r12
    0x23c5ed8: push   rbx
    0x23c5ed9: mov    r13,rdi
    0x23c5edc: mov    rax,QWORD PTR [rip+0x1758c05]        # 3b1eae8 <vtable for GameEffects::Requirements::PlotDistrictIsFunctioning+0xe9568>
    0x23c5ee3: add    rax,0x10
    0x23c5ee7: mov    QWORD PTR [r13+0x0],rax
    0x23c5eeb: lea    r14,[r13+0xa0]
    0x23c5ef2: mov    rdi,r14
    0x23c5ef5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c5efa: lea    r15,[r13+0xb0]
    0x23c5f01: mov    rdi,r15
    0x23c5f04: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c5f09: lea    r12,[r13+0xc0]
    0x23c5f10: mov    rdi,r12
    0x23c5f13: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c5f18: lea    rbx,[r13+0xd0]
    0x23c5f1f: mov    rdi,rbx
    0x23c5f22: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c5f27: mov    rdi,rbx
    0x23c5f2a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f2f: mov    rdi,r12
    0x23c5f32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f37: mov    rdi,r15
    0x23c5f3a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f3f: mov    rdi,r14
    0x23c5f42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f47: mov    rdi,r13
    0x23c5f4a: pop    rbx
    0x23c5f4b: pop    r12
    0x23c5f4d: pop    r13
    0x23c5f4f: pop    r14
    0x23c5f51: pop    r15
    0x23c5f53: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c5f58: mov    rbx,rax
    0x23c5f5b: lea    rdi,[r13+0xd0]
    0x23c5f62: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f67: lea    rdi,[r13+0xc0]
    0x23c5f6e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f73: lea    rdi,[r13+0xb0]
    0x23c5f7a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f7f: mov    rdi,r14
    0x23c5f82: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f87: mov    rdi,r13
    0x23c5f8a: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c5f8f: mov    rdi,rbx
    0x23c5f92: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c5fa0: push   rbx
    0x23c5fa1: mov    rbx,rdi
    0x23c5fa4: call   1f36320 <GameEffects::Requirements::PlotDistrictIsFunctioning::~PlotDistrictIsFunctioning()@plt>
    0x23c5fa9: mov    rdi,rbx
    0x23c5fac: pop    rbx
    0x23c5fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c5ed0);
}

} // namespace xp2::GameEffects::Requirements
