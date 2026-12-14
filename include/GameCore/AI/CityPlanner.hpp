#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "Types/Vector.hpp"
#include "FixedPointT.hpp"
#include <vector>

namespace GameCore::AI {

class CityPlanner {
public:
    using CityEvaluation = ::Types::Vector<CitySiteEvaluation, ::Types::LinearAlloc::Default<1, 0>>;

    GameCore::AI::BuildingPreference GetDistrictPreference(GameCore::DistrictTypes district) const;
    // XP2 declaration 0x1fe5030
    GameCore::AI::BuildingPreference GetWonderPreference(GameCore::BuildingTypes wonder) const;
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditDistrictPreferences();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & EditDistrictPreferences();
    // XP2 declaration 0x21135a0
    // DWARF: GameCore::AI::CityPlanner::CityEvaluation & GetSettlePreferences();
    CityEvaluation & GetSettlePreferences();
    // XP2 declaration 0x211ea90
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x211ecc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    bool hasDistrictPreference(unsigned type) const { return type < m_districtPreferences.size(); }
    CityPlanner();
    ~CityPlanner();
    void Uninitialize();
    // XP2 declaration 0x211ef30
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    // XP2 declaration 0x211f030
    void DoTurnActivate(int turnLimit, int settlementDecrement);
    // XP2 declaration 0x211f060
    // DWARF: void InitializeCityPriorities(const Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & yieldAdvantages, Types::Vector<FixedPointT<8>, Types::LinearAlloc::Default<1, 0> > & yieldPreferences) const;
    void InitializeCityPriorities(const std::vector<FixedPointT<8>> & yieldAdvantages, std::vector<FixedPointT<8>> & yieldPreferences) const;
    // XP2 declaration 0x211f220
    bool EvaluateSettleLocation(const GameCore::Map::Plot::Instance * plot, GameCore::AI::CitySettleSiteEvaluation & evaluation, GameCore::AI::PlotEvaluation & scratchpad) const;
    // XP2 declaration 0x211f6e0
    // DWARF: GameAttribute ScorePlot(const GameCore::AI::PlotEvaluation & plotEval, GameCore::AI::SettleScoreInformation * info) const;
    ::GameAttribute ScorePlot(const GameCore::AI::PlotEvaluation & plotEval, GameCore::AI::SettleScoreInformation * info) const;
    // XP2 declaration 0x211fab0
    bool DesiresTradeUnit() const;
    // XP2 declaration 0x211fdf0
    void ResetExpansionScore(int baseScore, int perCity);
    // XP2 declaration 0x2127bc0
    void SetBaseExpansionScore(int baseScore);
    int GetExpansionScore() const;
    // XP2 declaration 0x2127d70
    void ChangeExpansionScore(int delta);
    // XP2 declaration 0x212e920
    GameCore::AI::CityPlanner & operator=(const GameCore::AI::CityPlanner &);
    int GetTurnsSinceLastCityFounding() const;
private:
    friend struct StrategicLifetimeTest;
    GameCore::Player::Instance * m_player;  // 0x0
    int m_expansionScore;  // 0x8
    int m_turnsSinceCityFounding;  // 0xc
    CityEvaluation m_settlePreferences;  // 0x10
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_wonderPreferences;  // 0x28
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_districtPreferences;  // 0x40
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_defaultCitySpecializationOffsets;  // 0x58
};

} // namespace GameCore::AI
