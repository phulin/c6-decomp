#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GreatWork_ImprovementType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkTypeHash;
    uint32 m_ImprovementTypeHash;
    uint32 m_ResourceTypeHash;
    ::String::Basic m_GreatWorkType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ImprovementType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ResourceType;
public:
    // XP2 declaration 0x22392d0
    GreatWork_ImprovementType() = default;
    // XP2 declaration 0x227cf90
    // XP2 declaration 0x227cfd0
    GreatWork_ImprovementType(const GameCore::Definition::GreatWork_ImprovementType &);
    GreatWork_ImprovementType(GameCore::Definition::GreatWork_ImprovementType &&);
    GameCore::Definition::GreatWork_ImprovementType & operator=(const GameCore::Definition::GreatWork_ImprovementType &);
    GameCore::Definition::GreatWork_ImprovementType & operator=(GameCore::Definition::GreatWork_ImprovementType &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2239350
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d9070
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d95a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c7d0
    const char * GetTypeName() const;
    const char * GetGreatWorkType() const;
    uint32 GetGreatWorkTypeHash() const;
    // XP2 declaration 0x21fdd20
    void SetGreatWorkType(const char * greatWorkType);
    const char * GetImprovementType() const;
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x21fdd60
    void SetImprovementType(const char * improvementType);
    const char * GetResourceType() const;
    // XP2 declaration 0x264cd90
    uint32 GetResourceTypeHash() const;
    // XP2 declaration 0x21fdde0
    void SetResourceType(const char * resourceType);
    // XP2 declaration 0x231c7a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWork_ImprovementType; }

namespace GameCore::Definition {

class GreatWork_ImprovementTypeCollectionBuilder {
public:
    // XP2 declaration 0x21fde60
    static GameCore::Definition::GreatWork_ImprovementType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fdf60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fdf70
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x264cd90
inline uint32 GreatWork_ImprovementType::GetResourceTypeHash() const {
    return m_ResourceTypeHash;
}

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GreatWork_ImprovementType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWork_ImprovementType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWork_ImprovementType::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}

namespace GameCore::Definition {
inline void GreatWork_ImprovementType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c7d0
inline const char * GreatWork_ImprovementType::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition
