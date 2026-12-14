#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasTechnology : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2385370
    static const char * GetTypeName();
    // XP2 declaration 0x2385380
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2385670
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
public:
    // XP2 declaration 0x2385850
    // XP2 declaration 0x23858b0
    virtual ~PlayerHasTechnology();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnTechnologyResearchedEventHandle;  // 0x88
    GameCore::PlayerTypes m_PlayerId;  // 0x98
    GameCore::TechTypes m_Technology;  // 0x9c
};

} // namespace xp2::GameEffects::Requirements
