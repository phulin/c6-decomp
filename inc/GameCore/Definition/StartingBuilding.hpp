#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Building; }
namespace GameCore::Definition { class Difficulty; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class Era; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~StartingBuilding();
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
