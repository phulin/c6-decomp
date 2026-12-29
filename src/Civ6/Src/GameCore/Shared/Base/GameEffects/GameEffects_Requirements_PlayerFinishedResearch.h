#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerFinishedResearch final : public GameEffects::Requirements::SimpleRequirement {
    int m_TechCivicDifferential;
    GameCore::Message::Handle m_OnTechnologyResearchedHandle;
    GameCore::Message::Handle m_OnCivicCulturevatedHandle;
public:
    // XP2 declaration 0x237ec80
    // XP2 declaration 0x237ed00
    virtual ~PlayerFinishedResearch();
    // XP2 declaration 0x237eaa0
    static const char * GetTypeName();
    // XP2 declaration 0x237eab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237eac0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237ed20
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x237edf0
    void OnTechnologyResearched(const GameCore::Player::Instance * player, GameCore::TechTypes tech);
    // XP2 declaration 0x237ee80
    void OnCivicCulturevated(const GameCore::Player::Instance * player, GameCore::CivicTypes civic);
};

} // namespace GameEffects::Requirements
