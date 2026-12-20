#include "GameCore/Map/Feature/Manager.hpp"
#include "FAutoVariableAccess.inl"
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
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2dd2eb0
void GameCore::Map::Feature::Manager::Uninitialize() {
}

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd2b80
GameCore::Map::Feature::Manager * Manager::CreateComponent(GameCore::Map::IInstance * owner) {
    return new Manager(owner);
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
