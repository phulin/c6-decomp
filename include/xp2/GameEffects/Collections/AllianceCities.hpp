#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class AllianceCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2399200
    // XP2 declaration 0x2399270
    virtual ~AllianceCities();
    // XP2 declaration 0x23992a0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2561dc0
    AllianceCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
