#include "xp2/GameCore/WorldBuilder/Player/CommandSetGold.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6d7b0
CommandSetGold::CommandSetGold(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount) {
    /* XP2 assembly
    0x2d6d7b0: push   r14
    0x2d6d7b2: push   rbx
    0x2d6d7b3: push   rax
    0x2d6d7b4: mov    r14,rdx
    0x2d6d7b7: mov    rbx,rdi
    0x2d6d7ba: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d7bf: mov    rax,QWORD PTR [rip+0xdac30a]        # 3b19ad0 <vtable for GameCore::WorldBuilder::Player::CommandSetGold+0x21330>
    0x2d6d7c6: add    rax,0x10
    0x2d6d7ca: mov    QWORD PTR [rbx],rax
    0x2d6d7cd: lea    rdi,[rbx+0xc]
    0x2d6d7d1: mov    rsi,r14
    0x2d6d7d4: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d7d9: lea    r14,[rbx+0x10]
    0x2d6d7dd: mov    rdi,r14
    0x2d6d7e0: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2d6d7e5: mov    rdi,rbx
    0x2d6d7e8: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d7ed: test   rax,rax
    0x2d6d7f0: je     2d6d810
    0x2d6d7f2: mov    rdi,rax
    0x2d6d7f5: call   1fb1030 <GameCore::Player::Instance::GetTreasury() const@plt>
    0x2d6d7fa: mov    rdi,rsp
    0x2d6d7fd: mov    rsi,rax
    0x2d6d800: call   1fb8cb0 <GameCore::Player::Treasury::GetGoldBalance() const@plt>
    0x2d6d805: mov    rsi,rsp
    0x2d6d808: mov    rdi,r14
    0x2d6d80b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2d6d810: add    rsp,0x8
    0x2d6d814: pop    rbx
    0x2d6d815: pop    r14
    0x2d6d817: ret
    0x2d6d818: jmp    2d6d81c
    0x2d6d81a: jmp    2d6d81c
    0x2d6d81c: mov    r14,rax
    0x2d6d81f: mov    rdi,rbx
    0x2d6d822: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d827: mov    rdi,r14
    0x2d6d82a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6d7b0);
}

// XP2 pending 0x2d6d830
const char * CommandSetGold::GetName() const {
    /* XP2 assembly
    0x2d6d830: lea    rax,[rip+0x21ece9]        # 2f8c520 <rapidjson::internal::Pow10(int)::e+0xa10>
    0x2d6d837: ret
    */
    xp2::unimplemented(0x2d6d830);
}

// XP2 pending 0x2d6d840
bool CommandSetGold::CanRedo() const {
    /* XP2 assembly
    0x2d6d840: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d840);
}

// XP2 pending 0x2d6d850
bool CommandSetGold::Redo() {
    /* XP2 assembly
    0x2d6d850: push   r15
    0x2d6d852: push   r14
    0x2d6d854: push   rbx
    0x2d6d855: sub    rsp,0x10
    0x2d6d859: mov    rbx,rdi
    0x2d6d85c: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d861: test   rax,rax
    0x2d6d864: je     2d6d899
    0x2d6d866: mov    rdi,rax
    0x2d6d869: call   1f48ff0 <GameCore::Player::Instance::EditTreasury()@plt>
    0x2d6d86e: mov    r14,rax
    0x2d6d871: lea    rsi,[rbx+0xc]
    0x2d6d875: lea    r15,[rsp+0x8]
    0x2d6d87a: mov    rdi,r15
    0x2d6d87d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d882: mov    rdi,r14
    0x2d6d885: mov    rsi,r15
    0x2d6d888: call   1fb8930 <GameCore::Player::Treasury::SetGoldBalance(FixedPointT<8u>)@plt>
    0x2d6d88d: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d890: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d895: mov    al,0x1
    0x2d6d897: jmp    2d6d89b
    0x2d6d899: xor    eax,eax
    0x2d6d89b: add    rsp,0x10
    0x2d6d89f: pop    rbx
    0x2d6d8a0: pop    r14
    0x2d6d8a2: pop    r15
    0x2d6d8a4: ret
    */
    xp2::unimplemented(0x2d6d850);
}

// XP2 pending 0x2d6d8b0
bool CommandSetGold::CanUndo() const {
    /* XP2 assembly
    0x2d6d8b0: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d8b0);
}

// XP2 pending 0x2d6d8c0
bool CommandSetGold::Undo() {
    /* XP2 assembly
    0x2d6d8c0: push   r15
    0x2d6d8c2: push   r14
    0x2d6d8c4: push   rbx
    0x2d6d8c5: sub    rsp,0x10
    0x2d6d8c9: mov    rbx,rdi
    0x2d6d8cc: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d8d1: test   rax,rax
    0x2d6d8d4: je     2d6d909
    0x2d6d8d6: mov    rdi,rax
    0x2d6d8d9: call   1f48ff0 <GameCore::Player::Instance::EditTreasury()@plt>
    0x2d6d8de: mov    r14,rax
    0x2d6d8e1: lea    rsi,[rbx+0x10]
    0x2d6d8e5: lea    r15,[rsp+0x8]
    0x2d6d8ea: mov    rdi,r15
    0x2d6d8ed: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d8f2: mov    rdi,r14
    0x2d6d8f5: mov    rsi,r15
    0x2d6d8f8: call   1fb8930 <GameCore::Player::Treasury::SetGoldBalance(FixedPointT<8u>)@plt>
    0x2d6d8fd: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6d900: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6d905: mov    al,0x1
    0x2d6d907: jmp    2d6d90b
    0x2d6d909: xor    eax,eax
    0x2d6d90b: add    rsp,0x10
    0x2d6d90f: pop    rbx
    0x2d6d910: pop    r14
    0x2d6d912: pop    r15
    0x2d6d914: ret
    */
    xp2::unimplemented(0x2d6d8c0);
}

// XP2 pending 0x2d6e980
CommandSetGold::~CommandSetGold() {
    /* XP2 assembly
    0x2d6e980: push   rbx
    0x2d6e981: mov    rbx,rdi
    0x2d6e984: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e989: mov    rdi,rbx
    0x2d6e98c: pop    rbx
    0x2d6e98d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d6e980);
}

// XP2 pending 0x2d6e9a0
unsigned int CommandSetGold::GetType() const {
    /* XP2 assembly
    0x2d6e9a0: mov    eax,0x690e3026
    0x2d6e9a5: ret
    */
    xp2::unimplemented(0x2d6e9a0);
}

} // namespace xp2::GameCore::WorldBuilder::Player
