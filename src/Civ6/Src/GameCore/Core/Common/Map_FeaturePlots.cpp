#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.parts/FeatureLayoutCache.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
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
#include "au/GameCore/Map/FeaturePlots.cpp.h"
#include "au/GameCore/Map/FeatureLayout.cpp.h"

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

} // namespace GameCore::Map
