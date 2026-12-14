#include "xp2/GameCore/AI/HomelandAiRecruiter.hpp"

namespace xp2::GameCore::AI {

// XP2 pending 0x213c9a0
HomelandAiRecruiter::HomelandAiRecruiter() {
    /* XP2 assembly
    0x213c9a0: push   rbx
    0x213c9a1: mov    rbx,rdi
    0x213c9a4: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x213c9a9: mov    rax,QWORD PTR [rip+0x19d5e88]        # 3b12838 <vtable for GameCore::AI::HomelandAiRecruiter+0xf56a8>
    0x213c9b0: add    rax,0x10
    0x213c9b4: mov    QWORD PTR [rbx],rax
    0x213c9b7: pop    rbx
    0x213c9b8: ret
    */
    xp2::unimplemented(0x213c9a0);
}

// XP2 pending 0x213d510
bool HomelandAiRecruiter::ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits) {
    /* XP2 assembly
    0x213d510: push   r15
    0x213d512: push   r14
    0x213d514: push   rbx
    0x213d515: mov    r14,rsi
    0x213d518: mov    rdi,r14
    0x213d51b: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x213d520: mov    rbx,rax
    0x213d523: jmp    213d546
    0x213d525: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x213d530: lea    r15,[rbx-0x8]
    0x213d534: mov    rdi,r14
    0x213d537: mov    rsi,rbx
    0x213d53a: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x213d53f: mov    rbx,r15
    0x213d542: add    rbx,0x8
    0x213d546: mov    rdi,r14
    0x213d549: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x213d54e: cmp    rbx,rax
    0x213d551: je     213d5ae
    0x213d553: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x213d558: mov    r15,rax
    0x213d55b: mov    rdi,QWORD PTR [rbx]
    0x213d55e: call   1e0fc50 <GameCore::Unit::IInstance::GetType() const@plt>
    0x213d563: mov    rdi,r15
    0x213d566: mov    esi,eax
    0x213d568: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x213d56d: mov    rdi,rax
    0x213d570: call   1e45f30 <GameCore::Definition::Unit::IsMakeTradeRoute() const@plt>
    0x213d575: test   al,al
    0x213d577: jne    213d530
    0x213d579: mov    rdi,QWORD PTR [rbx]
    0x213d57c: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x213d581: test   al,al
    0x213d583: jne    213d530
    0x213d585: mov    rdi,QWORD PTR [rbx]
    0x213d588: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x213d58d: mov    rdi,rax
    0x213d590: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x213d595: test   al,al
    0x213d597: je     213d5a8
    0x213d599: mov    rsi,rbx
    0x213d59c: lea    rbx,[rbx-0x8]
    0x213d5a0: mov    rdi,r14
    0x213d5a3: call   1e394e0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::Unit::Instance**)@plt>
    0x213d5a8: add    rbx,0x8
    0x213d5ac: jmp    213d546
    0x213d5ae: mov    rdi,r14
    0x213d5b1: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x213d5b6: test   eax,eax
    0x213d5b8: setne  al
    0x213d5bb: pop    rbx
    0x213d5bc: pop    r14
    0x213d5be: pop    r15
    0x213d5c0: ret
    */
    xp2::unimplemented(0x213d510);
}

} // namespace xp2::GameCore::AI
