#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasTechnology final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnTechnologyResearchedEventHandle;
    GameCore::PlayerTypes m_PlayerId;
    GameCore::TechTypes m_Technology;
public:
    // XP2 declaration 0x2385850
    // XP2 declaration 0x23858b0
    virtual ~PlayerHasTechnology();
    // XP2 declaration 0x2385370
    static const char * GetTypeName();
    // XP2 declaration 0x2385380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2385390
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x2385500
    virtual bool GetProgress(int & current, int & total) const;
    // XP2 declaration 0x2385670
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x23858d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2385930
    void OnTechnologyResearched(const GameCore::Player::Instance * player, GameCore::TechTypes tech);
};

} // namespace GameEffects::Requirements
