#include "xp2/GameCore/AI/BehaviorTree/SpyAtCityEvaluator.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x2704900
SpyAtCityEvaluator::SpyAtCityEvaluator(const GameCore::PlotCoord & destination) {
    /* XP2 assembly
    0x2704900: push   r14
    0x2704902: push   rbx
    0x2704903: push   rax
    0x2704904: mov    r14,rsi
    0x2704907: mov    rbx,rdi
    0x270490a: call   1dfe380 <GameCore::AI::Control::UnitEvaluator::UnitEvaluator()@plt>
    0x270490f: mov    rax,QWORD PTR [rip+0x141887a]        # 3b1d190 <vtable for GameCore::AI::BehaviorTree::SpyAtCityEvaluator+0x68a18>
    0x2704916: add    rax,0x10
    0x270491a: mov    QWORD PTR [rbx],rax
    0x270491d: add    rbx,0x8
    0x2704921: mov    rdi,rbx
    0x2704924: mov    rsi,r14
    0x2704927: add    rsp,0x8
    0x270492b: pop    rbx
    0x270492c: pop    r14
    0x270492e: jmp    1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    */
    xp2::unimplemented(0x2704900);
}

// XP2 pending 0x2704a50
bool SpyAtCityEvaluator::ChooseUnitsFrom(xp2::Type<"Types::Vector<GameCore::Unit::Instance *, Types::LinearAlloc::Default<1, 0> >"> & availableUnits) {
    /* XP2 assembly
    0x2704a50: push   r15
    0x2704a52: push   r14
    0x2704a54: push   r12
    0x2704a56: push   rbx
    0x2704a57: sub    rsp,0x18
    0x2704a5b: mov    r14,rsi
    0x2704a5e: mov    r15,rdi
    0x2704a61: mov    rbx,rsp
    0x2704a64: mov    rdi,rbx
    0x2704a67: call   1e5a050 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2704a6c: mov    rdi,r14
    0x2704a6f: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2704a74: mov    esi,eax
    0x2704a76: mov    rdi,rbx
    0x2704a79: call   1ef7080 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2704a7e: mov    rdi,r14
    0x2704a81: call   1ed5b60 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2704a86: mov    rbx,rax
    0x2704a89: mov    rdi,r14
    0x2704a8c: call   1fa7de0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2704a91: mov    r12,rax
    0x2704a94: cmp    rbx,r12
    0x2704a97: je     2704ae9
    0x2704a99: add    r15,0x8
    0x2704a9d: nop    DWORD PTR [rax]
    0x2704aa0: mov    rdi,QWORD PTR [rbx]
    0x2704aa3: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2704aa8: mov    rdi,rax
    0x2704aab: mov    rsi,r15
    0x2704aae: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2704ab3: test   al,al
    0x2704ab5: je     2704ae0
    0x2704ab7: mov    rdi,QWORD PTR [rbx]
    0x2704aba: call   1e0b440 <GameCore::Unit::Instance::GetAiController() const@plt>
    0x2704abf: cmp    eax,0xffffffff
    0x2704ac2: jne    2704ae0
    0x2704ac4: mov    rdi,QWORD PTR [rbx]
    0x2704ac7: call   1f29750 <GameCore::Unit::IInstance::GetDefinition() const@plt>
    0x2704acc: mov    rdi,rax
    0x2704acf: call   1eb1900 <GameCore::Definition::Unit::IsSpy() const@plt>
    0x2704ad4: test   al,al
    0x2704ad6: jne    2704b17
    0x2704ad8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2704ae0: add    rbx,0x8
    0x2704ae4: cmp    r12,rbx
    0x2704ae7: jne    2704aa0
    0x2704ae9: mov    rsi,rsp
    0x2704aec: mov    rdi,r14
    0x2704aef: call   1fb5450 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2704af4: mov    rdi,r14
    0x2704af7: call   1eaaaf0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2704afc: test   eax,eax
    0x2704afe: setne  bl
    0x2704b01: mov    rdi,rsp
    0x2704b04: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2704b09: mov    eax,ebx
    0x2704b0b: add    rsp,0x18
    0x2704b0f: pop    rbx
    0x2704b10: pop    r12
    0x2704b12: pop    r14
    0x2704b14: pop    r15
    0x2704b16: ret
    0x2704b17: mov    rdi,rsp
    0x2704b1a: mov    rsi,rbx
    0x2704b1d: call   1e244b0 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance* const&)@plt>
    0x2704b22: jmp    2704ae9
    0x2704b24: jmp    2704b28
    0x2704b26: jmp    2704b28
    0x2704b28: mov    rbx,rax
    0x2704b2b: mov    rdi,rsp
    0x2704b2e: call   1f35550 <Types::Vector<GameCore::Unit::Instance*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2704b33: mov    rdi,rbx
    0x2704b36: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2704a50);
}

} // namespace xp2::GameCore::AI::BehaviorTree
