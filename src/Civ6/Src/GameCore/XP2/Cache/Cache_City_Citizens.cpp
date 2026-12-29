#include <cstring>
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Citizens_EventStream.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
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
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_Array.h"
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
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Buildings_EventStream.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Cache::City {

// Linux XP2 RVA 0x2710380
Citizens::Citizens(GameCore::Cache::City::Instance * pkParent)
    : m_pkParent(pkParent) {}

// Linux XP2 RVA 0x2710390
void Citizens::Initialize(const GameCore::City::Citizens * pkCityCitizens, bool) {
    Update(pkCityCitizens, false, false);
}

// Linux XP2 RVA 0x27103a0
void Citizens::Update(const GameCore::City::Citizens * pkCityCitizens, bool, bool bSyncCheck) {
    if (bSyncCheck) Check(pkCityCitizens, m_kValues);
    Fill(pkCityCitizens, m_kValues);
}

// Linux XP2 RVA 0x27103d0
void Citizens::Check(const GameCore::City::Citizens * pkCityCitizens, const GameCore::Cache::City::Citizens::Values &) {
    Values scratch;
    Fill(pkCityCitizens, scratch);
}

// Linux XP2 RVA 0x2710550
void Citizens::Update(const GameCore::Cache::CityCitizens::EventStream::Entry & kEntry, bool) {
    m_kValues.m_aiWorkingPlot = kEntry.m_kValues.m_aiWorkingPlot;
    m_kValues.m_aiForcedWorkingPlot = kEntry.m_kValues.m_aiForcedWorkingPlot;
    m_kValues.m_abFavoredYields = kEntry.m_kValues.m_abFavoredYields;
    m_kValues.m_abDisfavoredYields = kEntry.m_kValues.m_abDisfavoredYields;
}

// Linux XP2 RVA 0x2710650
bool Citizens::IsFavoredYield(GameCore::YieldTypes yield) const {
    const int index = static_cast<int>(yield);
    if (index < static_cast<int>(m_kValues.m_abFavoredYields.size())) return m_kValues.m_abFavoredYields[index];
    return false;
}

// Linux XP2 RVA 0x2710690
bool Citizens::IsDisfavoredYield(GameCore::YieldTypes yield) const {
    const int index = static_cast<int>(yield);
    if (index < static_cast<int>(m_kValues.m_abDisfavoredYields.size())) return m_kValues.m_abDisfavoredYields[index];
    return false;
}

// Linux XP2 RVA 0x2710420
void Citizens::Fill(const GameCore::City::Citizens* source, Values& values) {
    const uint working = source->m_aiWorkingPlot.size();
    const uint forced = source->m_aiForcedWorkingPlot.size();
    values.m_aiWorkingPlot.resize(working);
    values.m_aiForcedWorkingPlot.resize(forced);
    std::memcpy(values.m_aiWorkingPlot.data(), source->m_aiWorkingPlot.data(), working * sizeof(int));
    std::memcpy(values.m_aiForcedWorkingPlot.data(), source->m_aiForcedWorkingPlot.data(), forced * sizeof(int));

    const uint yields = source->m_favoredYields.size();
    values.m_abFavoredYields.resize(yields);
    values.m_abDisfavoredYields.resize(yields);
    std::memcpy(values.m_abFavoredYields.data(), source->m_favoredYields.data(), yields);
    std::memcpy(values.m_abDisfavoredYields.data(), source->m_disfavoredYields.data(), yields);
}

// Linux XP2 RVA 0x27105a0
bool Citizens::IsPlotWorked(const GameCore::PlotCoord & kPlot) const { return GetPlotWorkers(kPlot) > 0; }

// Linux XP2 RVA 0x27105b0
int Citizens::GetPlotWorkers(const GameCore::PlotCoord & kPlot) const {
    if (m_pkParent) return GetPlotIndexWorkers(Manager::GetCityIndexFromPlot(m_pkParent->GetComponentID(), kPlot));
    return 0;
}

// Linux XP2 RVA 0x2710600
int Citizens::GetPlotIndexWorkers(int iCityPlotIndex) const {
    if (iCityPlotIndex < 0 || iCityPlotIndex >= static_cast<int>(m_kValues.m_aiWorkingPlot.size())) return 0;
    return static_cast<int>(static_cast<unsigned>(m_kValues.m_aiWorkingPlot[iCityPlotIndex])
                            + m_kValues.m_aiForcedWorkingPlot[iCityPlotIndex]);
}

} // namespace GameCore::Cache::City
