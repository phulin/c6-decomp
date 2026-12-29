#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class CityID; }
namespace GameEffects { struct CollectionParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Collections_SimpleCollection.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

namespace GameEffects::Collections {

class EmergencyTradeRoutes final : public GameEffects::Collections::SimpleCollection {
    GameCore::Message::Handle m_OnTradeRouteAddedEventHandle;
    GameCore::Message::Handle m_OnTradeRouteRemovedEventHandle;
    GameCore::Message::Handle m_OnFakeTradeRouteAddedEventHandle;
    GameCore::Message::Handle m_OnFakeTradeRouteRemovedEventHandle;
    GameCore::Message::Handle m_OnFakeTradeRoutesClearedEventHandle;
public:
    // XP2 declaration 0x239cf90
    // XP2 declaration 0x239d080
    virtual ~EmergencyTradeRoutes();
    // XP2 declaration 0x239d0a0
    static const char * GetTypeName();
    // XP2 declaration 0x239d0b0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
protected:
    // XP2 declaration 0x239d3a0
    virtual bool GetItems(GameEffects::ModifierObjectReferenceList & items);
private:
    // XP2 declaration 0x239d0c0
    virtual bool OnInitialize(const GameEffects::CollectionParameters & parameters);
    // XP2 declaration 0x239d700
    void OnTradeRouteAdded(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination);
    // XP2 declaration 0x239d7d0
    void OnTradeRouteRemoved(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination);
    // XP2 declaration 0x239d8a0
    void OnPotentialTradeRouteAdded(const GameCore::Player::CityID & origin, const GameCore::Player::CityID & destination);
    // XP2 declaration 0x239d970
    void OnPotentialTradeRouteRemoved(const GameCore::Player::CityID & start, const GameCore::Player::CityID & end);
};

} // namespace GameEffects::Collections
