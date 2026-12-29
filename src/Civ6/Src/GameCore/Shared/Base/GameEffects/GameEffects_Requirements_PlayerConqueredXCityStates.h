#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerConqueredXCityStates final : public GameEffects::Requirements::SimpleRequirement {
    GameEffects::ArgumentNumeric m_conqueredTriggerCount;
    GameCore::Message::Handle m_OnCityConqueredEventHandle;
    GameCore::Message::Handle m_OnWMDDirectCityHitsChangedEventHandle;
public:
    // XP2 declaration 0x237cec0
    // XP2 declaration 0x237cf30
    virtual ~PlayerConqueredXCityStates();
    // XP2 declaration 0x237cc50
    static const char * GetTypeName();
    // XP2 declaration 0x237cc60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237cc70
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x237cd90
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237cf50
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237d020
    void OnCityConquered(GameCore::PlayerTypes prevOwner, const GameCore::City::Instance * newCity);
    void OnWMDDirectCityHitsChanged(const GameCore::Player::Instance *);
};

} // namespace GameEffects::Requirements
