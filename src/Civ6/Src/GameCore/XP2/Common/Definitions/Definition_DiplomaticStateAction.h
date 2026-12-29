#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticAction; }
namespace GameCore::Definition { class DiplomaticState; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class DiplomaticStateAction final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Cost;
    int32 m_DiplomaticActionType;
    int32 m_StateType;
    int32 m_Worth;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TransitionToState;
    bool m_AiAllowed : 1;
    bool m_TeamOnly : 1;
    const GameCore::Definition::DiplomaticAction * m_DiplomaticActionReference;
    const GameCore::Definition::DiplomaticState * m_TransitionStateReference;
public:
    // XP2 declaration 0x222ce20
    DiplomaticStateAction() = default;
    // XP2 declaration 0x227a930
    // XP2 declaration 0x227a960
    DiplomaticStateAction(const GameCore::Definition::DiplomaticStateAction &);
    DiplomaticStateAction(GameCore::Definition::DiplomaticStateAction &&);
    GameCore::Definition::DiplomaticStateAction & operator=(const GameCore::Definition::DiplomaticStateAction &);
    GameCore::Definition::DiplomaticStateAction & operator=(GameCore::Definition::DiplomaticStateAction &&);
    // XP2 declaration 0x228c2b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222ce60
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22bfee0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2096bd0
    bool IsAiAllowed() const;
    // XP2 declaration 0x222ce70
    void SetIsAiAllowed(bool aiAllowed);
    // XP2 declaration 0x208c4e0
    int32 GetCost() const;
    // XP2 declaration 0x222ce80
    void SetCost(int32 cost);
    int32 GetDiplomaticActionType() const;
    // XP2 declaration 0x222ce90
    void SetDiplomaticActionType(int32 diplomaticActionType);
    int32 GetStateType() const;
    // XP2 declaration 0x222cea0
    void SetStateType(int32 stateType);
    // XP2 declaration 0x2ab7040
    bool IsTeamOnly() const;
    // XP2 declaration 0x222ceb0
    void SetIsTeamOnly(bool teamOnly);
    const char * GetTransitionToState() const;
    // XP2 declaration 0x21f35c0
    void SetTransitionToState(const char * transitionToState);
    // XP2 declaration 0x208c500
    int32 GetWorth() const;
    // XP2 declaration 0x222cec0
    void SetWorth(int32 worth);
    // XP2 declaration 0x208c4d0
    const GameCore::Definition::DiplomaticAction * GetDiplomaticActionReference() const;
    // XP2 declaration 0x228c980
    void SetDiplomaticActionReference(const GameCore::Definition::DiplomaticAction * diplomaticActionReference);
    // XP2 declaration 0x2096be0
    const GameCore::Definition::DiplomaticState * GetTransitionStateReference() const;
    // XP2 declaration 0x228c9b0
    void SetTransitionStateReference(const GameCore::Definition::DiplomaticState * transitionStateReference);
    // XP2 declaration 0x231b8f0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class DiplomaticStateAction; }

namespace GameCore::Definition {

class DiplomaticStateActionCollectionBuilder {
public:
    // XP2 declaration 0x21f3620
    static GameCore::Definition::DiplomaticStateAction * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f3770
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f3780
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition
