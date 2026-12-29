#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civilization; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void StartBiasRiver::SetCivilizationType(const char * civilizationType) {
    if (civilizationType) {
        m_CivilizationType = civilizationType;
        m_CivilizationTypeHash = GameCore::Utilities::MakeHash(civilizationType);
    } else {
        m_CivilizationType.Empty();
        m_CivilizationTypeHash = 0;
    }
}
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
}

namespace GameCore::Definition {
inline const char * StartBiasRiverCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartBiasRivers";
}
}
namespace GameCore::Definition {
inline const char * StartBiasRiverCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivilizationType, Tier FROM StartBiasRivers ORDER BY rowid";
}
}
