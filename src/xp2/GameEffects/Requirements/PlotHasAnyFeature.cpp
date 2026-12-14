#include "xp2/GameEffects/Requirements/PlotHasAnyFeature.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x23c7100
void PlotHasAnyFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7100: ret
    */
    xp2::unimplemented(0x23c7100);
}

// XP2 pending 0x23c7410
// XP2 pending 0x23c7490
PlotHasAnyFeature::~PlotHasAnyFeature() {
    /* XP2 assembly
    0x23c7410: push   r15
    0x23c7412: push   r14
    0x23c7414: push   rbx
    0x23c7415: mov    r15,rdi
    0x23c7418: mov    rax,QWORD PTR [rip+0x1753219]        # 3b1a638 <vtable for GameEffects::Requirements::PlotHasAnyFeature+0xe4d38>
    0x23c741f: add    rax,0x10
    0x23c7423: mov    QWORD PTR [r15],rax
    0x23c7426: lea    r14,[r15+0xa0]
    0x23c742d: mov    rdi,r14
    0x23c7430: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c7435: lea    rbx,[r15+0xb0]
    0x23c743c: mov    rdi,rbx
    0x23c743f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c7444: mov    rdi,rbx
    0x23c7447: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c744c: mov    rdi,r14
    0x23c744f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7454: mov    rdi,r15
    0x23c7457: pop    rbx
    0x23c7458: pop    r14
    0x23c745a: pop    r15
    0x23c745c: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c7461: mov    rbx,rax
    0x23c7464: lea    rdi,[r15+0xb0]
    0x23c746b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7470: mov    rdi,r14
    0x23c7473: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7478: mov    rdi,r15
    0x23c747b: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c7480: mov    rdi,rbx
    0x23c7483: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x23c7490: push   rbx
    0x23c7491: mov    rbx,rdi
    0x23c7494: call   1f1f4e0 <GameEffects::Requirements::PlotHasAnyFeature::~PlotHasAnyFeature()@plt>
    0x23c7499: mov    rdi,rbx
    0x23c749c: pop    rbx
    0x23c749d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x23c7410);
}

} // namespace xp2::GameEffects::Requirements
