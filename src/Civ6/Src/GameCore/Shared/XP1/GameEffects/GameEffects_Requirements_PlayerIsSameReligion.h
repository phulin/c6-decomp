#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Requirements_SimpleRequirement.h"

namespace GameEffects::Requirements {

class PlayerIsSameReligion final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityConvertedHandle;
public:
    // XP2 declaration 0x23bf800
    // XP2 declaration 0x23bf860
    virtual ~PlayerIsSameReligion();
    // XP2 declaration 0x23bf730
    static const char * GetTypeName();
    // XP2 declaration 0x23bf740
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23bf750
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23bf880
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23bf990
    void OnCityConverted(const GameCore::Player::Instance * pkConvertingPlayer, const GameCore::Player::Instance * pkConvertedPlayer);
    // XP2 declaration 0x23bf900
    bool ArePlayersFollowingSameReligion(GameCore::PlayerTypes ePlayer1, GameCore::PlayerTypes ePlayer2);
};

} // namespace GameEffects::Requirements
