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

class NamedMountain final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedMountainTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedMountainType;
    GameCore::Definition::CivilizationReferenceCollection m_MountainCivilizations;
public:
    // XP2 declaration 0x2240010
    NamedMountain() = default;
    // XP2 declaration 0x227e380
    // XP2 declaration 0x227e3c0
    virtual ~NamedMountain();
    NamedMountain(const GameCore::Definition::NamedMountain &);
    NamedMountain(GameCore::Definition::NamedMountain &&);
    GameCore::Definition::NamedMountain & operator=(const GameCore::Definition::NamedMountain &);
    GameCore::Definition::NamedMountain & operator=(GameCore::Definition::NamedMountain &&);
    // XP2 declaration 0x229a140
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240080
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295db10
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ea4b0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ea9e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d1c0
    const char * GetTypeName() const;
    // XP2 declaration 0x295dc80
    const char * GetName() const;
    // XP2 declaration 0x2203be0
    void SetName(const char * name);
    const char * GetNamedMountainType() const;
    uint32 GetNamedMountainTypeHash() const;
    // XP2 declaration 0x2203c00
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x2df2c30
    const GameCore::Definition::CivilizationReferenceCollection & GetMountainCivilizations() const;
    // XP2 declaration 0x229a160
    void SetMountainCivilizations(GameCore::Definition::CivilizationReferenceCollection && mountainCivilizations);
    // XP2 declaration 0x231d190
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
