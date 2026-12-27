#pragma once

#include "Libraries.hpp"

namespace GameCore::AI { struct CityPlotReservationInfo; }
namespace GameCore::City { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/CityPlotInfo.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint32.hpp"

namespace GameCore::AI { class CityPlotEvaluation; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CityPlotEvaluation &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CityPlotEvaluation &);
}

namespace GameCore::AI {

class CityPlotEvaluation {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CityPlotEvaluation &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CityPlotEvaluation &);
    GameCore::AI::CityPlotInfo m_evaluation;
    int m_index;
    GameCore::PlotCoord m_plot;
    bool m_evaluateWonders;
    GameCore::Player::ComponentID m_cityId;
public:
    // XP2 declaration 0x1fd58e0
    CityPlotEvaluation();
    // XP2 declaration 0x1fd5910
    void Initialize(const GameCore::City::Instance * city, int plotIndex, int dataIndex, GameCore::FixedPoint * districtInfo, GameCore::FixedPoint * buildingInfo, GameCore::FixedPoint * improvementInfo, GameCore::FixedPoint * unitInfo, GameCore::FixedPoint * projectInfo, GameCore::AI::CityPlotReservationInfo * reservationInfo);
    // XP2 declaration 0x1fd5a60
    void FindNeighbors(const ::Types::Vector<GameCore::AI::CityPlotEvaluation, ::Types::LinearAlloc::Default<1, 0> > & evaluators);
    // XP2 declaration 0x1fd3c40
    void Execute(const uint32 threadId);
    // XP2 declaration 0x1fe5020
    const GameCore::AI::CityPlotInfo & GetEvaluation() const;
    // XP2 declaration 0x1fe59a0
    GameCore::AI::CityPlotReservationInfo & GetReservation();
    // XP2 declaration 0x1fd5b30
    GameCore::FixedPoint BestNetPresentValue(int horizon, GameCore::ImprovementTypes & bestImprovement, bool & needsClearing) const;
};

} // namespace GameCore::AI
