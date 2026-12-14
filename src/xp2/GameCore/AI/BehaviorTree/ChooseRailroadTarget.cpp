#include "xp2/GameCore/AI/BehaviorTree/ChooseRailroadTarget.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// XP2 pending 0x26d4c80
GameCore::AI::BehaviorTree::ACTION_STATE ChooseRailroadTarget::Update(GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE currentState, bool runFromDeferred, const GameCore::Player::Instance & owner, GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    /* XP2 assembly
    0x26d4c80: push   rbp
    0x26d4c81: push   r15
    0x26d4c83: push   r14
    0x26d4c85: push   r13
    0x26d4c87: push   r12
    0x26d4c89: push   rbx
    0x26d4c8a: sub    rsp,0x38
    0x26d4c8e: mov    r13,r8
    0x26d4c91: mov    r12,rcx
    0x26d4c94: mov    rbx,rdi
    0x26d4c97: cmp    DWORD PTR [rbx+0x10],0x0
    0x26d4c9b: je     26d4da7
    0x26d4ca1: mov    rdi,rbx
    0x26d4ca4: call   1f61a20 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get()@plt>
    0x26d4ca9: mov    r14,rax
    0x26d4cac: test   r14,r14
    0x26d4caf: je     26d4deb
    0x26d4cb5: lea    rdi,[rsp+0x20]
    0x26d4cba: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x26d4cbf: mov    rdi,r12
    0x26d4cc2: call   1ef48e0 <GameCore::Player::Instance::GetAiControlManager() const@plt>
    0x26d4cc7: mov    rbp,rax
    0x26d4cca: mov    rdi,r13
    0x26d4ccd: call   1f0b560 <GameCore::AI::BehaviorTree::BehaviorTree::GetControlId() const@plt>
    0x26d4cd2: lea    rdx,[rsp+0x20]
    0x26d4cd7: mov    rdi,rbp
    0x26d4cda: mov    esi,eax
    0x26d4cdc: call   1f27580 <GameCore::AI::Control::Manager::GetMyUnits(unsigned int, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&) const@plt>
    0x26d4ce1: lea    rdi,[rsp+0x20]
    0x26d4ce6: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x26d4ceb: mov    r15d,0x3
    0x26d4cf1: test   eax,eax
    0x26d4cf3: je     26d4e0e
    0x26d4cf9: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x26d4cfe: mov    rbp,rax
    0x26d4d01: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x26d4d06: mov    r13,rax
    0x26d4d09: mov    rdi,r12
    0x26d4d0c: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d4d11: mov    edx,DWORD PTR [rbx+0x10]
    0x26d4d14: lea    rdi,[rsp+0x18]
    0x26d4d19: mov    esi,eax
    0x26d4d1b: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x26d4d20: mov    rdi,r12
    0x26d4d23: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26d4d28: mov    edx,DWORD PTR [rbx+0x14]
    0x26d4d2b: lea    rdi,[rsp+0x10]
    0x26d4d30: mov    esi,eax
    0x26d4d32: call   1e09430 <GameCore::Player::CityID::CityID(GameCore::PlayerTypes, unsigned int)@plt>
    0x26d4d37: lea    rsi,[rsp+0x18]
    0x26d4d3c: lea    rdx,[rsp+0x10]
    0x26d4d41: mov    rdi,rbp
    0x26d4d44: call   1f6af50 <GameCore::Trade::Manager::GetExistingPath(GameCore::Player::CityID, GameCore::Player::CityID) const@plt>
    0x26d4d49: mov    rbp,rax
    0x26d4d4c: test   rbp,rbp
    0x26d4d4f: je     26d4e0e
    0x26d4d55: mov    rdi,rbp
    0x26d4d58: call   1f1b550 <eastl::vector<int, eastl::allocator>::begin() const@plt>
    0x26d4d5d: mov    rbx,rax
    0x26d4d60: mov    rdi,rbp
    0x26d4d63: call   1eab150 <eastl::vector<int, eastl::allocator>::end() const@plt>
    0x26d4d68: mov    r12,rax
    0x26d4d6b: mov    r15d,0x1
    0x26d4d71: cmp    rbx,r12
    0x26d4d74: je     26d4e0e
    0x26d4d7a: nop    WORD PTR [rax+rax*1+0x0]
    0x26d4d80: mov    rax,QWORD PTR [r13+0x0]
    0x26d4d84: mov    esi,DWORD PTR [rbx]
    0x26d4d86: mov    rdi,r13
    0x26d4d89: call   QWORD PTR [rax+0x48]
    0x26d4d8c: mov    rbp,rax
    0x26d4d8f: mov    rdi,rbp
    0x26d4d92: call   1fb9490 <GameCore::Map::Plot::Instance::GetRouteType() const@plt>
    0x26d4d97: cmp    eax,0x3
    0x26d4d9a: jle    26d4df3
    0x26d4d9c: add    rbx,0x4
    0x26d4da0: cmp    r12,rbx
    0x26d4da3: jne    26d4d80
    0x26d4da5: jmp    26d4e0e
    0x26d4da7: mov    rdi,r13
    0x26d4daa: call   1f99070 <GameCore::AI::BehaviorTree::BehaviorTree::GetTrigger() const@plt>
    0x26d4daf: mov    rbp,rax
    0x26d4db2: mov    r15d,0x4
    0x26d4db8: cmp    QWORD PTR [rbp+0x70],0x0
    0x26d4dbd: je     26d4e18
    0x26d4dbf: lea    r14,[rbp+0x10]
    0x26d4dc3: mov    rdi,r14
    0x26d4dc6: call   1e1d680 <GameCore::Player::ComponentID::IsInvalid() const@plt>
    0x26d4dcb: test   al,al
    0x26d4dcd: jne    26d4e18
    0x26d4dcf: mov    rdi,QWORD PTR [rbp+0x70]
    0x26d4dd3: call   1e9f7e0 <GameCore::City::IInstance::GetID() const@plt>
    0x26d4dd8: mov    DWORD PTR [rbx+0x10],eax
    0x26d4ddb: mov    rdi,r14
    0x26d4dde: call   1f74f10 <GameCore::Player::ComponentID::GetID() const@plt>
    0x26d4de3: mov    DWORD PTR [rbx+0x14],eax
    0x26d4de6: jmp    26d4ca1
    0x26d4deb: mov    r15d,0x4
    0x26d4df1: jmp    26d4e18
    0x26d4df3: lea    rdi,[rsp+0x8]
    0x26d4df8: mov    rsi,rbp
    0x26d4dfb: call   1e28000 <GameCore::Map::Plot::Instance::GetLocation() const@plt>
    0x26d4e00: mov    rax,QWORD PTR [rsp+0x8]
    0x26d4e05: mov    QWORD PTR [r14],rax
    0x26d4e08: mov    r15d,0x2
    0x26d4e0e: lea    rdi,[rsp+0x20]
    0x26d4e13: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d4e18: mov    eax,r15d
    0x26d4e1b: add    rsp,0x38
    0x26d4e1f: pop    rbx
    0x26d4e20: pop    r12
    0x26d4e22: pop    r13
    0x26d4e24: pop    r14
    0x26d4e26: pop    r15
    0x26d4e28: pop    rbp
    0x26d4e29: ret
    0x26d4e2a: jmp    26d4e34
    0x26d4e2c: jmp    26d4e34
    0x26d4e2e: jmp    26d4e34
    0x26d4e30: jmp    26d4e34
    0x26d4e32: jmp    26d4e34
    0x26d4e34: mov    rbx,rax
    0x26d4e37: lea    rdi,[rsp+0x20]
    0x26d4e3c: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x26d4e41: mov    rdi,rbx
    0x26d4e44: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26d4c80);
}

// XP2 pending 0x26d4e50
const char * ChooseRailroadTarget::Log(const GameCore::AI::BehaviorTree::NodeData & data, GameCore::AI::BehaviorTree::ACTION_STATE result, const GameCore::AI::BehaviorTree::BehaviorTree & currentTree, String::Basic & output) {
    /* XP2 assembly
    0x26d4e50: push   rbx
    0x26d4e51: mov    rbx,rcx
    0x26d4e54: call   1f7def0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Get() const@plt>
    0x26d4e59: test   rax,rax
    0x26d4e5c: je     26d4e76
    0x26d4e5e: mov    edx,DWORD PTR [rax]
    0x26d4e60: mov    ecx,DWORD PTR [rax+0x4]
    0x26d4e63: lea    rsi,[rip+0x82fdc7]        # 2f04c31 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6f1>
    0x26d4e6a: xor    eax,eax
    0x26d4e6c: mov    rdi,rbx
    0x26d4e6f: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26d4e74: jmp    26d4e85
    0x26d4e76: lea    rsi,[rip+0x82fda8]        # 2f04c25 <typeinfo name for GameCore::Message::Slot<GameCore::AI::BehaviorTree::BehaviorTree, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Control::ControlPriority, int, bool, unsigned int>(GameCore::AI::BehaviorTree::BehaviorTree*, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > (GameCore::AI::BehaviorTree::BehaviorTree::*)(GameCore::AI::Control::ControlPriority, int, bool, unsigned int))::{lambda(GameCore::AI::Control::ControlPriority, int, bool, unsigned int)#1}+0x6e5>
    0x26d4e7d: mov    rdi,rbx
    0x26d4e80: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x26d4e85: mov    rdi,rbx
    0x26d4e88: pop    rbx
    0x26d4e89: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    xp2::unimplemented(0x26d4e50);
}

} // namespace xp2::GameCore::AI::BehaviorTree
