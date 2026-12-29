#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Economic/PlayerCorporation.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Economic_PlayerCorporation = 2;

// Linux XP2 RVA 0x2646280
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::PlayerCorporation& value) {
    stream << CurrentVersion_Game_Economic_PlayerCorporation;
    stream << value.m_ePlayer;
    stream << value.m_eResource;
    stream << value.m_bDisabled;
    stream << value.m_kLocation;
    stream << value.m_sName;
    return stream;
}

// Linux XP2 RVA 0x26462e0
IStream& operator>>(IStream& stream, GameCore::Game::Economic::PlayerCorporation& value) {
    int version;
    stream >> version;
    stream >> value.m_ePlayer;
    stream >> value.m_eResource;
    ReadVersioned(stream, value.m_bDisabled, version, 2, false);
    ReadVersioned(stream, value.m_kLocation, version, 2, GameCore::PlotCoord());
    ReadVersioned(stream, value.m_sName, version, 2, String::Base<String::UTF8>::EmptyString);
    return stream;
}

} // namespace Serialization
