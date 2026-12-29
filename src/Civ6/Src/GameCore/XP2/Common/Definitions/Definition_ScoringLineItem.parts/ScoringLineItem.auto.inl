#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringCategory.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
namespace GameCore::Definition {
inline void ScoringLineItem::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline int32 ScoringLineItem::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetDatabaseRowId(int32 rowId) {
    m_DatabaseRowId = rowId;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetCollectionIndex(uint32 index) {
    m_CollectionIndex = index;
}
}
namespace GameCore::Definition {
inline uint32 ScoringLineItem::GetTypeHash() const {
    return m_LineItemTypeHash;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsBuildings() const {
    return m_Buildings;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsBuildings(bool buildings) {
    m_Buildings = buildings;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetCategory(const char * category) {
    if (category) m_Category = category;
    else m_Category.Empty();
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsCities() const {
    return m_Cities;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsCities(bool cities) {
    m_Cities = cities;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsCivics() const {
    return m_Civics;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsCivics(bool civics) {
    m_Civics = civics;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsConverted() const {
    return m_Converted;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsConverted(bool converted) {
    m_Converted = converted;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsDistricts() const {
    return m_Districts;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsDistricts(bool districts) {
    m_Districts = districts;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsEraScore() const {
    return m_EraScore;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsEraScore(bool eraScore) {
    m_EraScore = eraScore;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsGoldPerTurn() const {
    return m_GoldPerTurn;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsGoldPerTurn(bool goldPerTurn) {
    m_GoldPerTurn = goldPerTurn;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsGreatPeople() const {
    return m_GreatPeople;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsGreatPeople(bool greatPeople) {
    m_GreatPeople = greatPeople;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetLineItemType(const char * lineItemType) {
    if (lineItemType) {
        m_LineItemType = lineItemType;
        m_LineItemTypeHash = GameCore::Utilities::MakeHash(lineItemType);
    } else {
        m_LineItemType.Empty();
        m_LineItemTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline float ScoringLineItem::GetMultiplier() const {
    return m_Multiplier;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetMultiplier(float multiplier) {
    m_Multiplier = multiplier;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsPillage() const {
    return m_Pillage;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsPillage(bool pillage) {
    m_Pillage = pillage;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsPopulation() const {
    return m_Population;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsPopulation(bool population) {
    m_Population = population;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsReligion() const {
    return m_Religion;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsReligion(bool religion) {
    m_Religion = religion;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsScaleByCost(bool scaleByCost) {
    m_ScaleByCost = scaleByCost;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsScoringScenario1() const {
    return m_ScoringScenario1;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsScoringScenario1(bool scoringScenario1) {
    m_ScoringScenario1 = scoringScenario1;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsScoringScenario2() const {
    return m_ScoringScenario2;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsScoringScenario2(bool scoringScenario2) {
    m_ScoringScenario2 = scoringScenario2;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsScoringScenario3() const {
    return m_ScoringScenario3;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsScoringScenario3(bool scoringScenario3) {
    m_ScoringScenario3 = scoringScenario3;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsTechs() const {
    return m_Techs;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsTechs(bool techs) {
    m_Techs = techs;
}
}
namespace GameCore::Definition {
inline int32 ScoringLineItem::GetTieBreakerPriority() const {
    return m_TieBreakerPriority;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetTieBreakerPriority(int32 tieBreakerPriority) {
    m_TieBreakerPriority = tieBreakerPriority;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsTrade() const {
    return m_Trade;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsTrade(bool trade) {
    m_Trade = trade;
}
}
namespace GameCore::Definition {
inline bool ScoringLineItem::IsWonders() const {
    return m_Wonders;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetIsWonders(bool wonders) {
    m_Wonders = wonders;
}
}
namespace GameCore::Definition {
inline void ScoringLineItem::SetCategoryReference(const ScoringCategory * categoryReference) {
    m_CategoryReference = categoryReference;
}
}
