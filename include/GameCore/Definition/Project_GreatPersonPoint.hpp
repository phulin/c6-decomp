#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Project_GreatPersonPoint : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_PointProgressionModelHash{};
    std::int32_t m_PointProgressionParam1{};
    std::int32_t m_Points{};
    std::string m_GreatPersonClassType{};
    std::string m_PointProgressionModel{};
    std::string m_ProjectType{};
    const GreatPersonClass* m_GreatPersonClassReference{};
    const Project* m_ProjectReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetPointProgressionParam1(std::int32_t pointProgressionParam1);
    void SetPoints(std::int32_t points);
    void SetGreatPersonClassReference(const GreatPersonClass* greatPersonClassReference);
    void SetProjectReference(const Project* projectReference);

    [[nodiscard]] const GreatPersonClass* GetGreatPersonClassReference() const;

    [[nodiscard]] std::uint32_t GetPointProgressionModelHash() const;
    [[nodiscard]] std::int32_t GetPointProgressionParam1() const;
    [[nodiscard]] std::int32_t GetPoints() const;

    void SetGreatPersonClassType(const char * greatPersonClassType);
    void SetPointProgressionModel(const char * pointProgressionModel);
    void SetProjectType(const char * projectType);
    Project_GreatPersonPoint();
    ~Project_GreatPersonPoint() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
