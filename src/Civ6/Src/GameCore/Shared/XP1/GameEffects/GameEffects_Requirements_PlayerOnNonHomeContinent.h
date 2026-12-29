#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerOnNonHomeContinent final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityBuiltHandle;
    GameCore::Message::Handle m_OnCityConqueredHandle;
    GameCore::Message::Handle m_OnLastCityConqueredHandle;
    GameCore::Message::Handle m_OnCityDestroyedHandle;
public:
    // XP2 declaration 0x23c20d0
    // XP2 declaration 0x23c21a0
    virtual ~PlayerOnNonHomeContinent();
    // XP2 declaration 0x23c1e70
    static const char * GetTypeName();
    // XP2 declaration 0x23c1e80
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23c1e90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c21c0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c2300
    void OnCityBuilt(const GameEffects::CityReference & city);
    // XP2 declaration 0x23c23a0
    void OnCityConquered(GameCore::PlayerTypes player, const GameCore::City::Instance * city);
    // XP2 declaration 0x23c2440
    void OnCityDestroyed(const GameEffects::CityReference & city);
};

} // namespace GameEffects::Requirements
