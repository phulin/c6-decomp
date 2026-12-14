#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include <charconv>

namespace Simulation::Detail {

// XP2 reserves 32 extra characters, then appends "%i" even for unsigned hashes.
inline AutoVariableString& append_enum(AutoVariableString& out, std::int32_t value) {
    out.reserve(out.size() + 32);
    char digits[12];
    const auto end = std::to_chars(digits, digits + sizeof digits, value).ptr;
    out.append(digits, end - digits);
    return out;
}

} // namespace Simulation::Detail

// Linux XP2 RVA 0x2ab1280
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::PromiseTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2ab12c0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GossipTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d556e0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55720
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::PlayerTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55760
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitAITypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d557a0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::MilitaryFormationTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d557e0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DirectionTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55820
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitActivityTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55860
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DomainTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d558a0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitAutomateTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d558e0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::EndTurnBlockingTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55920
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::EraTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55960
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatPersonClassTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d559a0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatPersonIndividualTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d559e0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GovernmentTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55a20
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GovernmentSlotTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55a60
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::CivicTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55aa0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::AgendaTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ae0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::BeliefTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55b20
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::BeliefYieldTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55b60
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DiplomaticVisibilityTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ba0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DiplomaticVisibilitySources& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55be0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ReligionTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55c20
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::TechTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55c60
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::MapSizeTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ca0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ContinentTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ce0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ImprovementTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55d20
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DistrictTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55d60
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::BuildingTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55da0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatWorkListIndex& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55de0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatWorkTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55e20
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::HandicapTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55e60
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ResourceTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ea0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GovernorTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55f20
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::CityTransferTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55f60
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::CommemorationTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55fa0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::LoyaltyLevels& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55fe0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::SecretSocietyTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56020
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::RandomEventTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56060
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::TerrainClassTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d560a0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ProjectTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d560e0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DeforestationTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56120
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DeforestationEffectTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56160
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::YieldTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d561a0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitPromotionClassTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d561e0
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::FreePowerSourceTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56220
inline AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitAbilityTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}
