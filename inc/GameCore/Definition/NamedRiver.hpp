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

class NamedRiver final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedRiverTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedRiverType;
    GameCore::Definition::CivilizationReferenceCollection m_RiverCivilizations;
public:
    // XP2 declaration 0x2240650
    NamedRiver() = default;
    // XP2 declaration 0x227e4e0
    // XP2 declaration 0x227e520
    virtual ~NamedRiver();
    NamedRiver(const GameCore::Definition::NamedRiver &);
    NamedRiver(GameCore::Definition::NamedRiver &&);
    GameCore::Definition::NamedRiver & operator=(const GameCore::Definition::NamedRiver &);
    GameCore::Definition::NamedRiver & operator=(GameCore::Definition::NamedRiver &&);
    // XP2 declaration 0x229a360
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22406c0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295dd30
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ebb10
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ec040
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d260
    const char * GetTypeName() const;
    // XP2 declaration 0x295dea0
    const char * GetName() const;
    // XP2 declaration 0x2204080
    void SetName(const char * name);
    const char * GetNamedRiverType() const;
    uint32 GetNamedRiverTypeHash() const;
    // XP2 declaration 0x22040a0
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2dea2f0
    const GameCore::Definition::CivilizationReferenceCollection & GetRiverCivilizations() const;
    // XP2 declaration 0x229a380
    void SetRiverCivilizations(GameCore::Definition::CivilizationReferenceCollection && riverCivilizations);
    // XP2 declaration 0x231d230
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
