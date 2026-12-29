#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerDominationVictory final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::PlayerTypes m_PlayerId;
    GameCore::Message::Handle m_OnCityBuiltEventHandle;
    GameCore::Message::Handle m_OnCityDestroyedEventHandle;
    GameCore::Message::Handle m_OnCityRazedEventHandle;
    GameCore::Message::Handle m_OnPlayerRemovedEventHandle;
public:
    // XP2 declaration 0x23bab40
    // XP2 declaration 0x23bac10
    virtual ~PlayerDominationVictory();
    // XP2 declaration 0x23ba680
    static const char * GetTypeName();
    // XP2 declaration 0x23ba690
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23ba6a0
    virtual bool GetProgress(int & current, int & total) const;
private:
    // XP2 declaration 0x23ba8a0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bac30
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bae60
    void OnCityBuiltOrDestroyed(GameCore::City::Instance * city);
    // XP2 declaration 0x23baeb0
    void OnCityRazed(GameCore::PlayerTypes ePrevOwner, GameCore::City::Instance * city);
    // XP2 declaration 0x23baed0
    void OnPlayerRemoved(GameCore::Player::Instance * player);
};

} // namespace GameEffects::Requirements
