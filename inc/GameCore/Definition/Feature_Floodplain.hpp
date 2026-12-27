#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class Feature_Floodplain final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_FeatureTypeHash;
    ::String::Basic m_FeatureType;
public:
    // XP2 declaration 0x2234af0
    Feature_Floodplain() = default;
    // XP2 declaration 0x227bf00
    // XP2 declaration 0x227bf30
    virtual ~Feature_Floodplain();
    Feature_Floodplain(const GameCore::Definition::Feature_Floodplain &);
    Feature_Floodplain(GameCore::Definition::Feature_Floodplain &&);
    GameCore::Definition::Feature_Floodplain & operator=(const GameCore::Definition::Feature_Floodplain &);
    GameCore::Definition::Feature_Floodplain & operator=(GameCore::Definition::Feature_Floodplain &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2234b30
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cb710
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22cbc40
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231bf90
    const char * GetTypeName() const;
    const char * GetFeatureType() const;
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f9350
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x231bf60
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
