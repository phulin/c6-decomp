#include "GameEffects/Collections/CityPlotYields.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/PlotYields.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/CityPlotYields.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233f830
const char* CityPlotYields::GetTypeName() { return "COLLECTION_CITY_PLOT_YIELDS"; }

// Linux XP2 RVA 0x233f840
void CityPlotYields::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x233f7b0
// Linux XP2 RVA 0x233f810
CityPlotYields::~CityPlotYields() {
    m_OnPlotYieldsCollectionItemAddedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233f850
bool CityPlotYields::GetItems(ModifierObjectReferenceList& items) {
    if (!m_PlotYields) return true;
    const auto& collection = m_PlotYields->GetCollection();
    items.reserve(collection.size());
    for (const auto& object : collection)
        if (ObjectRelevant(object)) items.emplace_back(object);
    return true;
}

// Linux XP2 RVA 0x233f940
bool CityPlotYields::OnInitialize(const CollectionParameters& parameters) {
    m_PlotYields = nullptr;
    m_CityId.Reset();
    if (auto* city = GetOwner()->QueryInterface<ICityInterface>())
        m_CityId = city->GetCityComponentId();
    if (!m_CityId.IsValid()) return false;
    m_PlotYields = &parameters.GameEffects.GetPlotYields();
    m_OnPlotYieldsCollectionItemAddedEventHandle = m_PlotYields->GetCollectionItemAddedEvent().Subscribe(
        // Linux XP2 RVA 0x23faaf0
        [this](const ModifierObjectReference& object) {
            if (ObjectRelevant(object)) SimpleCollection::AddItem(object);
        });
    return true;
}

// Linux XP2 RVA 0x233f8f0
bool CityPlotYields::ObjectRelevant(const ModifierObjectReference& object) const {
    auto* subject = object->QueryInterface<ICityInterface>();
    if (subject) {
        if (m_CityId == subject->GetCityComponentId()) return true;
    }
    return false;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/CityPlotYields.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::CityPlotYields>> autoregCityPlotYields;
}
