#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GovernmentBonusName.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Bonuses.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Bonuses = 4;

// Linux XP2 RVA 0x2a562e0
OStream& operator<<(OStream& stream, const GameCore::Player::Bonuses& value) {
    stream << CurrentVersion_Player_Bonuses;
    WriteIndexHashArray(stream, &value.m_iFlatBonuses.get().front(),
                        GameCore::Definitions::GetGovernmentBonusNameDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2a56330
IStream& operator>>(IStream& stream, GameCore::Player::Bonuses& value) {
    int iVersion;
    stream >> iVersion;
    value.Reset();

    if (iVersion <= 3) {
        stream >> value.m_iFlatBonuses;
        value.m_iFlatBonuses.edit().resize(
            GameCore::Definitions::GetGovernmentBonusNameDefinitions().size(), 0);
        if (iVersion > 2) return stream;
    } else {
        ReadIndexHashArray(
            stream, &value.m_iFlatBonuses.edit().front(),
            GameCore::Definitions::GetGovernmentBonusNameDefinitions());
        if (iVersion > 2) return stream;
    }

    eastl::vector<int> throwawayloader;
    stream >> throwawayloader;
    stream >> throwawayloader;
    stream >> throwawayloader;
    stream >> throwawayloader;
    ReadVersioned(stream, throwawayloader, iVersion, 2, throwawayloader);
    return stream;
}

} // namespace Serialization
