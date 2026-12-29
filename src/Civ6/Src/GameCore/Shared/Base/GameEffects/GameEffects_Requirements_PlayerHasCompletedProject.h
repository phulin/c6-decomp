#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasCompletedProject final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnProjectAdvancedEventHandle;
    GameCore::PlayerTypes m_PlayerId;
    GameCore::ProjectTypes m_Project;
    GameEffects::ArgumentNumeric m_MinimumCompletions;
public:
    // XP2 declaration 0x2381090
    // XP2 declaration 0x23810f0
    virtual ~PlayerHasCompletedProject();
    // XP2 declaration 0x2380ec0
    static const char * GetTypeName();
    // XP2 declaration 0x2380ed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2380ee0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2381110
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2381190
    void OnProjectAdvanced(GameCore::PlayerTypes player, GameCore::ProjectTypes project);
};

} // namespace GameEffects::Requirements
