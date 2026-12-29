#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerHasCivic final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCivicCompletedEventHandle;
    GameCore::PlayerTypes m_PlayerId;
    GameCore::CivicTypes m_eCivic;
public:
    // XP2 declaration 0x2380150
    // XP2 declaration 0x23801b0
    virtual ~PlayerHasCivic();
    // XP2 declaration 0x237fc90
    static const char * GetTypeName();
    // XP2 declaration 0x237fca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237fcb0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x237fe00
    virtual bool GetProgress(int & current, int & total) const;
    // XP2 declaration 0x237ff70
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x23801d0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2380230
    void OnCivicCompleted(const GameCore::Player::Instance * player, GameCore::CivicTypes eCivic);
};

} // namespace GameEffects::Requirements
