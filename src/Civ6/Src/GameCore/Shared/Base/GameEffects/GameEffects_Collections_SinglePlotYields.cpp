#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_SinglePlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::SinglePlotYields>> autoregSinglePlotYields;
}
