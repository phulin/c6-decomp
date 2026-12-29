#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Player { class Instance; }
namespace GameCore::Cache::PlayerGreatPeoplePoints::EventStream { class Entry; }
namespace GameCore::Player { class GreatPeoplePoints; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_FixedPoint.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerGreatPeoplePoints_Reflection.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Cache::Player {

class GreatPeoplePoints {
    GameCore::Cache::Player::Instance * m_pkPlayer;
    GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 m_Variants;
public:
    // XP2 declaration 0x27dadb0
    GreatPeoplePoints(GameCore::Cache::Player::Instance * pkPlayer);
    // XP2 declaration 0x27dadc0
    ~GreatPeoplePoints();
    // XP2 declaration 0x27dadd0
    void Initialize(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, bool bInitializeChildObjects);
    // XP2 declaration 0x27dae50
    void Uninitialize();
    // XP2 declaration 0x27dade0
    void Update(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, bool bUpdateChildObjects, bool bSyncCheck);
    // XP2 declaration 0x27daf30
    void Update(const GameCore::Cache::PlayerGreatPeoplePoints::EventStream::Entry & kEventData, bool bUpdateChildObjects);
    // XP2 declaration 0x27daf40
    GameCore::FixedPoint GetPointsTotal(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x27daf60
    GameCore::FixedPoint GetPointsPerTurn(GameCore::GreatPersonClassTypes eClass) const;
    // XP2 declaration 0x27daf80
    bool IsNoPatronageWith(GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x27dae60
    static void Fill(const GameCore::Player::GreatPeoplePoints * pkGreatPeoplePoints, GameCore::PlayerGreatPeoplePoints::Reflection::Variants1 * pkBuffer, bool bUpdateChildObjects);
};

} // namespace GameCore::Cache::Player
