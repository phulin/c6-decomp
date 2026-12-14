#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class GameHasCivilizationOrLeaderTrait : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b5560
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b5570
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;
    // XP2 declaration 0x23b5610
    virtual ~GameHasCivilizationOrLeaderTrait();
    // XP2 declaration 0x25b3d50
    GameHasCivilizationOrLeaderTrait();
private:
    const char * m_szTrait;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
