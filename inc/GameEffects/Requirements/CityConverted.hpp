#pragma once

#include "Libraries.hpp"

namespace GameCore::City { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameEffects { struct RequirementParameters; }
namespace GameEffects { class TypeInfo; }

#include "GameCore/Message/Handle.hpp"
#include "GameEffects/RequirementState.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace GameEffects::Requirements {

class CityConverted final : public GameEffects::Requirements::SimpleRequirement {
    GameCore::Message::Handle m_OnCityConvertedHandle;
public:
    // XP2 declaration 0x23b00e0
    // XP2 declaration 0x23b0140
    virtual ~CityConverted();
    // XP2 declaration 0x23b0010
    static const char * GetTypeName();
    // XP2 declaration 0x23b0020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23b0030
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23b0160
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23b01f0
    void OnCityConverted(const GameCore::Player::Instance * pkConvertingPlayer, const GameCore::Player::Instance * pkConvertedPlayer, const GameCore::City::Instance & city);
};

} // namespace GameEffects::Requirements
