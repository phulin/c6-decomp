#pragma once

#include "Serialization/CivKnowledgeStream.hpp"

#include "AutoVariableString.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/AI/DistrictDefenses.hpp"
#include <EASTL/vector.h>
#include <span>
#include <vector>

namespace Simulation { struct DistrictWork; struct BuildingDefinition; }
namespace Simulation::DistrictConstruction { struct World; }
namespace GameCore::City { struct Placement; }
namespace Simulation::CityRangeAttack { struct DistrictStrength; }

namespace GameCore::Map::Improvement { struct Builder; }

namespace GameCore::AI {

struct ValueManager;

class CityKnowledge {
    template<class T>
    using ResourceIndexList = IndexList<T, Definition::ResourceCollection, &Definitions::GetResourceDefinitions>;
    friend Serialization::OStream& Serialization::operator<<(Serialization::OStream&, const CityKnowledge&);
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, CityKnowledge&);
    void Write(Serialization::OStream & stream) const;
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x1ffd9d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    CityKnowledge();
    CityKnowledge(const Player::CityID& id, const ValueManager& defs, std::size_t buildings);
    CityKnowledge(const GameCore::Player::CityID & id, const GameCore::City::Instance& city);
    void IncrementTurn();
private:
    void Update(const GameCore::City::Instance & city, const GameCore::City::Placement& world);
public:
    void Update(Simulation::DistrictWork& district, Simulation::DistrictConstruction::World& sites, const Simulation::CityRangeAttack::DistrictStrength& strength);
    void Update(BuildingTypes wonder, const Simulation::PlotCoord& location, const Map::Improvement::Builder& builder);
    int GetNumDefenses() const;
    int GetNumDistricts() const;
    int GetNumWonders(std::span<const Simulation::BuildingDefinition> buildings) const;
    int GetDefense(bool fullValue) const;
    // XP2 declaration 0x1ffeab0
    void LogCityKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
    int GetNumDefensiveDistricts() const;
    GameCore::Player::CityID GetId() const;
    GameCore::PlayerTypes GetOwner() const;
    const Simulation::PlotCoord & GetLocation() const;
    bool OwnedBy(GameCore::PlayerTypes player) const;
    ~CityKnowledge();
    CityKnowledge(GameCore::AI::CityKnowledge &&) noexcept;
    GameCore::AI::CityKnowledge & operator=(GameCore::AI::CityKnowledge &&);
    bool IsOccupied() const;
    GameCore::FixedPoint GetLoyaltyChange() const;
    GameCore::PlayerTypes GetNextHighestIdentity() const;
    GameCore::FixedPoint GetLoyalty() const;
    int TimeSinceSeen() const;
    GameCore::ReligionTypes GetReligion() const;
    CityKnowledge(const GameCore::AI::CityKnowledge &);
    int GetPopulation() const;
    bool IsOriginalCapitalCity() const;
    bool IsCapitalCity() const;
    int GetExpectedYield(GameCore::YieldTypes yieldType) const;
    // DWARF: const Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> > & GetCityGreatWorks() const;
    const std::vector<GameCore::GreatWorkListIndex> & GetCityGreatWorks() const;
    // DWARF: const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GetOwnedResources() const;
    const ResourceIndexList<int> & GetOwnedResources() const;
public:
    GameCore::Player::CityID m_id;  // 0x0
    Simulation::PlotCoord m_location = Simulation::PlotCoord::Default();  // 0x8
    unsigned m_region{UINT32_MAX};  // 0x10
    bool m_isOriginalCapital{};  // 0x14
    bool m_isCapital{};  // 0x15
    bool m_isOccupied{};  // 0x16
    int m_turnsSinceObservation{};  // 0x18
    int m_population{};  // 0x1c
    FixedPointT<8> m_currentLoyalty;  // 0x20
    FixedPointT<8> m_loyaltyChangePerTurn;  // 0x24
    GameCore::PlayerTypes m_nextCivIdentity;  // 0x28
    GameCore::ReligionTypes m_cityReligion{};  // 0x2c
    std::vector<int> m_expectedYield;  // 0x30
    std::vector<GameCore::AI::DistrictDefenses> m_cityDefenses;  // 0x48
    std::vector<int> m_cityDistricts;  // 0x60
    eastl::vector<bool> m_hasBuildings;  // 0x78
    eastl::vector<bool> m_buildingsInProgress;  // 0x90
    std::vector<GameCore::GreatWorkListIndex> m_greatWorksInCity;  // 0xa8
    ResourceIndexList<int> m_ownedResources;  // 0xc0
};

} // namespace GameCore::AI
