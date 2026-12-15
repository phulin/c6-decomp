#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/Message/Handle.hpp"
#include "XP2/Types.hpp"
#include "Types/Vector.hpp"
#include "FAutoVariable.hpp"
#include "FixedPointT.hpp"
#include <memory>
#include <span>
#include <vector>

namespace Simulation {
struct DistrictWork;
struct InfluenceSearch;
namespace CityRangeAttack { struct DistrictStrength; }
namespace CoastalRaid { struct Capture; }
namespace DistrictConstruction { struct World; }
namespace Movement { struct Relations; }
}

namespace GameCore::AI {

class InfluenceMap {
public:
    // Supply the game map and access the player's live signed influence cells.
    std::vector<short>& bindMap(const Map::IInstance& map) {
        map_ = &map;
        return m_influence.m_value;
    }
    std::vector<short>& religiousCells() { return m_religiousInfluence.m_value; }
    // Borrow the same rosters, war table and city strength rules as target collection.
    void bindGeneration(Simulation::DistrictConstruction::World&, const Simulation::Movement::Relations&,
                        const Simulation::CityRangeAttack::DistrictStrength* = nullptr,
                        const Simulation::CoastalRaid::Capture* = nullptr,
                        const Simulation::InfluenceSearch* = nullptr);
    bool generatesFor(const Player::Instance& player) const { return sites_ && m_player == &player; }
    void bindMovement(std::span<const Map::Plot::Instance> plots, const Game::Fallout::Manager& fallout);
    using LocationVector = ::Types::Vector<GameCore::PlotCoord, ::Types::LinearAlloc::Default<1, 0>>;
    InfluenceMap();
    ~InfluenceMap();
    void Uninitialize();
    void Initialize(GameCore::Player::Instance * player);
private:
    void Allocate();
public:
    void UpdateInfluenceMap();
private:
    bool ShouldIgnorePlayer(const GameCore::Player::Instance & player) const;
    bool ShouldIgnoreUnit(const GameCore::Unit::Instance & unit) const;
    bool ShouldIgnoreDistrict(const Simulation::DistrictWork& district) const;
public:
    unsigned int NumCells() const;
    int GetInfluence(int index) const;
    int GetInfluence(const GameCore::PlotCoord & plot) const;
    int GetReligiousInfluence(int index) const;
    // DWARF: const GameCore::Map::Plot::Instance * GetSafestMovePlotFor(GameCore::Unit::Instance * unit, GameCore::FixedPoint range, const GameCore::AI::InfluenceMap::LocationVector * excludedPlots, bool canSwap, GameCore::PlotCoord goal, int needMovesLeft) const;
    const Map::Plot::Instance* GetSafestMovePlotFor(Unit::Instance* unit, FixedPointT<8> range,
        const LocationVector* excludedPlots, bool canSwap, PlotCoord goal, int needMovesLeft) const;
private:
    bool ShouldIgnoreCity(const GameCore::City::Instance & city) const;
public:
    const short * front() const;
private:
    friend struct InfluenceMapTest;
    static const int CITY_INFLUENCE_VALUE = 5;
    ::FAutoArchiveClassContainer<GameCore::AI::InfluenceMap> m_syncArchive{*this, "AI::InfluenceMap"};  // 0x0
    GameCore::Player::Instance * m_player{};  // 0x98
    GameCore::Message::Handle m_unitDiedHandle;  // 0xa0
    FAutoVariable<std::vector<short>, GameCore::AI::InfluenceMap> m_influence;  // 0xb0
    FAutoVariable<std::vector<short>, GameCore::AI::InfluenceMap> m_religiousInfluence;  // 0xd8
    Simulation::DistrictConstruction::World* sites_{};
    const Simulation::Movement::Relations* relations_{};
    const Simulation::CityRangeAttack::DistrictStrength* strength_{};
    const Simulation::CoastalRaid::Capture* raids_{};
    const Simulation::InfluenceSearch* search_{};
    const Map::IInstance* map_{};
    std::span<const Map::Plot::Instance> plots_{};
    const Game::Fallout::Manager* fallout_{};
    // A game reset can replace the signal table before this map is detached.
    std::shared_ptr<GameCore::Message::ISignal> deathEndpoint_;
};

} // namespace GameCore::AI
