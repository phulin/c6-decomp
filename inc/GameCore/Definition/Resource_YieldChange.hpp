#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Yield; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Resource_YieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_YieldChange;
    ::String::Basic m_ResourceType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x226cf90
    Resource_YieldChange() = default;
    // XP2 declaration 0x227ff80
    // XP2 declaration 0x227ffb0
    virtual ~Resource_YieldChange();
    Resource_YieldChange(const GameCore::Definition::Resource_YieldChange &);
    Resource_YieldChange(GameCore::Definition::Resource_YieldChange &&);
    GameCore::Definition::Resource_YieldChange & operator=(const GameCore::Definition::Resource_YieldChange &);
    GameCore::Definition::Resource_YieldChange & operator=(GameCore::Definition::Resource_YieldChange &&);
    // XP2 declaration 0x2320190
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226cff0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ff6f0
    void SetCollectionIndex(uint32 index);
    const char * GetResourceType() const;
    // XP2 declaration 0x2216720
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x21d6850
    int32 GetYieldChange() const;
    // XP2 declaration 0x226d000
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2216740
    void SetYieldType(const char * yieldType);
    // XP2 declaration 0x21d6860
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x23205d0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231dfb0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
