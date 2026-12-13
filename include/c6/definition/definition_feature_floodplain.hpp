#pragma once

#include "c6/definition/definition_i_properties.hpp"

namespace GameCore::Definition {
class Feature_Floodplain : public IProperties {
public:
    std::uint32_t m_FeatureTypeHash{};

    // Linux XP2 RVA 0x22cbc40
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_FeatureTypeHash; }

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_Floodplain
    // XP2 declaration 0x2234af0
    Feature_Floodplain();
    // XP2 declaration 0x227bf00
    // XP2 declaration 0x227bf30
    virtual ~Feature_Floodplain();  // virtual slot 0
    // No separate body
    Feature_Floodplain(const GameCore::Definition::Feature_Floodplain &);
    // No separate body
    Feature_Floodplain(GameCore::Definition::Feature_Floodplain &&);
    // No separate body
    GameCore::Definition::Feature_Floodplain & operator=(const GameCore::Definition::Feature_Floodplain &);
    // No separate body
    GameCore::Definition::Feature_Floodplain & operator=(GameCore::Definition::Feature_Floodplain &&);
    // No separate body
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2234b30
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cb710
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231bf90
    const char * GetTypeName() const;
    // No separate body
    const char * GetFeatureType() const;
    // No separate body
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f9350
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x231bf60
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_CollectionIndex;  // offset 0x14
    String::Basic m_FeatureType;  // offset 0x20
#endif // XP2 scaffold
};
}

#if 0 // XP2 scaffold
// GameCore::Definition::Feature_FloodplainCollectionBuilder
namespace GameCore::Definition {
class Feature_FloodplainCollectionBuilder {
public:
    // XP2 declaration 0x21f9390
    static GameCore::Definition::Feature_Floodplain * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9410
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9420
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold
