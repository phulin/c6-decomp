#include "GameCore/Quests/Logic/ClearBarbarianCamp.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Quests/Manager.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c95dd0
// Linux XP2 RVA 0x2c95e30
ClearBarbarianCamp::~ClearBarbarianCamp() {
    m_OnImprovementDestroyedByUnit.Unsubscribe();
}

// Linux XP2 RVA 0x2c96020
bool ClearBarbarianCamp::IsValidToStartQuest_Impl(PlayerTypes client, PlayerTypes) const {
    return GetManager().IsAnyCampNearClient(int(client));
}

// Linux XP2 RVA 0x2c960f0
void ClearBarbarianCamp::StartQuest_Impl(QuestData&, PlayerTypes, PlayerTypes) {}

// Linux XP2 RVA 0x2c96100
void ClearBarbarianCamp::CompleteQuest_Impl(QuestData& q) {
    GiveFreeToken(Context::Globals::EditPlayer(q.m_eActor), q.m_eClient);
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
