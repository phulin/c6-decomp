#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatWorkObjectType : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkObjectTypeHash{};
    std::int32_t m_Value{};
    std::string m_GreatWorkObjectType{};
    std::string m_IconString{};
    std::string m_Name{};
    std::string m_PseudoYieldType{};
    DefinitionReferenceCollection<Building> m_BuildingCollection{};
    const PseudoYield* m_PseudoYieldReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetValue(std::int32_t value);
    void SetBuildingCollection(BuildingReferenceCollection&& buildingCollection);
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const;
    void SetPseudoYieldReference(const PseudoYield* pseudoYieldReference);

    [[nodiscard]] const DefinitionReferenceCollection<Building>& GetBuildingCollection() const;
    [[nodiscard]] const char* GetGreatWorkObjectType() const;
    [[nodiscard]] const char* GetIconString() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const char* GetTypeName() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    void SetIconString(const char * iconString);
    void SetName(const char * name);
    void SetPseudoYieldType(const char * pseudoYieldType);
    GreatWorkObjectType();
    ~GreatWorkObjectType() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
};
}
