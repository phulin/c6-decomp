#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include <span>
#include <vector>

namespace GameCore::AI {

class InfluenceMap {
public:
    // Supply the game map and access the player's live signed influence cells.
    std::vector<short>& bindMap(const Map::IInstance& map) {
        map_ = &map;
        return m_influence.m_value;
    }
    std::vector<short>& religiousCells() { return m_religiousInfluence.m_value; }
    void bindMovement(std::span<const Map::Plot::Instance> plots, const Game::Fallout::Manager& fallout);
    using LocationVector = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0>>;
    InfluenceMap();
    ~InfluenceMap();
    void Uninitialize();
    // XP2 declaration 0x21410c0
    void Initialize(GameCore::Player::Instance * player);
private:
    // XP2 declaration 0x21411b0
    void Allocate();
public:
    // XP2 declaration 0x2141230
    void UpdateInfluenceMap();
private:
    // XP2 declaration 0x2141bf0
    bool ShouldIgnorePlayer(const GameCore::Player::Instance & player) const;
    // XP2 declaration 0x2141c10
    bool ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const;
    // XP2 declaration 0x2141c80
    bool ShouldIgnoreDistrict(const GameCore::District::Instance & district) const;
public:
    // XP2 declaration 0x2141d50
    unsigned int NumCells() const;
    int GetInfluence(int index) const;
    int GetInfluence(const GameCore::PlotCoord & plot) const;
    int GetReligiousInfluence(int index) const;
    // DWARF: const GameCore::Map::Plot::Instance * GetSafestMovePlotFor(GameCore::Unit::Instance * unit, GameCore::FixedPoint range, const GameCore::AI::InfluenceMap::LocationVector * excludedPlots, bool canSwap, GameCore::PlotCoord goal, int needMovesLeft) const;
    const Map::Plot::Instance* GetSafestMovePlotFor(Unit::Instance* unit, FixedPointT<8> range,
        const LocationVector* excludedPlots, bool canSwap, PlotCoord goal, int needMovesLeft) const;
private:
    // XP2 declaration 0x2142490
    bool ShouldIgnoreCity(const GameCore::City::Instance & city) const;
public:
    // XP2 declaration 0x2708950
    const short * front() const;
private:
    static const int CITY_INFLUENCE_VALUE = 5;
    ::FAutoArchiveClassContainer<GameCore::AI::InfluenceMap> m_syncArchive{*this, "AI::InfluenceMap"};  // 0x0
    GameCore::Player::Instance * m_player{};  // 0x98
    GameCore::Message::Handle m_unitDiedHandle;  // 0xa0
    FAutoVariable<std::vector<short>, GameCore::AI::InfluenceMap> m_influence;  // 0xb0
    FAutoVariable<std::vector<short>, GameCore::AI::InfluenceMap> m_religiousInfluence;  // 0xd8
    const Map::IInstance* map_{};
    std::span<const Map::Plot::Instance> plots_{};
    const Game::Fallout::Manager* fallout_{};
};

} // namespace GameCore::AI
