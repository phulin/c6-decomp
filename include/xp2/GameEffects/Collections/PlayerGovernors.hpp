#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class PlayerGovernors : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239f770
    // XP2 declaration 0x239f7d0
    virtual ~PlayerGovernors();
    // XP2 declaration 0x239f800
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x256e7b0
    PlayerGovernors();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorCreatedEventHandle;  // 0x58
};

} // namespace xp2::GameEffects::Collections
