#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civilization; }
namespace GameCore::Definition { class Resource; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class StartBiasResource final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationTypeHash;
    int32 m_Tier;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_ResourceType;
    const GameCore::Definition::Civilization * m_CivilizationReference;
    const GameCore::Definition::Resource * m_ResourceReference;
public:
    // XP2 declaration 0x226e790
    StartBiasResource() = default;
    // XP2 declaration 0x22804a0
    // XP2 declaration 0x22804d0
    StartBiasResource(const GameCore::Definition::StartBiasResource &);
    StartBiasResource(GameCore::Definition::StartBiasResource &&);
    GameCore::Definition::StartBiasResource & operator=(const GameCore::Definition::StartBiasResource &);
    GameCore::Definition::StartBiasResource & operator=(GameCore::Definition::StartBiasResource &&);
    // XP2 declaration 0x228a5a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226e7f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23057a0
    void SetCollectionIndex(uint32 index);
    const char * GetCivilizationType() const;
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217d40
    void SetCivilizationType(const char * civilizationType);
    const char * GetResourceType() const;
    // XP2 declaration 0x2217d80
    void SetResourceType(const char * resourceType);
    int32 GetTier() const;
    // XP2 declaration 0x226e800
    void SetTier(int32 tier);
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2320ff0
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    const GameCore::Definition::Resource * GetResourceReference() const;
    // XP2 declaration 0x2321020
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x231e480
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartBiasResource; }

namespace GameCore::Definition {

class StartBiasResourceCollectionBuilder {
public:
    // XP2 declaration 0x2217da0
    static GameCore::Definition::StartBiasResource * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217e60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217e70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::StartBiasResource::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartBiasResource::SetTier(int32 tier) {
    this->m_Tier = tier;
}
inline int32 GameCore::Definition::StartBiasResource::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartBiasResource::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void StartBiasResource::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void StartBiasResource::SetResourceType(const char * resourceType) {
    if (resourceType) {
        m_ResourceType = resourceType;
    } else {
        m_ResourceType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void StartBiasResource::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartBiasResource::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }
}
namespace GameCore::Definition {
inline void StartBiasResource::SetResourceReference(const GameCore::Definition::Resource * resourceReference) { m_ResourceReference = resourceReference; }
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * StartBiasResourceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasResources";
}
}
namespace GameCore::Definition {
inline const char * StartBiasResourceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, ResourceType, Tier FROM StartBiasResources ORDER BY rowid";
}
}
