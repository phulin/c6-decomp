#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI {

class CityKnowledge {
    // XP2 declaration 0x1ffc7e0
    void Write(Serialization::OStream & stream) const;
    // XP2 declaration 0x1ffc990
    void Read(Serialization::IStream & stream);
public:
    // XP2 declaration 0x1ffd9d0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x1ffdeb0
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
    void Update(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location);
    // XP2 declaration 0x1ffe7c0
    int GetNumDefenses() const;
    // XP2 declaration 0x1ffe870
    int GetNumDistricts() const;
    // XP2 declaration 0x1ffe8c0
    int GetNumWonders() const;
    // XP2 declaration 0x1ffe960
    int GetDefense(bool fullValue) const;
    // XP2 declaration 0x1ffeab0
    void LogCityKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
    // XP2 declaration 0x2002e00
    int GetNumDefensiveDistricts() const;
    // XP2 declaration 0x2003a00
    GameCore::Player::CityID GetId() const;
    // XP2 declaration 0x2003a10
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2004100
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x2004110
    bool OwnedBy(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x20042e0
    ~CityKnowledge();
    // XP2 declaration 0x20079d0
    CityKnowledge(GameCore::AI::CityKnowledge &&);
    // XP2 declaration 0x2008390
    GameCore::AI::CityKnowledge & operator=(GameCore::AI::CityKnowledge &&);
    // XP2 declaration 0x206f300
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
    // XP2 declaration 0x216f8e0
    CityKnowledge(const GameCore::AI::CityKnowledge &);
    // XP2 declaration 0x21b6ec0
    int GetPopulation() const;
    // XP2 declaration 0x21d6670
    bool IsOriginalCapitalCity() const;
    // XP2 declaration 0x21d6680
    bool IsCapitalCity() const;
    // XP2 declaration 0x21d6690
    int GetExpectedYield(GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x21d66c0
    // DWARF: const Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> > & GetCityGreatWorks() const;
    const xp2::Type<"Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> >"> & GetCityGreatWorks() const;
    // XP2 declaration 0x21d66d0
    // DWARF: const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GetOwnedResources() const;
    const xp2::Type<"GameCore::AI::CityKnowledge::ResourceIndexList<int>"> & GetOwnedResources() const;
private:
    xp2::Type<"GameCore::Player::CityID"> m_id;  // 0x0
    GameCore::PlotCoord m_location;  // 0x8
    GameCore::IDType m_region;  // 0x10
    bool m_isOriginalCapital;  // 0x14
    bool m_isCapital;  // 0x15
    bool m_isOccupied;  // 0x16
    int m_turnsSinceObservation;  // 0x18
    int m_population;  // 0x1c
    GameCore::FixedPoint m_currentLoyalty;  // 0x20
    GameCore::FixedPoint m_loyaltyChangePerTurn;  // 0x24
    GameCore::PlayerTypes m_nextCivIdentity;  // 0x28
    GameCore::ReligionTypes m_cityReligion;  // 0x2c
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_expectedYield;  // 0x30
    xp2::Type<"Types::Vector<GameCore::AI::DistrictDefenses, Types::LinearAlloc::Default<1, 0> >"> m_cityDefenses;  // 0x48
    xp2::Type<"Types::Vector<int, Types::LinearAlloc::Default<1, 0> >"> m_cityDistricts;  // 0x60
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_hasBuildings;  // 0x78
    xp2::Type<"Types::Vector<bool, Types::LinearAlloc::Default<1, 0> >"> m_buildingsInProgress;  // 0x90
    xp2::Type<"Types::Vector<GameCore::GreatWorkListIndex, Types::LinearAlloc::Default<1, 0> >"> m_greatWorksInCity;  // 0xa8
    xp2::Type<"GameCore::AI::CityKnowledge::ResourceIndexList<int>"> m_ownedResources;  // 0xc0
};

} // namespace GameCore::AI
