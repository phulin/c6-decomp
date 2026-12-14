#include "xp2/GameCore/AI/BehaviorTree/IsCityThreatenedNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26f4ae0
GameCore::AI::BehaviorTree::ACTION_STATE IsCityThreatenedNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26f4ae0: push   rbx
    0x26f4ae1: sub    rsp,0x10
    0x26f4ae5: mov    rdi,r8
    0x26f4ae8: call   1e0f690 <GameCore::AI::BehaviorTree::BehaviorTree::GetOperation() const@plt>
    0x26f4aed: mov    rbx,rax
    0x26f4af0: test   rbx,rbx
    0x26f4af3: je     26f4b8d
    0x26f4af9: mov    rdi,rbx
    0x26f4afc: call   1ed10e0 <GameCore::AI::Operation::Operation::IsFinished() const@plt>
    0x26f4b01: mov    ecx,eax
    0x26f4b03: mov    eax,0x1
    0x26f4b08: test   cl,cl
    0x26f4b0a: jne    26f4b92
    0x26f4b10: mov    rdi,rbx
    0x26f4b13: call   1efd1a0 <GameCore::AI::Operation::Operation::GetTargetPoint() const@plt>
    0x26f4b18: mov    rbx,rsp
    0x26f4b1b: mov    rdi,rbx
    0x26f4b1e: mov    rsi,rax
    0x26f4b21: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x26f4b26: mov    rdi,rbx
    0x26f4b29: call   1f8db50 <GameCore::PlotCoord::IsValid() const@plt>
    0x26f4b2e: mov    ecx,eax
    0x26f4b30: mov    eax,0x1
    0x26f4b35: test   cl,cl
    0x26f4b37: je     26f4b92
    0x26f4b39: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26f4b3e: mov    rcx,QWORD PTR [rax]
    0x26f4b41: mov    rsi,rsp
    0x26f4b44: mov    rdi,rax
    0x26f4b47: call   QWORD PTR [rcx+0x78]
    0x26f4b4a: mov    rcx,QWORD PTR [rax]
    0x26f4b4d: mov    rdi,rax
    0x26f4b50: call   QWORD PTR [rcx+0x38]
    0x26f4b53: lea    rbx,[rsp+0x8]
    0x26f4b58: mov    rdi,rbx
    0x26f4b5b: mov    rsi,rax
    0x26f4b5e: call   1edf4d0 <GameCore::Map::Plot::CityAttributes::GetOwningCity() const@plt>
    0x26f4b63: mov    rdi,rbx
    0x26f4b66: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x26f4b6b: test   rax,rax
    0x26f4b6e: je     26f4b8d
    0x26f4b70: mov    rdi,rax
    0x26f4b73: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x26f4b78: mov    rdi,rax
    0x26f4b7b: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x26f4b80: xor    al,0x1
    0x26f4b82: movzx  eax,al
    0x26f4b85: lea    eax,[rax+rax*1]
    0x26f4b88: add    eax,0x1
    0x26f4b8b: jmp    26f4b92
    0x26f4b8d: mov    eax,0x3
    0x26f4b92: add    rsp,0x10
    0x26f4b96: pop    rbx
    0x26f4b97: ret
    */
    xp2::unimplemented(0x26f4ae0);
}

// XP2 pending 0x26f4ba0
const char * IsCityThreatenedNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26f4ba0: cmp    esi,0x1
    0x26f4ba3: lea    rcx,[rip+0x8118a2]        # 2f0644c <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x36c>
    0x26f4baa: lea    rax,[rip+0x8118ad]        # 2f0645e <typeinfo name for GameCore::AI::BehaviorTree::LaunchNukesNode::Execute(GameCore::AI::BehaviorTree::NodeData&, GameCore::AI::BehaviorTree::BehaviorTree&, GameCore::AI::BehaviorTree::Manager&, GameCore::Player::Instance&)::$_0+0x37e>
    0x26f4bb1: cmove  rax,rcx
    0x26f4bb5: ret
    */
    xp2::unimplemented(0x26f4ba0);
}

} // namespace xp2::GameCore::AI::BehaviorTree
