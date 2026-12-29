#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerEnvironment final : public GameEffects::Requirements::SimpleRequirement {
    int m_iPlotFeatureRemovedValue;
    int m_iNationalParkConstructedValue;
    int m_iForestPlacedValue;
    int m_iOveralExploitationScoreThreshold;
    bool m_bBelowThreshold;
    GameCore::Message::Handle m_OnTurnStartedHandle;
public:
    // XP2 declaration 0x237ddb0
    // XP2 declaration 0x237de10
    virtual ~PlayerEnvironment();
    // XP2 declaration 0x237db20
    static const char * GetTypeName();
    // XP2 declaration 0x237db30
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237db40
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237de30
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237df40
    void OnTurnStarted(const GameEffects::PlayerReference player);
};

} // namespace GameEffects::Requirements
