#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class StartEra_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_EraTypeHash;
    int32 m_DiploVP;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_EraType;
public:
    // XP2 declaration 0x226f080
    StartEra_XP2() = default;
    // XP2 declaration 0x22805e0
    // XP2 declaration 0x2280610
    StartEra_XP2(const GameCore::Definition::StartEra_XP2 &);
    StartEra_XP2(GameCore::Definition::StartEra_XP2 &&);
    GameCore::Definition::StartEra_XP2 & operator=(const GameCore::Definition::StartEra_XP2 &);
    GameCore::Definition::StartEra_XP2 & operator=(GameCore::Definition::StartEra_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226f0c0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2306e20
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2307350
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e5d0
    const char * GetTypeName() const;
    // XP2 declaration 0x2b2c3b0
    int32 GetDiploVP() const;
    // XP2 declaration 0x226f0d0
    void SetDiploVP(int32 diploVP);
    const char * GetEraType() const;
    uint32 GetEraTypeHash() const;
    // XP2 declaration 0x22183e0
    void SetEraType(const char * eraType);
    // XP2 declaration 0x231e5a0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class StartEra_XP2; }

namespace GameCore::Definition {

class StartEra_XP2CollectionBuilder {
public:
    // XP2 declaration 0x2218460
    static GameCore::Definition::StartEra_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2218520
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2218530
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::StartEra_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::StartEra_XP2::SetDiploVP(int32 diploVP) {
    this->m_DiploVP = diploVP;
}
inline void GameCore::Definition::StartEra_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::StartEra_XP2::GetTypeHash() const {
    return m_EraTypeHash;
}
namespace GameCore::Definition {
inline void StartEra_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

// Linux XP2 RVA 0x2b2c3b0
inline int32 GameCore::Definition::StartEra_XP2::GetDiploVP() const {
    return m_DiploVP;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231e5d0
inline const char * StartEra_XP2::GetTypeName() const {
    return m_EraType ? m_EraType.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition
