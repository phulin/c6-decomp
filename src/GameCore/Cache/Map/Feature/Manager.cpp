#include "GameCore/Map/IInstance.inl"
#include "GameCore/Cache/Map/Feature/Manager.hpp"
#include "GameCore/Cache/Map/Functions.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "au/GameCore/Cache/Map/Feature/Manager.cpp.h"

namespace GameCore::Cache::Map::Feature {

uint Manager::ms_uiComponentIndex = ~0u;

// Linux XP2 RVA 0x2814990
const Manager& Manager::Get() {
    return *static_cast<const Manager*>(Map::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x28149b0
const Manager& Manager::Get(const GameCore::Map::IInstance* pkParent) {
    return *static_cast<const Manager*>(pkParent->GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x28149d0
const Manager& Manager::Get(const GameCore::Map::IInstance& kParent) {
    return *static_cast<const Manager*>(kParent.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x28149f0
Manager& Manager::Edit() {
    return *static_cast<Manager*>(Map::EditInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2814a10
Manager& Manager::Edit(GameCore::Map::IInstance* pkParent) {
    return *static_cast<Manager*>(pkParent->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2814a30
Manager& Manager::Edit(GameCore::Map::IInstance& kParent) {
    return *static_cast<Manager*>(kParent.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2814a50
void Manager::RegisterComponent(const char* pszComponentID, GameCore::Map::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Map::EditInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2814ac0
Manager* Manager::CreateComponent(GameCore::Map::IInstance* pkParent) {
    return new (Platform::GetMemBlockType(),
                "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP2/Cache/XP2_Cache_Map_Feature_Manager.cpp", 20, 51, 0) Manager(pkParent);
}

// Linux XP2 RVA 0x2814b40
Manager::Manager(ParentType* pkParent) : GameCore::Cache::Map::Component::IInstance(pkParent) {}

// Linux XP2 RVA 0x2814b70
void Manager::Initialize(GameCore::Map::IInstance* pkParent) {
    m_pkParent = pkParent;
    InitializeCache(true);
}

// Linux XP2 RVA 0x2814b90
void Manager::Uninitialize() {}

// Linux XP2 RVA 0x2814ba0
void Manager::Reset() {}

// Linux XP2 RVA 0x2814bb0
void Manager::InitializeCache(bool bInitailizeChildObjects) {
    UpdateCache(bInitailizeChildObjects, false);
}

// Linux XP2 RVA 0x2814bc0
void Manager::UpdateCache(bool, bool) {}

// Linux XP2 RVA 0x2814bd0
bool Manager::IsVolcano(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().IsVolcano(iPlotIndex);
}

// Linux XP2 RVA 0x2814c00
uint Manager::GetNumVolcanoes() const {
    return GameCore::Map::Feature::Manager::Get().GetNumVolcanoes();
}

// Linux XP2 RVA 0x2814c20
uint Manager::GetNumNaturalWonderVolcanoes() const {
    return GameCore::Map::Feature::Manager::Get().GetNumNaturalWonderVolcanoes();
}

// Linux XP2 RVA 0x2814c50
NamedVolcanoTypes Manager::GetVolcanoTypeAtIndex(uint uiIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoTypeAtIndex(uiIndex);
}

// Linux XP2 RVA 0x2814c80
NamedVolcanoTypes Manager::GetVolcanoType(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoType(iPlotIndex);
}

// Linux XP2 RVA 0x2814cb0
NamedVolcanoTypesVector Manager::GetVolcanosEffecting(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanosEffecting(iPlotIndex);
}

// Linux XP2 RVA 0x2814cf0
Localization::String Manager::GetVolcanoName(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoName(iPlotIndex);
}

// Linux XP2 RVA 0x2814d30
Localization::String Manager::GetVolcanoName(NamedVolcanoTypes eVolcano) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoName(eVolcano);
}

// Linux XP2 RVA 0x2814d70
PlotCoord Manager::GetVolcanoLocation(NamedVolcanoTypes eVolcano) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoLocation(eVolcano);
}

// Linux XP2 RVA 0x2814db0
const IVolcano* Manager::GetVolcanoAt(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanoAt(iPlotIndex);
}

// Linux XP2 RVA 0x2814de0
int Manager::GetPercentVolcanoesActive() const {
    return GameCore::Map::Feature::Manager::Get().GetPercentVolcanoesActive();
}

// Linux XP2 RVA 0x2814e10
int Manager::GetNumActiveVolcanoes() const {
    return GameCore::Map::Feature::Manager::Get().GetNumActiveVolcanoes();
}

// Linux XP2 RVA 0x2814e40
int Manager::GetTotalVolcanoes() const {
    return GameCore::Map::Feature::Manager::Get().GetTotalVolcanoes();
}

// Linux XP2 RVA 0x2814e70
int Manager::GetNumNormalVolcanoes(bool bMustBeNamed) const {
    return GameCore::Map::Feature::Manager::Get().GetNumNormalVolcanoes(bMustBeNamed);
}

// Linux XP2 RVA 0x2814ea0
int Manager::GetNumEruptions() const {
    return GameCore::Map::Feature::Manager::Get().GetNumEruptions();
}

// Linux XP2 RVA 0x2814ed0
bool Manager::CanSufferEruption(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().CanSufferEruption(iPlotIndex);
}

// Linux XP2 RVA 0x2814f00
bool Manager::IsActive(int iPlotIndex) const {
    return GameCore::Map::Feature::Manager::Get().IsActive(iPlotIndex);
}

// Linux XP2 RVA 0x2814f30
bool Manager::IsErupting(int iPlotIndex, RandomEventSeverityTypes* pSeverityOut, int* piRemainingTurns) const {
    return GameCore::Map::Feature::Manager::Get().IsErupting(iPlotIndex, pSeverityOut, piRemainingTurns);
}

// Linux XP2 RVA 0x2814f70
bool Manager::IsAffectedByEruption(int iPlotIndex, RandomEventSeverityTypes* pSeverityOut, int* piRemainingTurns) const {
    return GameCore::Map::Feature::Manager::Get().IsAffectedByEruption(iPlotIndex, pSeverityOut, piRemainingTurns);
}

// Linux XP2 RVA 0x2814fb0
FixedPoint Manager::GetVolcanicPeriod(int plotIndex, int minSeverity) const {
    return GameCore::Map::Feature::Manager::Get().GetVolcanicPeriod(plotIndex, minSeverity);
}

} // namespace GameCore::Cache::Map::Feature
