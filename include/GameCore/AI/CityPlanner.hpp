#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/CitySiteEvaluation.hpp"
#include "Types/Vector.hpp"
#include "FixedPointT.hpp"

namespace Serialization {
OStream& operator<<(OStream&, const GameCore::AI::CityPlanner&);
IStream& operator>>(IStream&, GameCore::AI::CityPlanner&);
} // namespace Serialization

namespace GameCore::AI {

class CityPlanner {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const CityPlanner&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, CityPlanner&);
public:
    using CityEvaluation = ::Types::Vector<CitySiteEvaluation, ::Types::LinearAlloc::Default<1, 0>>;

    GameCore::AI::BuildingPreference GetDistrictPreference(GameCore::DistrictTypes district) const;
    GameCore::AI::BuildingPreference GetWonderPreference(GameCore::BuildingTypes wonder) const;
    // DWARF: Types::Vector<int, Types::LinearAlloc::Default<1, 0> > & EditDistrictPreferences();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> & EditDistrictPreferences();
    // DWARF: GameCore::AI::CityPlanner::CityEvaluation & GetSettlePreferences();
    CityEvaluation & GetSettlePreferences();
    void Initialize(GameCore::Player::Instance * player);
    // XP2 declaration 0x211ecc0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // Mutable access for standalone scoring fixtures.
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>& wonderPreferences();
    bool hasWonderPreference(unsigned type) const;
    bool hasDistrictPreference(unsigned type) const;
    CityPlanner();
    ~CityPlanner();
    void Uninitialize();
    void AddPlayerAgenda(GameCore::AgendaTypes agenda);
    void DoTurnActivate(int turnLimit, int settlementDecrement);
    using YieldPreferences = ::Types::Vector<FixedPointT<8>, ::Types::LinearAlloc::Default<1, 0>>;
    void InitializeCityPriorities(const YieldPreferences & yieldAdvantages, YieldPreferences & yieldPreferences) const;
    bool EvaluateSettleLocation(const GameCore::Map::Plot::Instance * plot, GameCore::AI::CitySettleSiteEvaluation & evaluation, GameCore::AI::PlotEvaluation & scratchpad) const;
    // DWARF: GameAttribute ScorePlot(const GameCore::AI::PlotEvaluation & plotEval, GameCore::AI::SettleScoreInformation * info) const;
    ::GameAttribute ScorePlot(const GameCore::AI::PlotEvaluation & plotEval, GameCore::AI::SettleScoreInformation * info) const;
    // XP2 declaration 0x211fab0
    bool DesiresTradeUnit() const;
    void ResetExpansionScore(int baseScore, int perCity);
    void SetBaseExpansionScore(int baseScore);
    int GetExpansionScore() const;
    // XP2 declaration 0x2127d70
    void ChangeExpansionScore(int delta);
    // XP2 declaration 0x212e920
    GameCore::AI::CityPlanner & operator=(const GameCore::AI::CityPlanner &);
    int GetTurnsSinceLastCityFounding() const;
private:
    friend struct StrategicLifetimeTest;
    friend class GrandStrategic;
    GameCore::Player::Instance * m_player;  // 0x0
    int m_expansionScore{};  // 0x8
    int m_turnsSinceCityFounding{};  // 0xc
    CityEvaluation m_settlePreferences;  // 0x10
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_wonderPreferences;  // 0x28
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_districtPreferences;  // 0x40
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> m_defaultCitySpecializationOffsets;  // 0x58
};

} // namespace GameCore::AI
