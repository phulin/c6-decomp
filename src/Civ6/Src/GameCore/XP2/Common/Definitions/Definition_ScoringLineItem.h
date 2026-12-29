#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ScoringCategory; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class ScoringLineItem final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_LineItemTypeHash;
    int32 m_TieBreakerPriority;
    float m_Multiplier;
    ::String::Basic m_Category;
    ::String::Basic m_LineItemType;
    ::String::Basic m_Name;
    bool m_Buildings : 1;
    bool m_Cities : 1;
    bool m_Civics : 1;
    bool m_Converted : 1;
    bool m_Districts : 1;
    bool m_EraScore : 1;
    bool m_GoldPerTurn : 1;
    bool m_GreatPeople : 1;
    bool m_Pillage : 1;
    bool m_Population : 1;
    bool m_Religion : 1;
    bool m_ScaleByCost : 1;
    bool m_ScoringScenario1 : 1;
    bool m_ScoringScenario2 : 1;
    bool m_ScoringScenario3 : 1;
    bool m_Techs : 1;
    bool m_Trade : 1;
    bool m_Wonders : 1;
    const GameCore::Definition::ScoringCategory * m_CategoryReference;
public:
    // XP2 declaration 0x226de60
    ScoringLineItem() = default;
    // XP2 declaration 0x22802c0
    // XP2 declaration 0x2280300
    ScoringLineItem(const GameCore::Definition::ScoringLineItem &);
    ScoringLineItem(GameCore::Definition::ScoringLineItem &&);
    GameCore::Definition::ScoringLineItem & operator=(const GameCore::Definition::ScoringLineItem &);
    GameCore::Definition::ScoringLineItem & operator=(GameCore::Definition::ScoringLineItem &&);
    // XP2 declaration 0x2320be0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226dee0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2303420
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2303950
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e2e0
    const char * GetTypeName() const;
    // XP2 declaration 0x2b7c6f0
    bool IsBuildings() const;
    // XP2 declaration 0x226def0
    void SetIsBuildings(bool buildings);
    const char * GetCategory() const;
    // XP2 declaration 0x22172a0
    void SetCategory(const char * category);
    // XP2 declaration 0x2b7c5d0
    bool IsCities() const;
    // XP2 declaration 0x226df00
    void SetIsCities(bool cities);
    // XP2 declaration 0x2b7c5e0
    bool IsCivics() const;
    // XP2 declaration 0x226df10
    void SetIsCivics(bool civics);
    // XP2 declaration 0x2b7c700
    bool IsConverted() const;
    // XP2 declaration 0x226df20
    void SetIsConverted(bool converted);
    // XP2 declaration 0x2b7c5f0
    bool IsDistricts() const;
    // XP2 declaration 0x226df30
    void SetIsDistricts(bool districts);
    // XP2 declaration 0x2b7c6e0
    bool IsEraScore() const;
    // XP2 declaration 0x226df40
    void SetIsEraScore(bool eraScore);
    // XP2 declaration 0x2b7c670
    bool IsGoldPerTurn() const;
    // XP2 declaration 0x226df50
    void SetIsGoldPerTurn(bool goldPerTurn);
    // XP2 declaration 0x2b7c600
    bool IsGreatPeople() const;
    // XP2 declaration 0x226df60
    void SetIsGreatPeople(bool greatPeople);
    const char * GetLineItemType() const;
    uint32 GetLineItemTypeHash() const;
    // XP2 declaration 0x22172c0
    void SetLineItemType(const char * lineItemType);
    // XP2 declaration 0x2b7c5c0
    float GetMultiplier() const;
    // XP2 declaration 0x226df80
    void SetMultiplier(float multiplier);
    const char * GetName() const;
    // XP2 declaration 0x2217300
    void SetName(const char * name);
    // XP2 declaration 0x2b7c660
    bool IsPillage() const;
    // XP2 declaration 0x226df90
    void SetIsPillage(bool pillage);
    // XP2 declaration 0x2b7c610
    bool IsPopulation() const;
    // XP2 declaration 0x226dfb0
    void SetIsPopulation(bool population);
    // XP2 declaration 0x2b7c620
    bool IsReligion() const;
    // XP2 declaration 0x226dfd0
    void SetIsReligion(bool religion);
    bool IsScaleByCost() const;
    // XP2 declaration 0x226dff0
    void SetIsScaleByCost(bool scaleByCost);
    // XP2 declaration 0x2b7c680
    bool IsScoringScenario1() const;
    // XP2 declaration 0x226e010
    void SetIsScoringScenario1(bool scoringScenario1);
    // XP2 declaration 0x2b7c6a0
    bool IsScoringScenario2() const;
    // XP2 declaration 0x226e030
    void SetIsScoringScenario2(bool scoringScenario2);
    // XP2 declaration 0x2b7c6c0
    bool IsScoringScenario3() const;
    // XP2 declaration 0x226e050
    void SetIsScoringScenario3(bool scoringScenario3);
    // XP2 declaration 0x2b7c630
    bool IsTechs() const;
    // XP2 declaration 0x226e070
    void SetIsTechs(bool techs);
    // XP2 declaration 0x2525550
    int32 GetTieBreakerPriority() const;
    // XP2 declaration 0x226e090
    void SetTieBreakerPriority(int32 tieBreakerPriority);
    // XP2 declaration 0x2b7c650
    bool IsTrade() const;
    // XP2 declaration 0x226e0a0
    void SetIsTrade(bool trade);
    // XP2 declaration 0x2b7c640
    bool IsWonders() const;
    // XP2 declaration 0x226e0c0
    void SetIsWonders(bool wonders);
    const GameCore::Definition::ScoringCategory * GetCategoryReference() const;
    // XP2 declaration 0x2320f30
    void SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference);
    // XP2 declaration 0x231e2b0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ScoringLineItem; }

namespace GameCore::Definition {

class ScoringLineItemCollectionBuilder {
public:
    // XP2 declaration 0x2217320
    static GameCore::Definition::ScoringLineItem * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217610
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217620
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
namespace GameCore::Definition {
inline void ScoringLineItem::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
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

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e2e0
inline const char * ScoringLineItem::GetTypeName() const {
    return m_LineItemType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211aa0
void ResolveReferences_ScoringLineItemCategoryReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ScoringLineItemCollection & scoringLineItem, const GameCore::Definition::ScoringCategoryCollection & scoringCategoryDefinitions);

} // namespace GameCore::Definition
