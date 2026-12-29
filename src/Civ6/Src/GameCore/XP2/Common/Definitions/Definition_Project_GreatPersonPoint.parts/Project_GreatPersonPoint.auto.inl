#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project_GreatPersonPoint.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void Project_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Project_GreatPersonPoint::SetPointProgressionModel(const char * pointProgressionModel) {
    if (pointProgressionModel) {
        m_PointProgressionModel = pointProgressionModel;
        m_PointProgressionModelHash = GameCore::Utilities::MakeHash(pointProgressionModel);
    } else {
        m_PointProgressionModel.Empty();
        m_PointProgressionModelHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Project_GreatPersonPoint::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}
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
namespace GameCore::Definition {
}
