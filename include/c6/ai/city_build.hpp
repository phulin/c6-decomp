#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::CityPlotEvaluation
namespace GameCore::AI {
class CityPlotEvaluation {
public:
    // XP2 declaration 0x1ff8dd0
    CityPlotEvaluation(GameCore::AI::CityPlotEvaluation &&);
    // XP2 declaration 0x1ffb6e0
    CityPlotEvaluation(const GameCore::AI::CityPlotEvaluation &);
    // XP2 declaration 0x1fd58e0
    CityPlotEvaluation();
    // XP2 declaration 0x1fd5910
    void Initialize(const GameCore::City::Instance * city, int plotIndex, int dataIndex, GameCore::FixedPoint * districtInfo, GameCore::FixedPoint * buildingInfo, GameCore::FixedPoint * improvementInfo, GameCore::FixedPoint * unitInfo, GameCore::FixedPoint * projectInfo, GameCore::AI::CityPlotReservationInfo * reservationInfo);
    // XP2 declaration 0x1fd5a60
    void FindNeighbors(const Types::Vector<GameCore::AI::CityPlotEvaluation, Types::LinearAlloc::Default<1, 0> > & evaluators);
    // XP2 declaration 0x1fd3c40
    void Execute(const uint32 threadId);
    // XP2 declaration 0x1fe5020
    const GameCore::AI::CityPlotInfo & GetEvaluation() const;
    // XP2 declaration 0x1fe59a0
    GameCore::AI::CityPlotReservationInfo & GetReservation();
    // XP2 declaration 0x1fd5b30
    GameCore::FixedPoint BestNetPresentValue(int horizon, GameCore::ImprovementTypes & bestImprovement, bool & needsClearing) const;
private:
    GameCore::AI::CityPlotInfo m_evaluation;  // offset 0x0
    int m_index;  // offset 0x60
    GameCore::PlotCoord m_plot;  // offset 0x64
    bool m_evaluateWonders;  // offset 0x6c
    GameCore::Player::ComponentID m_cityId;  // offset 0x70
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityPlotInfo
namespace GameCore::AI {
struct CityPlotInfo {
public:
    // XP2 declaration 0x1ff8e20
    CityPlotInfo(GameCore::AI::CityPlotInfo &&);
    // XP2 declaration 0x1ffb730
    CityPlotInfo(const GameCore::AI::CityPlotInfo &);
    // XP2 declaration 0x1fd5890
    CityPlotInfo();
    GameCore::ResourceTypes Resource;  // offset 0x0
    GameCore::FeatureTypes Feature;  // offset 0x4
    GameCore::PlotCoord Location;  // offset 0x8
    short Neighbors[6];  // offset 0x10
    GameCore::FixedPoint * DistrictPresentValue;  // offset 0x20
    GameCore::FixedPoint * BuildingAdjacencyBonuses;  // offset 0x28
    GameCore::FixedPoint * ImprovementPresentValue;  // offset 0x30
    GameCore::FixedPoint * ProjectPresentValue;  // offset 0x38
    GameCore::FixedPoint * UnitPresentValue;  // offset 0x40
    GameCore::AI::CityPlotReservationInfo * Reservation;  // offset 0x48
    bool HasImprovement;  // offset 0x50
    bool HasDistrict;  // offset 0x51
    bool HasPillagedImprovement;  // offset 0x52
    bool FeatureRemovable;  // offset 0x53
    bool CanBuildImprovement;  // offset 0x54
    bool CanBuildDistrict;  // offset 0x55
    bool CanPlaceBuilding;  // offset 0x56
    bool CanPurchase;  // offset 0x57
    bool NeighborCanHaveDistrict;  // offset 0x58
    bool Revealed;  // offset 0x59
    bool Owned;  // offset 0x5a
    bool Worked;  // offset 0x5b
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::CityPlotReservationInfo
namespace GameCore::AI {
struct CityPlotReservationInfo {
public:
    // XP2 declaration 0x1fe59f0
    GameCore::AI::CityPlotReservationInfo & operator=(GameCore::AI::CityPlotReservationInfo &&);
    // XP2 declaration 0x1ff3cc0
    CityPlotReservationInfo(GameCore::AI::CityPlotReservationInfo &&);
    // XP2 declaration 0x1ff8fe0
    GameCore::AI::CityPlotReservationInfo & operator=(const GameCore::AI::CityPlotReservationInfo &);
    // XP2 declaration 0x1ff9010
    CityPlotReservationInfo(const GameCore::AI::CityPlotReservationInfo &);
    GameCore::IDType Controller;  // offset 0x0
    GameCore::FixedPoint Value;  // offset 0x4
    uint Tag;  // offset 0x8
    // XP2 declaration 0x1fe3ee0
    CityPlotReservationInfo();
};
}
#endif // XP2 scaffold
