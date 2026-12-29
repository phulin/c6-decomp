#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHappinessLead final : public GameEffects::Requirements::SimpleRequirement {
    int m_MinimumDelta;
    float m_HappinessRatio;
    GameCore::Message::Handle m_OnBuildingConstructedHandle;
    GameCore::Message::Handle m_OnBuildingDestroyedHandle;
    GameCore::Message::Handle m_OnBuildingPillagedHandle;
    GameCore::Message::Handle m_OnDistrictConstructedHandle;
    GameCore::Message::Handle m_OnDistrictDestroyedHandle;
public:
    // XP2 declaration 0x23bb7f0
    // XP2 declaration 0x23bb8e0
    virtual ~PlayerHappinessLead();
    // XP2 declaration 0x23bb420
    static const char * GetTypeName();
    // XP2 declaration 0x23bb430
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bb440
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bb900
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bbb20
    void OnCityChanged(const GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
