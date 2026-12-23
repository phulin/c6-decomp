#include "GameCore/AI/ResolutionAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2028950
OStream& operator<<(OStream& stream, const GameCore::AI::ResolutionAnalysis& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_player->GetID();
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_resolution),
                     GameCore::Definitions::GetResolutionDefinitions());
    stream << value.m_value;
    stream << value.m_optionOneValue;
    stream << value.m_optionTwoValue;
    stream << value.m_bestOption;
    return stream;
}

} // namespace Serialization
