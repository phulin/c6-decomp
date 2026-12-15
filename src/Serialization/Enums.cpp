#include "Serialization/Enums.hpp"

namespace Serialization {

// Linux XP2 RVA 0x2bf6d20
std::ostream& operator<<(std::ostream& out, const GameCore::IdentityConversionOutcome& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2bf6d50
std::istream& operator>>(std::istream& in, GameCore::IdentityConversionOutcome& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2bf6d80
std::ostream& operator<<(std::ostream& out, const GameCore::MomentTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::uint32_t>(value));
}

// Linux XP2 RVA 0x2bf6db0
std::istream& operator>>(std::istream& in, GameCore::MomentTypes& value) {
    return ReadEnum<std::uint32_t>(in, value);
}

// Linux XP2 RVA 0x2bf6de0
std::ostream& operator<<(std::ostream& out, const GameCore::MomentDataTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::uint32_t>(value));
}

// Linux XP2 RVA 0x2bf6e10
std::istream& operator>>(std::istream& in, GameCore::MomentDataTypes& value) {
    return ReadEnum<std::uint32_t>(in, value);
}

// Linux XP2 RVA 0x2c9ac00
std::ostream& operator<<(std::ostream& out, const GameCore::GovernmentSlotTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2c9ac30
std::istream& operator>>(std::istream& in, GameCore::GovernmentSlotTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2c9b040
std::ostream& operator<<(std::ostream& out, const GameCore::DiplomaticVisibilityTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2c9b070
std::istream& operator>>(std::istream& in, GameCore::DiplomaticVisibilityTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2c9b0a0
std::ostream& operator<<(std::ostream& out, const GameCore::DiplomaticSourceTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2c9b0d0
std::istream& operator>>(std::istream& in, GameCore::DiplomaticSourceTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d2d580
std::ostream& operator<<(std::ostream& out, const GameCore::Notifications::Types& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d2d5b0
std::istream& operator>>(std::istream& in, GameCore::Notifications::Types& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d2d5e0
std::ostream& operator<<(std::ostream& out, const GameCore::Notifications::Severity::Types& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d2d610
std::istream& operator>>(std::istream& in, GameCore::Notifications::Severity::Types& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d4f270
std::ostream& operator<<(std::ostream& out, const GameCore::DomainTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d4f2a0
std::istream& operator>>(std::istream& in, GameCore::DomainTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d4fab0
std::ostream& operator<<(std::ostream& out, const GameCore::PlunderTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d4fae0
std::istream& operator>>(std::istream& in, GameCore::PlunderTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d4fc30
std::ostream& operator<<(std::ostream& out, const GameCore::UnitAITypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d4fc60
std::istream& operator>>(std::istream& in, GameCore::UnitAITypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d4fcf0
std::ostream& operator<<(std::ostream& out, const GameCore::DirectionTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d4fd20
std::istream& operator>>(std::istream& in, GameCore::DirectionTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d4fd50
std::ostream& operator<<(std::ostream& out, const GameCore::CityTransferTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d4fd80
std::istream& operator>>(std::istream& in, GameCore::CityTransferTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d4fe70
std::ostream& operator<<(std::ostream& out, const GameCore::HiddenVisibilityTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d4fea0
std::istream& operator>>(std::istream& in, GameCore::HiddenVisibilityTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d4ff30
std::ostream& operator<<(std::ostream& out, const GameCore::GreatWorkSlotTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d4ff60
std::istream& operator>>(std::istream& in, GameCore::GreatWorkSlotTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d4ff90
std::ostream& operator<<(std::ostream& out, const GameCore::GreatWorkObjectTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d4ffc0
std::istream& operator>>(std::istream& in, GameCore::GreatWorkObjectTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d4fff0
std::ostream& operator<<(std::ostream& out, const GameCore::GreatWorkListIndex& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d50020
std::istream& operator>>(std::istream& in, GameCore::GreatWorkListIndex& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d500b0
std::ostream& operator<<(std::ostream& out, const GameCore::OrderTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d500e0
std::istream& operator>>(std::istream& in, GameCore::OrderTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d50110
std::ostream& operator<<(std::ostream& out, const GameCore::GossipTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::uint32_t>(value));
}

// Linux XP2 RVA 0x2d50140
std::istream& operator>>(std::istream& in, GameCore::GossipTypes& value) {
    return ReadEnum<std::uint32_t>(in, value);
}

// Linux XP2 RVA 0x2d50170
std::ostream& operator<<(std::ostream& out, const GameCore::PromiseTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::uint32_t>(value));
}

// Linux XP2 RVA 0x2d501a0
std::istream& operator>>(std::istream& in, GameCore::PromiseTypes& value) {
    return ReadEnum<std::uint32_t>(in, value);
}

// Linux XP2 RVA 0x2d501d0
std::ostream& operator<<(std::ostream& out, const GameCore::DiplomaticYieldSources& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::uint32_t>(value));
}

// Linux XP2 RVA 0x2d50200
std::istream& operator>>(std::istream& in, GameCore::DiplomaticYieldSources& value) {
    return ReadEnum<std::uint32_t>(in, value);
}

// Linux XP2 RVA 0x2d50230
std::ostream& operator<<(std::ostream& out, const GameCore::FreePowerSourceTypes& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d50260
std::istream& operator>>(std::istream& in, GameCore::FreePowerSourceTypes& value) {
    return ReadEnum<std::int32_t>(in, value);
}

// Linux XP2 RVA 0x2d50290
std::ostream& operator<<(std::ostream& out, const GameCore::RelicSource& value) {
    return Simulation::MessageStream::Write(out, static_cast<std::int32_t>(value));
}

// Linux XP2 RVA 0x2d502c0
std::istream& operator>>(std::istream& in, GameCore::RelicSource& value) {
    return ReadEnum<std::int32_t>(in, value);
}

} // namespace Serialization
