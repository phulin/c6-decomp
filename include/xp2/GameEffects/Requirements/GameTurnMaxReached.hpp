#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameTurnMaxReached : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237a720
    static const char * GetTypeName();
    // XP2 declaration 0x237a730
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a740
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x237a9b0
    virtual ~GameTurnMaxReached();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGameTurnIncrementedEventHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
