#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Game/Component/IInstance.hpp"

namespace xp2::GameCore::Game {

class RandomEvents : public GameCore::Game::Component::IInstance {
public:
    // XP2 declaration 0x2a0f280
    // XP2 declaration 0x2a0f2e0
    virtual ~RandomEvents();
private:
    // XP2 declaration 0x2a0f720
    void LogPossibleEvents(GameCore::RealismSettingTypes eRealism);
public:
    // XP2 declaration 0x2cb7340
    GameCore::FixedPoint GetStormPercentChance() const;
    // XP2 declaration 0x2cb7360
    GameCore::FixedPoint GetDroughtPercentChance() const;
    // XP2 declaration 0x2cb7380
    GameCore::FixedPoint GetFloodPercentChance() const;
    // XP2 declaration 0x2cb73a0
    GameCore::FixedPoint GetEruptionPercentChance() const;
    // XP2 declaration 0x2cb73c0
    GameCore::FixedPoint GetFirePercentChance() const;
    // XP2 declaration 0x2cb73e0
    GameCore::FixedPoint GetStormClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7400
    GameCore::FixedPoint GetDroughtClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7420
    GameCore::FixedPoint GetFloodClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7440
    GameCore::FixedPoint GetEruptionClimateIncreasedChance() const;
    // XP2 declaration 0x2cb7460
    GameCore::FixedPoint GetFireClimateIncreasedChance() const;
private:
    unsigned int ms_uiComponentIndex;
    unsigned int ms_uiComponentID;
    xp2::Type<"const uint"> GAME_RANDOM_EVENTS;
    xp2::Type<"FAutoArchiveClassContainer<GameCore::Game::RandomEvents>"> m_syncArchive;  // 0x18
    GameCore::FixedPoint m_xStormPercentChance;  // 0xb0
    GameCore::FixedPoint m_xDroughtPercentChance;  // 0xb4
    GameCore::FixedPoint m_xFirePercentChance;  // 0xb8
    GameCore::FixedPoint m_xFloodPercentChance;  // 0xbc
    GameCore::FixedPoint m_xOneOffPercentChance;  // 0xc0
    GameCore::FixedPoint m_xEruptionPercentChance;  // 0xc4
    GameCore::FixedPoint m_xStormClimateIncreasedChance;  // 0xc8
    GameCore::FixedPoint m_xDroughtClimateIncreasedChance;  // 0xcc
    GameCore::FixedPoint m_xFireClimateIncreasedChance;  // 0xd0
    GameCore::FixedPoint m_xFloodClimateIncreasedChance;  // 0xd4
    GameCore::FixedPoint m_xOneOffClimateIncreasedChance;  // 0xd8
    GameCore::FixedPoint m_xEruptionClimateIncreasedChance;  // 0xdc
    GameCore::RealismSettingTypes m_eRealismOverride;  // 0xe0
    GameCore::Game::HistoricalEventList m_aHistoricalEvents;  // 0xe8
    GameCore::Game::PossibleEventList m_aPossibleTriggerableEvents;  // 0x108
    GameCore::Game::PossibleEventList m_aPossibleEvents;  // 0x128
    xp2::Type<"GameCore::Utilities::WeightedVector<int, 1>"> m_aWeightedEvents;  // 0x148
};

} // namespace xp2::GameCore::Game
