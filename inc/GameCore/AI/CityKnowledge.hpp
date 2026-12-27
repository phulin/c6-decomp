#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI { class CivKnowledge; }
namespace GameCore::AI { struct DistrictDefenses; }
namespace GameCore::City { class Instance; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::District { class Instance; }
namespace GameCore::Interfaces { class ILogFile1; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "FixedPointT.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.hpp"
#include "GameCore/Definitions/GetResourceDefinitions.hpp"
#include "GameCore/FixedPoint.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/IDType.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/YieldTypes.hpp"
#include "Types/LinearAlloc/Default.hpp"
#include "Types/Vector.hpp"
#include "uint.hpp"

namespace GameCore::AI { class CityKnowledge; }
namespace Serialization {
Serialization::OStream & operator<<(Serialization::OStream &, const GameCore::AI::CityKnowledge &);
Serialization::IStream & operator>>(Serialization::IStream &, GameCore::AI::CityKnowledge &);
}

namespace GameCore::AI {

class CityKnowledge {
    friend ::Serialization::OStream & ::Serialization::operator<<(::Serialization::OStream &, const GameCore::AI::CityKnowledge &);
    friend ::Serialization::IStream & ::Serialization::operator>>(::Serialization::IStream &, GameCore::AI::CityKnowledge &);
    friend class CivKnowledge;
    template<class MethodT0>
    using ResourceIndexList = GameCore::IndexList<MethodT0, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Resource>, &GameCore::Definitions::GetResourceDefinitions, void>;
    GameCore::Player::CityID m_id;
    GameCore::PlotCoord m_location;
    GameCore::IDType m_region;
    bool m_isOriginalCapital;
    bool m_isCapital;
    bool m_isOccupied;
    int m_turnsSinceObservation;
    int m_population;
    GameCore::FixedPoint m_currentLoyalty;
    GameCore::FixedPoint m_loyaltyChangePerTurn;
    GameCore::PlayerTypes m_nextCivIdentity;
    GameCore::ReligionTypes m_cityReligion;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_expectedYield;
    ::Types::Vector<GameCore::AI::DistrictDefenses, ::Types::LinearAlloc::Default<1, 0> > m_cityDefenses;
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > m_cityDistricts;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_hasBuildings;
    ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0> > m_buildingsInProgress;
    ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > m_greatWorksInCity;
    GameCore::AI::CityKnowledge::ResourceIndexList<int> m_ownedResources;
public:
    // XP2 declaration 0x1ffdeb0
    CityKnowledge();
    // XP2 declaration 0x1ffe090
    CityKnowledge(const GameCore::Player::CityID & id);
    // XP2 declaration 0x1ffe270
    void IncrementTurn();
    // XP2 declaration 0x1ffe3f0
    void Update(const GameCore::District::Instance & district);
    // XP2 declaration 0x1ffe710
    void Update(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location);
    // XP2 declaration 0x2003a00
    GameCore::Player::CityID GetId() const;
    // XP2 declaration 0x2003a10
    GameCore::PlayerTypes GetOwner() const;
    // XP2 declaration 0x2004110
    bool OwnedBy(GameCore::PlayerTypes player) const;
    // XP2 declaration 0x21d6670
    bool IsOriginalCapitalCity() const;
    // XP2 declaration 0x21d6680
    bool IsCapitalCity() const;
    // XP2 declaration 0x206f300
    bool IsOccupied() const;
    bool IsInRegion(GameCore::IDType) const;
    // XP2 declaration 0x20def20
    int TimeSinceSeen() const;
    // XP2 declaration 0x21d6690
    int GetExpectedYield(GameCore::YieldTypes yieldType) const;
    // XP2 declaration 0x2004100
    const GameCore::PlotCoord & GetLocation() const;
    // XP2 declaration 0x21b6ec0
    int GetPopulation() const;
    // XP2 declaration 0x20def30
    GameCore::ReligionTypes GetReligion() const;
    // XP2 declaration 0x1ffe870
    int GetNumDistricts() const;
    // XP2 declaration 0x1ffe8c0
    int GetNumWonders() const;
    // XP2 declaration 0x20b3e70
    GameCore::FixedPoint GetLoyalty() const;
    // XP2 declaration 0x20b3e40
    GameCore::FixedPoint GetLoyaltyChange() const;
    // XP2 declaration 0x20b3e60
    GameCore::PlayerTypes GetNextHighestIdentity() const;
    // XP2 declaration 0x21d66c0
    const ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > & GetCityGreatWorks() const;
    // XP2 declaration 0x21d66d0
    const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GetOwnedResources() const;
    // XP2 declaration 0x2002e00
    int GetNumDefensiveDistricts() const;
    // XP2 declaration 0x1ffe7c0
    int GetNumDefenses() const;
    // XP2 declaration 0x1ffe960
    int GetDefense(bool fullValue) const;
    // XP2 declaration 0x1ffd9d0
    AutoVariableString toString() const;
    // XP2 declaration 0x1ffeab0
    void LogCityKnowledge(int gameTurn, GameCore::PlayerTypes owner, GameCore::Interfaces::ILogFile1 * log) const;
private:
    // XP2 declaration 0x1ffe280
    void Update(const GameCore::City::Instance & city);
    // XP2 declaration 0x1ffc990
    void Read(::Serialization::IStream & stream);
    // XP2 declaration 0x1ffc7e0
    void Write(::Serialization::OStream & stream) const;
};

} // namespace GameCore::AI
