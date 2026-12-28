#include "GameCore/Map/Plot/Instance.hpp"
#include "Serialization/FieldStreams.inl"
#include "GameCore/Map/FeatureLayoutCache.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Map/FeaturePlots.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Cache/Map/Instance.hpp"
#include "GameCore/Cache/Map/Plot/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/TerrainClass.hpp"
#include "GameCore/Map/CityContainer.hpp"
#include "GameCore/Map/FeatureLayout.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Pathfinder/Instance.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "au/GameCore/Map/FeaturePlots.cpp.h"

namespace GameCore::Map {


} // namespace GameCore::Map

namespace GameCore::Map {

static FeatureLayoutCache ms_kFeatureLayoutCache;
static const int CurrentVersion_GameCore_Map_FeaturePlots = 1;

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
    out << CurrentVersion_GameCore_Map_FeaturePlots;
    out << ms_kFeatureLayoutCache;
}

// Linux XP2 RVA 0x2a42810
void FeaturePlots::Read(Serialization::IStream& in) {
    int version;
    in >> version;
    in >> ms_kFeatureLayoutCache;
}

} // namespace GameCore::Map

namespace GameCore::Map {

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

}

namespace GameCore::Map {

FeaturePlots::~FeaturePlots() = default;

} // namespace GameCore::Map
