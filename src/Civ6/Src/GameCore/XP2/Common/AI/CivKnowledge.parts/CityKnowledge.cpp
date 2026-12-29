#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.parts/Sequence.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "au/GameCore/AI/CityKnowledge.cpp.h"
#include <numeric>
#include <algorithm>

template bool& ::Types::Vector<bool, ::Types::LinearAlloc::Default<1, 0>>::operator[](size_t);

namespace GameCore::AI {

// Linux XP2 RVA 0x1ffeab0
void CityKnowledge::LogCityKnowledge(int gameTurn, PlayerTypes owner, Interfaces::ILogFile1* log) const {
    if (!log) return;
    const int totalYield = std::accumulate(m_expectedYield.begin(), m_expectedYield.end(), 0);
    const int totalResources = std::accumulate(m_ownedResources.begin(), m_ownedResources.end(), 0);
    log->Message("%d, %d, CITY, %d:%d, %d, %d, %d, %3.2f, %d, %d, %d, %d, %d, %s original capital, %s capital",
                 gameTurn, owner, m_location.x, m_location.y, m_turnsSinceObservation, m_population,
                 m_currentLoyalty.AsInt(), m_loyaltyChangePerTurn.AsFloat(), GetNumDefensiveDistricts(),
                 GetNumDefenses(), GetDefense(false), totalYield, totalResources,
                 m_isOriginalCapital ? "Is" : "Not", m_isCapital ? "Is" : "Not");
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
    : m_id(id), m_turnsSinceObservation(-1), m_population(0), m_currentLoyalty(0),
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
    auto * defenseInfo = std::find_if(m_cityDefenses.begin(), m_cityDefenses.end(),
        [&district](const DistrictDefenses & defense) {
            return defense.DistrictId == district.GetComponentID();
        });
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
      m_loyaltyChangePerTurn(0), m_nextCivIdentity(static_cast<PlayerTypes>(-1)) {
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
