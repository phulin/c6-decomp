#include "GameCore/City/Buildings.hpp"
#include "GameCore/ParentPtr.inl"

// Linux XP2 RVA 0x2869290
GameCore::City::Instance & GameCore::City::Buildings::EditCity() {
    return *m_pCity;
}

// Linux XP2 RVA 0x28692a0
const GameCore::City::Instance & GameCore::City::Buildings::GetCity() const {
    return *m_pCity;
}

#include "GameCore/City/BuildingName.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Map/Functions.hpp"
#include "Types/Vector.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Buildings/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/City/ExtraGreatWorkSlots.hpp"
#include "GameCore/City/GreatWorkBuilding.hpp"
#include "GameCore/City/GreatWorkSlot.hpp"
#include "GameCore/City/WonderYieldModifier.hpp"
#include "GameCore/City/YieldChangeFromFeatures.hpp"
#include "GameCore/Game/Eras.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/City/BuildingYieldModifier.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"

// Linux XP2 RVA 0x2863e60
void GameCore::City::Buildings::DoFoundCity() {
}

namespace GameCore::City {

// Linux XP2 RVA 0x2863bf0
void Buildings::Initialize(GameCore::City::Instance * pCity) {
    m_pCity = pCity;
    Reset();
}

// Linux XP2 RVA 0x2863e70
bool Buildings::HasBuilding(GameCore::BuildingTypes eBuilding) const {
    return eBuilding != BuildingTypes::NO_BUILDING && GetBuildingLocation(eBuilding) >= 0;
}

// Linux XP2 RVA 0x2863e90
int Buildings::GetBuildingLocation(GameCore::BuildingTypes eBuilding) const {
    return static_cast<uint>(eBuilding) < m_aiBuildingLoc.size() ? m_aiBuildingLoc[int(eBuilding)] : -1;
}

// Linux XP2 RVA 0x2864b60
bool Buildings::IsPillaged(GameCore::BuildingTypes eBuilding) const {
    return int(eBuilding) >= 0 && int(eBuilding) < int(m_abPillaged.size()) && m_abPillaged[int(eBuilding)];
}

// Linux XP2 RVA 0x289c360
GameCore::EraTypes Buildings::GetEraCreated(GameCore::BuildingTypes eBuilding) const {
    return static_cast<EraTypes>(m_aeEraCreated[int(eBuilding)]);
}

// Linux XP2 RVA 0x28bcf50
void Buildings::SetEraCreated(GameCore::BuildingTypes eBuilding, GameCore::EraTypes eNewValue) {
    m_aeEraCreated[int(eBuilding)] = static_cast<short>(eNewValue);
}

// Linux XP2 RVA 0x1fe2700
int Buildings::GetNumUnitsSupported(GameCore::BuildingTypes eBuilding) const {
    return m_aiNumUnitsSupported[int(eBuilding)];
}

// Linux XP2 RVA 0x24214e0
void Buildings::ChangeNumUnitsSupported(GameCore::BuildingTypes eBuilding, int iDelta) {
    m_aiNumUnitsSupported[int(eBuilding)] += iDelta;
}

// Linux XP2 RVA 0x2864f00
void Buildings::SetEraCreatedToGameEra(GameCore::BuildingTypes eBuilding) {
    m_aeEraCreated[int(eBuilding)] = static_cast<short>(Game::Eras::Get().GetCurrentEra());
}

} // namespace GameCore::City

// Linux XP2 RVA 0x2002b20
const GameCore::City::GreatWorkBuildingArray & GameCore::City::Buildings::GetGreatWorkBuildings() const { return m_aGreatWorkBuildings; }

