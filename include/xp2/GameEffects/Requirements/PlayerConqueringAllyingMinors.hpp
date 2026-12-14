#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerConqueringAllyingMinors : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b8f60
    static const char * GetTypeName();
    // XP2 declaration 0x23b8f70
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b9150
    // XP2 declaration 0x23b9200
    virtual ~PlayerConqueringAllyingMinors();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnWarDeclaredHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPeaceDeclaredHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerGaveInfluenceToken;  // 0xa8
};

} // namespace xp2::GameEffects::Requirements
