#include "GameCore/AI/PlayerDistrictsAnalyzer.hpp"

#include "GameCore/AI/GameModifierAnalysis.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/Player/Districts/Production.hpp"
#include "GameCore/Player/Instance.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20bcb50
void PlayerDistrictsAnalyzer::Reset(GameModifierAnalysis& analysis) const {
    analysis.DistrictInstance = nullptr;
    if (analysis.Player) {
        analysis.CollectionIndex.IteratorIndex = 0;
    } else if (analysis.District != DistrictTypes{-1}) {
        analysis.CollectionIndex.IteratorIndex = 0;
        analysis.CollectionIndex.FoundItem = false;
    }
}

// Linux XP2 RVA 0x20bcb90
bool PlayerDistrictsAnalyzer::GetNext(GameModifierAnalysis& analysis) const {
    auto& index = analysis.CollectionIndex;
    if (!analysis.Player) {
        if (analysis.District == DistrictTypes{-1} || index.FoundItem) return false;
        index.FoundItem = true;
        return true;
    }

    const auto* districts = analysis.Player->GetDistricts();
    if (!districts) return false;
    const auto& list = districts->GetList();
    // The simulator stores the occupied slots in low-half ID order.
    while (index.IteratorIndex <= int(districts->peak_slot)) {
        const auto slot = unsigned(index.IteratorIndex++);
        analysis.DistrictInstance = nullptr;
        if (slot >= districts->slot_capacity) continue;
        const auto it = list.lower_bound(slot);
        if (it == list.end() || (it->first & 0xffffu) != slot || !it->second) continue;
        analysis.DistrictInstance = it->second->native;
        if (analysis.DistrictInstance) return true;
    }
    return false;
}

// Linux XP2 RVA 0x20bcc50
void PlayerDistrictsAnalyzer::ClearCollection(GameModifierAnalysis& analysis) const {
    analysis.DistrictInstance = nullptr;
}

} // namespace GameCore::AI
