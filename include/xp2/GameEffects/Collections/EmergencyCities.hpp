#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class EmergencyCities : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x239bc40
    // XP2 declaration 0x239bcb0
    virtual ~EmergencyCities();
    // XP2 declaration 0x239bce0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2567b00
    EmergencyCities();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityBuiltEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnCityDestroyedEventHandle;  // 0x68
};

} // namespace xp2::GameEffects::Collections
