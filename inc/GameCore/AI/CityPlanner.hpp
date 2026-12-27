#pragma once

#include "Libraries.hpp"

class AutoVariableString;
class GameAttribute;
namespace GameCore::AI { struct CitySettleSiteEvaluation; }
namespace GameCore::AI { struct CitySiteEvaluation; }
namespace GameCore::AI { struct PlotEvaluation; }
namespace GameCore::AI { struct SettleScoreInformation; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/AI/BuildingPreference.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"

namespace GameCore::AI { class CityPlanner; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CityPlanner &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CityPlanner &);
}

namespace GameCore::AI {

class CityPlanner {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CityPlanner &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CityPlanner &);
    using CityEvaluation = ::Types::Vector<GameCore::AI::CitySiteEvaluation, ::Types::LinearAlloc::Default<1, 0> >;
    GameCore::Player::Instance * m_player;
    int m_expansionScore;
    int m_turnsSinceCityFounding;
    GameCore::AI::CityPlanner::CityEvaluation m_settlePreferences;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_wonderPreferences;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_districtPreferences;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_defaultCitySpecializationOffsets;
public:
    // XP2 declaration 0x211ee60
    CityPlanner();
    // XP2 declaration 0x211eee0
    ~CityPlanner();
    // XP2 declaration 0x211ea90
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x211ef30
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x211ef20
    void Uninitialize();
    // XP2 declaration 0x211f030
    void DoTurnActivate(int turnLimit, int settlementDecrement);
    // XP2 declaration 0x211f060
    void InitializeCityPriorities(const ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & yieldAdvantages, ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0> > & yieldPreferences) const;
    // XP2 declaration 0x211f220
    bool EvaluateSettleLocation(const GameCore::Map::Plot::Instance * plot, GameCore::AI::CitySettleSiteEvaluation & evaluation, GameCore::AI::PlotEvaluation & scratchpad) const;
    // XP2 declaration 0x2127bd0
    int GetExpansionScore() const;
    // XP2 declaration 0x21d6600
    int GetTurnsSinceLastCityFounding() const;
    // XP2 declaration 0x211fab0
    bool DesiresTradeUnit() const;
    // XP2 declaration 0x1fe2510
    GameCore::AI::BuildingPreference GetDistrictPreference(GameCore::DistrictTypes district) const;
    // XP2 declaration 0x1fe5030
    GameCore::AI::BuildingPreference GetWonderPreference(GameCore::BuildingTypes wonder) const;
    // XP2 declaration 0x21127e0
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > & EditDistrictPreferences();
    // XP2 declaration 0x21135a0
    GameCore::AI::CityPlanner::CityEvaluation & GetSettlePreferences();
    // XP2 declaration 0x211f6e0
    GameAttribute ScorePlot(const GameCore::AI::PlotEvaluation & plotEval, GameCore::AI::SettleScoreInformation * info) const;
    // XP2 declaration 0x211fdf0
    void ResetExpansionScore(int baseScore, int perCity);
    // XP2 declaration 0x2127bc0
    void SetBaseExpansionScore(int baseScore);
    // XP2 declaration 0x2127d70
    void ChangeExpansionScore(int delta);
    // XP2 declaration 0x211ecc0
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
