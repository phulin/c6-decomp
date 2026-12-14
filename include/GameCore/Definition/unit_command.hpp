#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitCommand : public IProperties {
public:
    std::optional<std::string> m_CategoryInUI{};
    std::string m_CommandType{};
    std::string m_Description{};
    std::optional<std::string> m_DisabledHelp{};
    std::optional<std::string> m_HotkeyId{};
    std::string m_Icon{};
    std::optional<std::string> m_InterfaceMode{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    std::optional<std::string> m_Sound{};

    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    bool m_VisibleInUI{};

    // Linux XP2 RVA 0x2296c50
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2275980
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x295cb60
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x23136a0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2275990
    void SetIsHoldCycling(bool holdCycling) { m_HoldCycling = holdCycling; }
    // Linux XP2 RVA 0x22759b0
    void SetMaxEra(std::int32_t maxEra) { m_MaxEra = maxEra; }
    // Linux XP2 RVA 0x22759c0
    void SetIsVisibleInUI(bool visibleInUI) { m_VisibleInUI = visibleInUI; }
    // Linux XP2 RVA 0x2324e00
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x2324e30
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    std::optional<std::string> m_Help{};
    bool m_HoldCycling{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    // Linux XP2 RVA 0x2d7e910
    [[nodiscard]] const char* GetHelp() const { return m_Help ? m_Help->c_str() : nullptr; }
    // Linux XP2 RVA 0x2baa450
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x2baa460
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x2d8bed0
    [[nodiscard]] bool IsHoldCycling() const { return m_HoldCycling; }

    std::uint32_t m_CommandTypeHash{};
    std::int32_t m_MaxEra{};

    // Linux XP2 RVA 0x2d92740
    [[nodiscard]] std::int32_t GetMaxEra() const { return m_MaxEra; }
    // Linux XP2 RVA 0x2313bd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_CommandTypeHash; }

    void SetCategoryInUI(const char * categoryInUI);
    void SetCommandType(const char * commandType);
    void SetDescription(const char * description);
    void SetDisabledHelp(const char * disabledHelp);
    void SetHelp(const char * help);
    void SetHotkeyId(const char * hotkeyId);
    void SetIcon(const char * icon);
    void SetInterfaceMode(const char * interfaceMode);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqTech(const char * prereqTech);
    void SetSound(const char * sound);
    // XP2 declaration 0x22757f0
    static void Construct();
    // XP2 declaration 0x2281620
    // XP2 declaration 0x22816b0
    void Destruct();
    // XP2 declaration 0x231efb0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetDescription() const;
};
}
