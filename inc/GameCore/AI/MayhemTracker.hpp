#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class GlobalAi; }
namespace GameCore::City { class Instance; }
namespace GameCore::Combat { class Results; }
namespace GameCore::District { class Instance; }
namespace GameCore::Map::Plot { class Instance; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Unit { class Instance; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/BuildingTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/WMDTypes.hpp"
#include "GameCore/WarTypes.hpp"
#include "uint.hpp"

namespace GameCore::AI { class MayhemTracker; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::MayhemTracker &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::MayhemTracker &);
}

namespace GameCore::AI {

class MayhemTracker {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::MayhemTracker &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::MayhemTracker &);
    static const uint AI_MAYHEM_TRACKER = 1273490136;
    float m_currentMayhem;
public:
    // XP2 declaration 0x20f46c0
    MayhemTracker();
    // XP2 declaration 0x20f46d0
    ~MayhemTracker() = default;
    // XP2 declaration 0x20f46e0
    void Reset(GameCore::AI::GlobalAi & globalAi);
    // XP2 declaration 0x2988a20
    float GetMayhem() const;
    // XP2 declaration 0x20f4750
    void LogCombatEvent(const GameCore::Combat::Results & results);
    // XP2 declaration 0x20f4f30
    void LogCombatEvent(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * defender);
    // XP2 declaration 0x20f4af0
    void LogDeath(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * deadDefender);
    // XP2 declaration 0x20f4d90
    void LogDeath(const GameCore::Unit::Instance * attacker, const GameCore::District::Instance * deadDistrict, GameCore::PlayerTypes districtOwner);
    // XP2 declaration 0x20f4c60
    void LogDeath(const GameCore::District::Instance * attacker, const GameCore::Unit::Instance * deadUnit);
    // XP2 declaration 0x20f50a0
    void LogNuclearLaunch(const GameCore::Unit::Instance * attacker, const GameCore::Map::Plot::Instance * plot, GameCore::WMDTypes wmd);
    // XP2 declaration 0x20f51d0
    void LogWarDeclaration(const GameCore::Player::Instance * attacker, const GameCore::Player::Instance * defender, GameCore::WarTypes warType);
    // XP2 declaration 0x20f53c0
    void LogPeace(const GameCore::Player::Instance * team1, const GameCore::Player::Instance * team2);
    // XP2 declaration 0x20f54c0
    void LogBuildingPillageEvent(const GameCore::City::Instance * city, GameCore::BuildingTypes building);
    // XP2 declaration 0x20f55b0
    void LogDistrictPillageEvent(const GameCore::District::Instance * district);
    // XP2 declaration 0x20f56a0
    void LogPillageEvent(GameCore::Map::Plot::Instance * plot, GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x20f5790
    void LogDenouncement(const GameCore::Player::Instance * team1, const GameCore::Player::Instance * team2);
    // XP2 declaration 0x20f5870
    void LogCapture(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * defender);
    // XP2 declaration 0x20f52f0
    void LogPlayerDestruction(GameCore::Player::Instance * player);
    // XP2 declaration 0x20f4660
    AutoVariableString toString() const;
};

} // namespace GameCore::AI
