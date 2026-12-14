#include "xp2/GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26b2e20
GameCore::AI::BehaviorTree::ACTION_STATE BarbarianRaidingScoreNode::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26b2e20: push   rbp
    0x26b2e21: push   r15
    0x26b2e23: push   r14
    0x26b2e25: push   r13
    0x26b2e27: push   r12
    0x26b2e29: push   rbx
    0x26b2e2a: sub    rsp,0x18
    0x26b2e2e: mov    r15,r8
    0x26b2e31: mov    r12,rcx
    0x26b2e34: mov    rbx,rdi
    0x26b2e37: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2e3c: mov    ebp,0x4
    0x26b2e41: test   rax,rax
    0x26b2e44: je     26b2f5f
    0x26b2e4a: lea    r14,[rbx+0x10]
    0x26b2e4e: mov    rdi,r14
    0x26b2e51: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2e56: test   rax,rax
    0x26b2e59: je     26b2f5f
    0x26b2e5f: lea    rbp,[rbx+0x20]
    0x26b2e63: mov    rdi,rbp
    0x26b2e66: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2e6b: test   rax,rax
    0x26b2e6e: je     26b2f2e
    0x26b2e74: mov    rdi,rbp
    0x26b2e77: call   1e1ed50 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get()@plt>
    0x26b2e7c: cmp    BYTE PTR [rax],0x0
    0x26b2e7f: je     26b2f2e
    0x26b2e85: cmp    BYTE PTR [rbx+0x30],0x0
    0x26b2e89: jne    26b2f2e
    0x26b2e8f: mov    rdi,r15
    0x26b2e92: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2e97: cmp    QWORD PTR [rax+0x70],0x0
    0x26b2e9c: je     26b2f2e
    0x26b2ea2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x26b2ea7: mov    rdi,rax
    0x26b2eaa: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x26b2eaf: lea    r13,[rax+0xa8]
    0x26b2eb6: mov    rdi,rbx
    0x26b2eb9: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2ebe: mov    ebp,DWORD PTR [rax]
    0x26b2ec0: mov    rdi,r15
    0x26b2ec3: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2ec8: mov    rdx,QWORD PTR [rax+0x70]
    0x26b2ecc: mov    rdi,r13
    0x26b2ecf: mov    esi,ebp
    0x26b2ed1: call   1ea5a40 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::BarbarianNameTypes, GameCore::City::Instance const*), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::BarbarianNameTypes, GameCore::City::Instance const*)@plt>
    0x26b2ed6: mov    rdi,r12
    0x26b2ed9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26b2ede: mov    ebp,eax
    0x26b2ee0: mov    rdi,rbx
    0x26b2ee3: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2ee8: mov    edx,DWORD PTR [rax]
    0x26b2eea: lea    r12,[rsp+0x10]
    0x26b2eef: mov    rdi,r12
    0x26b2ef2: mov    esi,ebp
    0x26b2ef4: call   1fb3c20 <GameCore::Player::UnitID::UnitID(GameCore::PlayerTypes, unsigned int)@plt>
    0x26b2ef9: mov    rdi,rsp
    0x26b2efc: mov    esi,0xad786513
    0x26b2f01: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x26b2f06: mov    rdi,r15
    0x26b2f09: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26b2f0e: mov    rsi,QWORD PTR [rax+0x70]
    0x26b2f12: lea    rbp,[rsp+0x8]
    0x26b2f17: mov    rdi,rbp
    0x26b2f1a: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x26b2f1f: mov    rdi,QWORD PTR [rsp]
    0x26b2f23: mov    rsi,rbp
    0x26b2f26: mov    rdx,r12
    0x26b2f29: call   1e36790 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::Player::ComponentID const&)@plt>
    0x26b2f2e: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26b2f33: mov    rbp,rax
    0x26b2f36: mov    rdi,rbx
    0x26b2f39: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2f3e: mov    esi,DWORD PTR [rax]
    0x26b2f40: mov    rdi,rbp
    0x26b2f43: call   1e51630 <GameCore::Barbarian::Manager::GetRaidScoreForTribe(int) const@plt>
    0x26b2f48: mov    ebx,eax
    0x26b2f4a: mov    rdi,r14
    0x26b2f4d: call   1e2fa30 <GameCore::AI::BehaviorTree::SharedData<int const>::Get()@plt>
    0x26b2f52: xor    ecx,ecx
    0x26b2f54: cmp    ebx,DWORD PTR [rax]
    0x26b2f56: setl   cl
    0x26b2f59: lea    ebp,[rcx+rcx*1]
    0x26b2f5c: add    ebp,0x1
    0x26b2f5f: mov    eax,ebp
    0x26b2f61: add    rsp,0x18
    0x26b2f65: pop    rbx
    0x26b2f66: pop    r12
    0x26b2f68: pop    r13
    0x26b2f6a: pop    r14
    0x26b2f6c: pop    r15
    0x26b2f6e: pop    rbp
    0x26b2f6f: ret
    */
    xp2::unimplemented(0x26b2e20);
}

