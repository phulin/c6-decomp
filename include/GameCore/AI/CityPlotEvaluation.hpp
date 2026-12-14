#pragma once

#include "XP2/Types.hpp"
#include "GameCore/AI/CityPlotInfo.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include <vector>

namespace GameCore::AI {

class CityPlotEvaluation {
public:
    // XP2 declaration 0x1fd3c40
    void Execute(const uint32_t threadId);
    // XP2 declaration 0x1fd58e0
    CityPlotEvaluation();
    // XP2 declaration 0x1fd5910
    void Initialize(const GameCore::City::Instance * city, int plotIndex, int dataIndex, GameCore::FixedPoint * districtInfo, GameCore::FixedPoint * buildingInfo, GameCore::FixedPoint * improvementInfo, GameCore::FixedPoint * unitInfo, GameCore::FixedPoint * projectInfo, GameCore::AI::CityPlotReservationInfo * reservationInfo);
    // XP2 declaration 0x1fd5a60
    // DWARF: void FindNeighbors(const Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> > & evaluators);
    void FindNeighbors(const std::vector<GameCore::AI::CityPlotEvaluation> & evaluators);
    // XP2 declaration 0x1fd5b30
    GameCore::FixedPoint BestNetPresentValue(int horizon, GameCore::ImprovementTypes & bestImprovement, bool & needsClearing) const;
    // XP2 declaration 0x1fe5020
    const GameCore::AI::CityPlotInfo & GetEvaluation() const;
    // XP2 declaration 0x1fe59a0
    GameCore::AI::CityPlotReservationInfo & GetReservation();
    // XP2 declaration 0x1ff8dd0
    CityPlotEvaluation(GameCore::AI::CityPlotEvaluation &&);
    // XP2 declaration 0x1ffb6e0
    CityPlotEvaluation(const GameCore::AI::CityPlotEvaluation &);
private:
    CityPlotInfo m_evaluation;  // 0x0
    int m_index;  // 0x60
    GameCore::PlotCoord m_plot;  // 0x64
    bool m_evaluateWonders;  // 0x6c
    GameCore::Player::ComponentID m_cityId;  // 0x70
};

} // namespace GameCore::AI
