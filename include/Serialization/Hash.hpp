#pragma once

#include "Serialization/MessageStream.hpp"
#include "XP2/Types.hpp"

#include <cstdint>

namespace Serialization {

// Linux XP2 template Serialization.HashToIndex
template<class Collection>
[[nodiscard]] std::int32_t HashToIndex(std::uint32_t hash, const Collection& definitions) {
    const auto row = definitions.Find(hash);
    return row ? static_cast<std::int32_t>(row->GetCollectionIndex()) : -1;
}

// Linux XP2 template Serialization.IndexToHash
template<class Collection>
[[nodiscard]] std::uint32_t IndexToHash(std::uint32_t index, const Collection& definitions) {
    if (index < definitions.GetCount()) return definitions.At(index)->GetTypeHash();
    // Some callers already hold a hash. Preserve it only if the catalog resolves it.
    return definitions.Find(index) ? index : UINT32_MAX;
}

// Linux XP2 template Serialization.WriteIndexToHash
template<class Collection>
void WriteIndexToHash(std::ostream& out, std::uint32_t index, const Collection& definitions) {
    Simulation::MessageStream::Write(out, IndexToHash(index, definitions));
}

// Linux XP2 template Serialization.ReadHashToIndex
template<class Collection>
[[nodiscard]] std::int32_t ReadHashToIndex(std::istream& in, const Collection& definitions) {
    std::uint32_t hash;
    Simulation::MessageStream::Read(in, hash);
    return HashToIndex(hash, definitions);
}

// Linux XP2 template Serialization.ReadHashToIndexVersioned
template<class Collection>
[[nodiscard]] std::int32_t ReadHashToIndexVersioned(std::istream& in, const Collection& definitions,
                                                    std::int32_t version, std::int32_t&& required,
                                                    std::int32_t&& fallback) {
    if (version < required) return fallback;
    std::uint32_t hash;
    Simulation::MessageStream::Read(in, hash);
    return HashToIndex(hash, definitions);
}

// Typed definition fields resolve the current GameCore repository.
OStream& operator<<(OStream&, const GameCore::EmergencyTypes&);
IStream& operator>>(IStream&, GameCore::EmergencyTypes&);
OStream& operator<<(OStream&, const GameCore::CommemorationTypes&);
IStream& operator>>(IStream&, GameCore::CommemorationTypes&);
OStream& operator<<(OStream&, const GameCore::LoyaltyLevels&);
IStream& operator>>(IStream&, GameCore::LoyaltyLevels&);
OStream& operator<<(OStream&, const GameCore::SecretSocietyTypes&);
IStream& operator>>(IStream&, GameCore::SecretSocietyTypes&);
OStream& operator<<(OStream&, const GameCore::CoastalLowlandTypes&);
IStream& operator>>(IStream&, GameCore::CoastalLowlandTypes&);
OStream& operator<<(OStream&, const GameCore::NamedDesertTypes&);
IStream& operator>>(IStream&, GameCore::NamedDesertTypes&);
OStream& operator<<(OStream&, const GameCore::NamedMountainTypes&);
IStream& operator>>(IStream&, GameCore::NamedMountainTypes&);
OStream& operator<<(OStream&, const GameCore::NamedRiverTypes&);
IStream& operator>>(IStream&, GameCore::NamedRiverTypes&);
OStream& operator<<(OStream&, const GameCore::NamedVolcanoTypes&);
IStream& operator>>(IStream&, GameCore::NamedVolcanoTypes&);
OStream& operator<<(OStream&, const GameCore::RandomEventTypes&);
IStream& operator>>(IStream&, GameCore::RandomEventTypes&);
OStream& operator<<(OStream&, const GameCore::DiscussionTypes&);
IStream& operator>>(IStream&, GameCore::DiscussionTypes&);
OStream& operator<<(OStream&, const GameCore::RockBandResultTypes&);
IStream& operator>>(IStream&, GameCore::RockBandResultTypes&);
OStream& operator<<(OStream&, const GameCore::DeforestationTypes&);
IStream& operator>>(IStream&, GameCore::DeforestationTypes&);
OStream& operator<<(OStream&, const GameCore::DeforestationEffectTypes&);
IStream& operator>>(IStream&, GameCore::DeforestationEffectTypes&);
OStream& operator<<(OStream&, const GameCore::MinorCivBonusTypes&);
IStream& operator>>(IStream&, GameCore::MinorCivBonusTypes&);
OStream& operator<<(OStream&, const GameCore::BuildingTypes&);
IStream& operator>>(IStream&, GameCore::BuildingTypes&);
OStream& operator<<(OStream&, const GameCore::UnitTypes&);
IStream& operator>>(IStream&, GameCore::UnitTypes&);
OStream& operator<<(OStream&, const GameCore::DistrictTypes&);
IStream& operator>>(IStream&, GameCore::DistrictTypes&);
OStream& operator<<(OStream&, const GameCore::ProjectTypes&);
IStream& operator>>(IStream&, GameCore::ProjectTypes&);
OStream& operator<<(OStream&, const GameCore::AgendaTypes&);
IStream& operator>>(IStream&, GameCore::AgendaTypes&);
OStream& operator<<(OStream&, const GameCore::GovernmentTypes&);
IStream& operator>>(IStream&, GameCore::GovernmentTypes&);
OStream& operator<<(OStream&, const GameCore::PolicyTypes&);
IStream& operator>>(IStream&, GameCore::PolicyTypes&);
OStream& operator<<(OStream&, const GameCore::UnitAbilityTypes&);
IStream& operator>>(IStream&, GameCore::UnitAbilityTypes&);
OStream& operator<<(OStream&, const GameCore::GreatWorkTypes&);
IStream& operator>>(IStream&, GameCore::GreatWorkTypes&);
OStream& operator<<(OStream&, const GameCore::QuestTypes&);
IStream& operator>>(IStream&, GameCore::QuestTypes&);
OStream& operator<<(OStream&, const GameCore::WMDTypes&);
IStream& operator>>(IStream&, GameCore::WMDTypes&);
OStream& operator<<(OStream&, const GameCore::AI::DiplomaticActions&);
IStream& operator>>(IStream&, GameCore::AI::DiplomaticActions&);
OStream& operator<<(OStream&, const GameCore::HappinessTypes&);
IStream& operator>>(IStream&, GameCore::HappinessTypes&);
OStream& operator<<(OStream&, const GameCore::UnitOperationTypes&);
IStream& operator>>(IStream&, GameCore::UnitOperationTypes&);
OStream& operator<<(OStream&, const GameCore::DiplomaticVisibilitySources&);
IStream& operator>>(IStream&, GameCore::DiplomaticVisibilitySources&);
OStream& operator<<(OStream&, const GameCore::CivilizationTypes&);
IStream& operator>>(IStream&, GameCore::CivilizationTypes&);
OStream& operator<<(OStream&, const GameCore::UnitPromotionClassTypes&);
IStream& operator>>(IStream&, GameCore::UnitPromotionClassTypes&);

} // namespace Serialization
