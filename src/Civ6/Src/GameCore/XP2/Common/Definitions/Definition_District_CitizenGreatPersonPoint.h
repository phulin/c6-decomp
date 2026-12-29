#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class GreatPersonClass; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class District_CitizenGreatPersonPoint final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PointsPerTurn;
    ::String::Basic m_DistrictType;
    ::String::Basic m_GreatPersonClassType;
    const GameCore::Definition::District * m_DistrictReference;
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;
public:
    // XP2 declaration 0x2230410
    District_CitizenGreatPersonPoint() = default;
    // XP2 declaration 0x227b190
    // XP2 declaration 0x227b1c0
    District_CitizenGreatPersonPoint(const GameCore::Definition::District_CitizenGreatPersonPoint &);
    District_CitizenGreatPersonPoint(GameCore::Definition::District_CitizenGreatPersonPoint &&);
    GameCore::Definition::District_CitizenGreatPersonPoint & operator=(const GameCore::Definition::District_CitizenGreatPersonPoint &);
    GameCore::Definition::District_CitizenGreatPersonPoint & operator=(GameCore::Definition::District_CitizenGreatPersonPoint &&);
    // XP2 declaration 0x228dd40
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2230470
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3950
    void SetCollectionIndex(uint32 index);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5690
    void SetDistrictType(const char * districtType);
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21f56b0
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x2b14670
    int32 GetPointsPerTurn() const;
    // XP2 declaration 0x2230480
    void SetPointsPerTurn(int32 pointsPerTurn);
    // XP2 declaration 0x2b14650
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x228faf0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x2b14660
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x228fb20
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x231baa0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_CitizenGreatPersonPoint; }

namespace GameCore::Definition {

class District_CitizenGreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21f56d0
    static GameCore::Definition::District_CitizenGreatPersonPoint * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5790
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f57a0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
