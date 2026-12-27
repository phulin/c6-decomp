#include "GameCore/AgendaTypes.hpp"
#include "GameCore/Definition/Agenda.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/AgendaTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4eb00
OStream& operator<<(OStream& stream, const GameCore::AgendaTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetAgendaDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4eb30
IStream& operator>>(IStream& stream, GameCore::AgendaTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::AgendaTypes>(HashToIndex(hash, GameCore::Definitions::GetAgendaDefinitions()));
    return stream;
}

} // namespace Serialization
