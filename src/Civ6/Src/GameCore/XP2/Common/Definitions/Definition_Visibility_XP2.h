#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Visibility_XP2 final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_VisibilityTypeHash;
    ::String::Basic m_VisibilityType;
    bool m_EspionageViewAll : 1;
    bool m_EspionageViewCapital : 1;
public:
    // XP2 declaration 0x22777d0
    Visibility_XP2() = default;
    // XP2 declaration 0x2281d00
    // XP2 declaration 0x2281d30
    Visibility_XP2(const GameCore::Definition::Visibility_XP2 &);
    Visibility_XP2(GameCore::Definition::Visibility_XP2 &&);
    GameCore::Definition::Visibility_XP2 & operator=(const GameCore::Definition::Visibility_XP2 &);
    GameCore::Definition::Visibility_XP2 & operator=(GameCore::Definition::Visibility_XP2 &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2277810
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23180e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2318610
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231f350
    const char * GetTypeName() const;
    bool IsEspionageViewAll() const;
    // XP2 declaration 0x2277820
    void SetIsEspionageViewAll(bool espionageViewAll);
    bool IsEspionageViewCapital() const;
    // XP2 declaration 0x2277830
    void SetIsEspionageViewCapital(bool espionageViewCapital);
    const char * GetVisibilityType() const;
    uint32 GetVisibilityTypeHash() const;
    // XP2 declaration 0x221f0f0
    void SetVisibilityType(const char * visibilityType);
    // XP2 declaration 0x231f320
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Visibility_XP2; }

namespace GameCore::Definition {

class Visibility_XP2CollectionBuilder {
public:
    // XP2 declaration 0x221f130
    static GameCore::Definition::Visibility_XP2 * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221f1f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221f200
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
