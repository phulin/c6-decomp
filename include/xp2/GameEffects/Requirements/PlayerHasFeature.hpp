#pragma once

#include "xp2/types.hpp"
#include "xp2/GameEffects/Requirements/SimpleRequirement.hpp"

namespace xp2::GameEffects::Requirements {

class PlayerHasFeature : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2381a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2381a50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);
public:
    // XP2 declaration 0x2381cd0
    // XP2 declaration 0x2381d80
    virtual ~PlayerHasFeature();
private:
    // XP2 declaration 0x2381da0
    virtual GameEffects::RequirementState Test();
    // XP2 declaration 0x2381f40
    void OnFeatureChanged(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes Feature);
    xp2::Type<"GameCore::Message::Handle"> m_OnFeaturePlacedHandle;  // 0x88
    xp2::Type<"GameCore::Message::Handle"> m_OnFeatureRemovedHandle;  // 0x98
    xp2::Type<"GameCore::Message::Handle"> m_OnPlotAnnexedHandle;  // 0xa8
    GameCore::PlayerTypes m_PlayerId;  // 0xb8
    GameCore::FeatureTypes m_Feature;  // 0xbc
};

} // namespace xp2::GameEffects::Requirements
