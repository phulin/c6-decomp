#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedDesert; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class NamedDesertCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedDesertType;
    const GameCore::Definition::NamedDesert * m_NamedDesertReference;
public:
    // XP2 declaration 0x223fb80
    NamedDesertCivilization() = default;
    // XP2 declaration 0x227e280
    // XP2 declaration 0x227e2b0
    virtual ~NamedDesertCivilization();
    NamedDesertCivilization(const GameCore::Definition::NamedDesertCivilization &);
    NamedDesertCivilization(GameCore::Definition::NamedDesertCivilization &&);
    GameCore::Definition::NamedDesertCivilization & operator=(const GameCore::Definition::NamedDesertCivilization &);
    GameCore::Definition::NamedDesertCivilization & operator=(GameCore::Definition::NamedDesertCivilization &&);
    // XP2 declaration 0x2299f80
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223fbe0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e9660
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2df2a70
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2203880
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedDesertType() const;
    // XP2 declaration 0x22038a0
    void SetNamedDesertType(const char * namedDesertType);
    // XP2 declaration 0x2df2a80
    const GameCore::Definition::NamedDesert * GetNamedDesertReference() const;
    // XP2 declaration 0x2299ff0
    void SetNamedDesertReference(const GameCore::Definition::NamedDesert * namedDesertReference);
    // XP2 declaration 0x231d130
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
