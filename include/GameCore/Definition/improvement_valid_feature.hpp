#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Improvement_ValidFeature : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    const Feature* m_FeatureReference{};

    // Linux XP2 RVA 0x2298dc0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x223cb70
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22e02f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2298de0
    void SetFeatureReference(const Feature* featureReference) { m_FeatureReference = featureReference; }
    // Linux XP2 RVA 0x2298e10
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x2298e40
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    std::string m_FeatureType{};
    std::string m_ImprovementType{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x2a3e500
    [[nodiscard]] const char* GetFeatureType() const { return m_FeatureType.c_str(); }
    // Linux XP2 RVA 0x2a3e510
    [[nodiscard]] const char* GetImprovementType() const { return m_ImprovementType.c_str(); }
    // Linux XP2 RVA 0x2a3e540
    [[nodiscard]] const char* GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a3e520
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2a3e570
    [[nodiscard]] const char* GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x2a3e530
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }

    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2a3e4f0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }

    // XP2 declaration 0x22008d0
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x22008f0
    void SetImprovementType(const char * improvementType);
    // XP2 declaration 0x2200910
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x2200970
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x223cae0
    static void Construct();
    // XP2 declaration 0x227d8c0
    // XP2 declaration 0x227d900
    void Destruct();
    // XP2 declaration 0x231cb60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
};
}
