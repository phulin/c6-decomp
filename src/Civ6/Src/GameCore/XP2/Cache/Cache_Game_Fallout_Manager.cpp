#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "EASTL/vector.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "au/GameCore/Cache/Game/Fallout/Manager.cpp.h"

namespace GameCore::Cache::Game::Fallout {

// Linux XP2 RVA 0x27520f0
void Manager::Initialize(const GameCore::Game::Fallout::Manager* pkParent) {
    m_pkParent = pkParent;
    Update(pkParent, false, false);
}

// Linux XP2 RVA 0x2752100
void Manager::Update(const GameCore::Game::Fallout::Manager* pkParent, bool, bool) { Fill(pkParent, m_kValues); }

// Linux XP2 RVA 0x2752110
void Manager::Uninitialize() {
    m_kValues.m_Plots.clear();
    m_kValues.m_aNuclearReactors.clear();
}

// Linux XP2 RVA 0x2752130
void Manager::Fill(const GameCore::Game::Fallout::Manager* pkFallout, Values& kValues) {
    const uint uiCount = pkFallout->m_Plots.get().size();
    kValues.m_Plots.resize(uiCount);
    pkFallout->GetFalloutData(kValues.m_Plots.data(), uiCount);
    kValues.m_damageOverride = pkFallout->GetFalloutDamageOverride();
    pkFallout->GetReactorData(kValues.m_aNuclearReactors);
}

} // namespace GameCore::Cache::Game::Fallout

namespace GameCore::Cache::Game::Fallout {
Manager::Manager() {}
}

namespace GameCore::Cache::Game::Fallout {
Manager::~Manager() = default;
}

namespace GameCore::Cache::Game::Fallout {

// Linux XP2 RVA 0x2752190
void Manager::UpdateFallout(const GameCore::Cache::Game::Fallout::EventStream::FalloutEntry & kEventEntry) {
    if (kEventEntry.m_iPlotID < m_kValues.m_Plots.size()) {
        m_kValues.m_Plots[kEventEntry.m_iPlotID].iTurnsRemaining = kEventEntry.m_iFalloutTurnsRemaining;
        m_kValues.m_Plots[kEventEntry.m_iPlotID].bPreventWork = kEventEntry.m_bPreventWork;
        return;
    }
}

} // namespace GameCore::Cache::Game::Fallout

namespace GameCore::Cache::Game::Fallout {

// Linux XP2 RVA 0x2752290
bool Manager::GetFalloutPreventsWork(int iPlotID) {
    if (m_kValues.m_Plots.size() > iPlotID) return m_kValues.m_Plots[iPlotID].bPreventWork;
    return false;
}

// Linux XP2 RVA 0x2752220
int Manager::GetFalloutTurnsRemaining(int iPlotID) {
    if (m_kValues.m_Plots.size() > iPlotID) return m_kValues.m_Plots[iPlotID].iTurnsRemaining;
    return 0;
}

// Linux XP2 RVA 0x2752250
bool Manager::HasFallout(int iPlotID) {
    if (m_kValues.m_Plots.size() > iPlotID) return m_kValues.m_Plots[iPlotID].iTurnsRemaining > 0;
    return false;
}

} // namespace GameCore::Cache::Game::Fallout

namespace GameCore::Cache::Game::Fallout {

// Linux XP2 RVA 0x2812660
int Manager::GetReactorCount() const {
    return m_kValues.m_aNuclearReactors.size();
}

} // namespace GameCore::Cache::Game::Fallout

namespace GameCore::Cache::Game::Fallout {

// Linux XP2 RVA 0x27521e0
void Manager::UpdateReactor(const GameCore::Cache::Game::Fallout::EventStream::ReactorEntry & kEventEntry) {
    if (static_cast<int>(kEventEntry.m_iPlotID) < m_kValues.m_Plots.size()) GameCore::Game::Fallout::Manager::GetInstance().GetReactorData(m_kValues.m_aNuclearReactors);
}

} // namespace GameCore::Cache::Game::Fallout

namespace GameCore::Cache::Game::Fallout {

// Linux XP2 RVA 0x2752560
const GameCore::Cache::Game::Fallout::NuclearReactors * Manager::GetReactorByIndex(int iIndex) const {
    if (m_kValues.m_aNuclearReactors.size() > iIndex) return &m_kValues.m_aNuclearReactors[iIndex];
    return nullptr;
}

} // namespace GameCore::Cache::Game::Fallout

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.parts/Manager.auto.inl"

namespace GameCore::Cache::Game::Fallout {

static int ReactorLocation(const City::Instance* city) {
    if (!city) return -1;
    const auto& buildings = city->GetBuildings();
    for (const auto* building : Definitions::GetBuildingDefinitions()) {
        const auto* xp2 = Definitions::GetBuilding_XP2Definitions().Find(building->GetTypeHash());
        if (xp2 && xp2->IsNuclearReactor())
            return buildings.GetBuildingLocation(static_cast<BuildingTypes>(building->GetCollectionIndex()));
    }
    return -1;
}

int Manager::GetReactorAge(const City::Instance* city) {
    const int plot = ReactorLocation(city);
    return plot >= 0 ? GetReactorAge(plot) : 0;
}

int Manager::GetReactorAccidentThreshold(const City::Instance* city) {
    const int age = GetReactorAge(city);
    if (age <= 0) return 0;
    int threshold = 0;
    for (const auto* event : Definitions::GetRandomEventDefinitions()) {
        if (event->GetEffectOperatorTypeHash() != 0x3965526fu) continue;
        // XP2 calls the adjustment but compares against the unadjusted turn.
        Rules::Economic::Get().AdjustForGameSpeed(event->GetMinTurnAtRisk());
        if (age >= event->GetMinTurnAtRisk()) threshold = event->GetSeverity() + 1;
    }
    return threshold;
}

} // namespace GameCore::Cache::Game::Fallout
#endif
