#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2183b10
OStream& operator<<(OStream& stream, const GameCore::AI::TechTreeAnalysis& value) {
    const int version = 3;
    stream << version;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_tech),
                     GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_nextTech),
                     GameCore::Definitions::GetTechnologyDefinitions());
    EnumToStream(stream, value.m_player->GetID());
    stream << value.m_turnsToResearch;
    stream << value.m_value;
    stream << value.m_fullValue;
    stream << value.m_hasTech;
    stream << value.m_isRepeatable;
    stream << value.m_hasBoost;
    stream << value.m_isLeaf;
    return stream;
}

} // namespace Serialization
