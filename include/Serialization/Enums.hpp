#pragma once

#include "Serialization/MessageStream.hpp"
#include "XP2/Types.hpp"

namespace Serialization {

// The scalar codec is selected by the native operator, independently of
// the enum's declared signedness. Commit the field only after a full read.
template<class Word, class Enum>
std::istream& ReadEnum(std::istream& in, Enum& value) {
    Word word;
    Simulation::MessageStream::Read(in, word);
    value = static_cast<Enum>(word);
    return in;
}

std::ostream& operator<<(std::ostream& out, const GameCore::IdentityConversionOutcome& value);
std::istream& operator>>(std::istream& in, GameCore::IdentityConversionOutcome& value);
std::ostream& operator<<(std::ostream& out, const GameCore::MomentTypes& value);
std::istream& operator>>(std::istream& in, GameCore::MomentTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::MomentDataTypes& value);
std::istream& operator>>(std::istream& in, GameCore::MomentDataTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::GovernmentSlotTypes& value);
std::istream& operator>>(std::istream& in, GameCore::GovernmentSlotTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::DiplomaticVisibilityTypes& value);
std::istream& operator>>(std::istream& in, GameCore::DiplomaticVisibilityTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::DiplomaticSourceTypes& value);
std::istream& operator>>(std::istream& in, GameCore::DiplomaticSourceTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::Notifications::Types& value);
std::istream& operator>>(std::istream& in, GameCore::Notifications::Types& value);
std::ostream& operator<<(std::ostream& out, const GameCore::Notifications::Severity::Types& value);
std::istream& operator>>(std::istream& in, GameCore::Notifications::Severity::Types& value);
std::ostream& operator<<(std::ostream& out, const GameCore::DomainTypes& value);
std::istream& operator>>(std::istream& in, GameCore::DomainTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::PlunderTypes& value);
std::istream& operator>>(std::istream& in, GameCore::PlunderTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::UnitAITypes& value);
std::istream& operator>>(std::istream& in, GameCore::UnitAITypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::DirectionTypes& value);
std::istream& operator>>(std::istream& in, GameCore::DirectionTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::CityTransferTypes& value);
std::istream& operator>>(std::istream& in, GameCore::CityTransferTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::HiddenVisibilityTypes& value);
std::istream& operator>>(std::istream& in, GameCore::HiddenVisibilityTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::GreatWorkSlotTypes& value);
std::istream& operator>>(std::istream& in, GameCore::GreatWorkSlotTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::GreatWorkObjectTypes& value);
std::istream& operator>>(std::istream& in, GameCore::GreatWorkObjectTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::GreatWorkListIndex& value);
std::istream& operator>>(std::istream& in, GameCore::GreatWorkListIndex& value);
std::ostream& operator<<(std::ostream& out, const GameCore::OrderTypes& value);
std::istream& operator>>(std::istream& in, GameCore::OrderTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::GossipTypes& value);
std::istream& operator>>(std::istream& in, GameCore::GossipTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::PromiseTypes& value);
std::istream& operator>>(std::istream& in, GameCore::PromiseTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::DiplomaticYieldSources& value);
std::istream& operator>>(std::istream& in, GameCore::DiplomaticYieldSources& value);
std::ostream& operator<<(std::ostream& out, const GameCore::FreePowerSourceTypes& value);
std::istream& operator>>(std::istream& in, GameCore::FreePowerSourceTypes& value);
std::ostream& operator<<(std::ostream& out, const GameCore::RelicSource& value);
std::istream& operator>>(std::istream& in, GameCore::RelicSource& value);
} // namespace Serialization
