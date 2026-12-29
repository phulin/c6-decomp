#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_ConstRequirement.h"

namespace GameEffects::Requirements {

class OpponentIsOtherReligion final : public GameEffects::Requirements::ConstRequirement {
public:
    // XP2 declaration 0x237b520
    static const char * GetTypeName();
    // XP2 declaration 0x237b530
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237b540
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237b6a0
    bool ArePlayersFollowingDifferentReligions(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);
};

} // namespace GameEffects::Requirements
