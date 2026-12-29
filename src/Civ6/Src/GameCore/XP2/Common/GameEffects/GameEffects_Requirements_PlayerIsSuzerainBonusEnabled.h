#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerIsSuzerainBonusEnabled final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnPlayerSuzerainUniqueBonusDisableChangedEventHandle;
public:
    // XP2 declaration 0x23f3d20
    // XP2 declaration 0x23f3d80
    virtual ~PlayerIsSuzerainBonusEnabled();
    // XP2 declaration 0x23f3c50
    static const char * GetTypeName();
    // XP2 declaration 0x23f3c60
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23f3c70
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f3da0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f3de0
    void OnPlayerSuzerainUniqueBonusDisableChanged(const GameEffects::PlayerReference & affectedMinorPlayer, bool bonusNowDisabled);
};

} // namespace GameEffects::Requirements
