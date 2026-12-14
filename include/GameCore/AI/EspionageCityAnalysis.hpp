#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::AI {

template<class T> using EspionageActionList = T[11];

class EspionageCityAnalysis {
    using const_iterator = const GameCore::FixedPoint*;
public:
    // XP2 declaration 0x20afff0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x20b00a0
    EspionageCityAnalysis();
    // XP2 declaration 0x20b00e0
    void Initialize(GameCore::Player::CityID cityId, int numCaptures);
    // XP2 declaration 0x20b3da0
    const GameCore::Player::CityID & GetCity() const;
    // XP2 declaration 0x20b42a0
    GameCore::FixedPoint GetBaseScoreFor(GameCore::AI::EspionageAct action) const;
    // XP2 declaration 0x20b42d0
    // DWARF: GameCore::AI::EspionageCityAnalysis::const_iterator begin() const;
    const_iterator begin() const;
    // XP2 declaration 0x20b42e0
    // DWARF: GameCore::AI::EspionageCityAnalysis::const_iterator end() const;
    const_iterator end() const;
    // XP2 declaration 0x20b6680
    EspionageCityAnalysis(GameCore::AI::EspionageCityAnalysis &&);
private:
    GameCore::Player::CityID m_cityId;  // 0x0
    GameCore::AI::EspionageActionList<GameCore::FixedPoint> m_actionValues;  // 0x8
    int m_numCaptures;  // 0x34
};

} // namespace GameCore::AI
