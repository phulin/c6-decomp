#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class Technology; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class UnitCommand final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CommandTypeHash;
    int32 m_MaxEra;
    ::String::Basic m_CommandType;
    ::String::Basic m_Description;
    ::String::Basic m_Icon;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_CategoryInUI;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_DisabledHelp;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Help;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_HotkeyId;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_InterfaceMode;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Sound;
    bool m_HoldCycling : 1;
    bool m_VisibleInUI : 1;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
public:
    // XP2 declaration 0x22757f0
    UnitCommand() = default;
    // XP2 declaration 0x2281620
    // XP2 declaration 0x22816b0
    UnitCommand(const GameCore::Definition::UnitCommand &);
    UnitCommand(GameCore::Definition::UnitCommand &&);
    GameCore::Definition::UnitCommand & operator=(const GameCore::Definition::UnitCommand &);
    GameCore::Definition::UnitCommand & operator=(GameCore::Definition::UnitCommand &&);
    // XP2 declaration 0x2296c50
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2275980
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x295cb60
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23136a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2313bd0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231efe0
    const char * GetTypeName() const;
    const char * GetCategoryInUI() const;
    // XP2 declaration 0x221c8f0
    void SetCategoryInUI(const char * categoryInUI);
    const char * GetCommandType() const;
    uint32 GetCommandTypeHash() const;
    // XP2 declaration 0x221c950
    void SetCommandType(const char * commandType);
    // XP2 declaration 0x295cb70
    const char * GetDescription() const;
    // XP2 declaration 0x221c990
    void SetDescription(const char * description);
    const char * GetDisabledHelp() const;
    // XP2 declaration 0x221c9b0
    void SetDisabledHelp(const char * disabledHelp);
    // XP2 declaration 0x2d7e910
    const char * GetHelp() const;
    // XP2 declaration 0x221ca10
    void SetHelp(const char * help);
    // XP2 declaration 0x2d8bed0
    bool IsHoldCycling() const;
    // XP2 declaration 0x2275990
    void SetIsHoldCycling(bool holdCycling);
    const char * GetHotkeyId() const;
    // XP2 declaration 0x221ca70
    void SetHotkeyId(const char * hotkeyId);
    const char * GetIcon() const;
    // XP2 declaration 0x221cad0
    void SetIcon(const char * icon);
    const char * GetInterfaceMode() const;
    // XP2 declaration 0x221caf0
    void SetInterfaceMode(const char * interfaceMode);
    // XP2 declaration 0x2d92740
    int32 GetMaxEra() const;
    // XP2 declaration 0x22759b0
    void SetMaxEra(int32 maxEra);
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x221cb50
    void SetPrereqCivic(const char * prereqCivic);
    const char * GetPrereqTech() const;
    // XP2 declaration 0x221cbc0
    void SetPrereqTech(const char * prereqTech);
    const char * GetSound() const;
    // XP2 declaration 0x221cc30
    void SetSound(const char * sound);
    bool IsVisibleInUI() const;
    // XP2 declaration 0x22759c0
    void SetIsVisibleInUI(bool visibleInUI);
    // XP2 declaration 0x2baa450
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2324e00
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2baa460
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x2324e30
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x231efb0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitCommand; }

namespace GameCore::Definition {

class UnitCommandCollectionBuilder {
public:
    // XP2 declaration 0x221cca0
    static GameCore::Definition::UnitCommand * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221cfc0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221cfd0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
inline void GameCore::Definition::UnitCommand::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitCommand::SetIsHoldCycling(bool holdCycling) {
    this->m_HoldCycling = holdCycling;
}
inline void GameCore::Definition::UnitCommand::SetMaxEra(int32 maxEra) {
    this->m_MaxEra = maxEra;
}
inline void GameCore::Definition::UnitCommand::SetIsVisibleInUI(bool visibleInUI) {
    this->m_VisibleInUI = visibleInUI;
}
inline int32 GameCore::Definition::UnitCommand::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::UnitCommand::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitCommand::GetTypeHash() const {
    return m_CommandTypeHash;
}
inline uint32 GameCore::Definition::UnitCommand::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline bool GameCore::Definition::UnitCommand::IsHoldCycling() const {
    return m_HoldCycling;
}
inline int32 GameCore::Definition::UnitCommand::GetMaxEra() const {
    return m_MaxEra;
}

namespace GameCore::Definition {
inline void UnitCommand::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * UnitCommand::GetTypeName() const {
    return m_CommandType.c_str();
}
}
namespace GameCore::Definition {
inline void UnitCommand::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void UnitCommand::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline const char * UnitCommand::GetDescription() const {
    return m_Description.c_str();
}
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * UnitCommand::GetPrereqCivicReference() const { return m_PrereqCivicReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * UnitCommand::GetPrereqTechReference() const { return m_PrereqTechReference; }
}
namespace GameCore::Definition {
inline const char * UnitCommand::GetHelp() const { return m_Help.IsValid() ? m_Help.Get().c_str() : nullptr; }
}

namespace Database { class IDatabaseConnection1; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

namespace GameCore::Definition {

// XP2 declaration 0x2211fe0
void ResolveReferences_UnitCommandPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCommandCollection & unitCommand, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2211ff0
void ResolveReferences_UnitCommandPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCommandCollection & unitCommand, const GameCore::Definition::TechnologyCollection & technologyDefinitions);

} // namespace GameCore::Definition
