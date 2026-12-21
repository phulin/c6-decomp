#include "FAutoVariableAccess.inl"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Game/HistoricalEvent.hpp"
#include "GameCore/Game/PossibleEvent.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Map/Feature/IVolcano.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

#include <algorithm>

namespace GameCore::Map::Feature {
const int Manager_CurrentVersion = 7;
}

// Linux XP2 RVA 0x2dd2eb0
void GameCore::Map::Feature::Manager::Uninitialize() {
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2b80
GameCore::Map::Feature::Manager * Manager::CreateComponent(GameCore::Map::IInstance * owner) {
    return new (Platform::GetMemBlockType(),
        "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.cpp",
        457, 0x33, 0) Manager(owner);
}

} // namespace GameCore::Map::Feature

#include "GameCore/Map/Functions.hpp"

namespace GameCore::Map {

// Linux XP2 RVA 0x2dd2a50
const GameCore::Map::Feature::Manager & Feature::Manager::Get() {
    return *static_cast<const Feature::Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dd2a70
const GameCore::Map::Feature::Manager & Feature::Manager::Get(const GameCore::Map::IInstance * pkParent) {
    return *static_cast<const Feature::Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dd2a90
const GameCore::Map::Feature::Manager & Feature::Manager::Get(const GameCore::Map::IInstance & kParent) {
    return *static_cast<const Feature::Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dd2ab0
GameCore::Map::Feature::Manager & Feature::Manager::Edit() {
    return *static_cast<Feature::Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dd2ad0
GameCore::Map::Feature::Manager & Feature::Manager::Edit(GameCore::Map::IInstance * pkParent) {
    return *static_cast<Feature::Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dd2af0
GameCore::Map::Feature::Manager & Feature::Manager::Edit(GameCore::Map::IInstance & kParent) {
    return *static_cast<Feature::Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2dd2ea0
void Feature::Manager::Initialize(GameCore::Map::IInstance * pkParent) {
    m_pkParent = pkParent;
    Reset();
}

// Linux XP2 RVA 0x2dd3610
void Feature::Manager::DoTurn() {
    UpdateVolcanoes();
    CalculateSusceptibleTiles();
}

// Linux XP2 RVA 0x2dd5dd0
bool Feature::Manager::IsVolcano(int iPlotIndex) const {
    return GetVolcanoAt(iPlotIndex) != nullptr;
}

// Linux XP2 RVA 0x2dd9b50
uint Feature::Manager::GetNumVolcanoes() const {
    return m_aVolcanoes.get().size();
}

// Linux XP2 RVA 0x2dd9b60
uint Feature::Manager::GetNumNaturalWonderVolcanoes() const {
    return m_aNaturalWonderVolcanoes.get().size();
}

// Linux XP2 RVA 0x2dd6c90
int Feature::Manager::GetDefaultEruptionDuration(GameCore::RandomEventSeverityTypes eSeverity) {
    if (eSeverity == RandomEventSeverityTypes{2}) return 3;
    return eSeverity == RandomEventSeverityTypes{1} ? 2 : 1;
}

} // namespace GameCore::Map

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd91a0
const XP2::Map::Instance & Manager::GetParent() const {
    return *static_cast<const XP2::Map::Instance*>(m_pkParent);
}

// Linux XP2 RVA 0x2dd5d50
const Volcano * Manager::GetVolcano(NamedVolcanoTypes volcano) const {
    const auto& sites = m_aVolcanoes.get();
    auto it = std::find_if(sites.begin(), sites.end(), [volcano](const Volcano& site) {
        return site.m_eVolcano == volcano;
    });
    return it != sites.end() ? &*it : nullptr;
}

// Linux XP2 RVA 0x2dd5e00
NamedVolcanoTypes Manager::GetVolcanoTypeAtIndex(uint uiIndex) const {
    const auto& sites = m_aVolcanoes.get();
    return uiIndex < sites.size() ? sites[uiIndex].m_eVolcano : NamedVolcanoTypes{-1};
}

// Linux XP2 RVA 0x2dd5e50
NamedVolcanoTypes Manager::GetVolcanoType(int iPlotIndex) const {
    auto* site = GetVolcanoAt(iPlotIndex);
    if (!site || site->IsNaturalWonder()) return NamedVolcanoTypes{-1};
    return static_cast<const Volcano*>(site)->m_eVolcano;
}

// Linux XP2 RVA 0x2dd5ea0
const IVolcano * Manager::GetVolcanoAt(int iPlotIndex) const {
    auto it = m_mVolcanoes.find(iPlotIndex);
    if (it != m_mVolcanoes.end()) {
        const auto index = (*it).second & ~NW_VOLCANO_FLAG;
        if ((*it).second & NW_VOLCANO_FLAG)
            return &m_aNaturalWonderVolcanoes.get()[index];
        return &m_aVolcanoes.get()[index];
    }
    return nullptr;
}

// Linux XP2 RVA 0x2dd63a0
int Manager::GetPercentVolcanoesActive() const {
    Game::GetInstance().GetCurrentGameTurn();
    uint active = 0, total = 0;
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) {
        active += it->IsActive();
        ++total;
    }
    const auto& naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    auto naturalWonder = naturalWonderVolcanoes.begin();
    if (naturalWonder == naturalWonderVolcanoes.end())
        return total ? active * 100 / total : 100;
    do {
        active += naturalWonder->IsActive();
        ++total;
        ++naturalWonder;
    } while (naturalWonder != naturalWonderVolcanoes.end());
    return active * 100 / total;
}

// Linux XP2 RVA 0x2dd6490
int Manager::GetNumActiveVolcanoes() const {
    Game::GetInstance().GetCurrentGameTurn();
    int count = 0;
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) count += it->IsActive();
    return count;
}

// Linux XP2 RVA 0x2dd6510
int Manager::GetTotalVolcanoes() const {
    const int normal = GetNumNormalVolcanoes(false);
    return normal + GetNumNaturalWonderVolcanoes();
}

// Linux XP2 RVA 0x2dd6550
int Manager::GetNumNormalVolcanoes(bool bMustBeNamed) const {
    int count = 0;
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it)
        if (!bMustBeNamed || it->m_eVolcano != NamedVolcanoTypes{-1}) ++count;
    return count;
}

// Linux XP2 RVA 0x2dd65d0
int Manager::GetNumEruptions() const {
    uint count = 0;
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it) count += it->m_aEruptions.size();
    const auto& naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = naturalWonderVolcanoes.begin(); it != naturalWonderVolcanoes.end(); ++it)
        count += it->m_aEruptions.size();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2dd8110
int Manager::GetNumNaturalWondersEruptions() const {
    uint count = 0;
    const auto& naturalWonderVolcanoes = m_aNaturalWonderVolcanoes.get();
    for (auto it = naturalWonderVolcanoes.begin(); it != naturalWonderVolcanoes.end(); ++it)
        count += it->m_aEruptions.size();
    return static_cast<int>(count);
}

// Linux XP2 RVA 0x2dd6760
bool Manager::IsActive(int iPlotIndex) const {
    const auto* site = GetVolcanoAt(iPlotIndex);
    return site && site->IsActive();
}

// Linux XP2 RVA 0x2dd6790
bool Manager::IsErupting(int iPlotIndex, RandomEventSeverityTypes * pSeverityOut, int * piRemainingTurns) const {
    const auto* site = GetVolcanoAt(iPlotIndex);
    return site && site->IsErupting(pSeverityOut, piRemainingTurns);
}

// Linux XP2 RVA 0x2dd6c30
bool Manager::IsVolcanoInGame(NamedVolcanoTypes eVolcano) const {
    const auto& volcanoes = m_aVolcanoes.get();
    for (auto it = volcanoes.begin(); it != volcanoes.end(); ++it)
        if (it->m_eVolcano == eVolcano) return true;
    return false;
}

// Linux XP2 RVA 0x2dd82c0
RandomEventTypes Manager::GetIceLossEvent(int iPlotIndex) const {
    for (const auto& ice : m_aIcePlots.get())
        if (ice.m_iPlotIndex == iPlotIndex) return ice.m_eIceLossEvent;
    return RandomEventTypes{-1};
}

// Linux XP2 RVA 0x2dd3630
void Manager::UpdateVolcanoes() {
    const int turn = GetParent().GetGame()->GetCurrentGameTurn();
    for (auto& site : m_aVolcanoes.edit()) site.DoTurn(turn);
    for (auto& site : m_aNaturalWonderVolcanoes.edit()) site.DoTurn(turn);
}

// Linux XP2 RVA 0x2dd3eb0
void Manager::DiscoverVolcano(int iPlotIndex, CivilizationTypes eDiscoveringCiv) {
    for (auto it = m_aVolcanoes.edit().begin(); it != m_aVolcanoes.edit().end(); ++it) {
        if (it->m_iPlotIndex != iPlotIndex) continue;
        if (it->m_uiDiscoveringCivHash) break;
        it->m_uiDiscoveringCivHash = static_cast<uint>(eDiscoveringCiv);
        it->m_eVolcano = ChooseVolcanoName(eDiscoveringCiv);
    }
}

// Linux XP2 RVA 0x2dd8170
void Manager::AddIce(int iPlotIndex, RandomEventTypes eIceLossEvent) {
    Ice ice;
    ice.m_iPlotIndex = iPlotIndex;
    ice.m_eIceLossEvent = eIceLossEvent;
    m_aIcePlots.edit().push_back(ice);
    if (ice.m_eIceLossEvent != RandomEventTypes{-1})
        if (auto* plot = Map::EditInstance().EditPlot(iPlotIndex)) plot->SetFeatureAsVolatile(true);
}

// Linux XP2 RVA 0x2dd35a0
bool Manager::Write(Serialization::OStream& out) const {
    out << Manager_CurrentVersion;
    out << m_aPlotExtraYields;
    out << m_aVolcanoes;
    out << m_aNaturalWonderVolcanoes;
    out << m_aVolcanoPlots;
    out << m_aIcePlots;
    return true;
}

} // namespace GameCore::Map::Feature
