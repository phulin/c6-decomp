#include "GameEffects/Collections/AllArtifactExtractions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/CollectionParameters.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "au/GameEffects/Collections/AllArtifactExtractions.cpp.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e040
const char* AllArtifactExtractions::GetTypeName() { return "COLLECTION_ALL_ARTIFACT_EXTRACTIONS"; }

// Linux XP2 RVA 0x233e050
void AllArtifactExtractions::GetTypeInfo(TypeInfo&) {}

// Linux XP2 RVA 0x233dfc0
// Linux XP2 RVA 0x233e020
AllArtifactExtractions::~AllArtifactExtractions() {
    m_OnExtraction.Unsubscribe();
}

// Linux XP2 RVA 0x233e060
bool AllArtifactExtractions::GetItems(ModifierObjectReferenceList& items) {
    return true;
}

// Linux XP2 RVA 0x233e070
bool AllArtifactExtractions::OnInitialize(const CollectionParameters& parameters) {
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnExtraction = signals.OnArtifactExtracted.Subscribe(
        // Linux XP2 RVA 0x23f9e40
        [this](GameCore::Unit::Instance*, GameCore::Map::Plot::Instance* plot, GameCore::GreatWorkTypes) {
            if (plot == nullptr) return;
            SimpleCollection::AddItem(MakeObject(plot->GetLocation(), GameCore::Context::Globals::GetGame()->GetCurrentGameTurn()));
        });
    return true;
}

} // namespace GameEffects::Collections

#include "GameEffects/IModifierCollectionFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/CollectionFactory.inl"
#include "GameEffects/Collections/AllArtifactExtractions.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>> autoregAllArtifactExtractions;
}
