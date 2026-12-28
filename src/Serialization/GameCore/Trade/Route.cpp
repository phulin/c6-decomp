#include "FixedPointT.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Trade/Route.hpp"
#include "Serialization/Array.inl"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/Trade/Route.cpp.h"

namespace Serialization {

static const int CurrentVersion_Trade_Route = 4;

// Linux XP2 RVA 0x2c113f0
OStream& operator<<(OStream& stream, const GameCore::Trade::Route& value) {
    stream << CurrentVersion_Trade_Route;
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

// Linux XP2 RVA 0x2c114b0
IStream& operator>>(IStream& stream, GameCore::Trade::Route& value) {
    int version;
    stream >> version;
    stream >> value.m_iID;
    stream >> value.m_iStartTurn;
    stream >> value.m_kTraderUnit;

    if (version <= 2) {
        eastl::vector<FixedPointT<8>, eastl::allocator> oldYields;
        oldYields.resize(GameCore::Definitions::GetYieldDefinitions().GetCount());
        ReadIndexHashArrayVersioned(stream, oldYields.begin(),
                                    GameCore::Definitions::GetYieldDefinitions(),
                                    version, 2, 0);
        ReadIndexHashArrayVersioned(stream, oldYields.begin(),
                                    GameCore::Definitions::GetYieldDefinitions(),
                                    version, 2, 0);
    }

    stream >> value.m_eResourceType;
    stream >> value.m_iResourceQuantity;
    ReadVersioned(stream, value.m_Origin, version, 3, GameCore::Player::CityID());
    ReadVersioned(stream, value.m_Destination, version, 3, GameCore::Player::CityID());
    ReadIndexHashArrayVersioned(stream, value.m_axOriginYields.begin(),
                                GameCore::Definitions::GetYieldDefinitions(),
                                version, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axDestinationYields.begin(),
                                GameCore::Definitions::GetYieldDefinitions(),
                                version, 4, 0);
    return stream;
}

} // namespace Serialization
