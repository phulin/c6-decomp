#pragma once

#include "Libraries.hpp"

namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class PlayerHasDesiredLuxury final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnImprovementConstructedHandle;
    GameCore::Message::Handle m_OnImprovementDestroyedHandle;
    GameCore::Message::Handle m_OnImprovementPillagedHandle;
    GameCore::Message::Handle m_OnImprovementRepairedHandle;
    GameCore::Message::Handle m_OnCityConqueredHandle;
    GameCore::Message::Handle m_OnTradeDealEnacted;
    GameCore::Message::Handle m_OnTradeDealExpired;
    GameCore::Message::Handle m_OnTradeDealReneged;
public:
    // XP2 declaration 0x2381640
    // XP2 declaration 0x23817b0
    virtual ~PlayerHasDesiredLuxury();
    // XP2 declaration 0x23811b0
    static const char * GetTypeName();
    // XP2 declaration 0x23811c0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23811d0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23817d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23818f0
    void OnLuxuriesChanged(const GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2381990
    void OnTradeDealChanged(GameCore::PlayerTypes first, GameCore::PlayerTypes second);
};

} // namespace GameEffects::Requirements
