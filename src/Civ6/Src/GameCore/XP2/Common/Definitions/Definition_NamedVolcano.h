#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class NamedVolcano final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_NamedVolcanoTypeHash;
    ::String::Basic m_Name;
    ::String::Basic m_NamedVolcanoType;
    GameCore::Definition::CivilizationReferenceCollection m_VolcanoCivilizations;
public:
    // XP2 declaration 0x2240c90
    NamedVolcano() = default;
    // XP2 declaration 0x227e640
    // XP2 declaration 0x227e680
    NamedVolcano(const GameCore::Definition::NamedVolcano &);
    NamedVolcano(GameCore::Definition::NamedVolcano &&);
    GameCore::Definition::NamedVolcano & operator=(const GameCore::Definition::NamedVolcano &);
    GameCore::Definition::NamedVolcano & operator=(GameCore::Definition::NamedVolcano &&);
    // XP2 declaration 0x229a580
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2240d00
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2907600
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ed170
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22ed6a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231d300
    const char * GetTypeName() const;
    // XP2 declaration 0x295dee0
    const char * GetName() const;
    // XP2 declaration 0x2204520
    void SetName(const char * name);
    const char * GetNamedVolcanoType() const;
    uint32 GetNamedVolcanoTypeHash() const;
    // XP2 declaration 0x2204540
    void SetNamedVolcanoType(const char * namedVolcanoType);
    // XP2 declaration 0x2dd96e0
    const GameCore::Definition::CivilizationReferenceCollection & GetVolcanoCivilizations() const;
    // XP2 declaration 0x229a5a0
    void SetVolcanoCivilizations(GameCore::Definition::CivilizationReferenceCollection && volcanoCivilizations);
    // XP2 declaration 0x231d2d0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class NamedVolcano; }

namespace GameCore::Definition {

class NamedVolcanoCollectionBuilder {
public:
    // XP2 declaration 0x2204580
    static GameCore::Definition::NamedVolcano * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2204630
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2204640
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::NamedVolcano::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::NamedVolcano::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::NamedVolcano::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::NamedVolcano::GetTypeHash() const {
    return m_NamedVolcanoTypeHash;
}

namespace GameCore::Definition {
inline void NamedVolcano::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * NamedVolcano::GetTypeName() const {
    return m_NamedVolcanoType.c_str();
}
}
namespace GameCore::Definition {
inline const char * NamedVolcano::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline void NamedVolcano::SetVolcanoCivilizations(CivilizationReferenceCollection && volcanoCivilizations) {
    m_VolcanoCivilizations = std::move(volcanoCivilizations);
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2907600
inline uint32 NamedVolcano::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2dd96e0
inline const CivilizationReferenceCollection & NamedVolcano::GetVolcanoCivilizations() const {
    return m_VolcanoCivilizations;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2204650
void ResolveReferences_NamedVolcanoVolcanoCivilizations(::Database::IDatabaseConnection1 * db, GameCore::Definition::NamedVolcanoCollection & namedVolcano, const GameCore::Definition::CivilizationCollection & civilizationDefinitions);

} // namespace GameCore::Definition
