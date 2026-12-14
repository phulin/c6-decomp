#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityConverted : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b0020
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b00e0
    // XP2 declaration 0x23b0140
    virtual ~CityConverted();
private:
    xp2::Type<"GameCore::Message::Handle"> m_OnCityConvertedHandle;  // 0x88
};

} // namespace xp2::GameEffects::Requirements