namespace GameCore::City {

// Linux XP2 RVA 0x2863580
Buildings::Buildings() : m_pCity(nullptr) {}

// Linux XP2 RVA 0x2863730
Buildings::~Buildings() {
    if (Game::GetInstance().IsInitialized() && !m_pCity.IsNULL()) RemoveAllBuildings();
}

// Linux XP2 RVA 0x2863ed0
bool Buildings::HasAnyWonders() const {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    definitions.GetCount();
    auto it = definitions.begin();
    const auto end = definitions.end();
    for (; it != end; ++it) {
        if (m_aiBuildingLoc[(*it)->GetCollectionIndex()] >= 0 && (*it)->IsIsWonder()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2864270
void Buildings::SetBuildingLocation(GameCore::BuildingTypes eBuilding, const GameCore::PlotCoord & kLocation) {
    if (!kLocation.IsValid()) return;
    if (const auto* plot = Context::Globals::GetMap()->GetPlot(kLocation))
        SetBuildingLocation(eBuilding, plot->GetIndex());
}

// Linux XP2 RVA 0x2864470
void Buildings::RemoveGreatWorkSlots(GameCore::BuildingTypes eBuilding) {
    auto previous = m_aGreatWorkBuildings;
    m_aGreatWorkBuildings.clear();
    for (auto row : previous)
        if (row.m_eBuilding != eBuilding) m_aGreatWorkBuildings.push_back(row);
}

// Linux XP2 RVA 0x2864540
uint Buildings::GetBuildingsAtLocation(int iPlotIndex, GameCore::City::Buildings::BuildingTypeArray & kOut) const {
    kOut.clear();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (int i = 0; i < static_cast<int>(definitions.GetCount()); ++i)
        if (GetBuildingLocation(BuildingTypes(i)) == iPlotIndex) kOut.push_back(BuildingTypes(i));
    return kOut.size();
}

// Linux XP2 RVA 0x28645d0
uint Buildings::GetBuildingsAtLocation(int iPlotIndex, GameCore::City::Buildings::PlotBuildingTypeFixedArray & kOut) const {
    kOut.clear();
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (int i = 0; i < static_cast<int>(definitions.GetCount()); ++i)
        if (GetBuildingLocation(BuildingTypes(i)) == iPlotIndex) kOut.push_back(BuildingTypes(i));
    return kOut.size();
}

// Linux XP2 RVA 0x2864660
uint Buildings::GetNumBuildings() const {
    uint count = 0;
    const auto& definitions = Definitions::GetBuildingDefinitions();
    const int size = definitions.GetCount();
    for (int i = 0; i < size; ++i)
        if (!definitions.At(i)->IsIsWonder() && HasBuilding(BuildingTypes(definitions.At(i)->GetCollectionIndex()))) ++count;
    return count;
}

// Linux XP2 RVA 0x2864760
uint Buildings::GetNumWonders() const {
    uint count = 0;
    const auto& definitions = Definitions::GetBuildingDefinitions();
    const int size = definitions.GetCount();
    for (int i = 0; i < size; ++i)
        if (definitions.At(i)->IsIsWonder() && HasBuilding(BuildingTypes(definitions.At(i)->GetCollectionIndex()))) ++count;
    return count;
}

// Linux XP2 RVA 0x28646f0
uint Buildings::GetNumBuildingsAtLocation(int iPlotIndex) const {
    int count = 0;
    const auto& definitions = Definitions::GetBuildingDefinitions();
    const int size = definitions.GetCount();
    for (int i = 0; i < size; ++i)
        if (HasBuilding(BuildingTypes(i)) && GetBuildingLocation(BuildingTypes(i)) == iPlotIndex) ++count;
    return static_cast<uint>(count);
}

// Linux XP2 RVA 0x28647f0
GameCore::BuildingTypes Buildings::GetWonderAtLocation(int iPlotIndex) const {
    const auto& definitions = Definitions::GetBuildingDefinitions();
    const int size = definitions.GetCount();
    for (int i = 0; i < size; ++i)
        if (definitions.At(i)->IsIsWonder() && HasBuilding(BuildingTypes(i)) &&
            GetBuildingLocation(BuildingTypes(i)) == iPlotIndex) return BuildingTypes(i);
    return BuildingTypes::NO_BUILDING;
}

// Linux XP2 RVA 0x2864880
void Buildings::CopyBuildings(GameCore::City::Buildings && rhs) {
    m_aiBuildingLoc = std::move(rhs.m_aiBuildingLoc);
    m_abPillaged = std::move(rhs.m_abPillaged);
    m_aeEraCreated = std::move(rhs.m_aeEraCreated);
    m_aiNumUnitsSupported = std::move(rhs.m_aiNumUnitsSupported);
    m_aGreatWorkBuildings = std::move(rhs.m_aGreatWorkBuildings);
    m_aExtraGreatWorks = std::move(rhs.m_aExtraGreatWorks);
    m_aBuildingNameOverrides = std::move(rhs.m_aBuildingNameOverrides);
    m_aYieldModifiers = std::move(rhs.m_aYieldModifiers);
    m_aYieldChanges = std::move(rhs.m_aYieldChanges);
}

// Linux XP2 RVA 0x28653f0
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator Buildings::FindUpdateModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    m_aYieldModifiers.end();
    auto it = m_aYieldModifiers.begin();
    for (; it != m_aYieldModifiers.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865510
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Buildings::FindYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    m_aYieldModifiers.end();
    auto it = m_aYieldModifiers.begin();
    for (; it != m_aYieldModifiers.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865350
void Buildings::ChangeYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield, int iChange) {
    const auto it = FindUpdateModifier(eBuilding, eYield);
    if (it == m_aYieldModifiers.end()) {
        if (eBuilding != BuildingTypes::NO_BUILDING && eYield != YieldTypes::NO_YIELD) {
            const BuildingYieldModifier row{eBuilding, eYield, iChange};
            m_aYieldModifiers.push_back(row);
        }
        return;
    }
    unsigned value = unsigned(iChange);
    value += unsigned(it->m_iModifier);
    if (!value) {
        RemoveYieldModifier(eBuilding, eYield);
        return;
    }
    it->m_iModifier = static_cast<int>(value);
}

// Linux XP2 RVA 0x2865450
void Buildings::RemoveYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    const auto it = FindUpdateModifier(eBuilding, eYield);
    if (it == m_aYieldModifiers.end()) return;
    if (m_aYieldModifiers.size() == 1) m_aYieldModifiers.clear();
    else {
        const auto last = m_aYieldModifiers.back();
        const auto building = last.m_eBuilding;
        const auto yield = last.m_eYield;
        const int modifier = last.m_iModifier;
        it->m_eBuilding = building;
        it->m_eYield = yield;
        it->m_iModifier = modifier;
        m_aYieldModifiers.pop_back();
    }
}

// Linux XP2 RVA 0x2865680
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator Buildings::FindUpdateChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    m_aYieldChanges.end();
    auto it = m_aYieldChanges.begin();
    for (; it != m_aYieldChanges.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865970
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Buildings::FindYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    m_aYieldChanges.end();
    auto it = m_aYieldChanges.begin();
    for (; it != m_aYieldChanges.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x28655e0
void Buildings::ChangeYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield, int iChange) {
    const auto it = FindUpdateChange(eBuilding, eYield);
    if (it == m_aYieldChanges.end()) {
        if (eBuilding != BuildingTypes::NO_BUILDING && eYield != YieldTypes::NO_YIELD) {
            const BuildingYieldModifier row{eBuilding, eYield, iChange};
            m_aYieldChanges.push_back(row);
        }
        return;
    }
    unsigned value = unsigned(iChange);
    value += unsigned(it->m_iModifier);
    if (!value) {
        RemoveYieldChange(eBuilding, eYield);
        return;
    }
    it->m_iModifier = static_cast<int>(value);
}

// Linux XP2 RVA 0x2865710
void Buildings::RemoveYieldChange(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    const auto it = FindUpdateChange(eBuilding, eYield);
    if (it == m_aYieldChanges.end()) return;
    if (m_aYieldChanges.size() == 1) m_aYieldChanges.clear();
    else {
        const auto last = m_aYieldChanges.back();
        const auto building = last.m_eBuilding;
        const auto yield = last.m_eYield;
        const int modifier = last.m_iModifier;
        it->m_eBuilding = building;
        it->m_eYield = yield;
        it->m_iModifier = modifier;
        m_aYieldChanges.pop_back();
    }
}

// Linux XP2 RVA 0x2865c10
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::iterator Buildings::FindUpdateChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    m_aYieldChangesCityStates.end();
    auto it = m_aYieldChangesCityStates.begin();
    for (; it != m_aYieldChangesCityStates.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865d50
::Types::Vector<GameCore::City::BuildingYieldModifier, ::Types::LinearAlloc::Default<1, 0> >::const_iterator Buildings::FindYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    m_aYieldChangesCityStates.end();
    auto it = m_aYieldChangesCityStates.begin();
    for (; it != m_aYieldChangesCityStates.end(); ++it) {
        if (it->m_eBuilding == eBuilding && it->m_eYield == eYield) return it;
        const auto& cities = Context::Globals::GetPlayer(GetCity().GetOwner()).GetCities();
        if (cities.GetBuildBuilding(it->m_eBuilding) == eBuilding && it->m_eYield == eYield) return it;
    }
    return it;
}

// Linux XP2 RVA 0x2865b70
void Buildings::ChangeYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield, int iChange) {
    const auto it = FindUpdateChangeCityStates(eBuilding, eYield);
    if (it == m_aYieldChangesCityStates.end()) {
        if (eBuilding != BuildingTypes::NO_BUILDING && eYield != YieldTypes::NO_YIELD) {
            const BuildingYieldModifier row{eBuilding, eYield, iChange};
            m_aYieldChangesCityStates.push_back(row);
        }
        return;
    }
    unsigned value = unsigned(iChange);
    value += unsigned(it->m_iModifier);
    if (!value) {
        RemoveYieldChangeCityStates(eBuilding, eYield);
        return;
    }
    it->m_iModifier = static_cast<int>(value);
}

// Linux XP2 RVA 0x2865ca0
void Buildings::RemoveYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) {
    const auto it = FindUpdateChangeCityStates(eBuilding, eYield);
    if (it == m_aYieldChangesCityStates.end()) return;
    if (m_aYieldChangesCityStates.size() == 1) m_aYieldChangesCityStates.clear();
    else {
        const auto last = m_aYieldChangesCityStates.back();
        const auto building = last.m_eBuilding;
        const auto yield = last.m_eYield;
        const int modifier = last.m_iModifier;
        it->m_eBuilding = building;
        it->m_eYield = yield;
        it->m_iModifier = modifier;
        m_aYieldChangesCityStates.pop_back();
    }
}

// Linux XP2 RVA 0x28654c0
int Buildings::GetYieldModifier(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    const auto it = FindYieldModifier(Rules::Buildings::Get().GetGenericEquivalent(eBuilding), eYield);
    return it == m_aYieldModifiers.end() ? 0 : it->m_iModifier;
}

// Linux XP2 RVA 0x2865d10
int Buildings::GetYieldChangeCityStates(GameCore::BuildingTypes eBuilding, GameCore::YieldTypes eYield) const {
    const auto it = FindYieldChangeCityStates(eBuilding, eYield);
    return it == m_aYieldChangesCityStates.end() ? 0 : it->m_iModifier;
}

// Linux XP2 RVA 0x2865570
void Buildings::ChangeWonderYieldChange(GameCore::YieldTypes eYield, int iChange) {
    for (auto& row : m_aWonderYieldChanges) {
        if (row.m_eYield != eYield) continue;
        row.m_iModifier = static_cast<int>(unsigned(row.m_iModifier) + iChange);
        return;
    }
    const WonderYieldModifier row{eYield, iChange};
    m_aWonderYieldChanges.push_back(row);
}

// Linux XP2 RVA 0x2865a00
void Buildings::ChangeYieldChangeFromFeature(GameCore::FeatureTypes eFeature, GameCore::YieldTypes eYield, int iChange) {
    if (iChange >= 0) {
        if (int(eFeature) != -1 && eYield != YieldTypes::NO_YIELD) {
            const YieldChangeFromFeatures row{eFeature, eYield, iChange};
            m_aYieldChangeFromFeatures.push_back(row);
        }
        return;
    }
    // XP2 discards this temporary without replacing the original list. It omits
    // the first matching row with the negated amount, then copies the rest.
    YieldChangeFromFeaturesArray prefix;
    bool removed = false;
    for (const auto& row : m_aYieldChangeFromFeatures) {
        if (!removed && row.m_eFeature == eFeature && row.m_eYield == eYield &&
            row.m_iAmount == static_cast<int>(0u - unsigned(iChange))) removed = true;
        else prefix.push_back(row);
    }
}

// Linux XP2 RVA 0x2865b00
int Buildings::GetYieldChangeFromFeature(GameCore::FeatureTypes eFeature, GameCore::YieldTypes eYield) const {
    unsigned total = 0;
    for (const auto& row : m_aYieldChangeFromFeatures)
        if (row.m_eFeature == eFeature && row.m_eYield == eYield) total += row.m_iAmount;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2864ab0
void Buildings::ChangeExtraGreatWorkSlots(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes eSlot, int iAmount) {
    auto it = m_aExtraGreatWorks.begin();
    const auto end = m_aExtraGreatWorks.end();
    while (it != end && (it->m_eBuilding != eBuilding || it->m_eSlot != eSlot)) ++it;
    if (it == end) {
        const ExtraGreatWorkSlots row{eBuilding, eSlot, iAmount};
        m_aExtraGreatWorks.push_back(row);
    }
    else it->m_iAmount = static_cast<int>(unsigned(it->m_iAmount) + iAmount);
    if (iAmount && HasBuilding(eBuilding)) {
        RemoveGreatWorkSlots(eBuilding);
        AddGreatWorkSlots(eBuilding);
    }
}

// Linux XP2 RVA 0x28665c0
int Buildings::GetNumGreatWorkSlots(GameCore::BuildingTypes eBuilding) const {
    for (const auto& row : m_aGreatWorkBuildings)
        if (row.m_eBuilding == eBuilding) return row.m_kSlots.size();
    return 0;
}

// Linux XP2 RVA 0x2866620
GameCore::GreatWorkListIndex Buildings::GetGreatWorkInSlot(GameCore::BuildingTypes eBuilding, int iSlot) const {
    if (iSlot < 0) return GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
    for (const auto& row : m_aGreatWorkBuildings)
        if (row.m_eBuilding == eBuilding)
            return iSlot < static_cast<int>(row.m_kSlots.size()) ? row.m_kSlots[iSlot].m_eGreatWorkIndex : GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
    return GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
}

// Linux XP2 RVA 0x28666b0
GameCore::GreatWorkSlotTypes Buildings::GetGreatWorkSlotType(GameCore::BuildingTypes eBuilding, int iSlot) const {
    if (iSlot < 0) return GreatWorkSlotTypes::NO_GREATWORKSLOT;
    for (const auto& row : m_aGreatWorkBuildings)
        if (row.m_eBuilding == eBuilding)
            return iSlot < static_cast<int>(row.m_kSlots.size()) ? row.m_kSlots[iSlot].m_eSlotType : GreatWorkSlotTypes::NO_GREATWORKSLOT;
    return GreatWorkSlotTypes::NO_GREATWORKSLOT;
}

// Linux XP2 RVA 0x2866740
int Buildings::GetFreeSlot(GameCore::BuildingTypes eBuilding) const {
    for (const auto& row : m_aGreatWorkBuildings) {
        if (row.m_eBuilding != eBuilding) continue;
        for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i)
            if (row.m_kSlots[i].m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) return i;
    }
    return -1;
}

// Linux XP2 RVA 0x28667f0
int Buildings::GetFreeSlotOfType(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes slotType) const {
    for (const auto& row : m_aGreatWorkBuildings) {
        if (row.m_eBuilding != eBuilding) continue;
        for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i)
            if (row.m_kSlots[i].m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM &&
                row.m_kSlots[i].m_eSlotType == slotType) return i;
    }
    return -1;
}

// Linux XP2 RVA 0x28668b0
int Buildings::GetNumFreeSlots(GameCore::GreatWorkSlotTypes slotType) const {
    int count = 0;
    for (const auto& row : m_aGreatWorkBuildings)
        for (const auto& slot : row.m_kSlots)
            if (slot.m_eSlotType == slotType && slot.m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM)
                ++count;
    return count;
}

// Linux XP2 RVA 0x28661e0
void Buildings::AddGreatWorkToSlot(GameCore::GreatWorkListIndex iIndex, GameCore::BuildingTypes eBuilding, int iSlot) {
    auto building = m_aGreatWorkBuildings.begin();
    const auto end = m_aGreatWorkBuildings.end();
    for (; building != end; ++building) {
        if (building->m_eBuilding != eBuilding) continue;
        auto& row = *building;
        if (iSlot < 0) {
            for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i) {
                if (row.m_kSlots[i].m_eGreatWorkIndex == GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM) {
                    iSlot = i;
                    break;
                }
            }
        }
        if (iSlot < 0) return;
        if (iSlot >= static_cast<int>(row.m_kSlots.size())) return;
        if (iSlot >= static_cast<int>(row.m_kSlots.size())) continue;
        row.m_kSlots[iSlot].m_eGreatWorkIndex = iIndex;
        CheckForThemedBuilding(eBuilding);
        return;
    }
}

// Linux XP2 RVA 0x2866a50
int Buildings::RemoveGreatWork(GameCore::GreatWorkListIndex iIndex) {
    for (auto& row : m_aGreatWorkBuildings) {
        for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i) {
            if (row.m_kSlots[i].m_eGreatWorkIndex != iIndex) continue;
            row.m_kSlots[i].m_eGreatWorkIndex = GreatWorkListIndex::NO_GREAT_WORK_LIST_ITEM;
            return i;
        }
    }
    return -1;
}

