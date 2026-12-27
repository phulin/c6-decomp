#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~AiBuildSpecialization();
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
