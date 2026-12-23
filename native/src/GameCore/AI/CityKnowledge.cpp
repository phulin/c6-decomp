#include "FixedPointT.inl"
#include "GameCore/Player/ComponentID.inl"
#include "Types/Vector.inl"
#include "GameCore/IndexList.hpp"
#include "GameCore/IndexList.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/CityKnowledge.inl"
#include "AutoVariableString.hpp"
#include "GameCore/AI/DistrictDefenses.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/Religion.hpp"
#include "GameCore/City/Resources.hpp"
#include "GameCore/City/Commands/RangeAttack.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/DistrictID.hpp"
#include "GameCore/Map/Region/Instance.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Serialization/Enum.inl"
#include "Serialization/Sequence.inl"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

#include <algorithm>

// Linux XP2 RVA 0x206f300
bool GameCore::AI::CityKnowledge::IsOccupied() const {
    return m_isOccupied;
}

// Linux XP2 RVA 0x20def20
int GameCore::AI::CityKnowledge::TimeSinceSeen() const {
    return m_turnsSinceObservation;
}

// Linux XP2 RVA 0x21b6ec0
int GameCore::AI::CityKnowledge::GetPopulation() const {
    return m_population;
}

// Linux XP2 RVA 0x21d6670
bool GameCore::AI::CityKnowledge::IsOriginalCapitalCity() const {
    return m_isOriginalCapital;
}

