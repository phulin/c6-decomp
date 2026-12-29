#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Economic/Manager.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Economic_Manager = 2;

// Linux XP2 RVA 0x26463a0
OStream& operator<<(OStream& stream, const GameCore::Game::Economic::Manager& value) {
    stream << CurrentVersion_Game_Economic_Manager;
    stream << value.m_aPlayerControlledResources;
    stream << value.m_aResourceMonopolies;
    stream << value.m_aPlayerIndustries;
    stream << value.m_aPlayerCorporations;
    return stream;
}

} // namespace Serialization
