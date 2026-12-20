#include "GameCore/AI/GreatWorkComboInfo.hpp"
#include "GreatWorkScores.hpp"
#include <algorithm>

namespace GameCore::AI {

// Linux XP2 RVA 0x20543e0
GreatWorkComboInfo::GreatWorkComboInfo(GreatWorkListIndex gwIndex, int index, int building,
        unsigned slot, const Player::Instance* player)
    : Index(index), Building(building), OriginalSlot(slot) {
    const auto& work = civicRules(*player).works->works.at(unsigned(gwIndex));
    const auto& def = *Definitions::GetGreatWorkDefinitions().At(work.type);
    GreatWorkListIndices.push_back(gwIndex);
    ObjectTypes.push_back(GreatWorkObjectTypes(def.GetGreatWorkObjectReference()->GetCollectionIndex()));
    const auto* creator = def.GetGreatPersonReference();
    const auto* era = def.GetEraReference();
    Creators.push_back(GreatPersonIndividualTypes(creator ? int(creator->GetCollectionIndex()) : -1));
    Eras.push_back(EraTypes(era ? int(era->GetCollectionIndex()) : -1));
    Civilizations.push_back(PlayerTypes(work.player));
    ThemedByCreator = int(Creators[0]) != -1;
    ThemedByEra = int(Eras[0]) != -1;
    GreatWorkScores::addYields(BaseYieldScore, def, player);
    BaseTourismScore = GreatWorkScores::tourism(def.GetTourism(), player);
}

// Linux XP2 RVA 0x2054730
bool GreatWorkComboInfo::CanCombine(const GreatWorkComboInfo& other) const {
    if (GreatWorkListIndices.empty() || other.GreatWorkListIndices.empty()) return true;
    const auto known = [](const auto& rows) {
        return std::ranges::none_of(rows, [](auto id) { return int(id) == -1; });
    };
    return (known(Creators) && known(other.Creators)) || (known(Eras) && known(other.Eras)) ||
           ObjectTypes[0] == other.ObjectTypes[0];
}

// Linux XP2 RVA 0x20548a0
GreatWorkComboInfo GreatWorkComboInfo::operator+(const GreatWorkComboInfo& rhs) const {
    auto result = *this;
    if (!CanCombine(rhs)) {
        result.BaseTourismScore = result.BaseYieldScore = 0;
        return result;
    }
    result.Index = -1;
    result.GreatWorkListIndices.push_back(rhs.GreatWorkListIndices.begin(), rhs.GreatWorkListIndices.size());
    result.ObjectTypes.push_back(rhs.ObjectTypes.begin(), rhs.ObjectTypes.size());
    result.Creators.push_back(rhs.Creators.begin(), rhs.Creators.size());
    result.Eras.push_back(rhs.Eras.begin(), rhs.Eras.size());
    result.Civilizations.push_back(rhs.Civilizations.begin(), rhs.Civilizations.size());
    if (Building != rhs.Building) result.Building = -1;
    result.OriginalSlot = -1;
    const auto uniform = [](const auto& rows) {
        return std::ranges::all_of(rows, [&](auto value) { return value == rows[0]; });
    };
    const auto missing = [](const auto& rows) {
        return std::ranges::all_of(rows, [](auto value) { return int(value) == -1; });
    };
    // XP2 counts every occurrence of a duplicate, including its first occurrence.
    const auto duplicates = [](const auto& rows) {
        return std::ranges::count_if(rows, [&](auto value) {
            return int(value) != -1 && std::ranges::count(rows, value) != 1;
        });
    };
    result.DuplicateCreators = missing(result.Eras) ? duplicates(result.Creators) : 0;
    result.ThemedByCreator = ThemedByCreator && rhs.ThemedByCreator && uniform(result.ObjectTypes) && !result.DuplicateCreators;
    result.DuplicateEras = missing(result.Creators) ? duplicates(result.Civilizations) : 0;
    result.ThemedByEra = ThemedByEra && rhs.ThemedByEra && uniform(result.Eras) && !result.DuplicateEras;
    result.WorkingScore += rhs.WorkingScore;
    return result;
}

} // namespace GameCore::AI
