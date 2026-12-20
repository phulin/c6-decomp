#include "GameCore/Quests/Logic/SendTradeRoute.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c97a60
void SendTradeRoute::StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) {}

// Linux XP2 RVA 0x2c97a90
void SendTradeRoute::CancelQuest_Impl(GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c97ae0
const char * SendTradeRoute::GetTypeName() const {
    return "QUEST_SEND_TRADE_ROUTE";
}

// Linux XP2 RVA 0x2c97af0
void SendTradeRoute::WriteParameterData(::Serialization::OStream &, const GameCore::Quests::QuestData &) {}

// Linux XP2 RVA 0x2c97b00
void SendTradeRoute::ReadParameterData(::Serialization::IStream &, GameCore::Quests::QuestData &) {}

} // namespace GameCore::Quests::Logic
