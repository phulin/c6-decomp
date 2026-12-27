#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedMountain; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class NamedMountainCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedMountainType;
    const GameCore::Definition::NamedMountain * m_NamedMountainReference;
public:
    // XP2 declaration 0x22401c0
    NamedMountainCivilization() = default;
    // XP2 declaration 0x227e3e0
    // XP2 declaration 0x227e410
    virtual ~NamedMountainCivilization();
    NamedMountainCivilization(const GameCore::Definition::NamedMountainCivilization &);
    NamedMountainCivilization(GameCore::Definition::NamedMountainCivilization &&);
    GameCore::Definition::NamedMountainCivilization & operator=(const GameCore::Definition::NamedMountainCivilization &);
    GameCore::Definition::NamedMountainCivilization & operator=(GameCore::Definition::NamedMountainCivilization &&);
    // XP2 declaration 0x229a1a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240220
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22eacc0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2ba0
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2203d20
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedMountainType() const;
    // XP2 declaration 0x2203d40
    void SetNamedMountainType(const char * namedMountainType);
    // XP2 declaration 0x2df2bb0
    const GameCore::Definition::NamedMountain * GetNamedMountainReference() const;
    // XP2 declaration 0x229a210
    void SetNamedMountainReference(const GameCore::Definition::NamedMountain * namedMountainReference);
    // XP2 declaration 0x231d1d0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
