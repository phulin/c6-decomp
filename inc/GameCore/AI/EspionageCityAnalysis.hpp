#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class EspionageAnalyzer; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/AI/EspionageAct.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/Player/CityID.hpp"
#include "uint.hpp"

namespace GameCore::AI { class EspionageCityAnalysis; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::EspionageCityAnalysis &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::EspionageCityAnalysis &);
}

namespace GameCore::AI {

class EspionageCityAnalysis {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::EspionageCityAnalysis &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::EspionageCityAnalysis &);
    friend class GameCore::AI::EspionageAnalyzer;
    using iterator = GameCore::FixedPoint *;
    using const_iterator = const GameCore::FixedPoint *;
    GameCore::Player::CityID m_cityId;
    FixedPointT<8> m_actionValues[11];
    int m_numCaptures;
public:
    // XP2 declaration 0x20b00a0
    EspionageCityAnalysis() = default;
    // XP2 declaration 0x20b00e0
    void Initialize(GameCore::Player::CityID cityId, int numCaptures);
    // XP2 declaration 0x20b3da0
    const GameCore::Player::CityID & GetCity() const;
    // XP2 declaration 0x20b42a0
    GameCore::FixedPoint GetBaseScoreFor(GameCore::AI::EspionageAct action) const;
    // XP2 declaration 0x20afff0
    AutoVariableString toString() const;
    GameCore::AI::EspionageCityAnalysis::iterator begin();
    // XP2 declaration 0x20b42d0
    GameCore::AI::EspionageCityAnalysis::const_iterator begin() const;
    GameCore::AI::EspionageCityAnalysis::iterator end();
    // XP2 declaration 0x20b42e0
    GameCore::AI::EspionageCityAnalysis::const_iterator end() const;
    uint size() const;
};

} // namespace GameCore::AI
