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

class District_GreatPersonPoint final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_PointsPerTurn;
    ::String::Basic m_DistrictType;
    ::String::Basic m_GreatPersonClassType;
    const GameCore::Definition::District * m_DistrictReference;
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;
public:
    // XP2 declaration 0x2230910
    District_GreatPersonPoint() = default;
    // XP2 declaration 0x227b230
    // XP2 declaration 0x227b260
    District_GreatPersonPoint(const GameCore::Definition::District_GreatPersonPoint &);
    District_GreatPersonPoint(GameCore::Definition::District_GreatPersonPoint &&);
    GameCore::Definition::District_GreatPersonPoint & operator=(const GameCore::Definition::District_GreatPersonPoint &);
    GameCore::Definition::District_GreatPersonPoint & operator=(GameCore::Definition::District_GreatPersonPoint &&);
    // XP2 declaration 0x228e7c0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2230970
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22c3f50
    void SetCollectionIndex(uint32 index);
    const char * GetDistrictType() const;
    // XP2 declaration 0x21f5930
    void SetDistrictType(const char * districtType);
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x21f5950
    void SetGreatPersonClassType(const char * greatPersonClassType);
    // XP2 declaration 0x21d5960
    int32 GetPointsPerTurn() const;
    // XP2 declaration 0x2230980
    void SetPointsPerTurn(int32 pointsPerTurn);
    // XP2 declaration 0x2b14600
    const GameCore::Definition::District * GetDistrictReference() const;
    // XP2 declaration 0x228fbf0
    void SetDistrictReference(const GameCore::Definition::District * districtReference);
    // XP2 declaration 0x21d5950
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x228fc20
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    // XP2 declaration 0x231bac0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District_GreatPersonPoint; }

namespace GameCore::Definition {

class District_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x21f5970
    static GameCore::Definition::District_GreatPersonPoint * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f5a30
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f5a40
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
