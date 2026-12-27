#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Definition/UnitCommand.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/UnitCommand.cpp.h"





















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



















} // namespace GameCore::Definition