// Linux XP2 RVA 0x2866b00
bool Buildings::IsInCity(GameCore::GreatWorkListIndex iIndex) const {
    for (const auto& row : m_aGreatWorkBuildings) {
        for (int i = 0; i < static_cast<int>(row.m_kSlots.size()); ++i)
            if (row.m_kSlots[i].m_eGreatWorkIndex == iIndex) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2866ba0
int Buildings::GetExtraGreatWorkSlotsAnyType(GameCore::BuildingTypes eBuilding) const {
    unsigned total = 0;
    for (const auto& row : m_aExtraGreatWorks)
        if (row.m_eBuilding == eBuilding) total += row.m_iAmount;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2866bf0
int Buildings::GetExtraGreatWorkSlots(GameCore::BuildingTypes eBuilding, GameCore::GreatWorkSlotTypes eSlot) const {
    for (const auto& row : m_aExtraGreatWorks)
        if (row.m_eBuilding == eBuilding && row.m_eSlot == eSlot) return row.m_iAmount;
    return 0;
}

// Linux XP2 RVA 0x2866c60
int Buildings::GetYieldFromGreatWorks(GameCore::YieldTypes eYield) const {
    unsigned total = 0;
    for (const auto& row : m_aGreatWorkBuildings) total += GetBuildingYieldFromGreatWorks(eYield, row.m_eBuilding);
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x28671a0
int Buildings::GetTourismFromGreatWorks(bool bReligious) const {
    unsigned total = 0;
    for (const auto& row : m_aGreatWorkBuildings) total += GetBuildingTourismFromGreatWorks(bReligious, row.m_eBuilding);
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2867670
int Buildings::GetTourismFromWonders() const {
    unsigned total = 0;
    const auto& definitions = Definitions::GetBuildingDefinitions();
    for (int i = 0; i < static_cast<int>(definitions.GetCount()); ++i) {
        const auto* def = definitions.At(i);
        if (HasBuilding(BuildingTypes(i)) && !IsPillaged(BuildingTypes(i)) && def->IsIsWonder())
            total += GetTourismFromOneWonder(BuildingTypes(i));
    }
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x28685f0
bool Buildings::GetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String & OutNameLocString) const {
    if (eBuilding == BuildingTypes::NO_BUILDING) return false;
    for (const auto row : m_aBuildingNameOverrides) {
        if (row.m_eBuilding != eBuilding) continue;
        OutNameLocString = row.m_sNameLocString;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x28686b0
void Buildings::SetBuildingNameOverride(GameCore::BuildingTypes eBuilding, Localization::String NameLocString) {
    if (eBuilding == BuildingTypes::NO_BUILDING) return;
    auto& names = m_aBuildingNameOverrides;
    for (auto it = names.rbegin(); it != names.rend(); it++) {
        if ((*it).m_eBuilding != eBuilding) continue;
        if (NameLocString.IsEmpty()) names.erase(it);
        else (*it).m_sNameLocString = NameLocString;
        return;
    }
    BuildingName row;
    row.m_eBuilding = eBuilding;
    row.m_sNameLocString = NameLocString;
    names.push_back(row);
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x2863880
void Buildings::RemoveAllBuildings() {
    Context::Globals::GetGame()->GetSignals();
    Map::GetInstance();
    const auto begin = m_aiBuildingLoc.begin();
    const auto end = m_aiBuildingLoc.end();
    int index = 0;
    for (auto it = begin; it != end; ++it, ++index) RemoveBuilding(BuildingTypes(index));
}

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x2863c30
Buildings& Buildings::operator=(const Buildings& source) {
    Initialize(const_cast<Instance*>(source.m_pCity.get()));
    const auto& buildings = Definitions::GetBuildingDefinitions();
    for (int i = 0; i < int(buildings.GetCount()); ++i) {
        m_aiBuildingLoc[i] = source.m_aiBuildingLoc[i];
        m_abPillaged[i] = source.m_abPillaged[i];
        m_aeEraCreated[i] = source.m_aeEraCreated[i];
        m_aiNumUnitsSupported[i] = source.m_aiNumUnitsSupported[i];
    }
    m_aGreatWorkBuildings = source.m_aGreatWorkBuildings;
    m_aExtraGreatWorks = source.m_aExtraGreatWorks;
    m_aBuildingNameOverrides = source.m_aBuildingNameOverrides;
    return *this;
}

} // namespace GameCore::City
