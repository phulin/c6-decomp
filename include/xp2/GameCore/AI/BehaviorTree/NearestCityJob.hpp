#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::AI::BehaviorTree {

// Native base: public Platform::Job
class NearestCityJob {
public:
    // XP2 declaration 0x26d7400
    void Initialize(const GameCore::Player::Instance & owner, GameCore::IDType unitId, GameCore::DistrictTypes goal);
    // XP2 declaration 0x26d7460
    NearestCityJob(const GameCore::AI::BehaviorTree::NearestCityJob &);
    // XP2 declaration 0x26d74c0
    GameCore::IDType GetUnit() const;
    // XP2 declaration 0x26d74d0
    GameCore::PlotCoord GetPlot() const;
    // XP2 declaration 0x26d7500
    GameCore::DistrictTypes GetNeededDistrict() const;
    // XP2 declaration 0x26d7510
    bool GetNeedsGreatWorkBuilding() const;
    // XP2 declaration 0x26d76e0
    virtual ~NearestCityJob();
    // XP2 declaration 0x26d7700
    virtual void Execute(const uint32_t nThreadID);
    // XP2 declaration 0x26d8090
    NearestCityJob(GameCore::AI::BehaviorTree::NearestCityJob &&);
    // XP2 declaration 0x26d8130
    NearestCityJob();
private:
    GameCore::PlayerTypes m_ownerId;  // 0x28
    GameCore::IDType m_unitId;  // 0x2c
    GameCore::DistrictTypes m_goalDistrict;  // 0x30
    GameCore::PlotCoord m_bestLocation;  // 0x34
    bool m_needsGreatWorkBuilding;  // 0x3c
    GameCore::DistrictTypes m_neededDistrict;  // 0x40
};

} // namespace xp2::GameCore::AI::BehaviorTree
