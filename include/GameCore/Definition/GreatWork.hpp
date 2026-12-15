#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatWork : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkObjectTypeHash{};
    std::uint32_t m_GreatWorkTypeHash{};
    std::int32_t m_Tourism{};
    std::string m_GreatWorkObjectType{};
    std::string m_GreatWorkType{};
    std::string m_Name{};
    std::optional<std::string> m_Audio{};
    std::optional<std::string> m_EraType{};
    std::optional<std::string> m_GreatPersonIndividualType{};
    std::optional<std::string> m_Image{};
    std::optional<std::string> m_Quote{};
    BuildingReferenceCollection m_BuildingCollection{};
    const Era* m_EraReference{};
    const GreatPersonIndividual* m_GreatPersonReference{};
    const GreatWorkObjectType* m_GreatWorkObjectReference{};
    DefinitionReferenceCollection<GreatWork_YieldChange> m_YieldChanges{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetTourism(std::int32_t tourism);
    [[nodiscard]] const BuildingReferenceCollection& GetBuildingCollection() const;
    void SetBuildingCollection(BuildingReferenceCollection&& buildingCollection);
    void SetEraReference(const Era* eraReference);
    [[nodiscard]] const GreatPersonIndividual* GetGreatPersonReference() const;
    void SetGreatPersonReference(const GreatPersonIndividual* greatPersonReference);
    void SetGreatWorkObjectReference(const GreatWorkObjectType* greatWorkObjectReference);
    void SetYieldChanges(GreatWork_YieldChangeReferenceCollection&& yieldChanges);

    [[nodiscard]] const Era* GetEraReference() const;
    [[nodiscard]] const char* GetGreatPersonIndividualType() const;
    [[nodiscard]] const GreatWorkObjectType* GetGreatWorkObjectReference() const;
    [[nodiscard]] const char* GetGreatWorkObjectType() const;
    [[nodiscard]] const char* GetName() const;
    [[nodiscard]] const char* GetTypeName() const;
    [[nodiscard]] const DefinitionReferenceCollection<GreatWork_YieldChange>& GetYieldChanges() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const;
    [[nodiscard]] std::uint32_t GetGreatWorkTypeHash() const;
    [[nodiscard]] std::int32_t GetTourism() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetAudio(const char * audio);
    void SetEraType(const char * eraType);
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    void SetGreatWorkType(const char * greatWorkType);
    void SetImage(const char * image);
    void SetName(const char * name);
    void SetQuote(const char * quote);
    GreatWork();
    ~GreatWork() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetGreatWorkType() const;
};
}