// Linux XP2 RVA 0x21d6680
bool GameCore::AI::CityKnowledge::IsCapitalCity() const {
    return m_isCapital;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffe270
void CityKnowledge::IncrementTurn() {
    m_turnsSinceObservation = int(unsigned(m_turnsSinceObservation) + 1);
}

// Linux XP2 RVA 0x1ffe870
int CityKnowledge::GetNumDistricts() const {
    return int(std::count(m_cityDistricts.begin(), m_cityDistricts.end(), 1));
}

// Linux XP2 RVA 0x2002e00
int CityKnowledge::GetNumDefensiveDistricts() const {
    return int(m_cityDefenses.size());
}

// Linux XP2 RVA 0x2003a00
GameCore::Player::CityID CityKnowledge::GetId() const {
    return m_id;
}

// Linux XP2 RVA 0x2003a10
GameCore::PlayerTypes CityKnowledge::GetOwner() const {
    return PlayerTypes(m_id.GetOwner());
}

// Linux XP2 RVA 0x2004110
bool CityKnowledge::OwnedBy(GameCore::PlayerTypes player) const {
    return m_id.GetPlayer() == player;
}

// Linux XP2 RVA 0x20b3e40
GameCore::FixedPoint CityKnowledge::GetLoyaltyChange() const {
    return m_loyaltyChangePerTurn;
}

// Linux XP2 RVA 0x20b3e60
GameCore::PlayerTypes CityKnowledge::GetNextHighestIdentity() const {
    return m_nextCivIdentity;
}

// Linux XP2 RVA 0x20b3e70
GameCore::FixedPoint CityKnowledge::GetLoyalty() const {
    return m_currentLoyalty;
}

// Linux XP2 RVA 0x20def30
GameCore::ReligionTypes CityKnowledge::GetReligion() const {
    return m_cityReligion;
}

// Linux XP2 RVA 0x21d6690
int CityKnowledge::GetExpectedYield(GameCore::YieldTypes yieldType) const {
    return m_expectedYield[int(yieldType)];
}

// Linux XP2 RVA 0x1ffe8c0
int CityKnowledge::GetNumWonders() const {
    int numWonders = 0;
    for (unsigned i = 0; i < Definitions::GetBuildingDefinitions().GetCount(); ++i) {
        if ((m_hasBuildings[i] || m_buildingsInProgress[i]) &&
            Definitions::GetBuildingDefinitions().At(i)->IsIsWonder()) {
            ++numWonders;
        }
    }
    return numWonders;
}

// Linux XP2 RVA 0x1ffe7c0
int CityKnowledge::GetNumDefenses() const {
    int numDefenses = 0;
    for (const auto & defense : m_cityDefenses) {
        numDefenses += defense.GarrisonDefense > 0;
        numDefenses += defense.OuterDefense > 0;
    }
    return numDefenses;
}

// Linux XP2 RVA 0x1ffe710
void CityKnowledge::Update(GameCore::BuildingTypes wonder, const GameCore::PlotCoord & location) {
    const auto * plot = Context::Globals::GetMap()->GetPlot(location);
    if (!plot) return;
    const auto * city = GameCore::City::CManager::GetCity(plot->GetCityAttributes().GetOwningCity());
    if (!city) return;
    if (m_turnsSinceObservation != 0) Update(*city);
    if (plot->GetCityAttributes().IsWonderComplete()) {
        m_buildingsInProgress[int(wonder)] = false;
        m_hasBuildings[int(wonder)] = true;
    } else {
        m_buildingsInProgress[int(wonder)] = true;
    }
}

// Linux XP2 RVA 0x1ffe960
int CityKnowledge::GetDefense(bool fullValue) const {
    int bestDefense = 0;
    for (const auto & defense : m_cityDefenses) {
        if (bestDefense <= defense.GarrisonDefense.AsInt() - 10)
            bestDefense = defense.GarrisonDefense.AsInt() - 10;
        if (bestDefense <= defense.OuterDefense.AsInt())
            bestDefense = defense.OuterDefense.AsInt();
    }
    if (!fullValue) return bestDefense;

    GameCore::FixedPoint total(0);
    for (const auto & defense : m_cityDefenses) {
        if (defense.OuterDefense > 0)
            total += bestDefense + 10;
        else
            total += defense.GarrisonDefense;
    }
    return total.AsInt();
}

// Linux XP2 RVA 0x1ffe280
void CityKnowledge::Update(const GameCore::City::Instance & city) {
    m_turnsSinceObservation = 0;
    const auto * plot = city.GetPlot();
    m_population = city.GetPopulation();
    m_location = city.GetLocation();
    m_isOriginalCapital = city.IsOriginalCapital();
    m_isCapital = city.IsCapital();
    m_isOccupied = city.IsOccupied(true);
    m_region = plot->GetRegion() ? plot->GetRegion()->GetID() : GameCore::IDType(-1);
    m_cityReligion = city.GetReligion().GetMajorityReligion();
    m_currentLoyalty = city.GetCulturalIdentity().GetLoyalty();
    m_loyaltyChangePerTurn = city.GetCulturalIdentity().GetLastLoyaltyChnage();
    m_nextCivIdentity = city.GetCulturalIdentity().GetPotentialTransferPlayer();

    const auto yieldCount = Definitions::GetYieldDefinitions().GetCount();
    for (unsigned i = 0; i < yieldCount; ++i)
        m_expectedYield[i] = city.GetYield(GameCore::YieldTypes(i)).AsInt();
}

// Linux XP2 RVA 0x1ffe090
CityKnowledge::CityKnowledge(const GameCore::Player::CityID & id)
    : m_id(id), m_turnsSinceObservation(-1), m_population(m_turnsSinceObservation), m_currentLoyalty(0),
      m_loyaltyChangePerTurn(0), m_nextCivIdentity(GameCore::PlayerTypes(-1)) {
    const auto buildingCount = Definitions::GetBuildingDefinitions().GetCount();
    const auto districtCount = Definitions::GetDistrictDefinitions().GetCount();
    const auto yieldCount = Definitions::GetYieldDefinitions().GetCount();
    m_hasBuildings.assign(buildingCount, false);
    m_buildingsInProgress.assign(buildingCount, false);
    m_cityDistricts.assign(districtCount, 0);
    m_expectedYield.assign(yieldCount, 0);
    m_greatWorksInCity.clear();
    m_ownedResources.Reset(0);
}

// Linux XP2 RVA 0x1ffe3f0
void CityKnowledge::Update(const GameCore::District::Instance & district) {
    const auto * city = district.GetCity();
    if (!city) return;
    if (m_turnsSinceObservation != 0) Update(*city);
    m_cityDistricts[int(district.GetType())] = 1;

    ::Types::Vector<GameCore::BuildingTypes, ::Types::LinearAlloc::Default<1, 0> > districtBuildings;
    city->GetBuildings().GetBuildingsAtLocation(district.GetPlot()->GetIndex(), districtBuildings);
    for (const GameCore::BuildingTypes bldg : districtBuildings) m_hasBuildings[int(bldg)] = true;

    m_greatWorksInCity.clear();
    const auto & cityBuildings = city->GetBuildings();
    if (cityBuildings.GetNumGreatWorks(GameCore::GreatWorkObjectTypes(-1)) > 0) {
        for (const GameCore::City::GreatWorkBuilding & gwBuilding : cityBuildings.GetGreatWorkBuildings()) {
            for (const GameCore::City::GreatWorkSlot & gwSlot : gwBuilding.m_kSlots) {
                if (int(gwSlot.m_eGreatWorkIndex) != -1)
                    m_greatWorksInCity.push_back(gwSlot.m_eGreatWorkIndex);
            }
        }
    }
    city->GetResources().GetLocalResourceTypes(m_ownedResources.edit(), true);

    if (district.GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) <= 0) return;
    const auto matches = [&district](const DistrictDefenses & defense) {
        return defense.DistrictId == district.GetComponentID();
    };
    auto * defenseInfo = std::find_if(m_cityDefenses.begin(), m_cityDefenses.end(), matches);
    if (defenseInfo == m_cityDefenses.end()) {
        m_cityDefenses.push_back();
        defenseInfo = &m_cityDefenses.back();
        defenseInfo->DistrictId = district.GetComponentID();
        defenseInfo->District = district.GetType();
    }
    defenseInfo->Location = district.GetLocation();
    defenseInfo->GarrisonDefense = district.GetDefenseStrength(false);
    defenseInfo->OuterDefense = district.HasWalls() ? defenseInfo->GarrisonDefense : GameCore::FixedPoint(0);
    defenseInfo->AttackStrength = district.GetAttackStrength(false);
}

} // namespace GameCore::AI

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffdeb0
CityKnowledge::CityKnowledge()
    : m_turnsSinceObservation(0), m_population(0), m_currentLoyalty(0),
      m_loyaltyChangePerTurn(0), m_nextCivIdentity(PlayerTypes{-1}) {
    const auto buildingCount = Definitions::GetBuildingDefinitions().GetCount();
    const auto districtCount = Definitions::GetDistrictDefinitions().GetCount();
    const auto yieldCount = Definitions::GetYieldDefinitions().GetCount();
    m_hasBuildings.assign(buildingCount, false);
    m_buildingsInProgress.assign(buildingCount, false);
    m_cityDistricts.assign(districtCount, 0);
    m_expectedYield.assign(yieldCount, 0);
    m_greatWorksInCity.clear();
    m_ownedResources.Reset(0);
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x21d66c0
const ::Types::Vector<GameCore::GreatWorkListIndex, ::Types::LinearAlloc::Default<1, 0> > & GameCore::AI::CityKnowledge::GetCityGreatWorks() const { return m_greatWorksInCity; }

// Linux XP2 RVA 0x21d66d0
const GameCore::AI::CityKnowledge::ResourceIndexList<int> & GameCore::AI::CityKnowledge::GetOwnedResources() const { return m_ownedResources; }

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffc7e0
void CityKnowledge::Write(Serialization::OStream & stream) const {
    const uint version = 7;
    stream << version;
    Serialization::EnumToStream(stream, m_id.GetOwner());
    stream << m_id.GetID();
    stream << m_turnsSinceObservation;
    stream << m_population;
    stream << m_location;
    stream << m_region;
    stream << m_isOriginalCapital;
    stream << m_isCapital;
    stream << m_isOccupied;
    stream << m_cityReligion;
    stream << m_currentLoyalty;
    stream << m_loyaltyChangePerTurn;
    stream << m_nextCivIdentity;
    stream << m_cityDefenses;
    Serialization::WriteIndexHashArray(stream, &m_expectedYield.front(),
                                       Definitions::GetYieldDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_hasBuildings.front(),
                                       Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_buildingsInProgress.front(),
                                       Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexHashArray(stream, &m_cityDistricts.front(),
                                       Definitions::GetDistrictDefinitions());
    stream << m_greatWorksInCity;
    stream << m_ownedResources;
}

// Linux XP2 RVA 0x1ffc990
void CityKnowledge::Read(Serialization::IStream & stream) {
    uint version;
    stream >> version;
    GameCore::PlayerTypes owner;
    uint id;
    Serialization::EnumFromStream(stream, owner);
    stream >> id;
    m_id = GameCore::Player::CityID(owner, id);
    stream >> m_turnsSinceObservation;
    stream >> m_population;
    stream >> m_location;
    stream >> m_region;
    Serialization::ReadVersioned(stream, m_isOriginalCapital, version, 5, false);
    stream >> m_isCapital;
    Serialization::ReadVersioned(stream, m_isOccupied, version, 4, false);
    Serialization::ReadVersioned(stream, m_cityReligion, version, 2,
                                 GameCore::ReligionTypes(-1));
    Serialization::ReadVersioned(stream, m_currentLoyalty, version, 6,
                                 GameCore::FixedPoint(100));
    Serialization::ReadVersioned(stream, m_loyaltyChangePerTurn, version, 6,
                                 GameCore::FixedPoint(0));
    Serialization::ReadVersioned(stream, m_nextCivIdentity, version, 6,
                                 GameCore::PlayerTypes(-1));
    stream >> m_cityDefenses;
    Serialization::ReadIndexHashArray(stream, &m_expectedYield.front(),
                                      Definitions::GetYieldDefinitions());
    Serialization::ReadIndexHashArray(stream, &m_hasBuildings.front(),
                                      Definitions::GetBuildingDefinitions());
    Serialization::ReadIndexHashArray(stream, &m_buildingsInProgress.front(),
                                      Definitions::GetBuildingDefinitions());
    Serialization::ReadIndexHashArrayVersioned(stream, &m_cityDistricts.front(),
                                               Definitions::GetDistrictDefinitions(), version, 3, 0);
    Serialization::ReadVersioned(stream, m_greatWorksInCity, version, 7, m_greatWorksInCity);
    Serialization::ReadVersioned(stream, m_ownedResources, version, 7, m_ownedResources);
}

} // namespace GameCore::AI
