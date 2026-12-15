#include "AutoVariableEnums.hpp"

namespace Simulation::Detail {

AutoVariableString& append_enum(AutoVariableString& out, std::int32_t value) {
    out.reserve(out.size() + 32);
    char digits[12];
    const auto end = std::to_chars(digits, digits + sizeof digits, value).ptr;
    out.append(digits, end - digits);
    return out;
}

} // namespace Simulation::Detail

// Linux XP2 RVA 0x2ab1280
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::PromiseTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2ab12c0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GossipTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d556e0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55720
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::PlayerTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55760
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitAITypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d557a0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::MilitaryFormationTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d557e0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DirectionTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55820
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitActivityTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55860
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DomainTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d558a0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitAutomateTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d558e0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::EndTurnBlockingTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55920
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::EraTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55960
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatPersonClassTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d559a0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatPersonIndividualTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d559e0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GovernmentTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55a20
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GovernmentSlotTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55a60
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::CivicTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55aa0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::AgendaTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ae0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::BeliefTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55b20
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::BeliefYieldTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55b60
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DiplomaticVisibilityTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ba0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DiplomaticVisibilitySources& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55be0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ReligionTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55c20
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::TechTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55c60
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::MapSizeTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ca0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ContinentTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ce0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ImprovementTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55d20
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DistrictTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55d60
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::BuildingTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55da0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatWorkListIndex& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55de0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GreatWorkTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55e20
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::HandicapTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55e60
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ResourceTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55ea0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::GovernorTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55f20
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::CityTransferTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55f60
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::CommemorationTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55fa0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::LoyaltyLevels& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d55fe0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::SecretSocietyTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56020
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::RandomEventTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56060
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::TerrainClassTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d560a0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::ProjectTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d560e0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DeforestationTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56120
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::DeforestationEffectTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56160
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::YieldTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d561a0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitPromotionClassTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d561e0
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::FreePowerSourceTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d56220
AutoVariableString& operator<<(AutoVariableString& out, const GameCore::UnitAbilityTypes& value) {
    return Simulation::Detail::append_enum(out, static_cast<std::int32_t>(value));
}
