#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedVolcano; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class NamedVolcanoCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedVolcanoType;
    const GameCore::Definition::NamedVolcano * m_NamedVolcanoReference;
public:
    // XP2 declaration 0x2240e40
    NamedVolcanoCivilization() = default;
    // XP2 declaration 0x227e6a0
    // XP2 declaration 0x227e6d0
    virtual ~NamedVolcanoCivilization();
    NamedVolcanoCivilization(const GameCore::Definition::NamedVolcanoCivilization &);
    NamedVolcanoCivilization(GameCore::Definition::NamedVolcanoCivilization &&);
    GameCore::Definition::NamedVolcanoCivilization & operator=(const GameCore::Definition::NamedVolcanoCivilization &);
    GameCore::Definition::NamedVolcanoCivilization & operator=(GameCore::Definition::NamedVolcanoCivilization &&);
    // XP2 declaration 0x229a5e0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240ea0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ed980
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2dd9650
    const char * GetCivilizationType() const;
    // XP2 declaration 0x2204660
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedVolcanoType() const;
    // XP2 declaration 0x2204680
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2dd9660
    const GameCore::Definition::NamedVolcano * GetNamedVolcanoReference() const;
    // XP2 declaration 0x229a650
    void SetNamedVolcanoReference(const GameCore::Definition::NamedVolcano * namedVolcanoReference);
    // XP2 declaration 0x231d310
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