// XP2 pending 0x26b2f70
const char * BarbarianRaidingScoreNode::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26b2f70: push   rbp
    0x26b2f71: push   r15
    0x26b2f73: push   r14
    0x26b2f75: push   r12
    0x26b2f77: push   rbx
    0x26b2f78: mov    r14,rcx
    0x26b2f7b: mov    rbx,rdi
    0x26b2f7e: call   1f58d00 <GameCore::Barbarian::Manager::Get()@plt>
    0x26b2f83: mov    rbp,rax
    0x26b2f86: mov    rdi,rbx
    0x26b2f89: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2f8e: mov    r15d,0xffffffff
    0x26b2f94: mov    r12d,0xffffffff
    0x26b2f9a: test   rax,rax
    0x26b2f9d: je     26b2fb4
    0x26b2f9f: mov    rdi,rbx
    0x26b2fa2: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fa7: mov    esi,DWORD PTR [rax]
    0x26b2fa9: mov    rdi,rbp
    0x26b2fac: call   1e51630 <GameCore::Barbarian::Manager::GetRaidScoreForTribe(int) const@plt>
    0x26b2fb1: mov    r12d,eax
    0x26b2fb4: mov    rdi,rbx
    0x26b2fb7: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fbc: test   rax,rax
    0x26b2fbf: je     26b2fcc
    0x26b2fc1: mov    rdi,rbx
    0x26b2fc4: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fc9: mov    r15d,DWORD PTR [rax]
    0x26b2fcc: add    rbx,0x10
    0x26b2fd0: mov    rdi,rbx
    0x26b2fd3: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fd8: test   rax,rax
    0x26b2fdb: je     26b2fea
    0x26b2fdd: mov    rdi,rbx
    0x26b2fe0: call   1f6cfd0 <GameCore::AI::BehaviorTree::SharedData<int const>::Get() const@plt>
    0x26b2fe5: mov    r8d,DWORD PTR [rax]
    0x26b2fe8: jmp    26b2ff0
    0x26b2fea: mov    r8d,0xffffffff
    0x26b2ff0: lea    rsi,[rip+0x850cba]        # 2f03cb1 <typeinfo name for GameCore::Unit::IManager+0x61>
    0x26b2ff7: xor    eax,eax
    0x26b2ff9: mov    rdi,r14
    0x26b2ffc: mov    edx,r15d
    0x26b2fff: mov    ecx,r12d
    0x26b3002: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26b3007: mov    rdi,r14
    0x26b300a: pop    rbx
    0x26b300b: pop    r12
    0x26b300d: pop    r14
    0x26b300f: pop    r15
    0x26b3011: pop    rbp
    0x26b3012: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26b2f70);
}

} // namespace xp2::GameCore::AI::BehaviorTree
