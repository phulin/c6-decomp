#include "GameCore/AI/Planning/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x21b7420
OStream& operator<<(OStream& stream, const GameCore::AI::Planning::Instance& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_unit->GetOwner();
    stream << value.m_unit->GetID();
    stream << value.m_turnsToSearch;
    stream << value.m_combatRange;
    stream << value.m_hasKill;
    return stream;
}

} // namespace Serialization
