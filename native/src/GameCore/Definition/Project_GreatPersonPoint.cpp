#include "String/BasicT.inl"
#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x21d60c0
int32 GameCore::Definition::Project_GreatPersonPoint::GetPoints() const {
    return m_Points;
}

// Linux XP2 RVA 0x21d60d0
int32 GameCore::Definition::Project_GreatPersonPoint::GetPointProgressionParam1() const {
    return m_PointProgressionParam1;
}

// Linux XP2 RVA 0x22432d0
void GameCore::Definition::Project_GreatPersonPoint::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x22432e0
void GameCore::Definition::Project_GreatPersonPoint::SetPointProgressionParam1(int32 pointProgressionParam1) {
    this->m_PointProgressionParam1 = pointProgressionParam1;
}

// Linux XP2 RVA 0x22432f0
void GameCore::Definition::Project_GreatPersonPoint::SetPoints(int32 points) {
    this->m_Points = points;
}

// Linux XP2 RVA 0x229b020
int32 GameCore::Definition::Project_GreatPersonPoint::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x22f1c40
void GameCore::Definition::Project_GreatPersonPoint::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2b148a0
uint32 GameCore::Definition::Project_GreatPersonPoint::GetPointProgressionModelHash() const {
    return m_PointProgressionModelHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21d60b0
const GameCore::Definition::GreatPersonClass * Project_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

// Linux XP2 RVA 0x22069a0
void Project_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}

// Linux XP2 RVA 0x22069c0
void Project_GreatPersonPoint::SetPointProgressionModel(const char * pointProgressionModel) {
    if (pointProgressionModel) {
        m_PointProgressionModel = pointProgressionModel;
        m_PointProgressionModelHash = GameCore::Utilities::MakeHash(pointProgressionModel);
    } else {
        m_PointProgressionModel.Empty();
        m_PointProgressionModelHash = 0;
    }
}

// Linux XP2 RVA 0x2206a00
void Project_GreatPersonPoint::SetProjectType(const char * projectType) {
    if (projectType) {
        m_ProjectType = projectType;
    } else {
        m_ProjectType.Empty();
    }
}

// Linux XP2 RVA 0x229b920
void Project_GreatPersonPoint::SetGreatPersonClassReference(const GameCore::Definition::GreatPersonClass * greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

// Linux XP2 RVA 0x229b950
void Project_GreatPersonPoint::SetProjectReference(const GameCore::Definition::Project * projectReference) { m_ProjectReference = projectReference; }

// Linux XP2 RVA 0x231d5a0
void Project_GreatPersonPoint::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2243250
Project_GreatPersonPoint::Project_GreatPersonPoint() = default;

// Linux XP2 RVA 0x227ecf0
// Linux XP2 RVA 0x227ed30
Project_GreatPersonPoint::~Project_GreatPersonPoint() = default;

} // namespace GameCore::Definition
