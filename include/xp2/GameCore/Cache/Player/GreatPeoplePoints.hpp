#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Player {

class GreatPeoplePoints {
public:
    // XP2 declaration 0x27dadb0
    GreatPeoplePoints(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27dadc0
    ~GreatPeoplePoints();
    // XP2 declaration 0x27dadd0
    void Initialize(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, bool bInitializeChildObjects);
    // XP2 declaration 0x27dade0
    void Update(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27dae50
    void Uninitialize();
    // XP2 declaration 0x27dae60
    static void Fill(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer, bool bUpdateChildObjects);
    // XP2 declaration 0x27daf30
    void Update(const GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27daf40
    GameCore::FixedPoint GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x27daf60
    GameCore::FixedPoint GetPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x27daf80
    bool IsNoPatronageWith(GameCore::YieldTypes eYield) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    xp2::Type<"GameCore::PlayerGreatPeoplePoints::Reflection::Variants1"> m_Variants;  // 0x8
};

} // namespace xp2::GameCore::Cache::Player
