#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Resource_Harvest final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_YieldTypeHash;
    int32 m_Amount;
    ::String::Basic m_ResourceType;
    ::String::Basic m_YieldType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x226c960
    Resource_Harvest() = default;
    // XP2 declaration 0x227fe40
    // XP2 declaration 0x227fe80
    Resource_Harvest(const GameCore::Definition::Resource_Harvest &);
    Resource_Harvest(GameCore::Definition::Resource_Harvest &&);
    GameCore::Definition::Resource_Harvest & operator=(const GameCore::Definition::Resource_Harvest &);
    GameCore::Definition::Resource_Harvest & operator=(GameCore::Definition::Resource_Harvest &&);
    // XP2 declaration 0x231f910
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226c9e0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fe7f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d6800
    int32 GetAmount() const;
    // XP2 declaration 0x226c9f0
    void SetAmount(int32 amount);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2215dc0
    void SetPrereqTech(const char * prereqTech);
    const char * GetResourceType() const;
    // XP2 declaration 0x2215e20
    void SetResourceType(const char * resourceType);
    const char * GetYieldType() const;
    // XP2 declaration 0x2bcd370
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x2215e40
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x26d1530
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2320540
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x21d6810
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2320570
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231dec0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_Harvest; }

namespace GameCore::Definition {

class Resource_HarvestCollectionBuilder {
public:
    // XP2 declaration 0x2215e80
    static GameCore::Definition::Resource_Harvest * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2215f80
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2215f90
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

inline int32 GameCore::Definition::Resource_Harvest::GetAmount() const {
    return m_Amount;
}
inline void GameCore::Definition::Resource_Harvest::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_Harvest::SetAmount(int32 amount) {
    this->m_Amount = amount;
}
inline void GameCore::Definition::Resource_Harvest::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Resource_Harvest::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline uint32 GameCore::Definition::Resource_Harvest::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Yield * Resource_Harvest::GetYieldReference() const { return m_YieldReference; }
}

namespace GameCore::Definition {
inline void Resource_Harvest::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void Resource_Harvest::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Resource_Harvest::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x26d1530
inline const GameCore::Definition::Technology * Resource_Harvest::GetPrereqTechReference() const { return m_PrereqTechReference; }

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x22119d0
void ResolveReferences_Resource_HarvestPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & resource_Harvest, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x22119e0
void ResolveReferences_Resource_HarvestYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Resource_HarvestCollection & resource_Harvest, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
