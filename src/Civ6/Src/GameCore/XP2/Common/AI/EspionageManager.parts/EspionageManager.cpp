#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/EspionageManager.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x20b9200
OStream& operator<<(OStream& stream, const GameCore::AI::EspionageManager& value) {
    const int version = 1;
    stream << version;
    stream << static_cast<unsigned int>(value.m_aPlayerEspionage.size());
    for (auto it = value.m_aPlayerEspionage.begin(); it != value.m_aPlayerEspionage.end(); ++it) {
        stream << **it;
    }
    return stream;
}

// Linux XP2 RVA 0x20b9280
IStream& operator>>(IStream& stream, GameCore::AI::EspionageManager& value) {
    int version;
    stream >> version;
    unsigned int numPlayers;
    stream >> numPlayers;
    value.m_aPlayerEspionage.clear();
    value.m_aPlayerEspionage.reserve(numPlayers);
    for (unsigned int i = 0; i < numPlayers; ++i) {
        auto* pkEspionage = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.cpp",
            48, 0x33, 0) GameCore::AI::Espionage;
        stream >> *pkEspionage;
        value.m_aPlayerEspionage.push_back(std::unique_ptr<GameCore::AI::Espionage>(pkEspionage));
    }
    return stream;
}

} // namespace Serialization
