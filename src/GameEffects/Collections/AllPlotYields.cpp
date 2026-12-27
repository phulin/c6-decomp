#include "GameEffects/Memory/Allocator.inl"
#include "GameEffects/Collections/AllPlotYields.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/IGameInterface.hpp"
#include "GameEffects/IPlotYieldsInterface.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/PlotYields.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllPlotYields.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233ec20
const char* AllPlotYields::GetTypeName() { return "COLLECTION_ALL_PLOT_YIELDS"; }

// Linux XP2 RVA 0x233ec30
void AllPlotYields::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AllPlotYields");
    info.Description("A collection of all plot yield objects.");
    info.ContextInterface<GameEffects::IGameInterface>();
    info.SubjectInterface<GameEffects::IPlotYieldsInterface>();
}

// Linux XP2 RVA 0x233eba0
// Linux XP2 RVA 0x233ec00
AllPlotYields::~AllPlotYields() {
    m_OnPlotYieldsCollectionItemAddedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x233ec60
bool AllPlotYields::GetItems(ModifierObjectReferenceList& items) {
    if (m_PlotYields) items = m_PlotYields->GetCollection();
    return true;
}

// Linux XP2 RVA 0x233eca0
bool AllPlotYields::OnInitialize(const CollectionParameters& parameters) {
    m_PlotYields = &parameters.GameEffects.GetPlotYields();
    m_OnPlotYieldsCollectionItemAddedEventHandle = m_PlotYields->GetCollectionItemAddedEvent().Subscribe(
        // Linux XP2 RVA 0x23fa460
        [this](const ModifierObjectReference& object) {
            SimpleCollection::AddItem(object);
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllPlotYields.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>> autoregAllPlotYields;
}
