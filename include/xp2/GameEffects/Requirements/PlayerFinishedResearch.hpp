#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerFinishedResearch : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237eaa0
    static const char * GetTypeName();
    // XP2 declaration 0x237eab0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237ec80
    // XP2 declaration 0x237ed00
    virtual ~PlayerFinishedResearch();
private:
    int m_TechCivicDifferential;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnTechnologyResearchedHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnCivicCulturevatedHandle;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
