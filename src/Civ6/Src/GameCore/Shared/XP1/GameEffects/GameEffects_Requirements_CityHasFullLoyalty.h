#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class CityHasFullLoyalty final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityLoyaltyScoreChangedHandle;
public:
    // XP2 declaration 0x23b0b40
    // XP2 declaration 0x23b0ba0
    virtual ~CityHasFullLoyalty();
    // XP2 declaration 0x23b0950
    static const char * GetTypeName();
    // XP2 declaration 0x23b0960
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b0970
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b0bc0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b0c50
    void OnCityLoyaltyScoreChanged(const GameCore::City::Instance * city);
};

} // namespace GameEffects::Requirements
