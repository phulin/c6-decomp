#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedLake; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class NamedLakeCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedLakeType;
    const GameCore::Definition::NamedLake * m_NamedLakeReference;
public:
    // XP2 declaration 0x223fea0
    NamedLakeCivilization() = default;
    // XP2 declaration 0x227e330
    // XP2 declaration 0x227e360
    virtual ~NamedLakeCivilization();
    NamedLakeCivilization(const GameCore::Definition::NamedLakeCivilization &);
    NamedLakeCivilization(GameCore::Definition::NamedLakeCivilization &&);
    GameCore::Definition::NamedLakeCivilization & operator=(const GameCore::Definition::NamedLakeCivilization &);
    GameCore::Definition::NamedLakeCivilization & operator=(GameCore::Definition::NamedLakeCivilization &&);
    // XP2 declaration 0x229a090
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223ff00
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ea190
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2cd0
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2203ad0
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedLakeType() const;
    // XP2 declaration 0x2203af0
    void SetNamedLakeType(const char * namedLakeType);
    // XP2 declaration 0x2df2ce0
    const GameCore::Definition::NamedLake * GetNamedLakeReference() const;
    // XP2 declaration 0x229a100
    void SetNamedLakeReference(const GameCore::Definition::NamedLake * namedLakeReference);
    // XP2 declaration 0x231d180
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
