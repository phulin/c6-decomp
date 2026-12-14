#pragma once

#include "xp2/types.hpp"
#include "GameCore/PlayerGreatPeoplePoints/Reflection/Variants1.hpp"

namespace GameCore::Cache::Player {

class GreatPeoplePoints {
public:
    GreatPeoplePoints(GameCore::Cache::Player::Instance * pkPlayer);
    ~GreatPeoplePoints();
    // XP2 declaration 0x27dadd0
    void Initialize(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, bool bInitializeChildObjects);
    // XP2 declaration 0x27dade0
    void Update(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, bool bUpdateChildObjects, bool bSyncCheck);
    void Uninitialize();
    // XP2 declaration 0x27dae60
    static void Fill(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer, bool bUpdateChildObjects);
    void Update(const GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    c6::FixedPointT<8> GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const;
    c6::FixedPointT<8> GetPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x27daf80
    bool IsNoPatronageWith(GameCore::YieldTypes eYield) const;
private:
    GameCore::Cache::Player::Instance * m_pkPlayer;  // 0x0
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 m_Variants;  // 0x8
};

} // namespace GameCore::Cache::Player
