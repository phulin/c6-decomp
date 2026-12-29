#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Religion final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_ReligionTypeHash;
    ::String::Basic m_Color;
    ::String::Basic m_IconString;
    ::String::Basic m_Name;
    ::String::Basic m_ReligionType;
    bool m_Pantheon : 1;
    bool m_RequiresCustomName : 1;
public:
    // XP2 declaration 0x2246310
    Religion() = default;
    // XP2 declaration 0x227f970
    // XP2 declaration 0x227f9b0
    Religion(const GameCore::Definition::Religion &);
    Religion(GameCore::Definition::Religion &&);
    GameCore::Definition::Religion & operator=(const GameCore::Definition::Religion &);
    GameCore::Definition::Religion & operator=(GameCore::Definition::Religion &&);
    // XP2 declaration 0x2289ea0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22463a0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x217a490
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22fb990
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x217a740
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231dcc0
    const char * GetTypeName() const;
    const char * GetColor() const;
    // XP2 declaration 0x220a070
    void SetColor(const char * color);
    const char * GetIconString() const;
    // XP2 declaration 0x220a090
    void SetIconString(const char * iconString);
    // XP2 declaration 0x27673d0
    const char * GetName() const;
    // XP2 declaration 0x220a0b0
    void SetName(const char * name);
    bool IsPantheon() const;
    // XP2 declaration 0x22463b0
    void SetIsPantheon(bool pantheon);
    // XP2 declaration 0x29074a0
    const char * GetReligionType() const;
    // XP2 declaration 0x2907750
    uint32 GetReligionTypeHash() const;
    // XP2 declaration 0x220a0d0
    void SetReligionType(const char * religionType);
    // XP2 declaration 0x217a4e0
    bool IsRequiresCustomName() const;
    // XP2 declaration 0x22463c0
    void SetIsRequiresCustomName(bool requiresCustomName);
    // XP2 declaration 0x231dc90
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Religion; }

namespace GameCore::Definition {

class ReligionCollectionBuilder {
public:
    // XP2 declaration 0x220a110
    static GameCore::Definition::Religion * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x220a230
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x220a240
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x217a4e0
inline bool Religion::IsRequiresCustomName() const {
    return m_RequiresCustomName;
}

// Linux XP2 RVA 0x217a490
inline uint32 Religion::GetCollectionIndex() const {
    return m_CollectionIndex;
}

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::Religion::GetTypeHash() const {
    return m_ReligionTypeHash;
}
inline void GameCore::Definition::Religion::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Religion::SetIsPantheon(bool pantheon) {
    this->m_Pantheon = pantheon;
}
inline void GameCore::Definition::Religion::SetIsRequiresCustomName(bool requiresCustomName) {
    this->m_RequiresCustomName = requiresCustomName;
}
inline int32 GameCore::Definition::Religion::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Religion::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Religion::GetReligionTypeHash() const {
    return m_ReligionTypeHash;
}

namespace GameCore::Definition {
inline void Religion::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Religion::GetTypeName() const { return m_ReligionType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Religion::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline const char * Religion::GetReligionType() const { return m_ReligionType.c_str(); }
}
