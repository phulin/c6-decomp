#include "GameEffects/PlotYields.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/ModifierSystem.hpp"
#include "GameEffects/Objects/PlotYields.hpp"
#include "GameEffects/PlotYieldData.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

#include <algorithm>
#include <utility>

namespace GameEffects {

// Linux XP2 RVA 0x23f1790
PlotYields::PlotYields(GameEffects::Instance & gameEffects)
    : m_GameEffects(gameEffects),
      m_Counter(0),
      m_CollectionItemAddedEvent({}),
      m_ObjectHandles(),
      m_Objects() {}

// Linux XP2 RVA 0x23f1810
PlotYields::~PlotYields() = default;

// Linux XP2 RVA 0x23f1840
PlotYields::Handle PlotYields::AddPlotYields(
    const GameCore::Map::Plot::Instance * pPlot,
    const GameCore::City::Instance * pCity,
    GameCore::ImprovementTypes eImprovementOverride) {
    GameEffects::Memory::Allocator<GameEffects::Objects::PlotYields> allocator;
    GameEffects::ModifierObjectReference object = std::allocate_shared<GameEffects::Objects::PlotYields>(
        allocator, pPlot, pCity, eImprovementOverride);
    const Handle handle = ++m_Counter;
    object->SetInstanceId(handle);
    m_ObjectHandles.push_back(handle);
    m_Objects.push_back(object);
    m_CollectionItemAddedEvent.Dispatch(object);
    return handle;
}

// Linux XP2 RVA 0x23f1970
void PlotYields::RemovePlotYields(Handle handle) {
    const auto range = std::equal_range(m_ObjectHandles.begin(), m_ObjectHandles.end(), handle);
    if (range.first == range.second) return;

    const auto index = range.first - m_ObjectHandles.begin();
    auto object = m_Objects.at(index);
    m_ObjectHandles.erase(m_ObjectHandles.begin() + index);
    m_Objects.erase(m_Objects.begin() + index);
    m_GameEffects.GetModifierSystem().ObjectDestroyed(object);
}

// Linux XP2 RVA 0x2328850
void PlotYields::RemoveAllPlotYields() {
    GameEffects::ModifierObjectReferenceList objects(std::move(m_Objects));
    m_ObjectHandles.clear();
    m_Objects.clear();
    for (auto & object : objects)
        m_GameEffects.GetModifierSystem().ObjectDestroyed(object);
}

// Linux XP2 RVA 0x23f1b40
ModifierReferenceList PlotYields::GetModifiers(Handle handle) {
    const auto range = std::equal_range(m_ObjectHandles.begin(), m_ObjectHandles.end(), handle);
    if (range.first != range.second && *range.first == handle) {
        const auto index = range.first - m_ObjectHandles.begin();
        const auto & object = m_Objects[index];
        return m_GameEffects.GetModifierSystem().GetModifiersAffecting(object);
    }
    ModifierReferenceList empty;
    return empty;
}

// Linux XP2 RVA 0x23f1c20
const GameEffects::PlotYieldData * PlotYields::GetPlotYields(Handle handle) const {
    const auto range = std::equal_range(m_ObjectHandles.begin(), m_ObjectHandles.end(), handle);
    if (range.first == range.second) return nullptr;

    const auto index = static_cast<size_t>(range.first - m_ObjectHandles.begin());
    const auto & object = m_Objects[index];
    if (!object) return nullptr;
    const auto * plotYields = object->QueryInterface<GameEffects::IPlotYieldsInterface>();
    if (!plotYields) return nullptr;
    return &plotYields->GetPlotYields();
}

} // namespace GameEffects

// Linux XP2 RVA 0x233ec90
const GameEffects::ModifierObjectReferenceList & GameEffects::PlotYields::GetCollection() const { return m_Objects; }

// Linux XP2 RVA 0x233ed30
GameEffects::SignalWithObject & GameEffects::PlotYields::GetCollectionItemAddedEvent() { return m_CollectionItemAddedEvent; }
