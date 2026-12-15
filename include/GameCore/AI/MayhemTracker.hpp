#pragma once

#include "Serialization/GlobalAiStream.hpp"

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

namespace GameCore::AI {

class MayhemTracker {
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const MayhemTracker&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, MayhemTracker&);
public:
    // XP2 declaration 0x20f4660
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    MayhemTracker();
    ~MayhemTracker();
    void Reset(GameCore::AI::GlobalAi & globalAi);
    // XP2 declaration 0x20f4750
    void LogCombatEvent(const GameCore::Combat::Results & results);
    // XP2 declaration 0x20f4af0
    void LogDeath(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * deadDefender);
    // XP2 declaration 0x20f4c60
    void LogDeath(const GameCore::District::Instance * attacker, const GameCore::Unit::Instance * deadUnit);
    // XP2 declaration 0x20f4d90
    void LogDeath(const GameCore::Unit::Instance * attacker, const GameCore::District::Instance * deadDistrict, GameCore::PlayerTypes districtOwner);
    // XP2 declaration 0x20f4f30
    void LogCombatEvent(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * defender);
    // XP2 declaration 0x20f50a0
    void LogNuclearLaunch(const GameCore::Unit::Instance * attacker, const GameCore::Map::Plot::Instance * plot, GameCore::WMDTypes wmd);
    // XP2 declaration 0x20f51d0
    void LogWarDeclaration(const GameCore::Player::Instance * attacker, const GameCore::Player::Instance * defender, GameCore::WarTypes warType);
    // XP2 declaration 0x20f52f0
    void LogPlayerDestruction(GameCore::Player::Instance * player);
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
    void LogCapture(const GameCore::Unit::Instance * attacker, const GameCore::Unit::Instance * defender);
    float GetMayhem() const;
private:
    static const unsigned int AI_MAYHEM_TRACKER = 1273490136U;
    float m_currentMayhem;  // 0x0
};

} // namespace GameCore::AI
