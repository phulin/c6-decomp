#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <charconv>

namespace Simulation::Detail {

// XP2 reserves 32 extra characters, then appends "%i" even for unsigned hashes.
AutoVariableString& append_enum(AutoVariableString& out, std::int32_t value);
} // namespace Simulation::Detail

AutoVariableString& operator<<(AutoVariableString& out, const GameCore::PromiseTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GossipTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::PlayerTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitAITypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::MilitaryFormationTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DirectionTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitActivityTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DomainTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitAutomateTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::EndTurnBlockingTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::EraTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatPersonClassTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatPersonIndividualTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GovernmentTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GovernmentSlotTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::CivicTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::AgendaTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::BeliefTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::BeliefYieldTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DiplomaticVisibilityTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DiplomaticVisibilitySources& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ReligionTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::TechTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::MapSizeTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ContinentTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ImprovementTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DistrictTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::BuildingTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatWorkListIndex& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatWorkTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::HandicapTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ResourceTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GovernorTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::CityTransferTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::CommemorationTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::LoyaltyLevels& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::SecretSocietyTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::RandomEventTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::TerrainClassTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ProjectTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DeforestationTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DeforestationEffectTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::YieldTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitPromotionClassTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::FreePowerSourceTypes& value);
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitAbilityTypes& value);
