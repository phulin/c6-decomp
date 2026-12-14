#pragma once

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Culture/Policies.hpp"

#include <iosfwd>

namespace c6::relics { struct GreatWork; }

namespace c6::research::stream {

// Additional definition hashes, in collection order. Civic, government and
// policy hashes live in GameCulture and policies::Rules.
using Hashes = std::span<const std::uint32_t>;
struct CultureCatalog {
    const civics::GameCulture& game;
    const policies::Rules& rules;
    Hashes tiers{}, buildings{}, districts{}, improvements{}, features{};
};

std::int32_t HashToIndex(const civics::GameCulture&, std::uint32_t hash);
std::uint32_t IndexToHash(const civics::GameCulture&, civics::CivicId);
std::ostream& WriteCivic(std::ostream&, const civics::GameCulture&, civics::CivicId);
std::istream& ReadCivic(std::istream&, const civics::GameCulture&, civics::CivicId&);
std::ostream& WriteCivicNode(std::ostream&, const civics::GameCulture&, const civics::CivicNode&);
std::istream& ReadCivicNode(std::istream&, const civics::GameCulture&, civics::CivicNode&);
std::ostream& WriteGreatWork(std::ostream&, Hashes, const relics::GreatWork&);
std::istream& ReadGreatWork(std::istream&, Hashes, relics::GreatWork&);
std::ostream& WriteCulture(std::ostream&, const civics::GameCulture&, Hashes work_hashes = {});
std::istream& ReadCulture(std::istream&, civics::GameCulture&, Hashes work_hashes = {});

std::ostream& WriteCivicQueue(std::ostream&, const civics::GameCulture&, std::span<const civics::CivicId>);
std::istream& ReadCivicQueue(std::istream&, const civics::GameCulture&, std::vector<civics::CivicId>&);
bool WriteCivicFlags(std::ostream&, const civics::GameCulture&, const std::vector<bool>&);
bool ReadCivicFlags(std::istream&, const civics::GameCulture&, std::vector<bool>&);
bool WriteCivicProgress(std::ostream&, const civics::GameCulture&, const std::vector<std::int32_t>&);
bool ReadCivicProgress(std::istream&, const civics::GameCulture&, std::vector<std::int32_t>&);

using Pair = std::pair<std::int32_t, std::int32_t>;
std::ostream& WriteSlot(std::ostream&, const policies::Rules&, const policies::Slot&);
std::istream& ReadSlot(std::istream&, const policies::Rules&, policies::Slot&);
bool WriteSlots(std::ostream&, const policies::Rules&, std::span<const policies::Slot>);
std::int32_t ReadSlots(std::istream&, const policies::Rules&, std::span<policies::Slot>);
std::ostream& WriteReplacement(std::ostream&, const policies::SlotReplacement&);
std::istream& ReadReplacement(std::istream&, policies::SlotReplacement&);
std::ostream& WriteSlotModifier(std::ostream&, const policies::Rules&, const policies::SlotModifier&);
std::istream& ReadSlotModifier(std::istream&, const policies::Rules&, policies::SlotModifier&);
std::ostream& WriteTourists(std::ostream&, const Pair&);
std::istream& ReadTourists(std::istream&, Pair&);
std::ostream& WriteLocation(std::ostream&, const civics::TourismLocation&);
std::istream& ReadLocation(std::istream&, civics::TourismLocation&);
std::ostream& WriteTrigger(std::ostream&, const CultureCatalog&, const civics::CultureBombTrigger&);
std::istream& ReadTrigger(std::istream&, const CultureCatalog&, civics::CultureBombTrigger&);
std::ostream& WriteUnlock(std::ostream&, const CultureCatalog&, const Pair&);
std::istream& ReadUnlock(std::istream&, const CultureCatalog&, Pair&);
std::ostream& WriteTourismFavor(std::ostream&, const Pair&);
std::istream& ReadTourismFavor(std::istream&, Pair&);
std::ostream& WriteTourismModifier(std::ostream&, const civics::GreatWorkObjectTourismModifier&);
std::istream& ReadTourismModifier(std::istream&, civics::GreatWorkObjectTourismModifier&);
std::ostream& WritePolicyFavor(std::ostream&, const policies::Rules&, const Pair&);
std::istream& ReadPolicyFavor(std::istream&, const policies::Rules&, Pair&);
std::ostream& WriteBuildingFavor(std::ostream&, Hashes, const Pair&);
std::istream& ReadBuildingFavor(std::istream&, Hashes, Pair&);

std::ostream& WritePlayerCulture(std::ostream&, const CultureCatalog&,
                                 const civics::PlayerCulture&, const policies::PlayerPolicies&);
std::istream& ReadPlayerCulture(std::istream&, const CultureCatalog&,
                                civics::PlayerCulture&, policies::PlayerPolicies&);
} // namespace c6::research::stream
