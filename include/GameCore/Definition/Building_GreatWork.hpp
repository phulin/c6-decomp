#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Building_GreatWork : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkSlotTypeHash{};
    std::int32_t m_NonUniquePersonTourism{};
    std::int32_t m_NonUniquePersonYield{};
    std::int32_t m_NumSlots{};
    std::int32_t m_ThemingTourismMultiplier{};
    std::int32_t m_ThemingYieldMultiplier{};
    std::string m_BuildingType{};
    std::string m_GreatWorkSlotType{};
    std::optional<std::string> m_ThemingBonusDescription{};
    bool m_ThemingSameEras{};
    bool m_ThemingSameObjectType{};
    bool m_ThemingUniqueCivs{};
    bool m_ThemingUniquePerson{};
    GreatWorkObjectTypeReferenceCollection m_ValidObjectTypes{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetNonUniquePersonTourism(std::int32_t nonUniquePersonTourism);
    void SetNonUniquePersonYield(std::int32_t nonUniquePersonYield);
    void SetNumSlots(std::int32_t numSlots);
    void SetIsThemingSameEras(bool themingSameEras);
    void SetIsThemingSameObjectType(bool themingSameObjectType);
    void SetThemingTourismMultiplier(std::int32_t themingTourismMultiplier);
    void SetIsThemingUniqueCivs(bool themingUniqueCivs);
    void SetIsThemingUniquePerson(bool themingUniquePerson);
    void SetThemingYieldMultiplier(std::int32_t themingYieldMultiplier);
    [[nodiscard]] const GreatWorkObjectTypeReferenceCollection& GetValidObjectTypes() const;
    void SetValidObjectTypes(GreatWorkObjectTypeReferenceCollection&& validObjectTypes);

    [[nodiscard]] bool IsThemingSameEras() const;
    [[nodiscard]] bool IsThemingSameObjectType() const;
    [[nodiscard]] bool IsThemingUniqueCivs() const;
    [[nodiscard]] bool IsThemingUniquePerson() const;

    [[nodiscard]] std::uint32_t GetGreatWorkSlotTypeHash() const;
    [[nodiscard]] std::int32_t GetNonUniquePersonTourism() const;
    [[nodiscard]] std::int32_t GetNonUniquePersonYield() const;
    [[nodiscard]] std::int32_t GetNumSlots() const;
    [[nodiscard]] std::int32_t GetThemingTourismMultiplier() const;
    [[nodiscard]] std::int32_t GetThemingYieldMultiplier() const;

    void SetBuildingType(const char * buildingType);
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    void SetThemingBonusDescription(const char * themingBonusDescription);
    Building_GreatWork();
    ~Building_GreatWork() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
