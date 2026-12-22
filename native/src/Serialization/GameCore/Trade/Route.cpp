#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Trade/Route.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2c113f0
OStream& operator<<(OStream& stream, const GameCore::Trade::Route& value) {
    stream << CurrentVersion;
    stream << value.m_iID;
    stream << value.m_iStartTurn;
    stream << value.m_kTraderUnit;
    stream << value.m_eResourceType;
    stream << value.m_iResourceQuantity;
    stream << value.m_Origin;
    stream << value.m_Destination;
    WriteIndexHashArray(stream, value.m_axOriginYields.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axDestinationYields.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    return stream;
}

} // namespace Serialization
