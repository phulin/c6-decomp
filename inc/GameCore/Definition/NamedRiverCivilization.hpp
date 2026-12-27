#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedRiver; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class NamedRiverCivilization final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CivilizationType;
    ::String::Basic m_NamedRiverType;
    const GameCore::Definition::NamedRiver * m_NamedRiverReference;
public:
    // XP2 declaration 0x2240800
    NamedRiverCivilization() = default;
    // XP2 declaration 0x227e540
    // XP2 declaration 0x227e570
    virtual ~NamedRiverCivilization();
    NamedRiverCivilization(const GameCore::Definition::NamedRiverCivilization &);
    NamedRiverCivilization(GameCore::Definition::NamedRiverCivilization &&);
    GameCore::Definition::NamedRiverCivilization & operator=(const GameCore::Definition::NamedRiverCivilization &);
    GameCore::Definition::NamedRiverCivilization & operator=(GameCore::Definition::NamedRiverCivilization &&);
    // XP2 declaration 0x229a3c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240860
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ec320
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2dea240
    const char * GetCivilizationType() const;
    // XP2 declaration 0x22041c0
    void SetCivilizationType(const char * civilizationType);
    const char * GetNamedRiverType() const;
    // XP2 declaration 0x22041e0
    void SetNamedRiverType(const char * namedRiverType);
    // XP2 declaration 0x2dea250
    const GameCore::Definition::NamedRiver * GetNamedRiverReference() const;
    // XP2 declaration 0x229a430
    void SetNamedRiverReference(const GameCore::Definition::NamedRiver * namedRiverReference);
    // XP2 declaration 0x231d270
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition
