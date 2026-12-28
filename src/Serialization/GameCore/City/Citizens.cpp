#include "GameCore/City/Citizens.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/City/Citizens.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Citizens = 2;

// Linux XP2 RVA 0x286e7b0
OStream& operator<<(OStream& stream, const GameCore::City::Citizens& value) {
    stream << CurrentVersion_City_Citizens;

    WriteArray(stream, &value.m_aiWorkingPlot.front(), value.m_aiWorkingPlot.size());
    WriteArray(stream, &value.m_aiForcedWorkingPlot.front(), value.m_aiForcedWorkingPlot.size());
    WriteIndexHashArray(stream, value.m_favoredYields.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_disfavoredYields.data(),
                        GameCore::Definitions::GetYieldDefinitions());
    stream << value.m_iNumUnassignedCitizens;
    stream << value.m_iNumCitizensWorkingPlots;
    stream << value.m_forceUpdatePlotAppeal;
    return stream;
}

// Linux XP2 RVA 0x286e890
IStream& operator>>(IStream& stream, GameCore::City::Citizens& value) {
    int version;
    stream >> version;

    ReadArray(stream, &value.m_aiWorkingPlot.front(), value.m_aiWorkingPlot.size());
    ReadArray(stream, &value.m_aiForcedWorkingPlot.front(), value.m_aiForcedWorkingPlot.size());
    ReadIndexHashArray(stream, value.m_favoredYields.data(),
                       GameCore::Definitions::GetYieldDefinitions());
    ReadIndexHashArray(stream, value.m_disfavoredYields.data(),
                       GameCore::Definitions::GetYieldDefinitions());
    stream >> value.m_iNumUnassignedCitizens;
    stream >> value.m_iNumCitizensWorkingPlots;
    ReadVersioned(stream, value.m_forceUpdatePlotAppeal, version, 2, true);
    return stream;
}

} // namespace Serialization
