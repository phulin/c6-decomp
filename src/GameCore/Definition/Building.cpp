#include "GameCore/Definition/Building.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ec670
void Building::SetAdjacentDistrict(const char* adjacentDistrict) {
    if (adjacentDistrict) m_AdjacentDistrict = adjacentDistrict;
    else m_AdjacentDistrict.reset();
    m_AdjacentDistrictHash = adjacentDistrict ? GameCore::Utilities::MakeHash(adjacentDistrict) : 0;
}

// Linux XP2 RVA 0x21ec6f0
void Building::SetAdjacentImprovement(const char* adjacentImprovement) {
    if (adjacentImprovement) m_AdjacentImprovement = adjacentImprovement;
    else m_AdjacentImprovement.reset();
}

// Linux XP2 RVA 0x21ec760
void Building::SetAdjacentResource(const char* adjacentResource) {
    if (adjacentResource) m_AdjacentResource = adjacentResource;
    else m_AdjacentResource.reset();
}

// Linux XP2 RVA 0x21ec7d0
void Building::SetAdvisorType(const char* advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.reset();
}

// Linux XP2 RVA 0x21ec840
void Building::SetBuildingType(const char* buildingType) {
    m_BuildingType = buildingType ? buildingType : "";
    m_BuildingTypeHash = buildingType ? GameCore::Utilities::MakeHash(buildingType) : 0;
}

// Linux XP2 RVA 0x21ec880
void Building::SetCityAdjacentTerrain(const char* cityAdjacentTerrain) {
    if (cityAdjacentTerrain) m_CityAdjacentTerrain = cityAdjacentTerrain;
    else m_CityAdjacentTerrain.reset();
}

// Linux XP2 RVA 0x21ec8f0
void Building::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x21ec960
void Building::SetGovernmentTierRequirement(const char* governmentTierRequirement) {
    if (governmentTierRequirement) m_GovernmentTierRequirement = governmentTierRequirement;
    else m_GovernmentTierRequirement.reset();
}

// Linux XP2 RVA 0x21ec9d0
void Building::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x21ec9f0
void Building::SetObsoleteEra(const char* obsoleteEra) {
    m_ObsoleteEra = obsoleteEra ? obsoleteEra : "";
}

// Linux XP2 RVA 0x21eca10
void Building::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x21eca80
void Building::SetPrereqDistrict(const char* prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.reset();
}

// Linux XP2 RVA 0x21ecaf0
void Building::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x21ecb60
void Building::SetPurchaseYield(const char* purchaseYield) {
    if (purchaseYield) m_PurchaseYield = purchaseYield;
    else m_PurchaseYield.reset();
    m_PurchaseYieldHash = purchaseYield ? GameCore::Utilities::MakeHash(purchaseYield) : 0;
}

// Linux XP2 RVA 0x21ecbe0
void Building::SetQuote(const char* quote) {
    if (quote) m_Quote = quote;
    else m_Quote.reset();
}

// Linux XP2 RVA 0x21ecc50
void Building::SetQuoteAudio(const char* quoteAudio) {
    if (quoteAudio) m_QuoteAudio = quoteAudio;
    else m_QuoteAudio.reset();
}

// Linux XP2 RVA 0x21eccc0
void Building::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x2224640
Building::Building() = default;

// Linux XP2 RVA 0x2278f70
// Linux XP2 RVA 0x2279110
Building::~Building() = default;

// Linux XP2 RVA 0x231afa0
void Building::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

} // namespace GameCore::Definition
