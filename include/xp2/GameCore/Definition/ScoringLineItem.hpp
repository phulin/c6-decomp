#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class ScoringLineItem : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22172a0
    void SetCategory(const char * category);
    // XP2 declaration 0x22172c0
    void SetLineItemType(const char * lineItemType);
    // XP2 declaration 0x2217300
    void SetName(const char * name);
    // XP2 declaration 0x226de60
    ScoringLineItem();
    // XP2 declaration 0x226dee0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226def0
    void SetIsBuildings(bool buildings);
    // XP2 declaration 0x226df00
    void SetIsCities(bool cities);
    // XP2 declaration 0x226df10
    void SetIsCivics(bool civics);
    // XP2 declaration 0x226df20
    void SetIsConverted(bool converted);
    // XP2 declaration 0x226df30
    void SetIsDistricts(bool districts);
    // XP2 declaration 0x226df40
    void SetIsEraScore(bool eraScore);
    // XP2 declaration 0x226df50
    void SetIsGoldPerTurn(bool goldPerTurn);
    // XP2 declaration 0x226df60
    void SetIsGreatPeople(bool greatPeople);
    // XP2 declaration 0x226df80
    void SetMultiplier(float multiplier);
    // XP2 declaration 0x226df90
    void SetIsPillage(bool pillage);
    // XP2 declaration 0x226dfb0
    void SetIsPopulation(bool population);
    // XP2 declaration 0x226dfd0
    void SetIsReligion(bool religion);
    // XP2 declaration 0x226dff0
    void SetIsScaleByCost(bool scaleByCost);
    // XP2 declaration 0x226e010
    void SetIsScoringScenario1(bool scoringScenario1);
    // XP2 declaration 0x226e030
    void SetIsScoringScenario2(bool scoringScenario2);
    // XP2 declaration 0x226e050
    void SetIsScoringScenario3(bool scoringScenario3);
    // XP2 declaration 0x226e070
    void SetIsTechs(bool techs);
    // XP2 declaration 0x226e090
    void SetTieBreakerPriority(int32_t tieBreakerPriority);
    // XP2 declaration 0x226e0a0
    void SetIsTrade(bool trade);
    // XP2 declaration 0x226e0c0
    void SetIsWonders(bool wonders);
    // XP2 declaration 0x22802c0
    // XP2 declaration 0x2280300
    virtual ~ScoringLineItem();
    // XP2 declaration 0x2303420
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x2303950
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231e2b0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e2e0
    const char * GetTypeName() const;
    // XP2 declaration 0x2320be0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2320f30
    void SetCategoryReference(const GameCore::Definition::ScoringCategory * categoryReference);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_LineItemTypeHash;  // 0x18
    int32_t m_TieBreakerPriority;  // 0x1c
    float m_Multiplier;  // 0x20
    String::Basic m_Category;  // 0x28
    String::Basic m_LineItemType;  // 0x30
    String::Basic m_Name;  // 0x38
    bool m_Buildings;  // 0x40
    bool m_Cities;  // 0x40
    bool m_Civics;  // 0x40
    bool m_Converted;  // 0x40
    bool m_Districts;  // 0x40
    bool m_EraScore;  // 0x40
    bool m_GoldPerTurn;  // 0x40
    bool m_GreatPeople;  // 0x40
    bool m_Pillage;  // 0x41
    bool m_Population;  // 0x41
    bool m_Religion;  // 0x41
    bool m_ScaleByCost;  // 0x41
    bool m_ScoringScenario1;  // 0x41
    bool m_ScoringScenario2;  // 0x41
    bool m_ScoringScenario3;  // 0x41
    bool m_Techs;  // 0x41
    bool m_Trade;  // 0x42
    bool m_Wonders;  // 0x42
    const GameCore::Definition::ScoringCategory * m_CategoryReference;  // 0x48
};

} // namespace xp2::GameCore::Definition
