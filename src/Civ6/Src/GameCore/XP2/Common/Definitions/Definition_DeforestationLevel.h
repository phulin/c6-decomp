#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class DeforestationLevel final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_DeforestationTypeHash;
    int32 m_DeforestationPointsPerTurn;
    int32 m_MaxDeforestationPercent;
    ::String::Basic m_DeforestationType;
    ::String::Basic m_Description;
    ::String::Basic m_Name;
public:
    // XP2 declaration 0x222b730
    DeforestationLevel() = default;
    // XP2 declaration 0x227a580
    // XP2 declaration 0x227a5c0
    DeforestationLevel(const GameCore::Definition::DeforestationLevel &);
    DeforestationLevel(GameCore::Definition::DeforestationLevel &&);
    GameCore::Definition::DeforestationLevel & operator=(const GameCore::Definition::DeforestationLevel &);
    GameCore::Definition::DeforestationLevel & operator=(GameCore::Definition::DeforestationLevel &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x222b7b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295e420
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bcb50
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22bd080
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231b750
    const char * GetTypeName() const;
    // XP2 declaration 0x2974510
    int32 GetDeforestationPointsPerTurn() const;
    // XP2 declaration 0x222b7c0
    void SetDeforestationPointsPerTurn(int32 deforestationPointsPerTurn);
    const char * GetDeforestationType() const;
    uint32 GetDeforestationTypeHash() const;
    // XP2 declaration 0x21f20e0
    void SetDeforestationType(const char * deforestationType);
    const char * GetDescription() const;
    // XP2 declaration 0x21f2120
    void SetDescription(const char * description);
    // XP2 declaration 0x2974500
    int32 GetMaxDeforestationPercent() const;
    // XP2 declaration 0x222b7d0
    void SetMaxDeforestationPercent(int32 maxDeforestationPercent);
    // XP2 declaration 0x295e590
    const char * GetName() const;
    // XP2 declaration 0x21f2140
    void SetName(const char * name);
    // XP2 declaration 0x231b720
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DeforestationLevel; }

namespace GameCore::Definition {

class DeforestationLevelCollectionBuilder {
public:
    // XP2 declaration 0x21f2160
    static GameCore::Definition::DeforestationLevel * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f2260
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f2270
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::DeforestationLevel::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::DeforestationLevel::SetDeforestationPointsPerTurn(int32 deforestationPointsPerTurn) {
    this->m_DeforestationPointsPerTurn = deforestationPointsPerTurn;
}
inline void GameCore::Definition::DeforestationLevel::SetMaxDeforestationPercent(int32 maxDeforestationPercent) {
    this->m_MaxDeforestationPercent = maxDeforestationPercent;
}
inline void GameCore::Definition::DeforestationLevel::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::DeforestationLevel::GetTypeHash() const {
    return m_DeforestationTypeHash;
}
inline uint32 GameCore::Definition::DeforestationLevel::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline int32 GameCore::Definition::DeforestationLevel::GetMaxDeforestationPercent() const {
    return m_MaxDeforestationPercent;
}
inline int32 GameCore::Definition::DeforestationLevel::GetDeforestationPointsPerTurn() const {
    return m_DeforestationPointsPerTurn;
}
namespace GameCore::Definition {
inline void DeforestationLevel::SetDeforestationType(const char * deforestationType) {
    if (deforestationType) {
        m_DeforestationType = deforestationType;
        m_DeforestationTypeHash = GameCore::Utilities::MakeHash(deforestationType);
    } else {
        m_DeforestationType.Empty();
        m_DeforestationTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void DeforestationLevel::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DeforestationLevel::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void DeforestationLevel::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * DeforestationLevel::GetTypeName() const {
    return m_DeforestationType.c_str();
}
}
namespace GameCore::Definition {
inline const char * DeforestationLevel::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
}
