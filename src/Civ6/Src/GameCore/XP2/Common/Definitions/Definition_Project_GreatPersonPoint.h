#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatPersonClass; }
namespace GameCore::Definition { class Project; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Project_GreatPersonPoint final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_PointProgressionModelHash;
    int32 m_PointProgressionParam1;
    int32 m_Points;
    ::String::Basic m_GreatPersonClassType;
    ::String::Basic m_PointProgressionModel;
    ::String::Basic m_ProjectType;
    const GameCore::Definition::GreatPersonClass * m_GreatPersonClassReference;
    const GameCore::Definition::Project * m_ProjectReference;
public:
    // XP2 declaration 0x2243250
    Project_GreatPersonPoint() = default;
    // XP2 declaration 0x227ecf0
    // XP2 declaration 0x227ed30
    Project_GreatPersonPoint(const GameCore::Definition::Project_GreatPersonPoint &);
    Project_GreatPersonPoint(GameCore::Definition::Project_GreatPersonPoint &&);
    GameCore::Definition::Project_GreatPersonPoint & operator=(const GameCore::Definition::Project_GreatPersonPoint &);
    GameCore::Definition::Project_GreatPersonPoint & operator=(GameCore::Definition::Project_GreatPersonPoint &&);
    // XP2 declaration 0x229b020
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22432d0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22f1c40
    void SetCollectionIndex(uint32 index);
    const char * GetGreatPersonClassType() const;
    // XP2 declaration 0x22069a0
    void SetGreatPersonClassType(const char * greatPersonClassType);
    const char * GetPointProgressionModel() const;
    // XP2 declaration 0x2b148a0
    uint32 GetPointProgressionModelHash() const;
    // XP2 declaration 0x22069c0
    void SetPointProgressionModel(const char * pointProgressionModel);
    // XP2 declaration 0x21d60d0
    int32 GetPointProgressionParam1() const;
    // XP2 declaration 0x22432e0
    void SetPointProgressionParam1(int32 pointProgressionParam1);
    // XP2 declaration 0x21d60c0
    int32 GetPoints() const;
    // XP2 declaration 0x22432f0
    void SetPoints(int32 points);
    const char * GetProjectType() const;
    // XP2 declaration 0x2206a00
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x21d60b0
    const GameCore::Definition::GreatPersonClass * GetGreatPersonClassReference() const;
    // XP2 declaration 0x229b920
    void SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
    const GameCore::Definition::Project * GetProjectReference() const;
    // XP2 declaration 0x229b950
    void SetProjectReference(const GameCore::Definition::Project * projectReference);
    // XP2 declaration 0x231d5a0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Project_GreatPersonPoint; }

namespace GameCore::Definition {

class Project_GreatPersonPointCollectionBuilder {
public:
    // XP2 declaration 0x2206a20
    static GameCore::Definition::Project_GreatPersonPoint * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2206b20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2206b30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

inline int32 GameCore::Definition::Project_GreatPersonPoint::GetPoints() const {
    return m_Points;
}
inline int32 GameCore::Definition::Project_GreatPersonPoint::GetPointProgressionParam1() const {
    return m_PointProgressionParam1;
}
inline void GameCore::Definition::Project_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Project_GreatPersonPoint::SetPointProgressionParam1(int32 pointProgressionParam1) {
    this->m_PointProgressionParam1 = pointProgressionParam1;
}
inline void GameCore::Definition::Project_GreatPersonPoint::SetPoints(int32 points) {
    this->m_Points = points;
}
inline int32 GameCore::Definition::Project_GreatPersonPoint::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Project_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Project_GreatPersonPoint::GetPointProgressionModelHash() const {
    return m_PointProgressionModelHash;
}
namespace GameCore::Definition {
inline const GameCore::Definition::GreatPersonClass * Project_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }
}

namespace GameCore::Definition {
inline void Project_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
}
namespace GameCore::Definition {
inline void Project_GreatPersonPoint::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }
}
namespace GameCore::Definition {
inline void Project_GreatPersonPoint::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2206b40
void ResolveReferences_Project_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & project_GreatPersonPoint, const GameCore::Definition::GreatPersonClassCollection & greatPersonClassDefinitions);
// XP2 declaration 0x2206b50
void ResolveReferences_Project_GreatPersonPointProjectReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Project_GreatPersonPointCollection & project_GreatPersonPoint, const GameCore::Definition::ProjectCollection & projectDefinitions);

} // namespace GameCore::Definition
