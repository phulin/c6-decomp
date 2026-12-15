#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Feature_XP2 : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_FeatureTypeHash{};
    std::string m_FeatureType{};
    bool m_Eruptable{};
    bool m_ValidDistrictPlacement{};
    bool m_ValidForReplacement{};
    bool m_ValidWonderPlacement{};
    bool m_Volcano{};

    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsEruptable(bool eruptable);
    void SetIsValidDistrictPlacement(bool validDistrictPlacement);
    void SetIsValidForReplacement(bool validForReplacement);
    void SetIsValidWonderPlacement(bool validWonderPlacement);
    void SetIsVolcano(bool volcano);

    [[nodiscard]] bool IsEruptable() const;
    [[nodiscard]] bool IsValidDistrictPlacement() const;
    [[nodiscard]] bool IsValidForReplacement() const;
    [[nodiscard]] bool IsValidWonderPlacement() const;
    [[nodiscard]] bool IsVolcano() const;

    [[nodiscard]] std::uint32_t GetTypeHash() const;

    void SetFeatureType(const char * featureType);
    Feature_XP2();
    ~Feature_XP2() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
};
}
