#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class AllianceSharesSecretSociety : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23afda0
    static const char * GetTypeName();
    // XP2 declaration 0x23afdb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x23afdc0
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
    // XP2 declaration 0x23afed0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x23aff20
    void OnSecretSocietyChanged(GameCore::PlayerTypes player, GameCore::SecretSocietyTypes eSecretSociety);
public:
    // XP2 declaration 0x23aff70
    // XP2 declaration 0x23afff0
    virtual ~AllianceSharesSecretSociety();
    // XP2 declaration 0x25a5810
    AllianceSharesSecretSociety();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnSecretSocietyJoinedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnSecretSocietyLeftHandle;  // 0x98
};

} // namespace xp2::GameEffects::Requirements
