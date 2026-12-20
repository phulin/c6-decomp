#include "GameEffects/Collections/SinglePlotYields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlotInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/PlotYieldData.hpp"
#include "GameEffects/PlotYields.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x2342390
const char* SinglePlotYields::GetTypeName() { return "COLLECTION_SINGLE_PLOT_YIELDS"; }

// Linux XP2 RVA 0x23423a0
void SinglePlotYields::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x2342310
// Linux XP2 RVA 0x2342370
SinglePlotYields::~SinglePlotYields() {
    m_OnPlotYieldsCollectionItemAddedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23423b0
bool SinglePlotYields::GetItems(ModifierObjectReferenceList& items) {
    if (!m_PlotYields) return true;
    const auto& collection = m_PlotYields->GetCollection();
    items.reserve(collection.size());
    for (const auto& object : collection)
        if (ObjectRelevant(object)) items.push_back(object);
    return true;
}

// Linux XP2 RVA 0x2342480
bool SinglePlotYields::OnInitialize(const CollectionParameters& parameters) {
    m_PlotYields = nullptr;
    m_PlotIndex = 0;
    if (auto* plot = GetOwner()->QueryInterface<IPlotInterface>())
        m_PlotIndex = plot->GetPlotIndex();
    if (m_PlotIndex < 0) return false;
    parameters.GameEffects.GetSignals();
    m_PlotYields = &parameters.GameEffects.GetPlotYields();
    m_OnPlotYieldsCollectionItemAddedEventHandle = m_PlotYields->GetCollectionItemAddedEvent().Subscribe(
        // Linux XP2 RVA 0x23fc420
        [this](ModifierObjectReference& object) {
            if (ObjectRelevant(object)) AddItem(object);
        });
    return true;
}

// Linux XP2 RVA 0x2342450
bool SinglePlotYields::ObjectRelevant(const ModifierObjectReference& object) const {
    auto* subject = object->QueryInterface<IPlotYieldsInterface>();
    return subject && subject->GetPlotYields().GetPlotIndex() == m_PlotIndex;
}

} // namespace GameEffects::Collections
