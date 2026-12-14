#include "xp2/GameCore/WorldBuilder/Player/CommandSetFaith.hpp"

namespace xp2::GameCore::WorldBuilder::Player {

// XP2 pending 0x2d6d920
CommandSetFaith::CommandSetFaith(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xAmount) {
    /* XP2 assembly
    0x2d6d920: push   r14
    0x2d6d922: push   rbx
    0x2d6d923: push   rax
    0x2d6d924: mov    r14,rdx
    0x2d6d927: mov    rbx,rdi
    0x2d6d92a: call   1eda910 <GameCore::WorldBuilder::Player::BaseCommand::BaseCommand(GameCore::PlayerTypes)@plt>
    0x2d6d92f: mov    rax,QWORD PTR [rip+0xdacf32]        # 3b1a868 <vtable for GameCore::WorldBuilder::Player::CommandSetFaith+0x22070>
    0x2d6d936: add    rax,0x10
    0x2d6d93a: mov    QWORD PTR [rbx],rax
    0x2d6d93d: lea    rdi,[rbx+0xc]
    0x2d6d941: mov    rsi,r14
    0x2d6d944: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d949: lea    r14,[rbx+0x10]
    0x2d6d94d: mov    rdi,r14
    0x2d6d950: call   1e4f8f0 <FixedPointT<8u>::FixedPointT()@plt>
    0x2d6d955: mov    rdi,rbx
    0x2d6d958: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d95d: test   rax,rax
    0x2d6d960: je     2d6d980
    0x2d6d962: mov    rdi,rax
    0x2d6d965: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2d6d96a: mov    rdi,rsp
    0x2d6d96d: mov    rsi,rax
    0x2d6d970: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2d6d975: mov    rsi,rsp
    0x2d6d978: mov    rdi,r14
    0x2d6d97b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2d6d980: add    rsp,0x8
    0x2d6d984: pop    rbx
    0x2d6d985: pop    r14
    0x2d6d987: ret
    0x2d6d988: jmp    2d6d98c
    0x2d6d98a: jmp    2d6d98c
    0x2d6d98c: mov    r14,rax
    0x2d6d98f: mov    rdi,rbx
    0x2d6d992: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6d997: mov    rdi,r14
    0x2d6d99a: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x2d6d920);
}

// XP2 pending 0x2d6d9a0
const char * CommandSetFaith::GetName() const {
    /* XP2 assembly
    0x2d6d9a0: lea    rax,[rip+0x21eb79]        # 2f8c520 <rapidjson::internal::Pow10(int)::e+0xa10>
    0x2d6d9a7: ret
    */
    xp2::unimplemented(0x2d6d9a0);
}

// XP2 pending 0x2d6d9b0
bool CommandSetFaith::CanRedo() const {
    /* XP2 assembly
    0x2d6d9b0: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6d9b0);
}

// XP2 pending 0x2d6d9c0
bool CommandSetFaith::Redo() {
    /* XP2 assembly
    0x2d6d9c0: push   r15
    0x2d6d9c2: push   r14
    0x2d6d9c4: push   rbx
    0x2d6d9c5: sub    rsp,0x10
    0x2d6d9c9: mov    rbx,rdi
    0x2d6d9cc: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6d9d1: test   rax,rax
    0x2d6d9d4: je     2d6da09
    0x2d6d9d6: mov    rdi,rax
    0x2d6d9d9: call   1e6e590 <GameCore::Player::Instance::EditReligion()@plt>
    0x2d6d9de: mov    r14,rax
    0x2d6d9e1: lea    rsi,[rbx+0xc]
    0x2d6d9e5: lea    r15,[rsp+0x8]
    0x2d6d9ea: mov    rdi,r15
    0x2d6d9ed: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6d9f2: mov    rdi,r14
    0x2d6d9f5: mov    rsi,r15
    0x2d6d9f8: call   1fb9100 <GameCore::Player::Religion::SetFaithBalance(FixedPointT<8u>)@plt>
    0x2d6d9fd: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6da00: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6da05: mov    al,0x1
    0x2d6da07: jmp    2d6da0b
    0x2d6da09: xor    eax,eax
    0x2d6da0b: add    rsp,0x10
    0x2d6da0f: pop    rbx
    0x2d6da10: pop    r14
    0x2d6da12: pop    r15
    0x2d6da14: ret
    */
    xp2::unimplemented(0x2d6d9c0);
}

// XP2 pending 0x2d6da20
bool CommandSetFaith::CanUndo() const {
    /* XP2 assembly
    0x2d6da20: jmp    1e80110 <GameCore::WorldBuilder::Player::BaseCommand::IsValidPlayerID() const@plt>
    */
    xp2::unimplemented(0x2d6da20);
}

// XP2 pending 0x2d6da30
bool CommandSetFaith::Undo() {
    /* XP2 assembly
    0x2d6da30: push   r15
    0x2d6da32: push   r14
    0x2d6da34: push   rbx
    0x2d6da35: sub    rsp,0x10
    0x2d6da39: mov    rbx,rdi
    0x2d6da3c: call   1f89e50 <GameCore::WorldBuilder::Player::BaseCommand::GetPlayer()@plt>
    0x2d6da41: test   rax,rax
    0x2d6da44: je     2d6da79
    0x2d6da46: mov    rdi,rax
    0x2d6da49: call   1e6e590 <GameCore::Player::Instance::EditReligion()@plt>
    0x2d6da4e: mov    r14,rax
    0x2d6da51: lea    rsi,[rbx+0x10]
    0x2d6da55: lea    r15,[rsp+0x8]
    0x2d6da5a: mov    rdi,r15
    0x2d6da5d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2d6da62: mov    rdi,r14
    0x2d6da65: mov    rsi,r15
    0x2d6da68: call   1fb9100 <GameCore::Player::Religion::SetFaithBalance(FixedPointT<8u>)@plt>
    0x2d6da6d: mov    edi,DWORD PTR [rbx+0x8]
    0x2d6da70: call   1e8d050 <GameCore::WorldBuilder::Player::Manager::OnPlayerEdited(GameCore::PlayerTypes)@plt>
    0x2d6da75: mov    al,0x1
    0x2d6da77: jmp    2d6da7b
    0x2d6da79: xor    eax,eax
    0x2d6da7b: add    rsp,0x10
    0x2d6da7f: pop    rbx
    0x2d6da80: pop    r14
    0x2d6da82: pop    r15
    0x2d6da84: ret
    */
    xp2::unimplemented(0x2d6da30);
}

// XP2 pending 0x2d6e9b0
CommandSetFaith::~CommandSetFaith() {
    /* XP2 assembly
    0x2d6e9b0: push   rbx
    0x2d6e9b1: mov    rbx,rdi
    0x2d6e9b4: call   1edf690 <GameCore::WorldBuilder::Command::Instance::~Instance()@plt>
    0x2d6e9b9: mov    rdi,rbx
    0x2d6e9bc: pop    rbx
    0x2d6e9bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2d6e9b0);
}

// XP2 pending 0x2d6e9d0
unsigned int CommandSetFaith::GetType() const {
    /* XP2 assembly
    0x2d6e9d0: mov    eax,0xbbec9e
    0x2d6e9d5: ret
    */
    xp2::unimplemented(0x2d6e9d0);
}

} // namespace xp2::GameCore::WorldBuilder::Player
