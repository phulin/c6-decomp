#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class CityID; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::City {

class EventManager {
    GameCore::City::Instance * m_pCity;
    GameCore::Message::Handle m_resourcesTradedHandle;
public:
    // XP2 declaration 0x28870a0
    EventManager();
    // XP2 declaration 0x28870b0
    ~EventManager();
    // XP2 declaration 0x28870c0
    void Initialize(GameCore::City::Instance * pCity);
    // XP2 declaration 0x2887170
    void Uninitialize();
private:
    // XP2 declaration 0x2887180
    void OnResourceTraded(GameCore::ResourceTypes resource, const GameCore::Player::CityID & fromCity, const GameCore::Player::CityID & toCity);
};

} // namespace GameCore::City
