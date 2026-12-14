#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GreatWork : public IProperties {
public:
    std::optional<std::string> m_Audio{};
    std::optional<std::string> m_EraType{};
    std::optional<std::string> m_Image{};
    std::optional<std::string> m_Quote{};

    std::int32_t m_DatabaseRowId{};
    BuildingReferenceCollection m_BuildingCollection{};
    const GreatPersonIndividual* m_GreatPersonReference{};

    // Linux XP2 RVA 0x2296140
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22389a0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22d8840
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x22389b0
    void SetTourism(std::int32_t tourism) { m_Tourism = tourism; }
    // Linux XP2 RVA 0x26d7520
    [[nodiscard]] const BuildingReferenceCollection& GetBuildingCollection() const { return m_BuildingCollection; }
    // Linux XP2 RVA 0x2296460
    void SetBuildingCollection(BuildingReferenceCollection&& buildingCollection) { m_BuildingCollection = std::move(buildingCollection); }
    // Linux XP2 RVA 0x2296490
    void SetEraReference(const Era* eraReference) { m_EraReference = eraReference; }
    // Linux XP2 RVA 0x20591c0
    [[nodiscard]] const GreatPersonIndividual* GetGreatPersonReference() const { return m_GreatPersonReference; }
    // Linux XP2 RVA 0x22964c0
    void SetGreatPersonReference(const GreatPersonIndividual* greatPersonReference) { m_GreatPersonReference = greatPersonReference; }
    // Linux XP2 RVA 0x22964f0
    void SetGreatWorkObjectReference(const GreatWorkObjectType* greatWorkObjectReference) { m_GreatWorkObjectReference = greatWorkObjectReference; }
    // Linux XP2 RVA 0x22967e0
    void SetYieldChanges(GreatWork_YieldChangeReferenceCollection&& yieldChanges) { m_YieldChanges = std::move(yieldChanges); }

    std::string m_GreatWorkObjectType{};
    std::string m_GreatWorkType{};
    std::string m_Name{};
    std::optional<std::string> m_GreatPersonIndividualType{};
    const Era* m_EraReference{};
    const GreatWorkObjectType* m_GreatWorkObjectReference{};
    DefinitionReferenceCollection<GreatWork_YieldChange> m_YieldChanges{};

    // Linux XP2 RVA 0x2059230
    [[nodiscard]] const Era* GetEraReference() const { return m_EraReference; }
    // Linux XP2 RVA 0x2869c90
    [[nodiscard]] const char* GetGreatPersonIndividualType() const { return m_GreatPersonIndividualType ? m_GreatPersonIndividualType->c_str() : nullptr; }
    // Linux XP2 RVA 0x203b8f0
    [[nodiscard]] const GreatWorkObjectType* GetGreatWorkObjectReference() const { return m_GreatWorkObjectReference; }
    // Linux XP2 RVA 0x2869ba0
    [[nodiscard]] const char* GetGreatWorkObjectType() const { return m_GreatWorkObjectType.c_str(); }
    // Linux XP2 RVA 0x264ce80
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x231c770
    [[nodiscard]] const char* GetTypeName() const { return m_GreatWorkType.c_str(); }
    // Linux XP2 RVA 0x20592c0
    [[nodiscard]] const DefinitionReferenceCollection<GreatWork_YieldChange>& GetYieldChanges() const { return m_YieldChanges; }

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_GreatWorkObjectTypeHash{};
    std::uint32_t m_GreatWorkTypeHash{};
    std::int32_t m_Tourism{};

    // Linux XP2 RVA 0x264cd10
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x264cd00
    [[nodiscard]] std::uint32_t GetGreatWorkObjectTypeHash() const { return m_GreatWorkObjectTypeHash; }
    // Linux XP2 RVA 0x297aa30
    [[nodiscard]] std::uint32_t GetGreatWorkTypeHash() const { return m_GreatWorkTypeHash; }
    // Linux XP2 RVA 0x2059310
    [[nodiscard]] std::int32_t GetTourism() const { return m_Tourism; }
    // Linux XP2 RVA 0x22d8d70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_GreatWorkTypeHash; }

    void SetAudio(const char * audio);
    void SetEraType(const char * eraType);
    void SetGreatPersonIndividualType(const char * greatPersonIndividualType);
    void SetGreatWorkObjectType(const char * greatWorkObjectType);
    void SetGreatWorkType(const char * greatWorkType);
    void SetImage(const char * image);
    void SetName(const char * name);
    void SetQuote(const char * quote);
    // XP2 declaration 0x2238860
    static void Construct();
    // XP2 declaration 0x227cdb0
    // XP2 declaration 0x227ce30
    void Destruct();
    // XP2 declaration 0x231c740
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetGreatWorkType() const;
};
}
