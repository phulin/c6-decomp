#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Improvement; }
namespace GameCore::Definition { class Resource; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Improvement_ValidAdjacentResource();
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
