#include "xp2/GameEffects/Requirements/PlotAdjacentFeatureTypeMatches.hpp"

namespace xp2::GameEffects::Requirements {

// XP2 pending 0x238a280
void PlotAdjacentFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238a280: ret
    */
    xp2::unimplemented(0x238a280);
}

// XP2 pending 0x238a440
// XP2 pending 0x238a4c0
PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches() {
    /* XP2 assembly
    0x238a440: push   r15
    0x238a442: push   r14
    0x238a444: push   rbx
    0x238a445: mov    r15,rdi
    0x238a448: mov    rax,QWORD PTR [rip+0x1783859]        # 3b0dca8 <vtable for GameEffects::Requirements::PlotAdjacentFeatureTypeMatches+0xdfb48>
    0x238a44f: add    rax,0x10
    0x238a453: mov    QWORD PTR [r15],rax
    0x238a456: lea    r14,[r15+0xb0]
    0x238a45d: mov    rdi,r14
    0x238a460: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a465: lea    rbx,[r15+0xc0]
    0x238a46c: mov    rdi,rbx
    0x238a46f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a474: mov    rdi,rbx
    0x238a477: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a47c: mov    rdi,r14
    0x238a47f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a484: mov    rdi,r15
    0x238a487: pop    rbx
    0x238a488: pop    r14
    0x238a48a: pop    r15
    0x238a48c: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a491: mov    rbx,rax
    0x238a494: lea    rdi,[r15+0xc0]
    0x238a49b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a4a0: mov    rdi,r14
    0x238a4a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a4a8: mov    rdi,r15
    0x238a4ab: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a4b0: mov    rdi,rbx
    0x238a4b3: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x238a4c0: push   rbx
    0x238a4c1: mov    rbx,rdi
    0x238a4c4: call   1e5d590 <GameEffects::Requirements::PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches()@plt>
    0x238a4c9: mov    rdi,rbx
    0x238a4cc: pop    rbx
    0x238a4cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x238a440);
}

} // namespace xp2::GameEffects::Requirements
