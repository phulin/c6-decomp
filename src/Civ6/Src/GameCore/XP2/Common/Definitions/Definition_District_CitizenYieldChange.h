#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class District_CitizenYieldChange final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_YieldTypeHash;
    int32 m_YieldChange;
    ::String::Basic m_DistrictType;
    ::String::Basic m_YieldType;
    const GameCore::Definition::District * m_DistrictReference;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2230690
    District_CitizenYieldChange() = default;
    // XP2 declaration 0x227b1e0
    // XP2 declaration 0x227b210
    District_CitizenYieldChange(const GameCore::Definition::District_CitizenYieldChange &);
    District_CitizenYieldChange(GameCore::Definition::District_CitizenYieldChange &&);
    GameCore::Definition::District_CitizenYieldChange & operator=(const GameCore::Definition::District_CitizenYieldChange &);
    GameCore::Definition::District_CitizenYieldChange & operator=(GameCore::Definition::District_CitizenYieldChange &&);
    // XP2 declaration 0x228e0c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22306f0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3c50
    void SetCollectionIndex(uint32 index);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f57d0
    void SetDistrictType(const char * districtType);
    // XP2 declaration 0x2bf6950
    int32 GetYieldChange() const;
    // XP2 declaration 0x2230700
    void SetYieldChange(int32 yieldChange);
    const char * GetYieldType() const;
    // XP2 declaration 0x2bf6940
    uint32 GetYieldTypeHash() const;
    // XP2 declaration 0x21f57f0
    void SetYieldType(const char * yieldType);
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x228fb70
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x228fba0
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231bab0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_CitizenYieldChange; }

namespace GameCore::Definition {

class District_CitizenYieldChangeCollectionBuilder {
public:
    // XP2 declaration 0x21f5830
    static GameCore::Definition::District_CitizenYieldChange * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f58f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5900
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
inline void GameCore::Definition::District_CitizenYieldChange::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::District_CitizenYieldChange::SetYieldChange(int32 yieldChange) {
    this->m_YieldChange = yieldChange;
}
inline int32 GameCore::Definition::District_CitizenYieldChange::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::District_CitizenYieldChange::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::District_CitizenYieldChange::GetYieldTypeHash() const {
    return m_YieldTypeHash;
}
inline int32 GameCore::Definition::District_CitizenYieldChange::GetYieldChange() const {
    return m_YieldChange;
}

namespace GameCore::Definition {
inline void District_CitizenYieldChange::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void District_CitizenYieldChange::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline void District_CitizenYieldChange::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f5910
void ResolveReferences_District_CitizenYieldChangeDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenYieldChangeCollection & district_CitizenYieldChange, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21f5920
void ResolveReferences_District_CitizenYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenYieldChangeCollection & district_CitizenYieldChange, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
