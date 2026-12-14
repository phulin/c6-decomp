#pragma once

#include "XP2/Types.hpp"
#include "Platform/Job.hpp"

namespace GameCore::AI::BehaviorTree {

class NearestCityJob : public Platform::Job {
public:
    void Initialize(const GameCore::Player::Instance & owner, unsigned unitId, GameCore::DistrictTypes goal);
    NearestCityJob(const GameCore::AI::BehaviorTree::NearestCityJob &);
    unsigned GetUnit() const;
    GameCore::PlotCoord GetPlot() const;
    GameCore::DistrictTypes GetNeededDistrict() const;
    bool GetNeedsGreatWorkBuilding() const;
    ~NearestCityJob() override;
    void Execute(uint32_t nThreadID) override;
    NearestCityJob(GameCore::AI::BehaviorTree::NearestCityJob &&);
    NearestCityJob();
private:
    GameCore::PlayerTypes m_ownerId;  // 0x28
    unsigned m_unitId;  // 0x2c
    GameCore::DistrictTypes m_goalDistrict;  // 0x30
    GameCore::PlotCoord m_bestLocation;  // 0x34
    bool m_needsGreatWorkBuilding;  // 0x3c
    GameCore::DistrictTypes m_neededDistrict;  // 0x40
    const Manager* context{}; // Simulator binding for Context::Globals.
};

} // namespace GameCore::AI::BehaviorTree
