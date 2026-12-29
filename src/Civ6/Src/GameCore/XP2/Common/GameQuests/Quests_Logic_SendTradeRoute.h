#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameCore::Quests { class QuestData; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_BaseQuest.h"

namespace GameCore::Quests::Logic {

class SendTradeRoute : public GameCore::Quests::Logic::BaseQuest {
    GameCore::Message::Handle m_OnTradeRouteStartedHandle;
public:
    // XP2 declaration 0x2c97820
    // XP2 declaration 0x2c97880
    virtual ~SendTradeRoute();
    // XP2 declaration 0x2c97ae0
    virtual const char * GetTypeName() const;
    // XP2 declaration 0x2c97af0
    virtual void WriteParameterData(::Serialization::OStream & writeTo, const GameCore::Quests::QuestData & data);
    // XP2 declaration 0x2c97b00
    virtual void ReadParameterData(::Serialization::IStream & loadFrom, GameCore::Quests::QuestData & data);
private:
    // XP2 declaration 0x2c978a0
    virtual void SubscribeToSignals_Impl();
    // XP2 declaration 0x2c97a20
    virtual bool IsValidToStartQuest_Impl(GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor) const;
    // XP2 declaration 0x2c97a60
    virtual void StartQuest_Impl(GameCore::Quests::QuestData & kQuestData, GameCore::PlayerTypes eClient, GameCore::PlayerTypes eActor);
    // XP2 declaration 0x2c97a70
    virtual void CompleteQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c97a90
    virtual void CancelQuest_Impl(GameCore::Quests::QuestData & kQuestData);
    // XP2 declaration 0x2c97960
    void OnTradeRouteStarted(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination);
};

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {

// Linux XP2 RVA 0x2c97ae0
inline const char * SendTradeRoute::GetTypeName() const {
    return "QUEST_SEND_TRADE_ROUTE";
}

} // namespace GameCore::Quests::Logic

namespace GameCore::Quests::Logic {
inline SendTradeRoute::~SendTradeRoute() {
    m_OnTradeRouteStartedHandle.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
namespace GameCore::Quests::Logic {
inline void SendTradeRoute::StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) {}
}
namespace GameCore::Quests::Logic {
inline void SendTradeRoute::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
namespace GameCore::Quests::Logic {
inline void SendTradeRoute::WriteParameterData(::Serialization::OStream &, const GameCore::Quests::QuestData &) {}
}
namespace GameCore::Quests::Logic {
inline void SendTradeRoute::ReadParameterData(::Serialization::IStream &, GameCore::Quests::QuestData &) {}
}
