#pragma once

#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Culture/Policies.hpp"

#include <iosfwd>

namespace GameCore::Game { struct GreatWork; }

namespace Simulation::Research::Stream {

// Additional definition hashes, in collection order. Civic, government and
// policy hashes live in GameCulture and policies::Rules.
using Hashes = std::span<const std::uint32_t>;
struct CultureCatalog {
    const GameCore::Game::Culture& game;
    const Policies::Rules& rules;
    Hashes tiers{}, buildings{}, districts{}, improvements{}, features{};
};

std::int32_t HashToIndex(const GameCore::Game::Culture&, std::uint32_t hash);
std::uint32_t IndexToHash(const GameCore::Game::Culture&, Simulation::Civics::CivicId);
std::ostream& WriteCivic(std::ostream&, const GameCore::Game::Culture&, Simulation::Civics::CivicId);
std::istream& ReadCivic(std::istream&, const GameCore::Game::Culture&, Simulation::Civics::CivicId&);
std::ostream& WriteCivicNode(std::ostream&, const GameCore::Game::Culture&, const GameCore::Game::CivicNode&);
std::istream& ReadCivicNode(std::istream&, const GameCore::Game::Culture&, GameCore::Game::CivicNode&);
std::ostream& WriteGreatWork(std::ostream&, Hashes, const GameCore::Game::GreatWork&);
std::istream& ReadGreatWork(std::istream&, Hashes, GameCore::Game::GreatWork&);
std::ostream& WriteCulture(std::ostream&, const GameCore::Game::Culture&, Hashes work_hashes = {});
std::istream& ReadCulture(std::istream&, GameCore::Game::Culture&, Hashes work_hashes = {});

std::ostream& WriteCivicQueue(std::ostream&, const GameCore::Game::Culture&, std::span<const Simulation::Civics::CivicId>);
std::istream& ReadCivicQueue(std::istream&, const GameCore::Game::Culture&, std::vector<Simulation::Civics::CivicId>&);
bool WriteCivicFlags(std::ostream&, const GameCore::Game::Culture&, const std::vector<bool>&);
bool ReadCivicFlags(std::istream&, const GameCore::Game::Culture&, std::vector<bool>&);
bool WriteCivicProgress(std::ostream&, const GameCore::Game::Culture&, const std::vector<std::int32_t>&);
bool ReadCivicProgress(std::istream&, const GameCore::Game::Culture&, std::vector<std::int32_t>&);

std::ostream& WriteSlot(std::ostream&, const Policies::Rules&, const Policies::Slot&);
std::istream& ReadSlot(std::istream&, const Policies::Rules&, Policies::Slot&);
bool WriteSlots(std::ostream&, const Policies::Rules&, std::span<const Policies::Slot>);
std::int32_t ReadSlots(std::istream&, const Policies::Rules&, std::span<Policies::Slot>);
std::ostream& WriteReplacement(std::ostream&, const Policies::SlotReplacement&);
std::istream& ReadReplacement(std::istream&, Policies::SlotReplacement&);
std::ostream& WriteSlotModifier(std::ostream&, const Policies::Rules&, const Policies::SlotModifier&);
std::istream& ReadSlotModifier(std::istream&, const Policies::Rules&, Policies::SlotModifier&);
std::ostream& WriteTourists(std::ostream&, const GameCore::Player::TouristCount&);
std::istream& ReadTourists(std::istream&, GameCore::Player::TouristCount&);
std::ostream& WriteLocation(std::ostream&, const GameCore::Player::TourismLocation&);
std::istream& ReadLocation(std::istream&, GameCore::Player::TourismLocation&);
std::ostream& WriteTrigger(std::ostream&, const CultureCatalog&, const GameCore::Player::CultureBombTrigger&);
std::istream& ReadTrigger(std::istream&, const CultureCatalog&, GameCore::Player::CultureBombTrigger&);
std::ostream& WriteUnlock(std::ostream&, const CultureCatalog&, const GameCore::Player::FeatureUnlock&);
std::istream& ReadUnlock(std::istream&, const CultureCatalog&, GameCore::Player::FeatureUnlock&);
std::ostream& WriteTourismFavor(std::ostream&, const GameCore::Player::TourismIntoFavor&);
std::istream& ReadTourismFavor(std::istream&, GameCore::Player::TourismIntoFavor&);
std::ostream& WriteTourismModifier(std::ostream&, const GameCore::Player::GreatWorkObjectTourismModifier&);
std::istream& ReadTourismModifier(std::istream&, GameCore::Player::GreatWorkObjectTourismModifier&);
std::ostream& WritePolicyFavor(std::ostream&, const Policies::Rules&, const GameCore::Player::PolicyFavor&);
std::istream& ReadPolicyFavor(std::istream&, const Policies::Rules&, GameCore::Player::PolicyFavor&);
std::ostream& WriteBuildingFavor(std::ostream&, Hashes, const GameCore::Player::BuildingFavor&);
std::istream& ReadBuildingFavor(std::istream&, Hashes, GameCore::Player::BuildingFavor&);

std::ostream& WritePlayerCulture(std::ostream&, const CultureCatalog&,
                                 const GameCore::Player::Culture&, const Policies::PlayerPolicies&);
std::istream& ReadPlayerCulture(std::istream&, const CultureCatalog&,
                                GameCore::Player::Culture&, Policies::PlayerPolicies&);
} // namespace Simulation::Research::Stream
