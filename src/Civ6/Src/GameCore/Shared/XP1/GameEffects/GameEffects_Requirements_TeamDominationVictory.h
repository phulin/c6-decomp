#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class TeamDominationVictory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::TeamTypes m_Team;
    GameCore::Message::Handle m_OnCityBuiltEventHandle;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
    GameCore::Message::Handle m_OnCityRazedEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedEventHandle;
public:
    // XP2 declaration 0x23c9500
    // XP2 declaration 0x23c95d0
    virtual ~TeamDominationVictory();
    // XP2 declaration 0x23c9040
    static const char * GetTypeName();
    // XP2 declaration 0x23c9050
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23c9060
    virtual bool GetProgress(int & current, int & total) const;
private:
    // XP2 declaration 0x23c9260
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23c95f0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23c9820
    void OnCityBuiltOrDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x23c9830
    void OnCityRazed(GameCore::PlayerTypes ePrevOwner, GameCore::City::Instance * city);
    // XP2 declaration 0x23c9850
    void OnPlayerRemoved(GameCore::Player::Instance * player);
};

} // namespace GameEffects::Requirements
