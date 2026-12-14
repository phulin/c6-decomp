#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"
#include "GameCore/Player/CityID.hpp"

namespace GameCore::AI {

class EspionageCityAnalysis {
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
    xp2::Type<"GameCore::AI::EspionageCityAnalysis::const_iterator"> begin() const;
    // XP2 declaration 0x20b42e0
    // DWARF: GameCore::AI::EspionageCityAnalysis::const_iterator end() const;
    xp2::Type<"GameCore::AI::EspionageCityAnalysis::const_iterator"> end() const;
    // XP2 declaration 0x20b6680
    EspionageCityAnalysis(GameCore::AI::EspionageCityAnalysis &&);
private:
    GameCore::Player::CityID m_cityId;  // 0x0
    xp2::Type<"GameCore::AI::EspionageActionList<GameCore::FixedPoint>"> m_actionValues;  // 0x8
    int m_numCaptures;  // 0x34
};

} // namespace GameCore::AI
