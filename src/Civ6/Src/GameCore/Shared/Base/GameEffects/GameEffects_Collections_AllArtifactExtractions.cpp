#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Collections_AllArtifactExtractions.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_CollectionFactory.h"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233dfc0
// Linux XP2 RVA 0x233e020
AllArtifactExtractions::~AllArtifactExtractions() {
    m_OnExtraction.Unsubscribe();
}

// Linux XP2 RVA 0x233e040
const char* AllArtifactExtractions::GetTypeName() { return "COLLECTION_ALL_ARTIFACT_EXTRACTIONS"; }

// Linux XP2 RVA 0x233e050
void AllArtifactExtractions::GetTypeInfo(TypeInfo&) {}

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

namespace {

GameEffects::AutoRegister<GameEffects::IModifierCollectionFactory, GameEffects::Factories::CollectionFactory<GameEffects::Collections::AllArtifactExtractions>> autoregAllArtifactExtractions;

} // namespace
