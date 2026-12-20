#include "String/BasicT.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/ScoringLineItem.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/ScoringCategory.hpp"
#include "GameCore/Player/EventManager.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e2b0
void ScoringLineItem::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231e2e0
const char * ScoringLineItem::GetTypeName() const {
    return m_LineItemType.c_str();
}

// Linux XP2 RVA 0x226de60
ScoringLineItem::ScoringLineItem() = default;

// Linux XP2 RVA 0x22802c0
// Linux XP2 RVA 0x2280300
ScoringLineItem::~ScoringLineItem() = default;

// Linux XP2 RVA 0x2320be0
int32 ScoringLineItem::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x226dee0
void ScoringLineItem::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2303420
void ScoringLineItem::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2303950
uint32 ScoringLineItem::GetTypeHash() const {
    return m_LineItemTypeHash;
}

// Linux XP2 RVA 0x2b7c6f0
bool ScoringLineItem::IsBuildings() const {
    return m_Buildings;
}

// Linux XP2 RVA 0x226def0
void ScoringLineItem::SetIsBuildings(bool buildings) {
    m_Buildings = buildings;
}

// Linux XP2 RVA 0x22172a0
void ScoringLineItem::SetCategory(const char * category) {
    if (category) m_Category = category;
    else m_Category.Empty();
}

// Linux XP2 RVA 0x2b7c5d0
bool ScoringLineItem::IsCities() const {
    return m_Cities;
}

// Linux XP2 RVA 0x226df00
void ScoringLineItem::SetIsCities(bool cities) {
    m_Cities = cities;
}

// Linux XP2 RVA 0x2b7c5e0
bool ScoringLineItem::IsCivics() const {
    return m_Civics;
}

// Linux XP2 RVA 0x226df10
void ScoringLineItem::SetIsCivics(bool civics) {
    m_Civics = civics;
}

// Linux XP2 RVA 0x2b7c700
bool ScoringLineItem::IsConverted() const {
    return m_Converted;
}

// Linux XP2 RVA 0x226df20
void ScoringLineItem::SetIsConverted(bool converted) {
    m_Converted = converted;
}

// Linux XP2 RVA 0x2b7c5f0
bool ScoringLineItem::IsDistricts() const {
    return m_Districts;
}

// Linux XP2 RVA 0x226df30
void ScoringLineItem::SetIsDistricts(bool districts) {
    m_Districts = districts;
}

// Linux XP2 RVA 0x2b7c6e0
bool ScoringLineItem::IsEraScore() const {
    return m_EraScore;
}

// Linux XP2 RVA 0x226df40
void ScoringLineItem::SetIsEraScore(bool eraScore) {
    m_EraScore = eraScore;
}

// Linux XP2 RVA 0x2b7c670
bool ScoringLineItem::IsGoldPerTurn() const {
    return m_GoldPerTurn;
}

// Linux XP2 RVA 0x226df50
void ScoringLineItem::SetIsGoldPerTurn(bool goldPerTurn) {
    m_GoldPerTurn = goldPerTurn;
}

// Linux XP2 RVA 0x2b7c600
bool ScoringLineItem::IsGreatPeople() const {
    return m_GreatPeople;
}

// Linux XP2 RVA 0x226df60
void ScoringLineItem::SetIsGreatPeople(bool greatPeople) {
    m_GreatPeople = greatPeople;
}

// Linux XP2 RVA 0x22172c0
void ScoringLineItem::SetLineItemType(const char * lineItemType) {
    if (lineItemType) m_LineItemType = lineItemType;
    else m_LineItemType.Empty();
    m_LineItemTypeHash = lineItemType ? GameCore::Utilities::MakeHash(lineItemType) : 0;
}

// Linux XP2 RVA 0x2b7c5c0
float ScoringLineItem::GetMultiplier() const {
    return m_Multiplier;
}

// Linux XP2 RVA 0x226df80
void ScoringLineItem::SetMultiplier(float multiplier) {
    m_Multiplier = multiplier;
}

// Linux XP2 RVA 0x2217300
void ScoringLineItem::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x2b7c660
bool ScoringLineItem::IsPillage() const {
    return m_Pillage;
}

// Linux XP2 RVA 0x226df90
void ScoringLineItem::SetIsPillage(bool pillage) {
    m_Pillage = pillage;
}

// Linux XP2 RVA 0x2b7c610
bool ScoringLineItem::IsPopulation() const {
    return m_Population;
}

// Linux XP2 RVA 0x226dfb0
void ScoringLineItem::SetIsPopulation(bool population) {
    m_Population = population;
}

// Linux XP2 RVA 0x2b7c620
bool ScoringLineItem::IsReligion() const {
    return m_Religion;
}

// Linux XP2 RVA 0x226dfd0
void ScoringLineItem::SetIsReligion(bool religion) {
    m_Religion = religion;
}

// Linux XP2 RVA 0x226dff0
void ScoringLineItem::SetIsScaleByCost(bool scaleByCost) {
    m_ScaleByCost = scaleByCost;
}

// Linux XP2 RVA 0x2b7c680
bool ScoringLineItem::IsScoringScenario1() const {
    return m_ScoringScenario1;
}

// Linux XP2 RVA 0x226e010
void ScoringLineItem::SetIsScoringScenario1(bool scoringScenario1) {
    m_ScoringScenario1 = scoringScenario1;
}

// Linux XP2 RVA 0x2b7c6a0
bool ScoringLineItem::IsScoringScenario2() const {
    return m_ScoringScenario2;
}

// Linux XP2 RVA 0x226e030
void ScoringLineItem::SetIsScoringScenario2(bool scoringScenario2) {
    m_ScoringScenario2 = scoringScenario2;
}

// Linux XP2 RVA 0x2b7c6c0
bool ScoringLineItem::IsScoringScenario3() const {
    return m_ScoringScenario3;
}

// Linux XP2 RVA 0x226e050
void ScoringLineItem::SetIsScoringScenario3(bool scoringScenario3) {
    m_ScoringScenario3 = scoringScenario3;
}

// Linux XP2 RVA 0x2b7c630
bool ScoringLineItem::IsTechs() const {
    return m_Techs;
}

// Linux XP2 RVA 0x226e070
void ScoringLineItem::SetIsTechs(bool techs) {
    m_Techs = techs;
}

// Linux XP2 RVA 0x2525550
int32 ScoringLineItem::GetTieBreakerPriority() const {
    return m_TieBreakerPriority;
}

// Linux XP2 RVA 0x226e090
void ScoringLineItem::SetTieBreakerPriority(int32 tieBreakerPriority) {
    m_TieBreakerPriority = tieBreakerPriority;
}

// Linux XP2 RVA 0x2b7c650
bool ScoringLineItem::IsTrade() const {
    return m_Trade;
}

// Linux XP2 RVA 0x226e0a0
void ScoringLineItem::SetIsTrade(bool trade) {
    m_Trade = trade;
}

// Linux XP2 RVA 0x2b7c640
bool ScoringLineItem::IsWonders() const {
    return m_Wonders;
}

// Linux XP2 RVA 0x226e0c0
void ScoringLineItem::SetIsWonders(bool wonders) {
    m_Wonders = wonders;
}

// Linux XP2 RVA 0x2320f30
void ScoringLineItem::SetCategoryReference(const ScoringCategory * categoryReference) {
    m_CategoryReference = categoryReference;
}

} // namespace GameCore::Definition
