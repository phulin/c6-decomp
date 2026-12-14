#include "xp2/GameCore/AI/BehaviorTree/UseScriptedCommand.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26fe200
GameCore::AI::BehaviorTree::ACTION_STATE UseScriptedCommand::Update(GameCore::AI::BehaviorTree::NodeData & data, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26fe200: mov    eax,0x1
    0x26fe205: ret
    */
    xp2::unimplemented(0x26fe200);
}

// XP2 pending 0x26fe210
const char * UseScriptedCommand::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26fe210: mov    rdi,rcx
    0x26fe213: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26fe210);
}

// XP2 pending 0x26fe220
void UseScriptedCommand::Execute(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::BehaviorTree & currentTree, GameCore::AI::BehaviorTree::Manager & manager, GameCore::Player::Instance & player) {
    /* XP2 assembly
    0x26fe220: push   rbp
    0x26fe221: push   r15
    0x26fe223: push   r14
    0x26fe225: push   r13
    0x26fe227: push   r12
    0x26fe229: push   rbx
    0x26fe22a: sub    rsp,0x68
    0x26fe22e: mov    r15,rcx
    0x26fe231: mov    r14,rsi
    0x26fe234: mov    rdi,r15
    0x26fe237: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x26fe23c: mov    rdi,rax
    0x26fe23f: call   1f13b30 <GameCore::AI::GrandStrategic::GetScriptedUnitCommands() const@plt>
    0x26fe244: mov    rbx,rax
    0x26fe247: mov    rdi,rbx
    0x26fe24a: call   1f62e80 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x26fe24f: mov    rbp,rax
    0x26fe252: mov    rdi,rbx
    0x26fe255: call   1f405b0 <Types::Vector<Types::pair<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x26fe25a: mov    QWORD PTR [rsp+0x8],rbp
    0x26fe25f: mov    QWORD PTR [rsp+0x18],rax
    0x26fe264: cmp    rbp,rax
    0x26fe267: je     26fe3f2
    0x26fe26d: lea    rbp,[rsp+0x50]
    0x26fe272: mov    QWORD PTR [rsp+0x10],r14
    0x26fe277: mov    rdi,rbp
    0x26fe27a: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26fe27f: mov    rdi,r15
    0x26fe282: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x26fe287: mov    rbx,rax
    0x26fe28a: mov    rdi,r14
    0x26fe28d: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26fe292: mov    rdi,rbx
    0x26fe295: mov    esi,eax
    0x26fe297: mov    rdx,rbp
    0x26fe29a: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26fe29f: lea    rdi,[rsp+0x30]
    0x26fe2a4: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x26fe2a9: mov    rdi,rbp
    0x26fe2ac: call   1ef2080 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x26fe2b1: mov    r14,rax
    0x26fe2b4: mov    rdi,rbp
    0x26fe2b7: call   1ec23c0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x26fe2bc: mov    r12,rax
    0x26fe2bf: cmp    r14,r12
    0x26fe2c2: je     26fe3bd
    0x26fe2c8: nop    DWORD PTR [rax+rax*1+0x0]
    0x26fe2d0: mov    ebx,DWORD PTR [r14]
    0x26fe2d3: mov    rdi,r15
    0x26fe2d6: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x26fe2db: mov    rdi,rax
    0x26fe2de: mov    esi,ebx
    0x26fe2e0: call   1f331b0 <GameCore::Player::Units::Find(unsigned int) const@plt>
    0x26fe2e5: mov    rbp,rax
    0x26fe2e8: test   rbp,rbp
    0x26fe2eb: je     26fe3b0
    0x26fe2f1: mov    rdi,rbp
    0x26fe2f4: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x26fe2f9: test   al,al
    0x26fe2fb: jne    26fe3b0
    0x26fe301: mov    rdi,r15
    0x26fe304: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26fe309: mov    ebx,eax
    0x26fe30b: mov    rdi,rbp
    0x26fe30e: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x26fe313: mov    edi,ebx
    0x26fe315: mov    esi,eax
    0x26fe317: lea    rdx,[rsp+0x30]
    0x26fe31c: call   1e56060 <GameCore::Unit::Commands::ExecuteScript::MakeRequests(GameCore::PlayerTypes, unsigned int, GameCore::Unit::Commands::Request*)@plt>
    0x26fe321: mov    rdi,QWORD PTR [rsp+0x8]
    0x26fe326: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26fe32b: mov    r13,rax
    0x26fe32e: mov    rax,QWORD PTR [rsp+0x38]
    0x26fe333: mov    QWORD PTR [rsp+0x20],rax
    0x26fe338: mov    rax,QWORD PTR [rsp+0x40]
    0x26fe33d: mov    QWORD PTR [rsp+0x28],rax
    0x26fe342: test   rax,rax
    0x26fe345: je     26fe350
    0x26fe347: lock add QWORD PTR [rax+0x8],0x1
    0x26fe350: lea    rbx,[rsp+0x20]
    0x26fe355: mov    rdi,rbx
    0x26fe358: call   1f50120 <GameCore::Unit::Commands::ExecuteScript::EditParameters(std::__1::shared_ptr<GameCore::SharedParameters::Instance>)@plt>
    0x26fe35d: lea    rdi,[rax+0x10]
    0x26fe361: mov    rsi,r13
    0x26fe364: call   1ede330 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)1>::operator=(char const*)@plt>
    0x26fe369: mov    rdi,rbx
    0x26fe36c: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x26fe371: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fe376: mov    rbx,QWORD PTR [rax]
    0x26fe379: xor    ecx,ecx
    0x26fe37b: xor    r8d,r8d
    0x26fe37e: mov    rdi,rax
    0x26fe381: mov    rsi,rbp
    0x26fe384: lea    rdx,[rsp+0x30]
    0x26fe389: call   QWORD PTR [rbx+0x50]
    0x26fe38c: test   al,al
    0x26fe38e: je     26fe3b0
    0x26fe390: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x26fe395: mov    rcx,QWORD PTR [rax]
    0x26fe398: mov    rdi,rax
    0x26fe39b: mov    rsi,rbp
    0x26fe39e: lea    rdx,[rsp+0x30]
    0x26fe3a3: call   QWORD PTR [rcx+0x60]
    0x26fe3a6: cs nop WORD PTR [rax+rax*1+0x0]
    0x26fe3b0: add    r14,0x4
    0x26fe3b4: cmp    r12,r14
    0x26fe3b7: jne    26fe2d0
    0x26fe3bd: lea    rdi,[rsp+0x30]
    0x26fe3c2: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fe3c7: lea    rbp,[rsp+0x50]
    0x26fe3cc: mov    rdi,rbp
    0x26fe3cf: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fe3d4: mov    rax,QWORD PTR [rsp+0x8]
    0x26fe3d9: add    rax,0x10
    0x26fe3dd: mov    QWORD PTR [rsp+0x8],rax
    0x26fe3e2: cmp    rax,QWORD PTR [rsp+0x18]
    0x26fe3e7: mov    r14,QWORD PTR [rsp+0x10]
    0x26fe3ec: jne    26fe277
    0x26fe3f2: add    rsp,0x68
    0x26fe3f6: pop    rbx
    0x26fe3f7: pop    r12
    0x26fe3f9: pop    r13
    0x26fe3fb: pop    r14
    0x26fe3fd: pop    r15
    0x26fe3ff: pop    rbp
    0x26fe400: ret
    0x26fe401: mov    rbx,rax
    0x26fe404: lea    rdi,[rsp+0x20]
    0x26fe409: call   1f424d0 <std::__1::shared_ptr<GameCore::SharedParameters::Instance>::~shared_ptr()@plt>
    0x26fe40e: jmp    26fe41d
    0x26fe410: mov    rbx,rax
    0x26fe413: jmp    26fe427
    0x26fe415: mov    rbx,rax
    0x26fe418: jmp    26fe427
    0x26fe41a: mov    rbx,rax
    0x26fe41d: lea    rdi,[rsp+0x30]
    0x26fe422: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x26fe427: lea    rdi,[rsp+0x50]
    0x26fe42c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26fe431: mov    rdi,rbx
    0x26fe434: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26fe220);
}

} // namespace xp2::GameCore::AI::BehaviorTree
