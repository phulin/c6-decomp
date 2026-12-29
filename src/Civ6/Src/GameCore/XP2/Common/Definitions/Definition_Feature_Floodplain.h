#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_Floodplain; }

namespace GameCore::Definition {

class Feature_FloodplainCollectionBuilder {
public:
    // XP2 declaration 0x21f9390
    static GameCore::Definition::Feature_Floodplain * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f9410
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f9420
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Feature_Floodplain::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Feature_Floodplain::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Feature_Floodplain::GetTypeHash() const {
    return m_FeatureTypeHash;
}

namespace GameCore::Definition {
inline void Feature_Floodplain::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231bf90
inline const char * Feature_Floodplain::GetTypeName() const {
    return m_FeatureType.c_str();
}

} // namespace GameCore::Definition
