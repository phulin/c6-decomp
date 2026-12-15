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


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2296c50
    [[nodiscard]] std::int32_t UnitCommand::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x2275980
    void UnitCommand::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x295cb60
    [[nodiscard]] std::uint32_t UnitCommand::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x23136a0
    void UnitCommand::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2275990
    void UnitCommand::SetIsHoldCycling(bool holdCycling) { m_HoldCycling = holdCycling; }

    // Linux XP2 RVA 0x22759b0
    void UnitCommand::SetMaxEra(std::int32_t maxEra) { m_MaxEra = maxEra; }

    // Linux XP2 RVA 0x22759c0
    void UnitCommand::SetIsVisibleInUI(bool visibleInUI) { m_VisibleInUI = visibleInUI; }

    // Linux XP2 RVA 0x2324e00
    void UnitCommand::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x2324e30
    void UnitCommand::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x2d7e910
    [[nodiscard]] const char* UnitCommand::GetHelp() const { return m_Help ? m_Help->c_str() : nullptr; }

    // Linux XP2 RVA 0x2baa450
    [[nodiscard]] const Civic* UnitCommand::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x2baa460
    [[nodiscard]] const Technology* UnitCommand::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x2d8bed0
    [[nodiscard]] bool UnitCommand::IsHoldCycling() const { return m_HoldCycling; }

    // Linux XP2 RVA 0x2d92740
    [[nodiscard]] std::int32_t UnitCommand::GetMaxEra() const { return m_MaxEra; }

    // Linux XP2 RVA 0x2313bd0
    [[nodiscard]] std::uint32_t UnitCommand::GetTypeHash() const { return m_CommandTypeHash; }

}
