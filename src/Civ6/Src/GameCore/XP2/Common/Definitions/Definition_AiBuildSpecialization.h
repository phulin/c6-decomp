#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class AiBuildSpecialization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PriorityOffset;
    ::String::Basic m_PrioritizationYield;
    ::String::Basic m_SpecializationType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_BuildingYield;
    bool m_IncludeDefense : 1;
    bool m_IncludeMilitaryUnits : 1;
    bool m_IncludePopulation : 1;
    bool m_IncludeTradeUnits : 1;
    const GameCore::Definition::Yield * m_PriorityReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x22211a0
    AiBuildSpecialization() = default;
    // XP2 declaration 0x2278390
    // XP2 declaration 0x22783d0
    AiBuildSpecialization(const GameCore::Definition::AiBuildSpecialization &);
    AiBuildSpecialization(GameCore::Definition::AiBuildSpecialization &&);
    GameCore::Definition::AiBuildSpecialization & operator=(const GameCore::Definition::AiBuildSpecialization &);
    GameCore::Definition::AiBuildSpecialization & operator=(GameCore::Definition::AiBuildSpecialization &&);
    // XP2 declaration 0x210ad60
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2221220
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x210ad50
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a8450
    void SetCollectionIndex(uint32 index);
    const char * GetBuildingYield() const;
    // XP2 declaration 0x21e8510
    void SetBuildingYield(const char * buildingYield);
    bool IsIncludeDefense() const;
    // XP2 declaration 0x2221230
    void SetIsIncludeDefense(bool includeDefense);
    bool IsIncludeMilitaryUnits() const;
    // XP2 declaration 0x2221240
    void SetIsIncludeMilitaryUnits(bool includeMilitaryUnits);
    bool IsIncludePopulation() const;
    // XP2 declaration 0x2221250
    void SetIsIncludePopulation(bool includePopulation);
    bool IsIncludeTradeUnits() const;
    // XP2 declaration 0x2221260
    void SetIsIncludeTradeUnits(bool includeTradeUnits);
    const char * GetPrioritizationYield() const;
    // XP2 declaration 0x21e8570
    void SetPrioritizationYield(const char * prioritizationYield);
    int32 GetPriorityOffset() const;
    // XP2 declaration 0x2221270
    void SetPriorityOffset(int32 priorityOffset);
    const char * GetSpecializationType() const;
    // XP2 declaration 0x21e8590
    void SetSpecializationType(const char * specializationType);
    const GameCore::Definition::Yield * GetPriorityReference() const;
    // XP2 declaration 0x2282e70
    void SetPriorityReference(const GameCore::Definition::Yield * priorityReference);
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2282ea0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231aa50
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiBuildSpecialization; }

namespace GameCore::Definition {

class AiBuildSpecializationCollectionBuilder {
public:
    // XP2 declaration 0x21e85b0
    static GameCore::Definition::AiBuildSpecialization * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8730
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8740
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::AiBuildSpecialization::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::AiBuildSpecialization::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::AiBuildSpecialization::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AiBuildSpecialization::SetIsIncludeDefense(bool includeDefense) {
    this->m_IncludeDefense = includeDefense;
}
inline void GameCore::Definition::AiBuildSpecialization::SetIsIncludeMilitaryUnits(bool includeMilitaryUnits) {
    this->m_IncludeMilitaryUnits = includeMilitaryUnits;
}
inline void GameCore::Definition::AiBuildSpecialization::SetIsIncludePopulation(bool includePopulation) {
    this->m_IncludePopulation = includePopulation;
}
inline void GameCore::Definition::AiBuildSpecialization::SetIsIncludeTradeUnits(bool includeTradeUnits) {
    this->m_IncludeTradeUnits = includeTradeUnits;
}
inline void GameCore::Definition::AiBuildSpecialization::SetPriorityOffset(int32 priorityOffset) {
    this->m_PriorityOffset = priorityOffset;
}
inline void GameCore::Definition::AiBuildSpecialization::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void AiBuildSpecialization::SetPriorityReference(const GameCore::Definition::Yield * priorityReference) { m_PriorityReference = priorityReference; }
}
namespace GameCore::Definition {
inline void AiBuildSpecialization::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void AiBuildSpecialization::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21e8750
void ResolveReferences_AiBuildSpecializationPriorityReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiBuildSpecializationCollection & aiBuildSpecialization, const GameCore::Definition::YieldCollection & yieldDefinitions);
// XP2 declaration 0x21e8760
void ResolveReferences_AiBuildSpecializationYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AiBuildSpecializationCollection & aiBuildSpecialization, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
