#include "GameCore/AI/GovernorAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2115780
OStream& operator<<(OStream& stream, const GameCore::AI::GovernorAnalysis& value) {
    const int version = 4;
    stream << version;
    stream << (value.m_player ? value.m_player->GetID() : GameCore::PlayerTypes{-1});
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_governor),
                     GameCore::Definitions::GetGovernorDefinitions());
    stream << value.m_cityIds;
    stream << value.m_values;
    return stream;
}

} // namespace Serialization
