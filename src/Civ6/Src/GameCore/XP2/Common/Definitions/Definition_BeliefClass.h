#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class BeliefClass final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_BeliefClassTypeHash;
    int32 m_AdoptionOrder;
    int32 m_MaxInReligion;
    ::String::Basic m_BeliefClassType;
    ::String::Basic m_Name;
public:
    // XP2 declaration 0x22230c0
    BeliefClass() = default;
    // XP2 declaration 0x2278c20
    // XP2 declaration 0x2278c50
    BeliefClass(const GameCore::Definition::BeliefClass &);
    BeliefClass(GameCore::Definition::BeliefClass &&);
    GameCore::Definition::BeliefClass & operator=(const GameCore::Definition::BeliefClass &);
    GameCore::Definition::BeliefClass & operator=(GameCore::Definition::BeliefClass &&);
    // XP2 declaration 0x22840f0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2223120
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2179680
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22af090
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22af5c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231af00
    const char * GetTypeName() const;
    int32 GetAdoptionOrder() const;
    // XP2 declaration 0x2223130
    void SetAdoptionOrder(int32 adoptionOrder);
    const char * GetBeliefClassType() const;
    uint32 GetBeliefClassTypeHash() const;
    // XP2 declaration 0x21eb1b0
    void SetBeliefClassType(const char * beliefClassType);
    // XP2 declaration 0x2a17d70
    int32 GetMaxInReligion() const;
    // XP2 declaration 0x2223140
    void SetMaxInReligion(int32 maxInReligion);
    const char * GetName() const;
    // XP2 declaration 0x21eb1f0
    void SetName(const char * name);
    // XP2 declaration 0x231aed0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class BeliefClass; }

namespace GameCore::Definition {

class BeliefClassCollectionBuilder {
public:
    // XP2 declaration 0x21eb210
    static GameCore::Definition::BeliefClass * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21eb2f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21eb300
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::BeliefClass::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::BeliefClass::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::BeliefClass::SetAdoptionOrder(int32 adoptionOrder) {
    this->m_AdoptionOrder = adoptionOrder;
}
inline void GameCore::Definition::BeliefClass::SetMaxInReligion(int32 maxInReligion) {
    this->m_MaxInReligion = maxInReligion;
}
inline int32 GameCore::Definition::BeliefClass::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::BeliefClass::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::BeliefClass::GetTypeHash() const {
    return m_BeliefClassTypeHash;
}
inline int32 GameCore::Definition::BeliefClass::GetMaxInReligion() const {
    return m_MaxInReligion;
}

namespace GameCore::Definition {
inline void BeliefClass::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231af00
inline const char * BeliefClass::GetTypeName() const {
    return m_BeliefClassType.c_str();
}

} // namespace GameCore::Definition
