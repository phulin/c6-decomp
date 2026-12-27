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

class NamedDesert final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedDesertTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedDesertType;
    GameCore::Definition::CivilizationReferenceCollection m_DesertCivilizations;
public:
    // XP2 declaration 0x223f9d0
    NamedDesert() = default;
    // XP2 declaration 0x227e220
    // XP2 declaration 0x227e260
    virtual ~NamedDesert();
    NamedDesert(const GameCore::Definition::NamedDesert &);
    NamedDesert(GameCore::Definition::NamedDesert &&);
    GameCore::Definition::NamedDesert & operator=(const GameCore::Definition::NamedDesert &);
    GameCore::Definition::NamedDesert & operator=(GameCore::Definition::NamedDesert &&);
    // XP2 declaration 0x2299f20
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223fa40
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295d8f0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e8e50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e9380
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d120
    const char * GetTypeName() const;
    // XP2 declaration 0x295da60
    const char * GetName() const;
    // XP2 declaration 0x2203740
    void SetName(const char * name);
    const char * GetNamedDesertType() const;
    uint32 GetNamedDesertTypeHash() const;
    // XP2 declaration 0x2203760
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x2df2b00
    const GameCore::Definition::CivilizationReferenceCollection & GetDesertCivilizations() const;
    // XP2 declaration 0x2299f40
    void SetDesertCivilizations(GameCore::Definition::CivilizationReferenceCollection && desertCivilizations);
    // XP2 declaration 0x231d0f0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
