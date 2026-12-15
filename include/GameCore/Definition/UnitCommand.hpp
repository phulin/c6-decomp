#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class UnitCommand : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CommandTypeHash{};
    std::int32_t m_MaxEra{};
    std::string m_CommandType{};
    std::string m_Description{};
    std::string m_Icon{};
    std::optional<std::string> m_CategoryInUI{};
    std::optional<std::string> m_DisabledHelp{};
    std::optional<std::string> m_Help{};
    std::optional<std::string> m_HotkeyId{};
    std::optional<std::string> m_InterfaceMode{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    std::optional<std::string> m_Sound{};
    bool m_HoldCycling{};
    bool m_VisibleInUI{};
    const Civic* m_PrereqCivicReference{};
    const Technology* m_PrereqTechReference{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    void SetCollectionIndex(std::uint32_t index);
    void SetIsHoldCycling(bool holdCycling);
    void SetMaxEra(std::int32_t maxEra);
    void SetIsVisibleInUI(bool visibleInUI);
    void SetPrereqCivicReference(const Civic* prereqCivicReference);
    void SetPrereqTechReference(const Technology* prereqTechReference);

    [[nodiscard]] const char* GetHelp() const;
    [[nodiscard]] const Civic* GetPrereqCivicReference() const;
    [[nodiscard]] const Technology* GetPrereqTechReference() const;
    [[nodiscard]] bool IsHoldCycling() const;

    [[nodiscard]] std::int32_t GetMaxEra() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;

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
    UnitCommand();
    ~UnitCommand() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetDescription() const;
};
}
