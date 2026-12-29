#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civilization; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class StartBiasRiver final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CivilizationTypeHash;
    int32 m_Tier;
    ::String::Basic m_CivilizationType;
    const GameCore::Definition::Civilization * m_CivilizationReference;
public:
    // XP2 declaration 0x226ea10
    StartBiasRiver() = default;
    // XP2 declaration 0x22804f0
    // XP2 declaration 0x2280520
    StartBiasRiver(const GameCore::Definition::StartBiasRiver &);
    StartBiasRiver(GameCore::Definition::StartBiasRiver &&);
    GameCore::Definition::StartBiasRiver & operator=(const GameCore::Definition::StartBiasRiver &);
    GameCore::Definition::StartBiasRiver & operator=(GameCore::Definition::StartBiasRiver &&);
    // XP2 declaration 0x228a920
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226ea50
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2305ac0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2305ff0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e4e0
    const char * GetTypeName() const;
    const char * GetCivilizationType() const;
    uint32 GetCivilizationTypeHash() const;
    // XP2 declaration 0x2217e80
    void SetCivilizationType(const char * civilizationType);
    int32 GetTier() const;
    // XP2 declaration 0x226ea60
    void SetTier(int32 tier);
    const GameCore::Definition::Civilization * GetCivilizationReference() const;
    // XP2 declaration 0x2321050
    void SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference);
    // XP2 declaration 0x231e4b0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartBiasRiver; }

namespace GameCore::Definition {

class StartBiasRiverCollectionBuilder {
public:
    // XP2 declaration 0x2217ec0
    static GameCore::Definition::StartBiasRiver * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217f60
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217f70
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::StartBiasRiver::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartBiasRiver::SetTier(int32 tier) {
    this->m_Tier = tier;
}
inline int32 GameCore::Definition::StartBiasRiver::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartBiasRiver::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::StartBiasRiver::GetTypeHash() const {
    return m_CivilizationTypeHash;
}

namespace GameCore::Definition {
inline void StartBiasRiver::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void StartBiasRiver::SetCivilizationReference(const GameCore::Definition::Civilization * civilizationReference) { m_CivilizationReference = civilizationReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e4e0
inline const char * StartBiasRiver::GetTypeName() const {
    return m_CivilizationType.c_str();
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211b00
void ResolveReferences_StartBiasRiverCivilizationReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartBiasRiverCollection & startBiasRiver, const GameCore::Definition::CivilizationCollection & civilizationDefinitions);

} // namespace GameCore::Definition
