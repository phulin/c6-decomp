#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/IndexList.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/AI/DistrictDefenses.hpp"
#include <EASTL/vector.h>
#include <vector>

namespace GameCore::AI {

class CityKnowledge {
    template<class T>
    using ResourceIndexList = IndexList<T, Definition::ResourceCollection, &Definitions::GetResourceDefinitions>;
    // XP2 declaration 0x1ffc7e0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x1ffc990
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x1ffd9d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    CityKnowledge();
    // XP2 declaration 0x1ffe090
    CityKnowledge(const GameCore::Player::CityID & id);
    // XP2 declaration 0x1ffe270
    void IncrementTurn();
private:
    // XP2 declaration 0x1ffe280
    void Update(const GameCore::City::Instance & city);
public:
    // XP2 declaration 0x1ffe3f0
    void Update(const GameCore::District::Instance & district);
    // XP2 declaration 0x1ffe710
    void Update(GameCore::BuildingTypes wonder, const Simulation::PlotCoord & location);
    // XP2 declaration 0x1ffe7c0
    int GetNumDefenses() const;
    // XP2 declaration 0x1ffe870
    int GetNumDistricts() const;
    // XP2 declaration 0x1ffe8c0
    int GetNumWonders() const;
    int GetDefense(bool fullValue) const;
    // XP2 declaration 0x1ffeab0
    void LogCityKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
    // XP2 declaration 0x2002e00
    int GetNumDefensiveDistricts() const;
    GameCore::Player::CityID GetId() const;
    // XP2 declaration 0x2003a10
    GameCore::PlayerTypes GetOwner() const;
    const Simulation::PlotCoord & GetLocation() const;
    bool OwnedBy(GameCore::PlayerTypes player) const;
    ~CityKnowledge();
    // XP2 declaration 0x20079d0
    CityKnowledge(GameCore::AI::CityKnowledge &&);
    // XP2 declaration 0x2008390
    GameCore::AI::CityKnowledge & operator=(GameCore::AI::CityKnowledge &&);
    bool IsOccupied() const;
    // XP2 declaration 0x20b3e40
    GameCore::FixedPoint GetLoyaltyChange() const;
    // XP2 declaration 0x20b3e60
    GameCore::PlayerTypes GetNextHighestIdentity() const;
    // XP2 declaration 0x20b3e70
    GameCore::FixedPoint GetLoyalty() const;
    // XP2 declaration 0x20def20
    int TimeSinceSeen() const;
    // XP2 declaration 0x20def30
    GameCore::ReligionTypes GetReligion() const;
    CityKnowledge(const GameCore::AI::CityKnowledge &);
    int GetPopulation() const;
    bool IsOriginalCapitalCity() const;
    bool IsCapitalCity() const;
    // XP2 declaration 0x21d6690
    int GetExpectedYield(GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x21d66c0
    // DWARF: const Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> > & GetCityGreatWorks() const;
    const std::vector<GameCore::GreatWorkListIndex> & GetCityGreatWorks() const;
    // XP2 declaration 0x21d66d0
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
