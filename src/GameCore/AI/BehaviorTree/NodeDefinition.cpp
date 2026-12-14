#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"

namespace GameCore::AI::BehaviorTree {

// XP2 pending 0x26e2380
template<> SharedData<PriorityList<GameCore::UnitTypes>>& NodeDefinition::Get<PriorityList<GameCore::UnitTypes>>(unsigned int i) {
    /* XP2 assembly
    0x26e2380: mov    eax,esi
    0x26e2382: shl    rax,0x4
    0x26e2386: add    rax,rdi
    0x26e2389: add    rax,0x8
    0x26e238d: ret
    */
    xp2::unimplemented(0x26e2380);
}

// XP2 pending 0x26e2460
template<> SharedData<PriorityList<GameCore::TechTypes>>& NodeDefinition::Get<PriorityList<GameCore::TechTypes>>(unsigned int i) {
    /* XP2 assembly
    0x26e2460: mov    eax,esi
    0x26e2462: shl    rax,0x4
    0x26e2466: add    rax,rdi
    0x26e2469: add    rax,0x8
    0x26e246d: ret
    */
    xp2::unimplemented(0x26e2460);
}

// XP2 pending 0x26e2540
template<> SharedData<PriorityList<GameCore::BuildingTypes>>& NodeDefinition::Get<PriorityList<GameCore::BuildingTypes>>(unsigned int i) {
    /* XP2 assembly
    0x26e2540: mov    eax,esi
    0x26e2542: shl    rax,0x4
    0x26e2546: add    rax,rdi
    0x26e2549: add    rax,0x8
    0x26e254d: ret
    */
    xp2::unimplemented(0x26e2540);
}

// XP2 pending 0x26e2620
template<> SharedData<int>& NodeDefinition::Get<int>(unsigned int i) {
    /* XP2 assembly
    0x26e2620: mov    eax,esi
    0x26e2622: shl    rax,0x4
    0x26e2626: add    rax,rdi
    0x26e2629: add    rax,0x8
    0x26e262d: ret
    */
    xp2::unimplemented(0x26e2620);
}

// XP2 pending 0x26e2700
template<> SharedData<bool>& NodeDefinition::Get<bool>(unsigned int i) {
    /* XP2 assembly
    0x26e2700: mov    eax,esi
    0x26e2702: shl    rax,0x4
    0x26e2706: add    rax,rdi
    0x26e2709: add    rax,0x8
    0x26e270d: ret
    */
    xp2::unimplemented(0x26e2700);
}

// XP2 pending 0x26e27e0
template<> SharedData<Simulation::PlotCoord>& NodeDefinition::Get<Simulation::PlotCoord>(unsigned int i) {
    /* XP2 assembly
    0x26e27e0: mov    eax,esi
    0x26e27e2: shl    rax,0x4
    0x26e27e6: add    rax,rdi
    0x26e27e9: add    rax,0x8
    0x26e27ed: ret
    */
    xp2::unimplemented(0x26e27e0);
}

// XP2 pending 0x26e28c0
template<> SharedData<std::string>& NodeDefinition::Get<std::string>(unsigned int i) {
    /* XP2 assembly
    0x26e28c0: mov    eax,esi
    0x26e28c2: shl    rax,0x4
    0x26e28c6: add    rax,rdi
    0x26e28c9: add    rax,0x8
    0x26e28cd: ret
    */
    xp2::unimplemented(0x26e28c0);
}

// XP2 pending 0x26e29a0
template<> SharedData<PriorityList<GameCore::ImprovementTypes>>& NodeDefinition::Get<PriorityList<GameCore::ImprovementTypes>>(unsigned int i) {
    /* XP2 assembly
    0x26e29a0: mov    eax,esi
    0x26e29a2: shl    rax,0x4
    0x26e29a6: add    rax,rdi
    0x26e29a9: add    rax,0x8
    0x26e29ad: ret
    */
    xp2::unimplemented(0x26e29a0);
}

// XP2 pending 0x26e2a80
template<> SharedData<PriorityList<unsigned int>>& NodeDefinition::Get<PriorityList<unsigned int>>(unsigned int i) {
    /* XP2 assembly
    0x26e2a80: mov    eax,esi
    0x26e2a82: shl    rax,0x4
    0x26e2a86: add    rax,rdi
    0x26e2a89: add    rax,0x8
    0x26e2a8d: ret
    */
    xp2::unimplemented(0x26e2a80);
}

// XP2 pending 0x26e2b60
template<> SharedData<FixedPointT<8>>& NodeDefinition::Get<FixedPointT<8>>(unsigned int i) {
    /* XP2 assembly
    0x26e2b60: mov    eax,esi
    0x26e2b62: shl    rax,0x4
    0x26e2b66: add    rax,rdi
    0x26e2b69: add    rax,0x8
    0x26e2b6d: ret
    */
    xp2::unimplemented(0x26e2b60);
}

// XP2 pending 0x26e2c40
template<> SharedData<PriorityList<GameCore::DistrictTypes>>& NodeDefinition::Get<PriorityList<GameCore::DistrictTypes>>(unsigned int i) {
    /* XP2 assembly
    0x26e2c40: mov    eax,esi
    0x26e2c42: shl    rax,0x4
    0x26e2c46: add    rax,rdi
    0x26e2c49: add    rax,0x8
    0x26e2c4d: ret
    */
    xp2::unimplemented(0x26e2c40);
}

// XP2 pending 0x26e2d20
template<> SharedData<PriorityList<GameCore::CivicTypes>>& NodeDefinition::Get<PriorityList<GameCore::CivicTypes>>(unsigned int i) {
    /* XP2 assembly
    0x26e2d20: mov    eax,esi
    0x26e2d22: shl    rax,0x4
    0x26e2d26: add    rax,rdi
    0x26e2d29: add    rax,0x8
    0x26e2d2d: ret
    */
    xp2::unimplemented(0x26e2d20);
}

} // namespace GameCore::AI::BehaviorTree
