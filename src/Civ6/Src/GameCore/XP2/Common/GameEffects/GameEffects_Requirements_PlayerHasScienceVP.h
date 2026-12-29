#pragma once

#include "Reconstruction/inc/Libraries.hpp"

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

class PlayerHasScienceVP final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnScienceVPEarnedEventHandle;
    GameCore::PlayerTypes m_PlayerId;
    GameEffects::ArgumentNumeric m_MinimumVP;
public:
    // XP2 declaration 0x23f3600
    // XP2 declaration 0x23f3660
    virtual ~PlayerHasScienceVP();
    // XP2 declaration 0x23f3380
    static const char * GetTypeName();
    // XP2 declaration 0x23f3390
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f33a0
    virtual bool GetProgress(int & current, int & total) const;
    // XP2 declaration 0x23f3440
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23f3520
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f3680
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f3700
    void OnScienceVPEarned(GameCore::PlayerTypes player);
};

} // namespace GameEffects::Requirements
