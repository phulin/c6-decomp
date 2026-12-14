#include "GameCore/Definition/UnitCommand.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221c8f0
void UnitCommand::SetCategoryInUI(const char* categoryInUI) {
    if (categoryInUI) m_CategoryInUI = categoryInUI;
    else m_CategoryInUI.reset();
}

// Linux XP2 RVA 0x221c950
void UnitCommand::SetCommandType(const char* commandType) {
    m_CommandType = commandType ? commandType : "";
    m_CommandTypeHash = commandType ? GameCore::Utilities::MakeHash(commandType) : 0;
}

// Linux XP2 RVA 0x221c990
void UnitCommand::SetDescription(const char* description) {
    m_Description = description ? description : "";
}

// Linux XP2 RVA 0x221c9b0
void UnitCommand::SetDisabledHelp(const char* disabledHelp) {
    if (disabledHelp) m_DisabledHelp = disabledHelp;
    else m_DisabledHelp.reset();
}

// Linux XP2 RVA 0x221ca10
void UnitCommand::SetHelp(const char* help) {
    if (help) m_Help = help;
    else m_Help.reset();
}

// Linux XP2 RVA 0x221ca70
void UnitCommand::SetHotkeyId(const char* hotkeyId) {
    if (hotkeyId) m_HotkeyId = hotkeyId;
    else m_HotkeyId.reset();
}

// Linux XP2 RVA 0x221cad0
void UnitCommand::SetIcon(const char* icon) {
    m_Icon = icon ? icon : "";
}

// Linux XP2 RVA 0x221caf0
void UnitCommand::SetInterfaceMode(const char* interfaceMode) {
    if (interfaceMode) m_InterfaceMode = interfaceMode;
    else m_InterfaceMode.reset();
}

// Linux XP2 RVA 0x221cb50
void UnitCommand::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x221cbc0
void UnitCommand::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x221cc30
void UnitCommand::SetSound(const char* sound) {
    if (sound) m_Sound = sound;
    else m_Sound.reset();
}

// Linux XP2 RVA 0x22757f0
UnitCommand::UnitCommand() = default;

// Linux XP2 RVA 0x2281620
// Linux XP2 RVA 0x22816b0
UnitCommand::~UnitCommand() = default;

// Linux XP2 RVA 0x231efb0
void UnitCommand::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x231efe0
const char* UnitCommand::GetTypeName() const {
    return m_CommandType.c_str();
}

// Linux XP2 RVA 0x295cb70
const char* UnitCommand::GetDescription() const {
    return m_Description.c_str();
}

} // namespace GameCore::Definition
