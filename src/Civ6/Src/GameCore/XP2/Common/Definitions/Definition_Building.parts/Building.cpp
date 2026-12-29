#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Building.cpp.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec670
void Building::SetAdjacentDistrict(const char * adjacentDistrict) {
    if (adjacentDistrict) {
        m_AdjacentDistrict = adjacentDistrict;
        m_AdjacentDistrictHash = GameCore::Utilities::MakeHash(adjacentDistrict);
    } else {
        m_AdjacentDistrict.Clear();
        m_AdjacentDistrictHash = 0;
    }
}

// Linux XP2 RVA 0x21ec6f0
void Building::SetAdjacentImprovement(const char * adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.Clear();
}

// Linux XP2 RVA 0x21ec760
void Building::SetAdjacentResource(const char * adjacentResource) {
    if (adjacentResource) m_AdjacentResource = adjacentResource;
    else m_AdjacentResource.Clear();
}

// Linux XP2 RVA 0x21ec7d0
void Building::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x21ec880
void Building::SetCityAdjacentTerrain(const char * cityAdjacentTerrain) {
    if (cityAdjacentTerrain) m_CityAdjacentTerrain = cityAdjacentTerrain;
    else m_CityAdjacentTerrain.Clear();
}

// Linux XP2 RVA 0x21ec8f0
void Building::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x21ec960
void Building::SetGovernmentTierRequirement(const char * governmentTierRequirement) {
    if (governmentTierRequirement) m_GovernmentTierRequirement = governmentTierRequirement;
    else m_GovernmentTierRequirement.Clear();
}

// Linux XP2 RVA 0x21eca10
void Building::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x21eca80
void Building::SetPrereqDistrict(const char * prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.Clear();
}

// Linux XP2 RVA 0x21ecaf0
void Building::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x21ecb60
void Building::SetPurchaseYield(const char * purchaseYield) {
    if (purchaseYield) {
        m_PurchaseYield = purchaseYield;
        m_PurchaseYieldHash = GameCore::Utilities::MakeHash(purchaseYield);
    } else {
        m_PurchaseYield.Clear();
        m_PurchaseYieldHash = 0;
    }
}

// Linux XP2 RVA 0x21ecbe0
void Building::SetQuote(const char * quote) {
    if (quote) m_Quote = quote;
    else m_Quote.Clear();
}

// Linux XP2 RVA 0x21ecc50
void Building::SetQuoteAudio(const char * quoteAudio) {
    if (quoteAudio) m_QuoteAudio = quoteAudio;
    else m_QuoteAudio.Clear();
}

// Linux XP2 RVA 0x21eccc0
void Building::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x2278f70
// Linux XP2 RVA 0x2279110

} // namespace GameCore::Definition
