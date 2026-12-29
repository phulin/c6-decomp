#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "au/Serialization/GameCore/Governor/Instance.cpp.h"

namespace Serialization {

static const int CurrentVersion_Governor_Instance = 16;

// Linux XP2 RVA 0x2a36430
OStream& operator<<(OStream& stream, const GameCore::Governor::Instance& value) {
    stream << CurrentVersion_Governor_Instance;
    stream << value.m_iGovernorID;
    stream << value.m_eGovernorType;
    stream << value.m_sGovernorName;
    stream << value.m_AssignedCityID;
    stream << value.m_eOwningPlayer;
    stream << value.m_iTurnsOnSite;
    stream << value.m_iCulturalPressure;
    stream << value.m_iDomesticIdentityPressure;
    stream << value.m_iForeignIdentityPressure;
    stream << value.m_iDomesticIdentityPressureOncePerCity;
    stream << value.m_iForeignIdentityPressureOncePerCity;
    stream << value.m_bIsEstablished;
    stream << value.m_iNeutralizedTurns;
    stream << value.m_iNeutralizedIndefinitely;
    stream << value.m_iIdentityPerTitle;
    stream << value.m_iAlliancePoints;
    stream << value.m_iIgnoreIdentityPressure;
    stream << value.m_iFeatureNoImprovementAppealModifier;
    stream << value.m_iPreventStructuralDamage;
    stream << value.m_bAssignToMajor;
    stream << value.m_iResourcePowerProvidedChange;
    stream << value.m_iFaithPurchaseDistricts;
    stream << value.m_iExtraHeal;

    const auto& establishedCities = value.m_EstablishedCities;
    stream << static_cast<uint>(establishedCities.size());
    for (const auto& it : establishedCities) {
        stream << it.first;
        stream << it.second;
    }

    WriteIndexHashArray(stream, &value.m_abPromotionsEarned.front(),
                        GameCore::Definitions::GetGovernorPromotionDefinitions());
    stream << value.m_bGovernCityState;
    stream << value.m_aGrievanceScore;
    return stream;
}

// Linux XP2 RVA 0x2a36660
IStream& operator>>(IStream& stream, GameCore::Governor::Instance& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_iGovernorID;
    stream >> value.m_eGovernorType;
    stream >> value.m_sGovernorName;
    stream >> value.m_AssignedCityID;
    stream >> value.m_eOwningPlayer;
    stream >> value.m_iTurnsOnSite;
    stream >> value.m_iCulturalPressure;
    ReadVersioned(stream, value.m_iDomesticIdentityPressure, iVersion, 5, 0);
    ReadVersioned(stream, value.m_iForeignIdentityPressure, iVersion, 5, 0);
    ReadVersioned(stream, value.m_iDomesticIdentityPressureOncePerCity, iVersion, 16, 0);
    ReadVersioned(stream, value.m_iForeignIdentityPressureOncePerCity, iVersion, 16, 0);
    ReadVersioned(stream, value.m_bIsEstablished, iVersion, 2, false);
    ReadVersioned(stream, value.m_iNeutralizedTurns, iVersion, 6, 0);
    ReadVersioned(stream, value.m_iNeutralizedIndefinitely, iVersion, 15, 0);
    ReadVersioned(stream, value.m_iIdentityPerTitle, iVersion, 7, 0);
    ReadVersioned(stream, value.m_iAlliancePoints, iVersion, 9, 0);
    ReadVersioned(stream, value.m_iIgnoreIdentityPressure, iVersion, 9, 0);
    ReadVersioned(stream, value.m_iFeatureNoImprovementAppealModifier, iVersion, 10, 0);
    ReadVersioned(stream, value.m_iPreventStructuralDamage, iVersion, 11, 0);
    ReadVersioned(stream, value.m_bAssignToMajor, iVersion, 8, false);
    ReadVersioned(stream, value.m_iResourcePowerProvidedChange, iVersion, 12, 0);
    ReadVersioned(stream, value.m_iFaithPurchaseDistricts, iVersion, 13, 0);
    ReadVersioned(stream, value.m_iExtraHeal, iVersion, 14, 0);

    if (iVersion >= 3) {
        int iCityListSize;
        stream >> iCityListSize;
        for (int i = 0; i < iCityListSize; ++i) {
            GameCore::Player::CityID cityID;
            stream >> cityID;
            int iTurnsOnSite;
            stream >> iTurnsOnSite;
            value.m_EstablishedCities[cityID] = iTurnsOnSite;
        }
    }

    ReadIndexHashArrayVersioned(stream, &value.m_abPromotionsEarned.front(),
                                GameCore::Definitions::GetGovernorPromotionDefinitions(),
                                iVersion, 4, false);
    ReadVersioned(stream, value.m_bGovernCityState, iVersion, 4, false);
    ReadVersioned(stream, value.m_aGrievanceScore, iVersion, 9, value.m_aGrievanceScore);
    return stream;
}

} // namespace Serialization
