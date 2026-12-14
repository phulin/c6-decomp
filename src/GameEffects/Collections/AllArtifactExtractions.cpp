#include "GameEffects/Collections/AllArtifactExtractions.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/modifiers/events/objects/artifact_extraction.hpp"

namespace GameEffects::Collections {

// Linux XP2 RVA 0x233e040
const char* AllArtifactExtractions::GetTypeName() { return "COLLECTION_ALL_ARTIFACT_EXTRACTIONS"; }

// Linux XP2 RVA 0x233e050
void AllArtifactExtractions::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x233e060
bool AllArtifactExtractions::GetItems(c6::modifiers::Objects&) {
    return true;
}

// Linux XP2 RVA 0x2457270
AllArtifactExtractions::AllArtifactExtractions(c6::modifiers::events::PlotEvents& data)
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
        [this](const auto*, const c6::Map::Plot* plot, int) {
            if (plot) AddItem(c6::modifiers::events::MakeObject(
                data_.objects, plot->location, data_.Grants().game.GetCurrentGameTurn()));
        });
    return true;
}

} // namespace GameEffects::Collections
