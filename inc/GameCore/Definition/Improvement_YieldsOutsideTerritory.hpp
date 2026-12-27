#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Improvement_YieldsOutsideTerritory final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ImprovementTypeHash;
    ::String::Basic m_ImprovementType;
public:
    // XP2 declaration 0x223d8b0
    Improvement_YieldsOutsideTerritory() = default;
    // XP2 declaration 0x227da70
    // XP2 declaration 0x227daa0
    virtual ~Improvement_YieldsOutsideTerritory();
    Improvement_YieldsOutsideTerritory(const GameCore::Definition::Improvement_YieldsOutsideTerritory &);
    Improvement_YieldsOutsideTerritory(GameCore::Definition::Improvement_YieldsOutsideTerritory &&);
    GameCore::Definition::Improvement_YieldsOutsideTerritory & operator=(const GameCore::Definition::Improvement_YieldsOutsideTerritory &);
    GameCore::Definition::Improvement_YieldsOutsideTerritory & operator=(GameCore::Definition::Improvement_YieldsOutsideTerritory &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d8f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e1740
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e1c70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231cc50
    const char * GetTypeName() const;
    const char * GetImprovementType() const;
    // XP2 declaration 0x289c440
    uint32 GetImprovementTypeHash() const;
    // XP2 declaration 0x2201190
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x231cc20
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
