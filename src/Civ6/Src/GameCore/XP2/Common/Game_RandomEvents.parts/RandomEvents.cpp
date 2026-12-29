#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/RandomEvents.cpp.h"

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

// Linux XP2 RVA 0x2a0dea0
IStream& operator>>(IStream& stream, GameCore::Game::RandomEvents& value) {
    int iVersion;
    stream >> iVersion;
    if (iVersion <= 2) {
        int temp;
        ReadVersioned(stream, temp, iVersion, 2, 0);
        value.m_xStormPercentChance = temp;
        ReadVersioned(stream, temp, iVersion, 2, 0);
        value.m_xFloodPercentChance = temp;
        ReadVersioned(stream, temp, iVersion, 2, 0);
        value.m_xEruptionPercentChance = temp;
    } else {
        stream >> value.m_xStormPercentChance;
        ReadVersioned(stream, value.m_xDroughtPercentChance, iVersion, 6, 0);
        stream >> value.m_xFloodPercentChance;
        stream >> value.m_xEruptionPercentChance;
        ReadVersioned(stream, value.m_xStormClimateIncreasedChance, iVersion, 4, 0);
        ReadVersioned(stream, value.m_xDroughtClimateIncreasedChance, iVersion, 6, 0);
        ReadVersioned(stream, value.m_xFloodClimateIncreasedChance, iVersion, 4, 0);
        ReadVersioned(stream, value.m_xEruptionClimateIncreasedChance, iVersion, 4, 0);
        ReadVersioned(stream, value.m_aHistoricalEvents, iVersion, 5,
                      value.m_aHistoricalEvents);
        ReadVersioned(stream, value.m_xFirePercentChance, iVersion, 7, 0);
        ReadVersioned(stream, value.m_xOneOffPercentChance, iVersion, 7, 0);
        ReadVersioned(stream, value.m_xFireClimateIncreasedChance, iVersion, 7, 0);
        ReadVersioned(stream, value.m_xOneOffClimateIncreasedChance, iVersion, 7, 0);
        int eRealismOverride;
        ReadVersioned(stream, eRealismOverride, iVersion, 8,
                      static_cast<GameCore::RealismSettingTypes>(-1));
        value.m_eRealismOverride =
            static_cast<GameCore::RealismSettingTypes>(eRealismOverride);
        value.CompilePossibleEvents(
            static_cast<GameCore::RealismSettingTypes>(eRealismOverride));
    }
    return stream;
}

} // namespace Serialization
