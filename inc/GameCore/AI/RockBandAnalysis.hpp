#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "uint.hpp"

namespace GameCore::AI { class RockBandAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::RockBandAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::RockBandAnalysis &);
}

namespace GameCore::AI {

class RockBandAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::RockBandAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::RockBandAnalysis &);
    GameCore::PlayerTypes m_player;
    GameCore::FixedPoint m_baseValue;
    GameCore::DistrictTypes m_district;
    GameCore::ImprovementTypes m_improvement;
    bool m_nationalPark;
    GameCore::PlotCoord m_location;
    GameCore::IDType m_bestUnit;
public:
    // XP2 declaration 0x202b410
    RockBandAnalysis();
    // XP2 declaration 0x203f050
    GameCore::PlayerTypes Opponent() const;
    // XP2 declaration 0x203ef90
    GameCore::FixedPoint BaseValue() const;
    // XP2 declaration 0x203efb0
    GameCore::DistrictTypes District() const;
    // XP2 declaration 0x203eff0
    GameCore::ImprovementTypes Improvement() const;
    // XP2 declaration 0x203f020
    bool IsNationalPark() const;
    // XP2 declaration 0x203ef70
    GameCore::PlotCoord Location() const;
    // XP2 declaration 0x203f0a0
    GameCore::IDType & BestUnit();
    // XP2 declaration 0x213d040
    const GameCore::IDType & BestUnit() const;
    // XP2 declaration 0x202b440
    void Initialize(GameCore::PlayerTypes player, const GameCore::PlotCoord & plot, GameCore::FixedPoint baseValue, GameCore::DistrictTypes district, GameCore::ImprovementTypes improvement, bool isPark);
    // XP2 declaration 0x202a750
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
