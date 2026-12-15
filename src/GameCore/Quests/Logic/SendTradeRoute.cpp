#include "GameCore/Quests/Logic/SendTradeRoute.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c97820
// Linux XP2 RVA 0x2c97880
SendTradeRoute::~SendTradeRoute() {
    m_OnTradeRouteStartedHandle.Unsubscribe();
}

// XP2 pending 0x2c97a60
void SendTradeRoute::StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) {
    /* XP2 assembly
    0x2c97a60: ret
    */
    xp2::unimplemented(0x2c97a60);
}

// Linux XP2 RVA 0x2c97a90
void SendTradeRoute::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c97ae0
const char * SendTradeRoute::GetTypeName() const {
    return "QUEST_SEND_TRADE_ROUTE";
}

// XP2 pending 0x2c97af0
void SendTradeRoute::WriteParameterData(Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97af0: ret
    */
    xp2::unimplemented(0x2c97af0);
}

// XP2 pending 0x2c97b00
void SendTradeRoute::ReadParameterData(Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data) {
    /* XP2 assembly
    0x2c97b00: ret
    */
    xp2::unimplemented(0x2c97b00);
}

} // namespace GameCore::Quests::Logic
