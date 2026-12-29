#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class MutuallyExclusiveDistrict final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_District;
    ::String::Basic m_MutuallyExclusiveDistrict;
    const GameCore::Definition::District * m_DistrictReference;
    const GameCore::Definition::District * m_MutuallyExclusiveDistrictReference;
public:
    // XP2 declaration 0x223f760
    MutuallyExclusiveDistrict() = default;
    // XP2 declaration 0x227e1d0
    // XP2 declaration 0x227e200
    MutuallyExclusiveDistrict(const GameCore::Definition::MutuallyExclusiveDistrict &);
    MutuallyExclusiveDistrict(GameCore::Definition::MutuallyExclusiveDistrict &&);
    GameCore::Definition::MutuallyExclusiveDistrict & operator=(const GameCore::Definition::MutuallyExclusiveDistrict &);
    GameCore::Definition::MutuallyExclusiveDistrict & operator=(GameCore::Definition::MutuallyExclusiveDistrict &&);
    // XP2 declaration 0x228eb40
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x223f7c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e8b30
    void SetCollectionIndex(uint32 index);
    const char * GetDistrict() const;
    // XP2 declaration 0x2203620
    void SetDistrict(const char * district);
    const char * GetMutuallyExclusiveDistrict() const;
    // XP2 declaration 0x2203640
    void SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict);
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x2299eb0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x285fcd0
    const GameCore::Definition::District * GetMutuallyExclusiveDistrictReference() const;
    // XP2 declaration 0x2299ee0
    void SetMutuallyExclusiveDistrictReference(const GameCore::Definition::District * mutuallyExclusiveDistrictReference);
    // XP2 declaration 0x231d0e0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class MutuallyExclusiveDistrict; }

namespace GameCore::Definition {

class MutuallyExclusiveDistrictCollectionBuilder {
public:
    // XP2 declaration 0x2203660
    static GameCore::Definition::MutuallyExclusiveDistrict * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2203700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2203710
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::MutuallyExclusiveDistrict::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::MutuallyExclusiveDistrict::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::MutuallyExclusiveDistrict::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void MutuallyExclusiveDistrict::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrictReference(const GameCore::Definition::District * mutuallyExclusiveDistrictReference) { m_MutuallyExclusiveDistrictReference = mutuallyExclusiveDistrictReference; }
}
namespace GameCore::Definition {
inline void MutuallyExclusiveDistrict::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * MutuallyExclusiveDistrict::GetMutuallyExclusiveDistrictReference() const { return m_MutuallyExclusiveDistrictReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2203720
void ResolveReferences_MutuallyExclusiveDistrictDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & mutuallyExclusiveDistrict, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x2203730
void ResolveReferences_MutuallyExclusiveDistrictMutuallyExclusiveDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & mutuallyExclusiveDistrict, const GameCore::Definition::DistrictCollection & districtDefinitions);

} // namespace GameCore::Definition
