#include "xp2/GameCore/Quests/Logic/ClearBarbarianCamp.hpp"

namespace xp2::GameCore::Quests::Logic {

// XP2 pending 0x26ab1e0
ClearBarbarianCamp::ClearBarbarianCamp() {
    /* XP2 assembly
    0x26ab1e0: push   r14
    0x26ab1e2: push   rbx
    0x26ab1e3: push   rax
    0x26ab1e4: mov    rbx,rdi
    0x26ab1e7: call   1e17530 <GameCore::Quests::Logic::BaseQuest::BaseQuest()@plt>
    0x26ab1ec: mov    rax,QWORD PTR [rip+0x14610bd]        # 3b0c2b0 <vtable for GameCore::Quests::Logic::ClearBarbarianCamp+0x1b0b0>
    0x26ab1f3: add    rax,0x10
    0x26ab1f7: mov    QWORD PTR [rbx],rax
    0x26ab1fa: lea    rdi,[rbx+0x28]
    0x26ab1fe: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x26ab203: add    rsp,0x8
    0x26ab207: pop    rbx
    0x26ab208: pop    r14
    0x26ab20a: ret
    0x26ab20b: mov    r14,rax
    0x26ab20e: mov    rdi,rbx
    0x26ab211: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x26ab216: mov    rdi,r14
    0x26ab219: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ab1e0);
}

// XP2 pending 0x2c95dd0
// XP2 pending 0x2c95e30
ClearBarbarianCamp::~ClearBarbarianCamp() {
    /* XP2 assembly
    0x2c95dd0: push   r15
    0x2c95dd2: push   r14
    0x2c95dd4: push   rbx
    0x2c95dd5: mov    rbx,rdi
    0x2c95dd8: mov    rax,QWORD PTR [rip+0xe764d1]        # 3b0c2b0 <vtable for GameCore::Quests::Logic::ClearBarbarianCamp+0x1b0b0>
    0x2c95ddf: add    rax,0x10
    0x2c95de3: mov    QWORD PTR [rbx],rax
    0x2c95de6: lea    r14,[rbx+0x28]
    0x2c95dea: mov    rdi,r14
    0x2c95ded: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2c95df2: mov    rdi,r14
    0x2c95df5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c95dfa: mov    rdi,rbx
    0x2c95dfd: pop    rbx
    0x2c95dfe: pop    r14
    0x2c95e00: pop    r15
    0x2c95e02: jmp    1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c95e07: mov    r15,rax
    0x2c95e0a: mov    rdi,r14
    0x2c95e0d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2c95e12: mov    rdi,rbx
    0x2c95e15: call   1f15b70 <GameCore::Quests::Logic::BaseQuest::~BaseQuest()@plt>
    0x2c95e1a: mov    rdi,r15
    0x2c95e1d: call   1fcd1f0 <__clang_call_terminate>
    */
    /* XP2 assembly
    0x2c95e30: push   rbx
    0x2c95e31: mov    rbx,rdi
    0x2c95e34: call   1f2bc70 <GameCore::Quests::Logic::ClearBarbarianCamp::~ClearBarbarianCamp()@plt>
    0x2c95e39: mov    rdi,rbx
    0x2c95e3c: pop    rbx
    0x2c95e3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    xp2::unimplemented(0x2c95dd0);
}

// XP2 pending 0x2c96020
bool ClearBarbarianCamp::IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const {
    /* XP2 assembly
    0x2c96020: jmp    1e19f80 <GameCore::Quests::Logic::ClearBarbarianCamp::IsAnyCampNearClient(GameCore::PlayerTypes) const@plt>
    */
    xp2::unimplemented(0x2c96020);
}

// XP2 pending 0x2c960f0
void ClearBarbarianCamp::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) {
    /* XP2 assembly
    0x2c960f0: ret
    */
    xp2::unimplemented(0x2c960f0);
}

// XP2 pending 0x2c96100
void ClearBarbarianCamp::CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c96100: push   rbx
    0x2c96101: mov    rbx,rsi
    0x2c96104: mov    edi,DWORD PTR [rbx+0x8]
    0x2c96107: call   1f4fc50 <GameCore::Context::Globals::EditPlayer(GameCore::PlayerTypes)@plt>
    0x2c9610c: mov    rdi,rax
    0x2c9610f: call   1fb6a90 <GameCore::Player::Instance::EditInfluence()@plt>
    0x2c96114: mov    esi,DWORD PTR [rbx+0x4]
    0x2c96117: mov    rdi,rax
    0x2c9611a: pop    rbx
    0x2c9611b: jmp    1e903f0 <GameCore::Player::Influence::GiveFreeTokenToPlayer(GameCore::PlayerTypes)@plt>
    */
    xp2::unimplemented(0x2c96100);
}

// XP2 pending 0x2c96120
void ClearBarbarianCamp::CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData) {
    /* XP2 assembly
    0x2c96120: ret
    */
    xp2::unimplemented(0x2c96120);
}

// XP2 pending 0x2c96350
const char * ClearBarbarianCamp::GetTypeName() const {
    /* XP2 assembly
    0x2c96350: lea    rax,[rip+0x26d05b]        # 2f033b2 <typeinfo name for GameCore::Quests::Manager+0xf2>
    0x2c96357: ret
    */
    xp2::unimplemented(0x2c96350);
}

// XP2 pending 0x2c96360
void ClearBarbarianCamp::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96360: ret
    */
    xp2::unimplemented(0x2c96360);
}

// XP2 pending 0x2c96370
void ClearBarbarianCamp::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c96370: ret
    */
    xp2::unimplemented(0x2c96370);
}

} // namespace xp2::GameCore::Quests::Logic
