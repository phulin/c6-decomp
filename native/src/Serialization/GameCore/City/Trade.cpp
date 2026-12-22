#include "GameCore/City/Trade.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 12;

// Linux XP2 RVA 0x28c71e0
OStream& operator<<(OStream& stream, const GameCore::City::Trade& value) {
    stream << CurrentVersion;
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

} // namespace Serialization
