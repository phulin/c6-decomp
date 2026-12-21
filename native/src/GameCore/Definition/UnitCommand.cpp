#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitCommand.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x2275980
void GameCore::Definition::UnitCommand::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2275990
void GameCore::Definition::UnitCommand::SetIsHoldCycling(bool holdCycling) {
    this->m_HoldCycling = holdCycling;
}

// Linux XP2 RVA 0x22759b0
void GameCore::Definition::UnitCommand::SetMaxEra(int32 maxEra) {
    this->m_MaxEra = maxEra;
}

// Linux XP2 RVA 0x22759c0
void GameCore::Definition::UnitCommand::SetIsVisibleInUI(bool visibleInUI) {
    this->m_VisibleInUI = visibleInUI;
}

// Linux XP2 RVA 0x2296c50
int32 GameCore::Definition::UnitCommand::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x23136a0
void GameCore::Definition::UnitCommand::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2313bd0
uint32 GameCore::Definition::UnitCommand::GetTypeHash() const {
    return m_CommandTypeHash;
}

// Linux XP2 RVA 0x295cb60
uint32 GameCore::Definition::UnitCommand::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2d8bed0
bool GameCore::Definition::UnitCommand::IsHoldCycling() const {
    return m_HoldCycling;
}

// Linux XP2 RVA 0x2d92740
int32 GameCore::Definition::UnitCommand::GetMaxEra() const {
    return m_MaxEra;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c8f0
void UnitCommand::SetCategoryInUI(const char * categoryInUI) {
    if (categoryInUI) m_CategoryInUI = categoryInUI;
    else m_CategoryInUI.Clear();
}

// Linux XP2 RVA 0x221c950
void UnitCommand::SetCommandType(const char * commandType) {
    if (commandType) {
        m_CommandType = commandType;
        m_CommandTypeHash = GameCore::Utilities::MakeHash(commandType);
    } else {
        m_CommandType.Empty();
        m_CommandTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221c990
void UnitCommand::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x221c9b0
void UnitCommand::SetDisabledHelp(const char * disabledHelp) {
    if (disabledHelp) m_DisabledHelp = disabledHelp;
    else m_DisabledHelp.Clear();
}

// Linux XP2 RVA 0x221ca10
void UnitCommand::SetHelp(const char * help) {
    if (help) m_Help = help;
    else m_Help.Clear();
}

// Linux XP2 RVA 0x221ca70
void UnitCommand::SetHotkeyId(const char * hotkeyId) {
    if (hotkeyId) m_HotkeyId = hotkeyId;
    else m_HotkeyId.Clear();
}

// Linux XP2 RVA 0x221cad0
void UnitCommand::SetIcon(const char * icon) {
    if (icon) {
        m_Icon = icon;
    } else {
        m_Icon.Empty();
    }
}

// Linux XP2 RVA 0x221caf0
void UnitCommand::SetInterfaceMode(const char * interfaceMode) {
    if (interfaceMode) m_InterfaceMode = interfaceMode;
    else m_InterfaceMode.Clear();
}

// Linux XP2 RVA 0x221cb50
void UnitCommand::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x221cbc0
void UnitCommand::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x221cc30
void UnitCommand::SetSound(const char * sound) {
    if (sound) m_Sound = sound;
    else m_Sound.Clear();
}

// Linux XP2 RVA 0x231efb0
void UnitCommand::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231efe0
const char * UnitCommand::GetTypeName() const {
    return m_CommandType.c_str();
}

// Linux XP2 RVA 0x2324e00
void UnitCommand::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x2324e30
void UnitCommand::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x295cb70
const char * UnitCommand::GetDescription() const {
    return m_Description.c_str();
}

// Linux XP2 RVA 0x2baa450
const GameCore::Definition::Civic * UnitCommand::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x2baa460
const GameCore::Definition::Technology * UnitCommand::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x2d7e910
const char * UnitCommand::GetHelp() const { return m_Help.IsValid() ? m_Help.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x22757f0
UnitCommand::UnitCommand() = default;

// Linux XP2 RVA 0x2281620
// Linux XP2 RVA 0x22816b0
UnitCommand::~UnitCommand() = default;

} // namespace GameCore::Definition
