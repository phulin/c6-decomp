#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerAllianceLevelWithPlayer final : public GameEffects::Requirements::SimpleRequirement {
    int m_Amount;
    GameCore::Message::Handle m_OnAllianceLevelIncreasedHandle;
public:
    // XP2 declaration 0x23b6e60
    // XP2 declaration 0x23b6ec0
    virtual ~PlayerAllianceLevelWithPlayer();
    // XP2 declaration 0x23b6ee0
    static const char * GetTypeName();
    // XP2 declaration 0x23b6ef0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b6f00
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b7030
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b7100
    void OnAllianceLevelIncreased(GameCore::PlayerTypes player, GameCore::PlayerTypes otherplayer, int newLevel);
};

} // namespace GameEffects::Requirements
