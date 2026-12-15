#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class GoodyHutSubType : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_SubTypeGoodyHutHash{};
    std::int32_t m_Heal{};
    std::int32_t m_Turn{};
    std::int32_t m_Weight{};
    std::string m_GoodyHut{};
    std::string m_ModifierID{};
    std::string m_SubTypeGoodyHut{};
    std::optional<std::string> m_Description{};
    bool m_Experience{};
    bool m_MinOneCity{};
    bool m_Relic{};
    bool m_RequiresUnit{};
    bool m_Trader{};
    bool m_UpgradeUnit{};

    [[nodiscard]] std::int32_t GetDatabaseRowId() const;
    void SetDatabaseRowId(std::int32_t rowId);
    void SetCollectionIndex(std::uint32_t index);
    void SetIsExperience(bool experience);
    void SetHeal(std::int32_t heal);
    void SetIsMinOneCity(bool minOneCity);
    void SetIsRelic(bool relic);
    void SetIsRequiresUnit(bool requiresUnit);
    void SetIsTrader(bool trader);
    void SetTurn(std::int32_t turn);
    void SetIsUpgradeUnit(bool upgradeUnit);
    void SetWeight(std::int32_t weight);

    [[nodiscard]] const char* GetGoodyHut() const;
    [[nodiscard]] const char* GetSubTypeGoodyHut() const;
    [[nodiscard]] bool IsExperience() const;
    [[nodiscard]] bool IsMinOneCity() const;
    [[nodiscard]] bool IsRelic() const;
    [[nodiscard]] bool IsRequiresUnit() const;
    [[nodiscard]] bool IsTrader() const;
    [[nodiscard]] bool IsUpgradeUnit() const;

    [[nodiscard]] std::uint32_t GetCollectionIndex() const;
    [[nodiscard]] std::int32_t GetHeal() const;
    [[nodiscard]] std::uint32_t GetSubTypeGoodyHutHash() const;
    [[nodiscard]] std::int32_t GetTurn() const;
    [[nodiscard]] std::uint32_t GetTypeHash() const;
    [[nodiscard]] std::int32_t GetWeight() const;

    void SetDescription(const char * description);
    void SetGoodyHut(const char * goodyHut);
    void SetModifierID(const char * modifierID);
    void SetSubTypeGoodyHut(const char * subTypeGoodyHut);
    GoodyHutSubType();
    ~GoodyHutSubType() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    const char * GetDescription() const;
};
}
