#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class AllianceTradeRoutes final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnTradeRouteAddedEventHandle;
    GameCore::Message::Handle m_OnTradeRouteRemovedEventHandle;
    GameCore::Message::Handle m_OnFakeTradeRouteAddedEventHandle;
    GameCore::Message::Handle m_OnFakeTradeRouteRemovedEventHandle;
    GameCore::Message::Handle m_OnFakeTradeRoutesClearedEventHandle;
public:
    // XP2 declaration 0x239a210
    // XP2 declaration 0x239a300
    virtual ~AllianceTradeRoutes();
    // XP2 declaration 0x239a320
    static const char * GetTypeName();
    // XP2 declaration 0x239a330
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239a620
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239a340
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239a930
    void OnTradeRouteAdded(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
    // XP2 declaration 0x239a9e0
    void OnTradeRouteRemoved(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
    // XP2 declaration 0x239aa80
    void OnPotentialTradeRouteAdded(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
    // XP2 declaration 0x239ab30
    void OnPotentialTradeRouteRemoved(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
};

} // namespace GameEffects::Collections
