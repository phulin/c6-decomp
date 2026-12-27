#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "GameCore/DistrictTypes.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Platform/Job.hpp"
#include "uint.hpp"
#include "uint32.hpp"

namespace GameCore::AI::BehaviorTree {

class NearestCityJob : public ::Platform::Job {
    GameCore::PlayerTypes m_ownerId;
    GameCore::IDType m_unitId;
    GameCore::DistrictTypes m_goalDistrict;
    GameCore::PlotCoord m_bestLocation;
    bool m_needsGreatWorkBuilding;
    GameCore::DistrictTypes m_neededDistrict;
public:
    // XP2 declaration 0x26d8130
    NearestCityJob();
    // XP2 declaration 0x26d7400
    void Initialize(const GameCore::Player::Instance & owner, GameCore::IDType unitId, GameCore::DistrictTypes goal);
    // XP2 declaration 0x26d7700
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x26d74c0
    GameCore::IDType GetUnit() const;
    // XP2 declaration 0x26d74d0
    GameCore::PlotCoord GetPlot() const;
    // XP2 declaration 0x26d7510
    bool GetNeedsGreatWorkBuilding() const;
    // XP2 declaration 0x26d7500
    GameCore::DistrictTypes GetNeededDistrict() const;
};

} // namespace GameCore::AI::BehaviorTree
