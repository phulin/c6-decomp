#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~Feature_UnitMovement();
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
