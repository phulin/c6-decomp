#include "GameCore/Quests/Logic/ClearBarbarianCamp.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c95dd0
// Linux XP2 RVA 0x2c95e30
ClearBarbarianCamp::~ClearBarbarianCamp() {
    m_OnImprovementDestroyedByUnit.Unsubscribe();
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

// Linux XP2 RVA 0x2c96120
void ClearBarbarianCamp::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c96350
const char * ClearBarbarianCamp::GetTypeName() const {
    return "QUEST_CLEAR_BARBARIAN_CAMP";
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

} // namespace GameCore::Quests::Logic
