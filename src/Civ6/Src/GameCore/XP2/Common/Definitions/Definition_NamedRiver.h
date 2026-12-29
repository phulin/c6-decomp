#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedRiver; }

namespace GameCore::Definition {

class NamedRiverCollectionBuilder {
public:
    // XP2 declaration 0x22040e0
    static GameCore::Definition::NamedRiver * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204190
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22041a0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x295dd30
inline uint32 NamedRiver::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2dea2f0
inline const CivilizationReferenceCollection & NamedRiver::GetRiverCivilizations() const {
    return m_RiverCivilizations;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::NamedRiver::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedRiver::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedRiver::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedRiver::GetTypeHash() const {
    return m_NamedRiverTypeHash;
}

namespace GameCore::Definition {
inline void NamedRiver::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedRiver::GetTypeName() const {
    return m_NamedRiverType.c_str();
}
}
namespace GameCore::Definition {
inline const char * NamedRiver::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline void NamedRiver::SetRiverCivilizations(CivilizationReferenceCollection && riverCivilizations) {
    m_RiverCivilizations = std::move(riverCivilizations);
}
}

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x22041b0
void ResolveReferences_NamedRiverRiverCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedRiverCollection & namedRiver, const GameCore::Definition::CivilizationCollection & civilizationDefinitions);

} // namespace GameCore::Definition
