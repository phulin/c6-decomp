#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class TeamDiplomaticVictory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::TeamTypes m_Team;
    GameCore::Message::Handle m_OnDiplomaticVPEarnedEventHandle;
public:
    // XP2 declaration 0x23f4070
    // XP2 declaration 0x23f40d0
    virtual ~TeamDiplomaticVictory();
    // XP2 declaration 0x23f3e40
    static const char * GetTypeName();
    // XP2 declaration 0x23f3e50
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23f3e80
    virtual bool GetProgress(int & current, int & total) const;
    // XP2 declaration 0x23f4230
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
private:
    // XP2 declaration 0x23f3f80
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23f40f0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23f41e0
    void OnDiplomaticVPEarned(GameCore::PlayerTypes ePlayer);
};

} // namespace GameEffects::Requirements
