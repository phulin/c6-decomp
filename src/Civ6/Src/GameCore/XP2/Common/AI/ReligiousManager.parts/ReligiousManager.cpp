#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/ReligiousManager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2182800
OStream& operator<<(OStream& stream, const GameCore::AI::ReligiousManager& value) {
    const int version = 2;
    stream << version;
    stream << static_cast<unsigned int>(value.m_aPlayerReligious.size());
    for (auto it = value.m_aPlayerReligious.begin(); it != value.m_aPlayerReligious.end(); ++it) {
        stream << **it;
    }
    return stream;
}

// Linux XP2 RVA 0x2182880
IStream& operator>>(IStream& stream, GameCore::AI::ReligiousManager& value) {
    int version;
    stream >> version;
    unsigned int numPlayers;
    stream >> numPlayers;
    if (version == 1) {
        stream >> numPlayers;
    }
    value.m_aPlayerReligious.clear();
    value.m_aPlayerReligious.reserve(numPlayers);
    for (unsigned int i = 0; i < numPlayers; ++i) {
        auto* pkReligious = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.cpp",
            53, 0x33, 0) GameCore::AI::Religious;
        stream >> *pkReligious;
        value.m_aPlayerReligious.push_back(std::unique_ptr<GameCore::AI::Religious>(pkReligious));
    }
    return stream;
}

} // namespace Serialization
