#include "GameCore/Game/StartingGrants.hpp"
#include "GameEffects/Collections/AllArtifactExtractions.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameEffects/Objects/ArtifactExtraction.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e040
const char* AllArtifactExtractions::GetTypeName() { return "COLLECTION_ALL_ARTIFACT_EXTRACTIONS"; }

// Linux XP2 RVA 0x233e050
void AllArtifactExtractions::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x233e060
bool AllArtifactExtractions::GetItems(Simulation::Modifiers::Objects&) {
    return true;
}

// Linux XP2 RVA 0x2457270
AllArtifactExtractions::AllArtifactExtractions(Simulation::Modifiers::Events::PlotEvents& data)
    : data_(data) {}

// Linux XP2 RVA 0x233dfc0
// Linux XP2 RVA 0x233e020
AllArtifactExtractions::~AllArtifactExtractions() {
    if (m_OnExtraction) m_OnExtraction();
}

// Linux XP2 RVA 0x233e070
bool AllArtifactExtractions::OnInitialize() {
    if (m_OnExtraction) m_OnExtraction();
    m_OnExtraction = data_.Grants().game.GetSignals().artifact_extracted.Subscribe(
        // Linux XP2 RVA 0x23f9e40
        [this](const auto*, const GameCore::Map::IInstance::Plot* plot, int) {
            if (plot) AddItem(Simulation::Modifiers::Events::MakeObject(
                data_.objects, plot->location, data_.Grants().game.GetCurrentGameTurn()));
        });
    return true;
}

} // namespace GameEffects::Collections
