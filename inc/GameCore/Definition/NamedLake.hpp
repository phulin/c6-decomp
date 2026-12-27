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

class NamedLake final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedLakeTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedLakeType;
    GameCore::Definition::CivilizationReferenceCollection m_LakeCivilizations;
public:
    // XP2 declaration 0x223fcf0
    NamedLake() = default;
    // XP2 declaration 0x227e2d0
    // XP2 declaration 0x227e310
    virtual ~NamedLake();
    NamedLake(const GameCore::Definition::NamedLake &);
    NamedLake(GameCore::Definition::NamedLake &&);
    GameCore::Definition::NamedLake & operator=(const GameCore::Definition::NamedLake &);
    GameCore::Definition::NamedLake & operator=(GameCore::Definition::NamedLake &&);
    // XP2 declaration 0x229a030
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223fd60
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2df2cf0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e9980
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22e9eb0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d170
    const char * GetTypeName() const;
    // XP2 declaration 0x2df2900
    const char * GetName() const;
    // XP2 declaration 0x2203990
    void SetName(const char * name);
    const char * GetNamedLakeType() const;
    uint32 GetNamedLakeTypeHash() const;
    // XP2 declaration 0x22039b0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x2df2d70
    const GameCore::Definition::CivilizationReferenceCollection & GetLakeCivilizations() const;
    // XP2 declaration 0x229a050
    void SetLakeCivilizations(GameCore::Definition::CivilizationReferenceCollection && lakeCivilizations);
    // XP2 declaration 0x231d140
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
