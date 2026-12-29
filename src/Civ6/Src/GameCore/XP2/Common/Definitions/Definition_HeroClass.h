#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }
namespace GameCore::Definition { class Unit; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class HeroClass final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CreationProjectTypeHash;
    uint32 m_HeroClassTypeHash;
    uint32 m_UnitTypeHash;
    uint32 m_ArtifactGreatWorkTypeHash;
    uint32 m_DiscoveryMinEraTypeHash;
    uint32 m_EpicGreatWorkTypeHash;
    ::String::Basic m_CreationProjectType;
    ::String::Basic m_HeroClassType;
    ::String::Basic m_UnitType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ArtifactGreatWorkType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_DiscoveryMinEraType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EpicGreatWorkType;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
    const GameCore::Definition::Era * m_DiscoveryMinEraReference;
    const GameCore::Definition::Unit * m_UnitReference;
public:
    // XP2 declaration 0x2239920
    HeroClass() = default;
    // XP2 declaration 0x227d1a0
    // XP2 declaration 0x227d210
    HeroClass(const GameCore::Definition::HeroClass &);
    HeroClass(GameCore::Definition::HeroClass &&);
    GameCore::Definition::HeroClass & operator=(const GameCore::Definition::HeroClass &);
    GameCore::Definition::HeroClass & operator=(GameCore::Definition::HeroClass &&);
    // XP2 declaration 0x2296a70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2239a40
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x20e32f0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22dca70
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22dcfa0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e32e0
    const char * GetTypeName() const;
    // XP2 declaration 0x265b290
    const char * GetArtifactGreatWorkType() const;
    // XP2 declaration 0x265b000
    uint32 GetArtifactGreatWorkTypeHash() const;
    // XP2 declaration 0x21fe780
    void SetArtifactGreatWorkType(const char * artifactGreatWorkType);
    const char * GetCreationProjectType() const;
    // XP2 declaration 0x265b140
    uint32 GetCreationProjectTypeHash() const;
    // XP2 declaration 0x21fe800
    void SetCreationProjectType(const char * creationProjectType);
    const char * GetDescription() const;
    // XP2 declaration 0x21fe840
    void SetDescription(const char * description);
    const char * GetDiscoveryMinEraType() const;
    uint32 GetDiscoveryMinEraTypeHash() const;
    // XP2 declaration 0x21fe860
    void SetDiscoveryMinEraType(const char * discoveryMinEraType);
    // XP2 declaration 0x265b1e0
    const char * GetEpicGreatWorkType() const;
    // XP2 declaration 0x265b280
    uint32 GetEpicGreatWorkTypeHash() const;
    // XP2 declaration 0x21fe8e0
    void SetEpicGreatWorkType(const char * epicGreatWorkType);
    const char * GetHeroClassType() const;
    uint32 GetHeroClassTypeHash() const;
    // XP2 declaration 0x21fe960
    void SetHeroClassType(const char * heroClassType);
    // XP2 declaration 0x265a750
    const char * GetName() const;
    // XP2 declaration 0x21fe9a0
    void SetName(const char * name);
    const char * GetUnitType() const;
    // XP2 declaration 0x2c2c140
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x21fe9c0
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x269ed80
    const GameCore::Definition::Era * GetDiscoveryMinEraReference() const;
    // XP2 declaration 0x2296a90
    void SetDiscoveryMinEraReference(const GameCore::Definition::Era * discoveryMinEraReference);
    // XP2 declaration 0x265a6a0
    const GameCore::Definition::Unit * GetUnitReference() const;
    // XP2 declaration 0x2296ac0
    void SetUnitReference(const GameCore::Definition::Unit * unitReference);
    // XP2 declaration 0x231c9e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class HeroClass; }

namespace GameCore::Definition {

class HeroClassCollectionBuilder {
public:
    // XP2 declaration 0x21fea00
    static GameCore::Definition::HeroClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21febd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21febe0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x20e32f0
inline uint32 HeroClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x265a6a0
inline const Unit* HeroClass::GetUnitReference() const {
    return m_UnitReference;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::HeroClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::HeroClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::HeroClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::HeroClass::GetTypeHash() const {
    return m_HeroClassTypeHash;
}
inline uint32 GameCore::Definition::HeroClass::GetArtifactGreatWorkTypeHash() const {
    return m_ArtifactGreatWorkTypeHash;
}
inline uint32 GameCore::Definition::HeroClass::GetCreationProjectTypeHash() const {
    return m_CreationProjectTypeHash;
}
inline uint32 GameCore::Definition::HeroClass::GetEpicGreatWorkTypeHash() const {
    return m_EpicGreatWorkTypeHash;
}
inline uint32 GameCore::Definition::HeroClass::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}
namespace GameCore::Definition {
inline const char * HeroClass::GetTypeName() const {
    return m_HeroClassType.c_str();
}
}

namespace GameCore::Definition {
inline void HeroClass::SetDiscoveryMinEraReference(const GameCore::Definition::Era * discoveryMinEraReference) { m_DiscoveryMinEraReference = discoveryMinEraReference; }
}
namespace GameCore::Definition {
inline void HeroClass::SetUnitReference(const GameCore::Definition::Unit * unitReference) { m_UnitReference = unitReference; }
}
namespace GameCore::Definition {
inline void HeroClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * HeroClass::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline const char * HeroClass::GetEpicGreatWorkType() const {
    return m_EpicGreatWorkType.IsValid() ? m_EpicGreatWorkType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const char * HeroClass::GetArtifactGreatWorkType() const {
    return m_ArtifactGreatWorkType.IsValid() ? m_ArtifactGreatWorkType.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * HeroClass::GetDiscoveryMinEraReference() const { return m_DiscoveryMinEraReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21febf0
void ResolveReferences_HeroClassDiscoveryMinEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassCollection & heroClass, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x21fec00
void ResolveReferences_HeroClassUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::HeroClassCollection & heroClass, const GameCore::Definition::UnitCollection & unitDefinitions);

} // namespace GameCore::Definition
