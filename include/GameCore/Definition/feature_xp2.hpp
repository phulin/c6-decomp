#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Feature_XP2 : public IProperties {
public:
    std::string m_FeatureType{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};

    // Linux XP2 RVA 0x2234e70
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22cca70
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2234e80
    void SetIsEruptable(bool eruptable) { m_Eruptable = eruptable; }
    // Linux XP2 RVA 0x2234e90
    void SetIsValidDistrictPlacement(bool validDistrictPlacement) { m_ValidDistrictPlacement = validDistrictPlacement; }
    // Linux XP2 RVA 0x2234ea0
    void SetIsValidForReplacement(bool validForReplacement) { m_ValidForReplacement = validForReplacement; }
    // Linux XP2 RVA 0x2234eb0
    void SetIsValidWonderPlacement(bool validWonderPlacement) { m_ValidWonderPlacement = validWonderPlacement; }
    // Linux XP2 RVA 0x2234ec0
    void SetIsVolcano(bool volcano) { m_Volcano = volcano; }

    bool m_ValidWonderPlacement{};
    bool m_ValidDistrictPlacement{};
    bool m_ValidForReplacement{};
    bool m_Eruptable{};
    bool m_Volcano{};

    // Linux XP2 RVA 0x2dd94b0
    [[nodiscard]] bool IsEruptable() const { return m_Eruptable; }
    // Linux XP2 RVA 0x21d5aa0
    [[nodiscard]] bool IsValidDistrictPlacement() const { return m_ValidDistrictPlacement; }
    // Linux XP2 RVA 0x2974e10
    [[nodiscard]] bool IsValidForReplacement() const { return m_ValidForReplacement; }
    // Linux XP2 RVA 0x21d5550
    [[nodiscard]] bool IsValidWonderPlacement() const { return m_ValidWonderPlacement; }
    // Linux XP2 RVA 0x2dd9880
    [[nodiscard]] bool IsVolcano() const { return m_Volcano; }

    std::uint32_t m_FeatureTypeHash{};

    // Linux XP2 RVA 0x21d6c60
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_FeatureTypeHash; }

    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2234e30
    static void Construct();
    // XP2 declaration 0x227bff0
    // XP2 declaration 0x227c020
    void Destruct();
    // XP2 declaration 0x231c030
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
