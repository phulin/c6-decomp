#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GoodyHutSubType_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_SubTypeGoodyHutHash;
    ::String::Basic m_SubTypeGoodyHut;
    bool m_CityState : 1;
    bool m_StrategicResources : 1;
public:
    // XP2 declaration 0x2235ba0
    GoodyHutSubType_XP2() = default;
    // XP2 declaration 0x227c410
    // XP2 declaration 0x227c440
    GoodyHutSubType_XP2(const GameCore::Definition::GoodyHutSubType_XP2 &);
    GoodyHutSubType_XP2(GameCore::Definition::GoodyHutSubType_XP2 &&);
    GameCore::Definition::GoodyHutSubType_XP2 & operator=(const GameCore::Definition::GoodyHutSubType_XP2 &);
    GameCore::Definition::GoodyHutSubType_XP2 & operator=(GameCore::Definition::GoodyHutSubType_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2235be0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d0470
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x22d09a0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231c290
    const char * GetTypeName() const;
    // XP2 declaration 0x2b07c60
    bool IsCityState() const;
    // XP2 declaration 0x2235bf0
    void SetIsCityState(bool cityState);
    // XP2 declaration 0x2b07c70
    bool IsStrategicResources() const;
    // XP2 declaration 0x2235c00
    void SetIsStrategicResources(bool strategicResources);
    const char * GetSubTypeGoodyHut() const;
    uint32 GetSubTypeGoodyHutHash() const;
    // XP2 declaration 0x21fa560
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    // XP2 declaration 0x231c260
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GoodyHutSubType_XP2; }

namespace GameCore::Definition {

class GoodyHutSubType_XP2CollectionBuilder {
public:
    // XP2 declaration 0x21fa5a0
    static GameCore::Definition::GoodyHutSubType_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fa660
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fa670
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::GoodyHutSubType_XP2::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GoodyHutSubType_XP2::SetIsCityState(bool cityState) {
    this->m_CityState = cityState;
}
inline void GameCore::Definition::GoodyHutSubType_XP2::SetIsStrategicResources(bool strategicResources) {
    this->m_StrategicResources = strategicResources;
}
inline void GameCore::Definition::GoodyHutSubType_XP2::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::GoodyHutSubType_XP2::GetTypeHash() const {
    return m_SubTypeGoodyHutHash;
}
inline bool GameCore::Definition::GoodyHutSubType_XP2::IsCityState() const {
    return m_CityState;
}
inline bool GameCore::Definition::GoodyHutSubType_XP2::IsStrategicResources() const {
    return m_StrategicResources;
}
namespace GameCore::Definition {
inline void GoodyHutSubType_XP2::SetSubTypeGoodyHut(const char * subTypeGoodyHut) {
    if (subTypeGoodyHut) {
        m_SubTypeGoodyHut = subTypeGoodyHut;
        m_SubTypeGoodyHutHash = GameCore::Utilities::MakeHash(subTypeGoodyHut);
    } else {
        m_SubTypeGoodyHut.Empty();
        m_SubTypeGoodyHutHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void GoodyHutSubType_XP2::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}
