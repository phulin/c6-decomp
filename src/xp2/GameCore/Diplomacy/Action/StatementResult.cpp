#include "xp2/GameCore/Diplomacy/Action/StatementResult.hpp"

namespace xp2::GameCore::Diplomacy::Action {

// XP2 pending 0x29110c0
// XP2 pending 0x29110f0
StatementResult::~StatementResult() {
    /* XP2 assembly
    0x29110c0: push   rbx
    0x29110c1: mov    rbx,rdi
    0x29110c4: mov    rax,QWORD PTR [rip+0x1203fed]        # 3b150b8 <vtable for GameCore::Diplomacy::Action::StatementResult+0x50f18>
    0x29110cb: add    rax,0x10
    0x29110cf: mov    QWORD PTR [rbx],rax
    0x29110d2: lea    rdi,[rbx+0x28]
    0x29110d6: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x29110db: mov    rdi,rbx
    0x29110de: pop    rbx
    0x29110df: jmp    1e37bc0 <GameCore::Diplomacy::Action::Instance::~Instance()@plt>
    */
    /* XP2 assembly
    0x29110f0: push   rbx
    0x29110f1: mov    rbx,rdi
    0x29110f4: call   1e2d000 <GameCore::Diplomacy::Action::StatementResult::~StatementResult()@plt>
    0x29110f9: mov    rdi,rbx
    0x29110fc: pop    rbx
    0x29110fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x29110c0);
}

} // namespace xp2::GameCore::Diplomacy::Action
