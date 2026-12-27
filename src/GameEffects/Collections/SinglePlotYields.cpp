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
#include "au/GameEffects/Collections/SinglePlotYields.cpp.h"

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
        if (ObjectRelevant(object)) items.emplace_back(object);
    return true;
}

// Linux XP2 RVA 0x2342480
bool SinglePlotYields::OnInitialize(const CollectionParameters& parameters) {
    m_PlotYields = nullptr;
    m_PlotIndex = 0;
    if (auto* plot = GetOwner()->QueryInterface<IPlotInterface>())
        m_PlotIndex = plot->GetPlotIndex();
    if (m_PlotIndex >= 0) {
        parameters.GameEffects.GetSignals();
        m_PlotYields = &parameters.GameEffects.GetPlotYields();
        m_OnPlotYieldsCollectionItemAddedEventHandle = m_PlotYields->GetCollectionItemAddedEvent().Subscribe(
            // Linux XP2 RVA 0x23fc420
            [this](const ModifierObjectReference& object) {
                if (ObjectRelevant(object)) SimpleCollection::AddItem(object);
            });
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2342450
bool SinglePlotYields::ObjectRelevant(const ModifierObjectReference& object) const {
    auto* subject = object->QueryInterface<IPlotYieldsInterface>();
    if (subject && subject->GetPlotYields().GetPlotIndex() == m_PlotIndex) return true;
    return false;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/SinglePlotYields.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>> autoregSinglePlotYields;
}
