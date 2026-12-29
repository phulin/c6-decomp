#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Resource_ValidFeature; }

namespace GameCore::Definition {

class Resource_ValidFeatureCollectionBuilder {
public:
    // XP2 declaration 0x2216660
    static GameCore::Definition::Resource_ValidFeature * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2216700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2216710
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Resource_ValidFeature::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Resource_ValidFeature::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Resource_ValidFeature::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Resource_ValidFeature::GetFeatureType() const {
    return m_FeatureType.c_str();
}
}

namespace GameCore::Definition {
inline const char * Resource_ValidFeature::GetResourceType() const {
    return m_ResourceType.c_str();
}
}
