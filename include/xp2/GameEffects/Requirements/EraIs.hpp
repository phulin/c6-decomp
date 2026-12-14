#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class EraIs : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2379700
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2379710
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2379850
    // XP2 declaration 0x23798c0
    virtual ~EraIs();
private:
    // XP2 declaration 0x23798e0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2379930
    void OnPlayerChangeEra(GameCore::PlayerTypes ePlayer, GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
    // XP2 declaration 0x2379980
    void OnGameEraChanged(GameCore::EraTypes eOldEra, GameCore::EraTypes eEra);
    xp2::Type<"GameCore::Message::Handle"> m_OnGameEraChangedEventHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnPlayerChangedEraHandle;  // 0x98
    GameCore::EraTypes m_EraType;  // 0xa8
    int m_EraChronologyIndex;  // 0xac
};

} // namespace xp2::GameEffects::Requirements
