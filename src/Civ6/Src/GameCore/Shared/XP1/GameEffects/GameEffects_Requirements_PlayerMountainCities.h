#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerMountainCities final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityBuiltHandle;
    GameCore::Message::Handle m_OnCityConqueredHandle;
    GameCore::Message::Handle m_OnLastCityConqueredHandle;
    GameCore::Message::Handle m_OnCityDestroyedHandle;
    int m_iMinimumCities;
    int m_iPercentage;
    bool m_bBelowPercentage;
    int m_iDistanceToMountain;
public:
    // XP2 declaration 0x23c1220
    // XP2 declaration 0x23c12f0
    virtual ~PlayerMountainCities();
    // XP2 declaration 0x23c0e60
    static const char * GetTypeName();
    // XP2 declaration 0x23c0e70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c0e80
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c1310
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c1520
    void OnCityBuilt(const GameEffects::CityReference & city);
    // XP2 declaration 0x23c15c0
    void OnCityConquered(GameCore::PlayerTypes player, const GameCore::City::Instance * city);
    // XP2 declaration 0x23c1660
    void OnCityDestroyed(const GameEffects::CityReference & city);
    // XP2 declaration 0x23c1470
    bool IsMountainWithinXTiles(const GameCore::Map::Plot::Instance * pkPlot, int iRange);
};

} // namespace GameEffects::Requirements
