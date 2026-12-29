#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Feature_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_FeatureTypeHash;
    ::String::Basic m_FeatureType;
    bool m_Eruptable : 1;
    bool m_ValidDistrictPlacement : 1;
    bool m_ValidForReplacement : 1;
    bool m_ValidWonderPlacement : 1;
    bool m_Volcano : 1;
public:
    // XP2 declaration 0x2234e30
    Feature_XP2() = default;
    // XP2 declaration 0x227bff0
    // XP2 declaration 0x227c020
    Feature_XP2(const GameCore::Definition::Feature_XP2 &);
    Feature_XP2(GameCore::Definition::Feature_XP2 &&);
    GameCore::Definition::Feature_XP2 & operator=(const GameCore::Definition::Feature_XP2 &);
    GameCore::Definition::Feature_XP2 & operator=(GameCore::Definition::Feature_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2234e70
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22cca70
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21d6c60
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c060
    const char * GetTypeName() const;
    // XP2 declaration 0x2dd94b0
    bool IsEruptable() const;
    // XP2 declaration 0x2234e80
    void SetIsEruptable(bool eruptable);
    const char * GetFeatureType() const;
    uint32 GetFeatureTypeHash() const;
    // XP2 declaration 0x21f9690
    void SetFeatureType(const char * featureType);
    // XP2 declaration 0x21d5aa0
    bool IsValidDistrictPlacement() const;
    // XP2 declaration 0x2234e90
    void SetIsValidDistrictPlacement(bool validDistrictPlacement);
    // XP2 declaration 0x2974e10
    bool IsValidForReplacement() const;
    // XP2 declaration 0x2234ea0
    void SetIsValidForReplacement(bool validForReplacement);
    // XP2 declaration 0x21d5550
    bool IsValidWonderPlacement() const;
    // XP2 declaration 0x2234eb0
    void SetIsValidWonderPlacement(bool validWonderPlacement);
    // XP2 declaration 0x2dd9880
    bool IsVolcano() const;
    // XP2 declaration 0x2234ec0
    void SetIsVolcano(bool volcano);
    // XP2 declaration 0x231c030
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Feature_XP2; }

namespace GameCore::Definition {

class Feature_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21f96d0
    static GameCore::Definition::Feature_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f97e0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f97f0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
