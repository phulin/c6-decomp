#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerAlliances : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239e0d0
    // XP2 declaration 0x239e140
    virtual ~PlayerAlliances();
    // XP2 declaration 0x239e170
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256b060
    PlayerAlliances();
private:
    xp2::Type<"GameCore::Message::Handle"> OnAllianceDeclaredHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> OnAllianceEndedHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
