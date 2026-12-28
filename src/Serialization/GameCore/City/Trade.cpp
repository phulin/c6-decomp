#include "FixedPointT.inl"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "Types/Vector.inl"
#include "au/Serialization/GameCore/City/Trade.cpp.h"

namespace Serialization {

static const int CurrentVersion_City_Trade = 12;

// Linux XP2 RVA 0x28c71e0
OStream& operator<<(OStream& stream, const GameCore::City::Trade& value) {
    stream << CurrentVersion_City_Trade;
    stream << value.m_vbConstructedTradingPosts;
    stream << value.m_iNumForeignRoutesPassingThrough;
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusToOthersForDomestic.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusToOthers.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusFromOthers.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerLocalBonusResourceForDomestic.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerLocalBonusResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerDestinationLuxuryResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerDestinationStrategicResourceForDomestic.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerDestinationStrategicResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForDomestic.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axFlatYieldBonusForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldFromForeignRoutesPassingThrough.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerLocalLuxuryResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerLocalStrategicResourceForInternational.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    WriteIndexHashArray(stream, value.m_axYieldPerMajorTradePartner.begin(),
                        GameCore::Definitions::GetYieldDefinitions());
    return stream;
}

// Linux XP2 RVA 0x28c73f0
IStream& operator>>(IStream& stream, GameCore::City::Trade& value) {
    value.InitializeLists();

    int version;
    stream >> version;
    if (version >= 2) stream >> value.m_vbConstructedTradingPosts;
    ReadVersioned(stream, value.m_iNumForeignRoutesPassingThrough, version, 3, 0);

    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusToOthersForDomestic.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 10, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusToOthers.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusFromOthers.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 4, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerLocalBonusResourceForDomestic.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerLocalBonusResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 5, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerDestinationLuxuryResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 6, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerDestinationStrategicResourceForDomestic.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 7, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerDestinationStrategicResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 7, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusForDomestic.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 8, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axFlatYieldBonusForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 8, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldFromForeignRoutesPassingThrough.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 9, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerLocalLuxuryResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 11, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerLocalStrategicResourceForInternational.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 11, 0);
    ReadIndexHashArrayVersioned(stream, value.m_axYieldPerMajorTradePartner.begin(),
                                GameCore::Definitions::GetYieldDefinitions(), version, 12, 0);
    return stream;
}

} // namespace Serialization
