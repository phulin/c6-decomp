#include "GameCore/AI/Targets.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/TargetType.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

template<class Key, class Value>
OStream& operator<<(OStream&, const eastl::map<Key, Value>&);

// Linux XP2 RVA 0x21a79c0
OStream& operator<<(OStream& stream, const GameCore::AI::Targets& value) {
    const int version = 4;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_desiredTargets;
    stream << value.m_newWarStarted;
    stream << value.m_knowledgeBase;
    stream << value.m_operationStartPoints;
    stream << value.m_releaseTurn;
    stream << value.m_mapAreaVisibility;
    stream << value.m_mapVisibility;
    stream << value.m_targets;
    return stream;
}

} // namespace Serialization
