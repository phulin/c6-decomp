#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasCivic : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237fc90
    static const char * GetTypeName();
    // XP2 declaration 0x237fca0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x237ff70
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
public:
    // XP2 declaration 0x2380150
    // XP2 declaration 0x23801b0
    virtual ~PlayerHasCivic();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCivicCompletedEventHandle;  // 0x88
    GameCore::PlayerTypes m_PlayerId;  // 0x98
    GameCore::CivicTypes m_eCivic;  // 0x9c
};

} // namespace xp2::GameEffects::Requirements
