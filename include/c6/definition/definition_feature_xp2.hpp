#pragma once

#include "c6/definition/references.hpp"
#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Feature_XP2 : public IProperties {
public:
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

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_XP2
    // XP2 declaration 0x2234e30
    Feature_XP2();
    // XP2 declaration 0x227bff0
    // XP2 declaration 0x227c020
    virtual ~Feature_XP2();  // virtual slot 0
    // No separate body
    Feature_XP2(const GameCore::Definition::Feature_XP2 &);
    // No separate body
    Feature_XP2(GameCore::Definition::Feature_XP2 &&);
    // No separate body
    GameCore::Definition::Feature_XP2 & operator=(const GameCore::Definition::Feature_XP2 &);
    // No separate body
    GameCore::Definition::Feature_XP2 & operator=(GameCore::Definition::Feature_XP2 &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2234e70
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cca70
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231c060
    const char * GetTypeName() const;
    // XP2 declaration 0x2234e80
    void SetIsEruptable(bool eruptable);
    // No separate body
    const char * GetFeatureType() const;
    // No separate body
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f9690
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x2234e90
    void SetIsValidDistrictPlacement(bool validDistrictPlacement);
    // XP2 declaration 0x2234ea0
    void SetIsValidForReplacement(bool validForReplacement);
    // XP2 declaration 0x2234eb0
    void SetIsValidWonderPlacement(bool validWonderPlacement);
    // XP2 declaration 0x2234ec0
    void SetIsVolcano(bool volcano);
    // XP2 declaration 0x231c030
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_FeatureType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_XP2CollectionBuilder
namespace GameCore::Definition {
class Feature_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f96d0
    static GameCore::Definition::Feature_XP2 * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f97e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f97f0
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
