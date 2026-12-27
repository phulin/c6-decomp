#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/CivilizationReferenceCollection.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class NamedOcean final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedOceanTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedOceanType;
    GameCore::Definition::CivilizationReferenceCollection m_OceanCivilizations;
public:
    // XP2 declaration 0x2240330
    NamedOcean() = default;
    // XP2 declaration 0x227e430
    // XP2 declaration 0x227e470
    virtual ~NamedOcean();
    NamedOcean(const GameCore::Definition::NamedOcean &);
    NamedOcean(GameCore::Definition::NamedOcean &&);
    GameCore::Definition::NamedOcean & operator=(const GameCore::Definition::NamedOcean &);
    GameCore::Definition::NamedOcean & operator=(GameCore::Definition::NamedOcean &&);
    // XP2 declaration 0x229a250
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22403a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2df2e30
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eafe0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22eb510
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d210
    const char * GetTypeName() const;
    // XP2 declaration 0x2df2a30
    const char * GetName() const;
    // XP2 declaration 0x2203e30
    void SetName(const char * name);
    const char * GetNamedOceanType() const;
    uint32 GetNamedOceanTypeHash() const;
    // XP2 declaration 0x2203e50
    void SetNamedOceanType(const char * namedOceanType);
    // XP2 declaration 0x2df2eb0
    const GameCore::Definition::CivilizationReferenceCollection & GetOceanCivilizations() const;
    // XP2 declaration 0x229a270
    void SetOceanCivilizations(GameCore::Definition::CivilizationReferenceCollection && oceanCivilizations);
    // XP2 declaration 0x231d1e0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
