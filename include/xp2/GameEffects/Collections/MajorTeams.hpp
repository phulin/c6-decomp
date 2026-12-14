#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Collections/SimpleCollection.hpp"

namespace xp2::GameEffects::Collections {

class MajorTeams : public GameEffects::Collections::SimpleCollection {
public:
    // XP2 declaration 0x2340850
    // XP2 declaration 0x23408f0
    virtual ~MajorTeams();
    // XP2 declaration 0x2340920
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x245fd10
    MajorTeams();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerAddedToGameEventHandle;  // 0x58
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRemovedFromGameEventHandle;  // 0x68
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerRevivedEventHandle;  // 0x78
};

} // namespace xp2::GameEffects::Collections
