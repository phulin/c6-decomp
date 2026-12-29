#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager.h"
#include "Reconstruction/inc/GameCore/Cache/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "EASTL/vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Fallout_Manager_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Ai_CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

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

// Linux XP2 RVA 0x27521e0
void Manager::UpdateReactor(const GameCore::Cache::Game::Fallout::EventStream::ReactorEntry & kEventEntry) {
    if (static_cast<int>(kEventEntry.m_iPlotID) < m_kValues.m_Plots.size()) GameCore::Game::Fallout::Manager::GetInstance().GetReactorData(m_kValues.m_aNuclearReactors);
}

// Linux XP2 RVA 0x2752560
const GameCore::Cache::Game::Fallout::NuclearReactors * Manager::GetReactorByIndex(int iIndex) const {
    if (m_kValues.m_aNuclearReactors.size() > iIndex) return &m_kValues.m_aNuclearReactors[iIndex];
    return nullptr;
}

} // namespace GameCore::Cache::Game::Fallout

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"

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

namespace GameCore::Cache::Game::Fallout {

int Manager::GetReactorAge(int iPlotIndex) {
    if (iPlotIndex >= 0) {
        for (auto& m_kValuesm_aNuclearReactor : m_kValues.m_aNuclearReactors) {
            if (m_kValuesm_aNuclearReactor.iPlotIndex == iPlotIndex) return m_kValuesm_aNuclearReactor.iBuildingAge;
        }
    }
    return 0;
}

} // namespace GameCore::Cache::Game::Fallout
