#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Improvement_ValidResource final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_ImprovementType;
    ::String::Basic m_ResourceType;
    bool m_MustRemoveFeature : 1;
    const GameCore::Definition::Improvement * m_ImprovementReference;
    const GameCore::Definition::Resource * m_ResourceReference;
public:
    // XP2 declaration 0x223ce80
    Improvement_ValidResource() = default;
    // XP2 declaration 0x227d920
    // XP2 declaration 0x227d950
    Improvement_ValidResource(const GameCore::Definition::Improvement_ValidResource &);
    Improvement_ValidResource(GameCore::Definition::Improvement_ValidResource &&);
    GameCore::Definition::Improvement_ValidResource & operator=(const GameCore::Definition::Improvement_ValidResource &);
    GameCore::Definition::Improvement_ValidResource & operator=(GameCore::Definition::Improvement_ValidResource &&);
    // XP2 declaration 0x2298320
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223cee0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e05f0
    void SetCollectionIndex(uint32 index);
    const char * GetImprovementType() const;
    // XP2 declaration 0x2200b40
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x21d5f60
    bool IsMustRemoveFeature() const;
    // XP2 declaration 0x223cef0
    void SetIsMustRemoveFeature(bool mustRemoveFeature);
    const char * GetResourceType() const;
    // XP2 declaration 0x2200b60
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x2194ca0
    const GameCore::Definition::Improvement * GetImprovementReference() const;
    // XP2 declaration 0x2298e90
    void SetImprovementReference(const GameCore::Definition::Improvement * improvementReference);
    // XP2 declaration 0x21d5f50
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x2298ec0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231cb70
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement_ValidResource; }

namespace GameCore::Definition {

class Improvement_ValidResourceCollectionBuilder {
public:
    // XP2 declaration 0x2200b80
    static GameCore::Definition::Improvement_ValidResource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2200c40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2200c50
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::Improvement_ValidResource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Improvement_ValidResource::SetIsMustRemoveFeature(bool mustRemoveFeature) {
    this->m_MustRemoveFeature = mustRemoveFeature;
}
inline int32 GameCore::Definition::Improvement_ValidResource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Improvement_ValidResource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void Improvement_ValidResource::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) { m_ImprovementReference = improvementReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
inline void Improvement_ValidResource::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5f50
inline const Resource * Improvement_ValidResource::GetResourceReference() const { return m_ResourceReference; }

// Linux XP2 RVA 0x2194ca0
inline const Improvement * Improvement_ValidResource::GetImprovementReference() const {
    return m_ImprovementReference;
}

// Linux XP2 RVA 0x21d5f60
inline bool Improvement_ValidResource::IsMustRemoveFeature() const {
    return m_MustRemoveFeature;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2200c60
void ResolveReferences_Improvement_ValidResourceImprovementReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & improvement_ValidResource, const GameCore::Definition::ImprovementCollection & improvementDefinitions);
// XP2 declaration 0x2200c70
void ResolveReferences_Improvement_ValidResourceResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidResourceCollection & improvement_ValidResource, const GameCore::Definition::ResourceCollection & resourceDefinitions);

} // namespace GameCore::Definition
