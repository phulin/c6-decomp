#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GreatWorkModifier final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GreatWorkType;
    ::String::Basic m_ModifierID;
public:
    // XP2 declaration 0x2238f20
    GreatWorkModifier() = default;
    // XP2 declaration 0x227ce80
    // XP2 declaration 0x227ceb0
    GreatWorkModifier(const GameCore::Definition::GreatWorkModifier &);
    GreatWorkModifier(GameCore::Definition::GreatWorkModifier &&);
    GameCore::Definition::GreatWorkModifier & operator=(const GameCore::Definition::GreatWorkModifier &);
    GameCore::Definition::GreatWorkModifier & operator=(GameCore::Definition::GreatWorkModifier &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2238f80
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22da6b0
    void SetCollectionIndex(uint32 index);
    const char * GetGreatWorkType() const;
    // XP2 declaration 0x21fd960
    void SetGreatWorkType(const char * greatWorkType);
    const char * GetModifierID() const;
    // XP2 declaration 0x21fd980
    void SetModifierID(const char * modifierID);
    // XP2 declaration 0x231c880
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GreatWorkModifier; }

namespace GameCore::Definition {

class GreatWorkModifierCollectionBuilder {
public:
    // XP2 declaration 0x21fd9a0
    static GameCore::Definition::GreatWorkModifier * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fda40
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fda50
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GreatWorkModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GreatWorkModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GreatWorkModifier::SetGreatWorkType(const char * greatWorkType) {
    if (greatWorkType) {
        m_GreatWorkType = greatWorkType;
    } else {
        m_GreatWorkType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GreatWorkModifier::SetModifierID(const char * modifierID) {
    if (modifierID) {
        m_ModifierID = modifierID;
    } else {
        m_ModifierID.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GreatWorkModifier::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline GameCore::Definition::GreatWorkModifier * GreatWorkModifierCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2238f20
    auto* row = new GreatWorkModifier();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatWorkType(query->GetText(1));
    row->SetModifierID(query->GetText(2));
    return row;
}
}
namespace GameCore::Definition {
inline const char * GreatWorkModifierCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GreatWorkModifiers";
}
}
namespace GameCore::Definition {
inline const char * GreatWorkModifierCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatWorkType, ModifierID FROM GreatWorkModifiers ORDER BY rowid";
}
}
