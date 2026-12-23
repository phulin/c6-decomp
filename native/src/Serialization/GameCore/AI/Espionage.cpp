#include "GameCore/AI/Espionage.hpp"
#include "GameCore/AI/EspionageCityAnalysis.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x20af790
OStream& operator<<(OStream& stream, const GameCore::AI::Espionage& value) {
    const int version = 4;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_priority;
    stream << value.m_analyses;
    stream << value.m_doneOffTurn;
    stream << value.m_citySpyMemoryCityId;
    stream << value.m_citySpyMemoryCaptures;
    stream << value.m_citySpyMemoryTurn;
    stream << value.m_spyMissionsAgainstMe;
    return stream;
}

} // namespace Serialization
