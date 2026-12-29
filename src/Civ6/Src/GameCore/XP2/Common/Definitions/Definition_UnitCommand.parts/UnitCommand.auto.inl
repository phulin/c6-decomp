#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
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
inline void UnitCommand::SetCommandType(const char * commandType) {
    if (commandType) {
        m_CommandType = commandType;
        m_CommandTypeHash = GameCore::Utilities::MakeHash(commandType);
    } else {
        m_CommandType.Empty();
        m_CommandTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitCommand::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitCommand::SetIcon(const char * icon) {
    if (icon) {
        m_Icon = icon;
    } else {
        m_Icon.Empty();
    }
}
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
namespace GameCore::Definition {
}
