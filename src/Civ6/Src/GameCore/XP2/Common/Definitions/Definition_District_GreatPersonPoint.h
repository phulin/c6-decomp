#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class GreatPersonClass; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::District_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::District_GreatPersonPoint::SetPointsPerTurn(int32 pointsPerTurn) {
    this->m_PointsPerTurn = pointsPerTurn;
}
inline int32 GameCore::Definition::District_GreatPersonPoint::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::District_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void District_GreatPersonPoint::SetDistrictReference(const GameCore::Definition::District * districtReference) { m_DistrictReference = districtReference; }
}
namespace GameCore::Definition {
inline void District_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
}
namespace GameCore::Definition {
inline void District_GreatPersonPoint::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * District_GreatPersonPoint::GetDistrictReference() const { return m_DistrictReference; }
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d5950
inline const GameCore::Definition::GreatPersonClass * District_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x21d5960
inline int32 District_GreatPersonPoint::GetPointsPerTurn() const {
    return m_PointsPerTurn;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x21f5a50
void ResolveReferences_District_GreatPersonPointDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_GreatPersonPointCollection & district_GreatPersonPoint, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x21f5a60
void ResolveReferences_District_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_GreatPersonPointCollection & district_GreatPersonPoint, const GameCore::Definition::GreatPersonClassCollection & greatPersonClassDefinitions);

} // namespace GameCore::Definition
