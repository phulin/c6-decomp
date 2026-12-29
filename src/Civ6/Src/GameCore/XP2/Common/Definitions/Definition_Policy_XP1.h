#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Policy_XP1 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_PolicyTypeHash;
    ::String::Basic m_PolicyType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MaximumGameEra;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinimumGameEra;
    bool m_RequiresDarkAge : 1;
    bool m_RequiresGoldenAge : 1;
    const GameCore::Definition::Era * m_MaximumGameEraReference;
    const GameCore::Definition::Era * m_MinimumGameEraReference;
public:
    // XP2 declaration 0x2241c90
    Policy_XP1() = default;
    // XP2 declaration 0x227e9e0
    // XP2 declaration 0x227ea20
    Policy_XP1(const GameCore::Definition::Policy_XP1 &);
    Policy_XP1(GameCore::Definition::Policy_XP1 &&);
    GameCore::Definition::Policy_XP1 & operator=(const GameCore::Definition::Policy_XP1 &);
    GameCore::Definition::Policy_XP1 & operator=(GameCore::Definition::Policy_XP1 &&);
    // XP2 declaration 0x229ab80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2241d10
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f0330
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x203ec10
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d4f0
    const char * GetTypeName() const;
    // XP2 declaration 0x2a80eb0
    const char * GetMaximumGameEra() const;
    // XP2 declaration 0x22059f0
    void SetMaximumGameEra(const char * maximumGameEra);
    // XP2 declaration 0x2a80e80
    const char * GetMinimumGameEra() const;
    // XP2 declaration 0x2205a50
    void SetMinimumGameEra(const char * minimumGameEra);
    const char * GetPolicyType() const;
    uint32 GetPolicyTypeHash() const;
    // XP2 declaration 0x2205ab0
    void SetPolicyType(const char * policyType);
    // XP2 declaration 0x20368a0
    bool IsRequiresDarkAge() const;
    // XP2 declaration 0x2241d20
    void SetIsRequiresDarkAge(bool requiresDarkAge);
    // XP2 declaration 0x20368b0
    bool IsRequiresGoldenAge() const;
    // XP2 declaration 0x2241d30
    void SetIsRequiresGoldenAge(bool requiresGoldenAge);
    // XP2 declaration 0x20368e0
    const GameCore::Definition::Era * GetMaximumGameEraReference() const;
    // XP2 declaration 0x229aba0
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x20368c0
    const GameCore::Definition::Era * GetMinimumGameEraReference() const;
    // XP2 declaration 0x229abd0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x231d4c0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Policy_XP1; }

namespace GameCore::Definition {

class Policy_XP1CollectionBuilder {
public:
    // XP2 declaration 0x2205af0
    static GameCore::Definition::Policy_XP1 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2205c30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2205c40
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline uint32 GameCore::Definition::Policy_XP1::GetTypeHash() const {
    return m_PolicyTypeHash;
}
inline void GameCore::Definition::Policy_XP1::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Policy_XP1::SetIsRequiresDarkAge(bool requiresDarkAge) {
    this->m_RequiresDarkAge = requiresDarkAge;
}
inline void GameCore::Definition::Policy_XP1::SetIsRequiresGoldenAge(bool requiresGoldenAge) {
    this->m_RequiresGoldenAge = requiresGoldenAge;
}
inline int32 GameCore::Definition::Policy_XP1::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Policy_XP1::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Policy_XP1::GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Era * Policy_XP1::GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
}

namespace GameCore::Definition {
inline void Policy_XP1::SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference) { m_MaximumGameEraReference = maximumGameEraReference; }
}
namespace GameCore::Definition {
inline void Policy_XP1::SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference) { m_MinimumGameEraReference = minimumGameEraReference; }
}
namespace GameCore::Definition {
inline void Policy_XP1::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Policy_XP1::GetMinimumGameEra() const { return m_MinimumGameEra.IsValid() ? m_MinimumGameEra.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Policy_XP1::GetMaximumGameEra() const { return m_MaximumGameEra.IsValid() ? m_MaximumGameEra.Get().c_str() : nullptr; }
}

// Linux XP2 RVA 0x20368a0
inline bool GameCore::Definition::Policy_XP1::IsRequiresDarkAge() const {
    return m_RequiresDarkAge;
}

// Linux XP2 RVA 0x20368b0
inline bool GameCore::Definition::Policy_XP1::IsRequiresGoldenAge() const {
    return m_RequiresGoldenAge;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231d4f0
inline const char * Policy_XP1::GetTypeName() const {
    return m_PolicyType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2205c50
void ResolveReferences_Policy_XP1MaximumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & policy_XP1, const GameCore::Definition::EraCollection & eraDefinitions);
// XP2 declaration 0x2205c60
void ResolveReferences_Policy_XP1MinimumGameEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Policy_XP1Collection & policy_XP1, const GameCore::Definition::EraCollection & eraDefinitions);

} // namespace GameCore::Definition
