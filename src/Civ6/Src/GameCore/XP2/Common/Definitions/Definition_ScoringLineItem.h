#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ScoringCategory; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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
