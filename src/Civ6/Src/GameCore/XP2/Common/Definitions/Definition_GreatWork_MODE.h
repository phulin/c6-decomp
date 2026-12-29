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

class GreatWork_MODE final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_GreatWorkTypeHash;
    uint32 m_RequiredGovernorHash;
    ::String::Basic m_GreatWorkType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_RequiredGovernor;
public:
    // XP2 declaration 0x2239360
    GreatWork_MODE() = default;
    // XP2 declaration 0x227cff0
    // XP2 declaration 0x227d020
    GreatWork_MODE(const GameCore::Definition::GreatWork_MODE &);
    GreatWork_MODE(GameCore::Definition::GreatWork_MODE &&);
    GameCore::Definition::GreatWork_MODE & operator=(const GameCore::Definition::GreatWork_MODE &);
    GameCore::Definition::GreatWork_MODE & operator=(GameCore::Definition::GreatWork_MODE &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22393c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d98a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d9dd0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c830
    const char * GetTypeName() const;
    const char * GetGreatWorkType() const;
    uint32 GetGreatWorkTypeHash() const;
    // XP2 declaration 0x21fdf80
    void SetGreatWorkType(const char * greatWorkType);
    const char * GetRequiredGovernor() const;
    // XP2 declaration 0x297aa40
    uint32 GetRequiredGovernorHash() const;
    // XP2 declaration 0x21fdfc0
    void SetRequiredGovernor(const char * requiredGovernor);
    // XP2 declaration 0x231c800
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWork_MODE; }

namespace GameCore::Definition {

class GreatWork_MODECollectionBuilder {
public:
    // XP2 declaration 0x21fe040
    static GameCore::Definition::GreatWork_MODE * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fe100
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fe110
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GreatWork_MODE::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWork_MODE::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GreatWork_MODE::GetTypeHash() const {
    return m_GreatWorkTypeHash;
}
inline uint32 GameCore::Definition::GreatWork_MODE::GetRequiredGovernorHash() const {
    return m_RequiredGovernorHash;
}

namespace GameCore::Definition {
inline void GreatWork_MODE::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c830
inline const char * GreatWork_MODE::GetTypeName() const {
    return m_GreatWorkType.c_str();
}

} // namespace GameCore::Definition
