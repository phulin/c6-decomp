#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Feature_UnitMovement final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_FeatureTypeHash;
    ::String::Basic m_FeatureType;
    bool m_AllowDestination : 1;
    bool m_AllowPassthrough : 1;
public:
    // XP2 declaration 0x2234dc0
    Feature_UnitMovement() = default;
    // XP2 declaration 0x227bfa0
    // XP2 declaration 0x227bfd0
    Feature_UnitMovement(const GameCore::Definition::Feature_UnitMovement &);
    Feature_UnitMovement(GameCore::Definition::Feature_UnitMovement &&);
    GameCore::Definition::Feature_UnitMovement & operator=(const GameCore::Definition::Feature_UnitMovement &);
    GameCore::Definition::Feature_UnitMovement & operator=(GameCore::Definition::Feature_UnitMovement &&);
    // XP2 declaration 0x22932a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2234e00
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cc240
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22cc770
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c000
    const char * GetTypeName() const;
    // XP2 declaration 0x294ada0
    bool IsAllowDestination() const;
    // XP2 declaration 0x2234e10
    void SetIsAllowDestination(bool allowDestination);
    // XP2 declaration 0x294ad90
    bool IsAllowPassthrough() const;
    // XP2 declaration 0x2234e20
    void SetIsAllowPassthrough(bool allowPassthrough);
    const char * GetFeatureType() const;
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f9570
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x231bfd0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_UnitMovement; }

namespace GameCore::Definition {

class Feature_UnitMovementCollectionBuilder {
public:
    // XP2 declaration 0x21f95b0
    static GameCore::Definition::Feature_UnitMovement * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9670
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9680
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Feature_UnitMovement::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_UnitMovement::SetIsAllowDestination(bool allowDestination) {
    this->m_AllowDestination = allowDestination;
}
inline void GameCore::Definition::Feature_UnitMovement::SetIsAllowPassthrough(bool allowPassthrough) {
    this->m_AllowPassthrough = allowPassthrough;
}
inline int32 GameCore::Definition::Feature_UnitMovement::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Feature_UnitMovement::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Feature_UnitMovement::GetTypeHash() const {
    return m_FeatureTypeHash;
}

namespace GameCore::Definition {
inline void Feature_UnitMovement::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline bool Feature_UnitMovement::IsAllowDestination() const {
    return m_AllowDestination;
}
}
namespace GameCore::Definition {
inline bool Feature_UnitMovement::IsAllowPassthrough() const {
    return m_AllowPassthrough;
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c000
inline const char * Feature_UnitMovement::GetTypeName() const {
    return m_FeatureType.c_str();
}

} // namespace GameCore::Definition
