#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class FeatureLayout; }

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

namespace GameCore::Map {

using FeatureLayoutCache = RecycledIDContainer<GameCore::Map::FeatureLayout, 8, 16>;

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/Serialization/Functions.hpp"

namespace GameCore::Map {

static FeatureLayoutCache ms_kFeatureLayoutCache;
static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2a428c0
FeaturePlots::FeaturePlots(Map::Instance* parent) : m_bInitialized(false), m_pkParent(parent) {
    ms_kFeatureLayoutCache.Reserve(16);
}

// Linux XP2 RVA 0x2a42aa0
const FeatureLayout* FeaturePlots::GetLayout(uint index) {
    return ms_kFeatureLayoutCache.GetAtIndex(index);
}

// Linux XP2 RVA 0x2a42970
const FeatureLayout* FeaturePlots::GetLayout(int x, int y) const {
    const auto* plot = m_pkParent->GetPlot(x, y);
    if (plot && plot->GetFeatureLayoutIndex())
        return ms_kFeatureLayoutCache.GetAtIndex(plot->GetFeatureLayoutIndex());
    return nullptr;
}

// Linux XP2 RVA 0x2a42ab0
FeatureLayout* FeaturePlots::EditLayout(uint index) {
    return ms_kFeatureLayoutCache.GetAtIndex(index);
}

// Linux XP2 RVA 0x2a42ac0
uint FeaturePlots::AllocateLayout() {
    FeatureLayout* layout;
    return ms_kFeatureLayoutCache.Add(&layout) & 0xffffu;
}

// Linux XP2 RVA 0x2a42a60
void FeaturePlots::DeallocateLayout(uint index) {
    if (!index) return;
    if (auto* layout = ms_kFeatureLayoutCache.GetAtIndex(index)) {
        layout->Clear();
        ms_kFeatureLayoutCache.Remove(index);
    }
}

// Linux XP2 RVA 0x2a428f0
bool FeaturePlots::Initialize() {
    if (!m_bInitialized) {
        ms_kFeatureLayoutCache.Clear();
        ms_kFeatureLayoutCache.AddAt(EMPTY_FEATURE_LAYOUT);
        m_bInitialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2a42930
void FeaturePlots::Uninitialize() {
    if (!m_bInitialized) return;
    m_bInitialized = false;
    ms_kFeatureLayoutCache.Clear();
}

// Linux XP2 RVA 0x2a42950
const GameCore::Map::FeatureLayout * FeaturePlots::GetLayoutIndex(uint uiIndex) const {
    return uiIndex ? ms_kFeatureLayoutCache.GetAtIndex(uiIndex) : nullptr;
}

// Linux XP2 RVA 0x2a427c0
void FeaturePlots::Write(Serialization::OStream& out) const {
    out << CurrentVersion;
    out << ms_kFeatureLayoutCache;
}

// Linux XP2 RVA 0x2a42810
void FeaturePlots::Read(Serialization::IStream& in) {
    int version;
    in >> version;
    in >> ms_kFeatureLayoutCache;
}

// Linux XP2 RVA 0x2a429b0
void FeaturePlots::Clear(int x, int y) {
    const auto* plot = m_pkParent->GetPlot(x, y);
    if (!plot) return;
    const auto index = plot->GetFeatureLayoutIndex();
    if (!index) return;
    const auto& plots = ms_kFeatureLayoutCache.GetAtIndex(index)->GetPlots();
    auto& map = EditInstance();
    for (auto it = plots.begin(); it != plots.end(); ++it)
        if (auto* part = map.EditPlot(*it))
            part->SetFeatureLayoutIndex(EMPTY_FEATURE_LAYOUT);
    DeallocateLayout(index);
}

} // namespace GameCore::Map

namespace Serialization {

// Linux XP2 RVA 0x2a427a0
OStream& operator<<(OStream& stream, const GameCore::Map::FeaturePlots& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2a427f0
IStream& operator>>(IStream& stream, GameCore::Map::FeaturePlots& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::Map {

FeaturePlots::~FeaturePlots() = default;

// Linux XP2 RVA 0x2a42840
void FeatureLayout::Add(uint uiPlotIndex) {
    m_uiLowestPlot = static_cast<std::uint16_t>(uiPlotIndex);
    if (m_kPlots.size() != 0) {
        auto plot = m_kPlots.begin();
        while (plot != m_kPlots.end()) {
            const auto & prior = *plot;
            if (prior < m_uiLowestPlot) m_uiLowestPlot = prior;
            ++plot;
        }
    }
    m_kPlots.push_back(static_cast<std::uint16_t>(uiPlotIndex));
}

// Linux XP2 RVA 0x2a428b0
void FeatureLayout::Clear() { m_kPlots.clear(); }

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"

namespace Serialization {

OStream& operator<<(OStream& stream, const GameCore::Map::FeatureLayout& value) {
    stream << value.m_uiLowestPlot;
    stream << value.m_kPlots;
    return stream;
}

IStream& operator>>(IStream& stream, GameCore::Map::FeatureLayout& value) {
    stream >> value.m_uiLowestPlot;
    stream >> value.m_kPlots;
    return stream;
}

} // namespace Serialization
