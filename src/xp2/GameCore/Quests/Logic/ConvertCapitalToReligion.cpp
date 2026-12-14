#include "xp2/GameCore/Quests/Logic/ConvertCapitalToReligion.hpp"

namespace xp2::GameCore::Quests::Logic {

// XP2 pending 0x26ab160
ConvertCapitalToReligion::ConvertCapitalToReligion() {
    /* XP2 assembly
    0x26ab160: push   r14
    0x26ab162: push   rbx
    0x26ab163: push   rax
    0x26ab164: mov    rbx,rdi
    0x26ab167: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab16c: mov    rax,QWORD PTR [rip+0x1476495]        # 3b21608 <vtable for GameCore::Quests::Logic::ConvertCapitalToReligion+0x30268>
    0x26ab173: add    rax,0x10
    0x26ab177: mov    QWORD PTR [rbx],rax
    0x26ab17a: lea    rdi,[rbx+0x28]
    0x26ab17e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab183: add    rsp,0x8
    0x26ab187: pop    rbx
    0x26ab188: pop    r14
    0x26ab18a: ret
    0x26ab18b: mov    r14,rax
    0x26ab18e: mov    rdi,rbx
    0x26ab191: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab196: mov    rdi,r14
    0x26ab199: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ab160);
}

// XP2 pending 0x2c964a0
// XP2 pending 0x2c96500
ConvertCapitalToReligion::~ConvertCapitalToReligion() {
    /* XP2 assembly
    0x2c964a0: push   r15
    0x2c964a2: push   r14
    0x2c964a4: push   rbx
    0x2c964a5: mov    rbx,rdi
    0x2c964a8: mov    rax,QWORD PTR [rip+0xe8b159]        # 3b21608 <vtable for GameCore::Quests::Logic::ConvertCapitalToReligion+0x30268>
    0x2c964af: add    rax,0x10
    0x2c964b3: mov    QWORD PTR [rbx],rax
    0x2c964b6: lea    r14,[rbx+0x28]
    0x2c964ba: mov    rdi,r14
    0x2c964bd: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c964c2: mov    rdi,r14
    0x2c964c5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c964ca: mov    rdi,rbx
    0x2c964cd: pop    rbx
    0x2c964ce: pop    r14
    0x2c964d0: pop    r15
    0x2c964d2: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c964d7: mov    r15,rax
    0x2c964da: mov    rdi,r14
    0x2c964dd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c964e2: mov    rdi,rbx
    0x2c964e5: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c964ea: mov    rdi,r15
    0x2c964ed: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2c96500: push   rbx
    0x2c96501: mov    rbx,rdi
    0x2c96504: call   1eb3ed0 <GameCore::Quests::Logic::ConvertCapitalToReligion::~ConvertCapitalToReligion()@plt>
    0x2c96509: mov    rdi,rbx
    0x2c9650c: pop    rbx
    0x2c9650d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c964a0);
}

// XP2 pending 0x2c96520
void ConvertCapitalToReligion::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96520: push   r14
    0x2c96522: push   rbx
    0x2c96523: push   rax
    0x2c96524: mov    r14,rdx
    0x2c96527: mov    rbx,rsi
    0x2c9652a: mov    DWORD PTR [rsp+0x4],0x1
    0x2c96532: lea    rsi,[rsp+0x4]
    0x2c96537: mov    rdi,rbx
    0x2c9653a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c9653f: lea    rsi,[r14+0x1c]
    0x2c96543: mov    rdi,rbx
    0x2c96546: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x2c9654b: add    rsp,0x8
    0x2c9654f: pop    rbx
    0x2c96550: pop    r14
    0x2c96552: ret
    */
    xp2::unimplemented(0x2c96520);
}

// XP2 pending 0x2c96560
void ConvertCapitalToReligion::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96560: push   r14
    0x2c96562: push   rbx
    0x2c96563: push   rax
    0x2c96564: mov    r14,rdx
    0x2c96567: mov    rbx,rsi
    0x2c9656a: lea    rsi,[rsp+0x4]
    0x2c9656f: mov    rdi,rbx
    0x2c96572: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c96577: lea    rsi,[r14+0x1c]
    0x2c9657b: mov    rdi,rbx
    0x2c9657e: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x2c96583: add    rsp,0x8
    0x2c96587: pop    rbx
    0x2c96588: pop    r14
    0x2c9658a: ret
    */
    xp2::unimplemented(0x2c96560);
}

// XP2 pending 0x2c967a0
void ConvertCapitalToReligion::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c967a0: push   rbx
    0x2c967a1: mov    rbx,rsi
    0x2c967a4: mov    edi,DWORD PTR [rbx+0x8]
    0x2c967a7: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2c967ac: mov    rdi,rax
    0x2c967af: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c967b4: mov    esi,DWORD PTR [rbx+0x4]
    0x2c967b7: mov    rdi,rax
    0x2c967ba: pop    rbx
    0x2c967bb: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2c967a0);
}

// XP2 pending 0x2c967c0
void ConvertCapitalToReligion::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c967c0: ret
    */
    xp2::unimplemented(0x2c967c0);
}

// XP2 pending 0x2c96810
const char * ConvertCapitalToReligion::GetTypeName() const {
    /* XP2 assembly
    0x2c96810: lea    rax,[rip+0x26cb62]        # 2f03379 <typeinfo name for GameCore::Quests::Manager+0xb9>
    0x2c96817: ret
    */
    xp2::unimplemented(0x2c96810);
}

} // namespace xp2::GameCore::Quests::Logic
