#include "GameCore/Game/RandomEvents.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int RandomEvents_CurrentVersion = 8;

// Linux XP2 RVA 0x2a0dda0
OStream& operator<<(OStream& stream, const GameCore::Game::RandomEvents& value) {
    stream << RandomEvents_CurrentVersion;
    stream << value.m_xStormPercentChance;
    stream << value.m_xDroughtPercentChance;
    stream << value.m_xFloodPercentChance;
    stream << value.m_xEruptionPercentChance;
    stream << value.m_xStormClimateIncreasedChance;
    stream << value.m_xDroughtClimateIncreasedChance;
    stream << value.m_xFloodClimateIncreasedChance;
    stream << value.m_xEruptionClimateIncreasedChance;
    stream << value.m_aHistoricalEvents;
    stream << value.m_xFirePercentChance;
    stream << value.m_xOneOffPercentChance;
    stream << value.m_xFireClimateIncreasedChance;
    stream << value.m_xOneOffClimateIncreasedChance;
    stream << static_cast<int>(value.m_eRealismOverride);
    return stream;
}

} // namespace Serialization
