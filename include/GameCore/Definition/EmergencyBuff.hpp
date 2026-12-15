#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class EmergencyBuff : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_EmergencyTypeHash{};
    std::uint32_t m_ModifierIDHash{};
    std::string m_EmergencyType{};
    std::string m_ModifierID{};
    std::optional<std::string> m_Description{};
    const EmergencyAlliance* m_EmergencyRef{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetEmergencyRef(const EmergencyAlliance* emergencyRef);

    [[nodiscard]] const char* GetModifierID() const;

    [[nodiscard]] std::uint32_t GetModifierIDHash() const;

    void SetDescription(const char * description);
    void SetEmergencyType(const char * emergencyType);
    void SetModifierID(const char * modifierID);
    EmergencyBuff();
    ~EmergencyBuff() override;
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    const char * GetDescription() const;
};
}
