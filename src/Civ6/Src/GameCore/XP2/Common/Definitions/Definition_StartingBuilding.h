#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Difficulty; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Era; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class StartingBuilding final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_Building;
    ::String::Basic m_Era;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_District;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MinDifficulty;
    bool m_MinorOnly : 1;
    const GameCore::Definition::Building * m_BuildingReference;
    const GameCore::Definition::Difficulty * m_DifficultyReference;
    const GameCore::Definition::District * m_DistrictReference;
    const GameCore::Definition::Era * m_EraReference;
public:
    // XP2 declaration 0x226f5c0
    StartingBuilding() = default;
    // XP2 declaration 0x22806d0
    // XP2 declaration 0x2280710
    StartingBuilding(const GameCore::Definition::StartingBuilding &);
    StartingBuilding(GameCore::Definition::StartingBuilding &&);
    GameCore::Definition::StartingBuilding & operator=(const GameCore::Definition::StartingBuilding &);
    GameCore::Definition::StartingBuilding & operator=(GameCore::Definition::StartingBuilding &&);
    // XP2 declaration 0x2286010
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x226f650
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2307c30
    void SetCollectionIndex(uint32 index);
    const char * GetBuilding() const;
    // XP2 declaration 0x2218740
    void SetBuilding(const char * building);
    const char * GetDistrict() const;
    // XP2 declaration 0x2218760
    void SetDistrict(const char * district);
    const char * GetEra() const;
    // XP2 declaration 0x22187c0
    void SetEra(const char * era);
    const char * GetMinDifficulty() const;
    // XP2 declaration 0x22187e0
    void SetMinDifficulty(const char * minDifficulty);
    // XP2 declaration 0x2b2c6a0
    bool IsMinorOnly() const;
    // XP2 declaration 0x226f660
    void SetIsMinorOnly(bool minorOnly);
    // XP2 declaration 0x2b2c670
    const GameCore::Definition::Building * GetBuildingReference() const;
    // XP2 declaration 0x23211d0
    void SetBuildingReference(const GameCore::Definition::Building * buildingReference);
    // XP2 declaration 0x2b2c690
    const GameCore::Definition::Difficulty * GetDifficultyReference() const;
    // XP2 declaration 0x2321200
    void SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference);
    // XP2 declaration 0x2b2c680
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x2321230
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    const GameCore::Definition::Era * GetEraReference() const;
    // XP2 declaration 0x2321260
    void SetEraReference(const GameCore::Definition::Era * eraReference);
    // XP2 declaration 0x231e680
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartingBuilding; }

namespace GameCore::Definition {

class StartingBuildingCollectionBuilder {
public:
    // XP2 declaration 0x2218840
    static GameCore::Definition::StartingBuilding * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218980
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218990
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
inline void GameCore::Definition::StartingBuilding::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartingBuilding::SetIsMinorOnly(bool minorOnly) {
    this->m_MinorOnly = minorOnly;
}
inline int32 GameCore::Definition::StartingBuilding::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::StartingBuilding::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline bool GameCore::Definition::StartingBuilding::IsMinorOnly() const {
    return m_MinorOnly;
}

namespace GameCore::Definition {
inline void StartingBuilding::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void StartingBuilding::SetBuildingReference(const GameCore::Definition::Building * buildingReference) { m_BuildingReference = buildingReference; }
}
namespace GameCore::Definition {
inline void StartingBuilding::SetDifficultyReference(const GameCore::Definition::Difficulty * difficultyReference) { m_DifficultyReference = difficultyReference; }
}
namespace GameCore::Definition {
inline void StartingBuilding::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void StartingBuilding::SetEraReference(const GameCore::Definition::Era * eraReference) { m_EraReference = eraReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Building * StartingBuilding::GetBuildingReference() const { return m_BuildingReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * StartingBuilding::GetDistrictReference() const { return m_DistrictReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Difficulty * StartingBuilding::GetDifficultyReference() const { return m_DifficultyReference; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211b80
void ResolveReferences_StartingBuildingBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & startingBuilding, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x2211b90
void ResolveReferences_StartingBuildingDifficultyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & startingBuilding, const GameCore::Definition::DifficultyCollection & difficultyDefinitions);
// XP2 declaration 0x2211ba0
void ResolveReferences_StartingBuildingDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & startingBuilding, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x2211bb0
void ResolveReferences_StartingBuildingEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBuildingCollection & startingBuilding, const GameCore::Definition::EraCollection & eraDefinitions);

} // namespace GameCore::Definition
