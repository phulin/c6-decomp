#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Gossip/ProjectData.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/ProjectData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_ProjectData = 6;

// Linux XP2 RVA 0x29b6610
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::ProjectData& value) {
    stream << CurrentVersion_Game_Gossip_ProjectData;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eProject), GameCore::Definitions::GetProjectDefinitions());
    return stream;
}

// Linux XP2 RVA 0x29b6650
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::ProjectData& value) {
    int version;
    stream >> version;
    value.eProject = static_cast<GameCore::ProjectTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetProjectDefinitions()));
    return stream;
}

} // namespace Serialization
