#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Optional.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~ScenarioSpecificCommand();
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
