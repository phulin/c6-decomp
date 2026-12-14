#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasImprovement : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2383190
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23834f0
    virtual ~PlayerHasImprovement();
private:
    GameCore::ImprovementTypes m_eImprovementType;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementConstructedEventHandle;  // 0x90
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementDestroyedEventHandle;  // 0xa0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementPillagedEventHandle;  // 0xb0
    xp2::Type<"GameCore::Message::Handle"> m_ImprovementRepairedEventHandle;  // 0xc0
};

} // namespace xp2::GameEffects::Requirements
