#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class PseudoYield; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Strategy_YieldPriority final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PercentageDelta;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PseudoYieldType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_StrategyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_YieldType;
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x22706d0
    Strategy_YieldPriority() = default;
    // XP2 declaration 0x22809b0
    // XP2 declaration 0x22809f0
    Strategy_YieldPriority(const GameCore::Definition::Strategy_YieldPriority &);
    Strategy_YieldPriority(GameCore::Definition::Strategy_YieldPriority &&);
    GameCore::Definition::Strategy_YieldPriority & operator=(const GameCore::Definition::Strategy_YieldPriority &);
    GameCore::Definition::Strategy_YieldPriority & operator=(GameCore::Definition::Strategy_YieldPriority &&);
    // XP2 declaration 0x2321b60
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2270750
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2309040
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21dd580
    int32 GetPercentageDelta() const;
    // XP2 declaration 0x2270760
    void SetPercentageDelta(int32 percentageDelta);
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x2219160
    void SetPseudoYieldType(const char * pseudoYieldType);
    const char * GetStrategyType() const;
    // XP2 declaration 0x22191c0
    void SetStrategyType(const char * strategyType);
    const char * GetYieldType() const;
    // XP2 declaration 0x2219220
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x21dd590
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x2321e90
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x21dd570
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2321ec0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231e7a0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Strategy_YieldPriority; }

namespace GameCore::Definition {

class Strategy_YieldPriorityCollectionBuilder {
public:
    // XP2 declaration 0x2219280
    static GameCore::Definition::Strategy_YieldPriority * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22193c0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22193d0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline int32 GameCore::Definition::Strategy_YieldPriority::GetPercentageDelta() const {
    return m_PercentageDelta;
}
inline void GameCore::Definition::Strategy_YieldPriority::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Strategy_YieldPriority::SetPercentageDelta(int32 percentageDelta) {
    this->m_PercentageDelta = percentageDelta;
}
inline void GameCore::Definition::Strategy_YieldPriority::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Strategy_YieldPriority::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Strategy_YieldPriority::GetYieldReference() const { return m_YieldReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::PseudoYield * Strategy_YieldPriority::GetPseudoYieldReference() const { return m_PseudoYieldReference; }
}
namespace GameCore::Definition {
inline void Strategy_YieldPriority::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Strategy_YieldPriority::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
}
namespace GameCore::Definition {
inline void Strategy_YieldPriority::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211c40
void ResolveReferences_Strategy_YieldPriorityPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Strategy_YieldPriorityCollection & strategy_YieldPriority, const GameCore::Definition::PseudoYieldCollection & pseudoYieldDefinitions);
// XP2 declaration 0x2211c50
void ResolveReferences_Strategy_YieldPriorityYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Strategy_YieldPriorityCollection & strategy_YieldPriority, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
