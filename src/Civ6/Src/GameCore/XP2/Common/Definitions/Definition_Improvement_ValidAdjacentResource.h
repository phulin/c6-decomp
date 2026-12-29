#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Improvement_ValidAdjacentResource final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_ResourceType;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Resource * m_ResourceReference;
public:
    // XP2 declaration 0x223c470
    Improvement_ValidAdjacentResource() = default;
    // XP2 declaration 0x227d7d0
    // XP2 declaration 0x227d800
    Improvement_ValidAdjacentResource(const GameCore::Definition::Improvement_ValidAdjacentResource &);
    Improvement_ValidAdjacentResource(GameCore::Definition::Improvement_ValidAdjacentResource &&);
    GameCore::Definition::Improvement_ValidAdjacentResource & operator=(const GameCore::Definition::Improvement_ValidAdjacentResource &);
    GameCore::Definition::Improvement_ValidAdjacentResource & operator=(GameCore::Definition::Improvement_ValidAdjacentResource &&);
    // XP2 declaration 0x2297870
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223c4d0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2a3e430
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22df9f0
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200540
    void SetImprovementType(const char * improvementType);
    const char * GetResourceType() const;
    // XP2 declaration 0x2200560
    void SetResourceType(const char * resourceType);
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298c80
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x2298cb0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231cb30
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidAdjacentResource; }

namespace GameCore::Definition {

class Improvement_ValidAdjacentResourceCollectionBuilder {
public:
    // XP2 declaration 0x2200580
    static GameCore::Definition::Improvement_ValidAdjacentResource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200620
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200630
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Improvement_ValidAdjacentResource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::Improvement_ValidAdjacentResource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_ValidAdjacentResource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Improvement_ValidAdjacentResource::GetCollectionIndex() const {
    return m_CollectionIndex;
}

namespace GameCore::Definition {
inline void Improvement_ValidAdjacentResource::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidAdjacentResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidAdjacentResource::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2200640
void ResolveReferences_Improvement_ValidAdjacentResourceImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentResourceCollection & improvement_ValidAdjacentResource, const GameCore::Definition::ImprovementCollection & improvementDefinitions);
// XP2 declaration 0x2200650
void ResolveReferences_Improvement_ValidAdjacentResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidAdjacentResourceCollection & improvement_ValidAdjacentResource, const GameCore::Definition::ResourceCollection & resourceDefinitions);

} // namespace GameCore::Definition
