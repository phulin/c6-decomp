#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatPersonClass : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatPersonClassTypeHash{};
    std::uint32_t m_UnitTypeHash{};
    std::optional<std::int32_t> m_MaxPlayerInstances{};
    std::string m_ActionIcon{};
    std::string m_DistrictType{};
    std::string m_GreatPersonClassType{};
    std::string m_IconString{};
    std::string m_Name{};
    std::string m_UnitType{};
    std::optional<std::string> m_PseudoYieldType{};
    bool m_AvailableInTimeline{};
    bool m_GenerateDuplicateIndividuals{};
    const District* m_DistrictReference{};
    DefinitionReferenceCollection<ExcludedGreatPersonClass> m_ExclusionReference{};
    const PseudoYield* m_PseudoYieldReference{};
    const Unit* m_UnitReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsAvailableInTimeline(bool availableInTimeline);
    void SetIsGenerateDuplicateIndividuals(bool generateDuplicateIndividuals);
    void SetMaxPlayerInstances(const std::optional<std::int32_t>& maxPlayerInstances);
    void SetDistrictReference(const District* districtReference);
    void SetExclusionReference(ExcludedGreatPersonClassReferenceCollection&& exclusionReference);
    void SetPseudoYieldReference(const PseudoYield* pseudoYieldReference);
    void SetUnitReference(const Unit* unitReference);

    [[nodiscard]] const District* GetDistrictReference() const;
    [[nodiscard]] const DefinitionReferenceCollection<ExcludedGreatPersonClass>& GetExclusionReference() const;
    [[nodiscard]] const char* GetGreatPersonClassType() const;
    [[nodiscard]] std::optional<std::int32_t> GetMaxPlayerInstances() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const Unit* GetUnitReference() const;
    [[nodiscard]] bool IsAvailableInTimeline() const;
    [[nodiscard]] bool IsGenerateDuplicateIndividuals() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetGreatPersonClassTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const;

    void SetActionIcon(const char * actionIcon);
    void SetDistrictType(const char * districtType);
    void SetGreatPersonClassType(const char * greatPersonClassType);
    void SetIconString(const char * iconString);
    void SetName(const char * name);
    void SetPseudoYieldType(const char * pseudoYieldType);
    void SetUnitType(const char * unitType);
    GreatPersonClass();
    ~GreatPersonClass() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetIconString() const;
};
}
