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

class NamedSea final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedSeaTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedSeaType;
    GameCore::Definition::CivilizationReferenceCollection m_SeaCivilizations;
public:
    // XP2 declaration 0x2240970
    NamedSea() = default;
    // XP2 declaration 0x227e590
    // XP2 declaration 0x227e5d0
    virtual ~NamedSea();
    NamedSea(const GameCore::Definition::NamedSea &);
    NamedSea(GameCore::Definition::NamedSea &&);
    GameCore::Definition::NamedSea & operator=(const GameCore::Definition::NamedSea &);
    GameCore::Definition::NamedSea & operator=(GameCore::Definition::NamedSea &&);
    // XP2 declaration 0x229a470
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22409e0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2df2f70
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ec640
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ecb70
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d2b0
    const char * GetTypeName() const;
    // XP2 declaration 0x2df29a0
    const char * GetName() const;
    // XP2 declaration 0x22042d0
    void SetName(const char * name);
    const char * GetNamedSeaType() const;
    uint32 GetNamedSeaTypeHash() const;
    // XP2 declaration 0x22042f0
    void SetNamedSeaType(const char * namedSeaType);
    // XP2 declaration 0x2df2ff0
    const GameCore::Definition::CivilizationReferenceCollection & GetSeaCivilizations() const;
    // XP2 declaration 0x229a490
    void SetSeaCivilizations(GameCore::Definition::CivilizationReferenceCollection && seaCivilizations);
    // XP2 declaration 0x231d280
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
