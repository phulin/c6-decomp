#pragma once

#include "XP2/Types.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/CityPlotInfo.hpp"
#include "GameCore/Reporting/Notification/Manager.hpp"
#include <memory>
#include <vector>

namespace GameCore::City { struct Placement; }

namespace GameCore::AI {

class CityPlotEvaluation {
public:
    void Execute(const uint32_t threadId);
    CityPlotEvaluation();
    void Initialize(const GameCore::City::Instance * city, int plotIndex, int dataIndex, FixedPointT<8> * districtInfo, FixedPointT<8> * buildingInfo, FixedPointT<8> * improvementInfo, FixedPointT<8> * unitInfo, FixedPointT<8> * projectInfo, GameCore::AI::CityPlotReservationInfo * reservationInfo);
    // DWARF: void FindNeighbors(const Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> > & evaluators);
    void FindNeighbors(const std::vector<GameCore::AI::CityPlotEvaluation> & evaluators);
    FixedPointT<8> BestNetPresentValue(int horizon, GameCore::ImprovementTypes & bestImprovement, bool & needsClearing) const;
    const GameCore::AI::CityPlotInfo & GetEvaluation() const;
    GameCore::AI::CityPlotReservationInfo & GetReservation();
    // XP2 declaration 0x1ff8dd0
    CityPlotEvaluation(GameCore::AI::CityPlotEvaluation &&);
    // XP2 declaration 0x1ffb6e0
    CityPlotEvaluation(const GameCore::AI::CityPlotEvaluation &);
private:
    CityPlotInfo m_evaluation;  // 0x0
    int m_index;  // 0x60
    GameCore::PlotCoord m_plot;  // 0x64
    bool m_evaluateWonders{};  // 0x6c
    GameCore::Player::ComponentID m_cityId;  // 0x70

    // Host bindings for the XP2 global map and the existing city decision cache.
    friend struct CityBuild;
    City::Placement* world{};
    CityBuild* build{};
    int data_index{};
    // The map host supplies a terrain view by value. Keep one stable borrowed
    // plot per evaluator until the next plot-analyzer initialization.
    mutable std::shared_ptr<Map::Plot::Instance> plot_view{};
    void Publish() const;
};

} // namespace GameCore::AI
