#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class CityHasSpecificGovernorPromotion : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x23b1fb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23b2190
    // XP2 declaration 0x23b2210
    virtual ~CityHasSpecificGovernorPromotion();
private:
    bool m_Established;  // 0x88
    GameCore::GovernorPromotionTypes m_eGovernorPromotionType;  // 0x8c
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorEstablished;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_OnGovernorRemoved;  // 0xa0
};

} // namespace xp2::GameEffects::Requirements
