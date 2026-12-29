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

class ScenarioSpecificCommand final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TargetHeuristicHash;
    ::String::Basic m_CommandName;
    ::String::Basic m_TraitName;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TargetHeuristic;
public:
    // XP2 declaration 0x226dc10
    ScenarioSpecificCommand() = default;
    // XP2 declaration 0x22801c0
    // XP2 declaration 0x2280200
    ScenarioSpecificCommand(const GameCore::Definition::ScenarioSpecificCommand &);
    ScenarioSpecificCommand(GameCore::Definition::ScenarioSpecificCommand &&);
    GameCore::Definition::ScenarioSpecificCommand & operator=(const GameCore::Definition::ScenarioSpecificCommand &);
    GameCore::Definition::ScenarioSpecificCommand & operator=(GameCore::Definition::ScenarioSpecificCommand &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226dc90
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23028d0
    void SetCollectionIndex(uint32 index);
    const char * GetCommandName() const;
    // XP2 declaration 0x2216fa0
    void SetCommandName(const char * commandName);
    const char * GetTargetHeuristic() const;
    uint32 GetTargetHeuristicHash() const;
    // XP2 declaration 0x2216fc0
    void SetTargetHeuristic(const char * targetHeuristic);
    const char * GetTraitName() const;
    // XP2 declaration 0x2217040
    void SetTraitName(const char * traitName);
    // XP2 declaration 0x231e220
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ScenarioSpecificCommand; }

namespace GameCore::Definition {

class ScenarioSpecificCommandCollectionBuilder {
public:
    // XP2 declaration 0x2217060
    static GameCore::Definition::ScenarioSpecificCommand * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2217140
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2217150
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ScenarioSpecificCommand::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::ScenarioSpecificCommand::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void ScenarioSpecificCommand::SetCommandName(const char * commandName) {
    if (commandName) {
        m_CommandName = commandName;
    } else {
        m_CommandName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ScenarioSpecificCommand::SetTraitName(const char * traitName) {
    if (traitName) {
        m_TraitName = traitName;
    } else {
        m_TraitName.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ScenarioSpecificCommand::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * ScenarioSpecificCommandCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ScenarioSpecificCommand";
}
}
namespace GameCore::Definition {
inline const char * ScenarioSpecificCommandCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommandName, TargetHeuristic, TraitName FROM ScenarioSpecificCommand ORDER BY rowid";
}
}
