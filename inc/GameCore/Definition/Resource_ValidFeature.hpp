#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Resource_ValidFeature final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_FeatureType;
    ::String::Basic m_ResourceType;
public:
    // XP2 declaration 0x226cf20
    Resource_ValidFeature() = default;
    // XP2 declaration 0x227ff30
    // XP2 declaration 0x227ff60
    virtual ~Resource_ValidFeature();
    Resource_ValidFeature(const GameCore::Definition::Resource_ValidFeature &);
    Resource_ValidFeature(GameCore::Definition::Resource_ValidFeature &&);
    GameCore::Definition::Resource_ValidFeature & operator=(const GameCore::Definition::Resource_ValidFeature &);
    GameCore::Definition::Resource_ValidFeature & operator=(GameCore::Definition::Resource_ValidFeature &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226cf80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ff3f0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2d0cc70
    const char * GetFeatureType() const;
    // XP2 declaration 0x2216620
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2d0cc60
    const char * GetResourceType() const;
    // XP2 declaration 0x2216640
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231df80
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
