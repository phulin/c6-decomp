#include "GameCore/Context/Globals.hpp"
#include "GameCore/AI/TechTreeAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/TechTreeAnalysis.cpp.h"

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

// Linux XP2 RVA 0x2183be0
IStream& operator>>(IStream& stream, GameCore::AI::TechTreeAnalysis& value) {
    int version;
    stream >> version;
    value.m_tech = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    value.m_nextTech = static_cast<GameCore::TechTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetTechnologyDefinitions()));
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    stream >> value.m_turnsToResearch;
    stream >> value.m_value;
    stream >> value.m_fullValue;
    stream >> value.m_hasTech;
    ReadVersioned(stream, value.m_isRepeatable, version, 3,
                  value.m_tech != GameCore::TechTypes(-1) &&
                      GameCore::Definitions::GetTechnologyDefinitions().At(
                          static_cast<unsigned int>(value.m_tech))->IsRepeatable());
    stream >> value.m_hasBoost;
    ReadVersioned(stream, value.m_isLeaf, version, 2, false);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    return stream;
}

} // namespace Serialization
