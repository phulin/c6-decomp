#include "GameCore/Definition/Project_GreatPersonPoint.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22069a0
void Project_GreatPersonPoint::SetGreatPersonClassType(const char* greatPersonClassType) {
    m_GreatPersonClassType = greatPersonClassType ? greatPersonClassType : "";
}

// Linux XP2 RVA 0x22069c0
void Project_GreatPersonPoint::SetPointProgressionModel(const char* pointProgressionModel) {
    m_PointProgressionModel = pointProgressionModel ? pointProgressionModel : "";
    m_PointProgressionModelHash = pointProgressionModel ? GameCore::Utilities::MakeHash(pointProgressionModel) : 0;
}

// Linux XP2 RVA 0x2206a00
void Project_GreatPersonPoint::SetProjectType(const char* projectType) {
    m_ProjectType = projectType ? projectType : "";
}

// Linux XP2 RVA 0x2243250
Project_GreatPersonPoint::Project_GreatPersonPoint() = default;

// Linux XP2 RVA 0x227ecf0
// Linux XP2 RVA 0x227ed30
Project_GreatPersonPoint::~Project_GreatPersonPoint() = default;

// Linux XP2 RVA 0x231d5a0
void Project_GreatPersonPoint::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x229b020
    [[nodiscard]] std::int32_t Project_GreatPersonPoint::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22432d0
    void Project_GreatPersonPoint::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x22f1c40
    void Project_GreatPersonPoint::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x22432e0
    void Project_GreatPersonPoint::SetPointProgressionParam1(std::int32_t pointProgressionParam1) { m_PointProgressionParam1 = pointProgressionParam1; }

    // Linux XP2 RVA 0x22432f0
    void Project_GreatPersonPoint::SetPoints(std::int32_t points) { m_Points = points; }

    // Linux XP2 RVA 0x229b920
    void Project_GreatPersonPoint::SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }

    // Linux XP2 RVA 0x229b950
    void Project_GreatPersonPoint::SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }

    // Linux XP2 RVA 0x21d60b0
    [[nodiscard]] const GreatPersonClass* Project_GreatPersonPoint::GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    // Linux XP2 RVA 0x2b148a0
    [[nodiscard]] std::uint32_t Project_GreatPersonPoint::GetPointProgressionModelHash() const { return m_PointProgressionModelHash; }

    // Linux XP2 RVA 0x21d60d0
    [[nodiscard]] std::int32_t Project_GreatPersonPoint::GetPointProgressionParam1() const { return m_PointProgressionParam1; }

    // Linux XP2 RVA 0x21d60c0
    [[nodiscard]] std::int32_t Project_GreatPersonPoint::GetPoints() const { return m_Points; }

}
