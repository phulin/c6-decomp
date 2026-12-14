#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_GreatPersonPoint : public IProperties {
public:
    std::string m_GreatPersonClassType{};
    std::string m_PointProgressionModel{};
    std::string m_ProjectType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    const Project* m_ProjectReference{};

    // Linux XP2 RVA 0x229b020
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22432d0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22f1c40
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22432e0
    void SetPointProgressionParam1(std::int32_t pointProgressionParam1) { m_PointProgressionParam1 = pointProgressionParam1; }
    // Linux XP2 RVA 0x22432f0
    void SetPoints(std::int32_t points) { m_Points = points; }
    // Linux XP2 RVA 0x229b920
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference) { m_GreatPersonClassReference = greatPersonClassReference; }
    // Linux XP2 RVA 0x229b950
    void SetProjectReference(const Project* projectReference) { m_ProjectReference = projectReference; }

    const GreatPersonClass* m_GreatPersonClassReference{};

    // Linux XP2 RVA 0x21d60b0
    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const { return m_GreatPersonClassReference; }

    std::uint32_t m_PointProgressionModelHash{};
    std::int32_t m_PointProgressionParam1{};
    std::int32_t m_Points{};

    // Linux XP2 RVA 0x2b148a0
    [[nodiscard]] std::uint32_t GetPointProgressionModelHash() const { return m_PointProgressionModelHash; }
    // Linux XP2 RVA 0x21d60d0
    [[nodiscard]] std::int32_t GetPointProgressionParam1() const { return m_PointProgressionParam1; }
    // Linux XP2 RVA 0x21d60c0
    [[nodiscard]] std::int32_t GetPoints() const { return m_Points; }

    void SetGreatPersonClassType(const char * greatPersonClassType);
    void SetPointProgressionModel(const char * pointProgressionModel);
    void SetProjectType(const char * projectType);
    // XP2 declaration 0x2243250
    static void Construct();
    // XP2 declaration 0x227ecf0
    // XP2 declaration 0x227ed30
    void Destruct();
    // XP2 declaration 0x231d5a0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
