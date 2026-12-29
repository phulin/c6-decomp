#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.parts/Allocator.inl"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllPlotYields.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.parts/CollectionFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllPlotYields>> autoregAllPlotYields;
}
