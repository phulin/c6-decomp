#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Moment : public IProperties {
public:
    std::optional<std::int32_t> m_EraScore{};
    std::optional<std::int32_t> m_RepeatTurnCooldown{};
    std::string m_Description{};
    std::string m_Name{};
    std::optional<std::string> m_InstanceDescription{};
    const Era* m_MaximumGameEraReference{};
    const Era* m_MinimumGameEraReference{};
    const Era* m_ObsoleteEraReference{};

    // Linux XP2 RVA 0x29e12f0
    [[nodiscard]] const char* GetDescription() const { return m_Description.c_str(); }
    // Linux XP2 RVA 0x29db630
    [[nodiscard]] std::optional<std::int32_t> GetEraScore() const { return m_EraScore; }
    // Linux XP2 RVA 0x29e12c0
    [[nodiscard]] const char* GetInstanceDescription() const { return m_InstanceDescription ? m_InstanceDescription->c_str() : nullptr; }
    // Linux XP2 RVA 0x29db680
    [[nodiscard]] const Era* GetMaximumGameEraReference() const { return m_MaximumGameEraReference; }
    // Linux XP2 RVA 0x29db670
    [[nodiscard]] const Era* GetMinimumGameEraReference() const { return m_MinimumGameEraReference; }
    // Linux XP2 RVA 0x295bea0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x29db690
    [[nodiscard]] const Era* GetObsoleteEraReference() const { return m_ObsoleteEraReference; }
    // Linux XP2 RVA 0x29db6a0
    [[nodiscard]] std::optional<std::int32_t> GetRepeatTurnCooldown() const { return m_RepeatTurnCooldown; }

    std::uint32_t m_MomentTypeHash{};

    // Linux XP2 RVA 0x22e69c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_MomentTypeHash; }

public:
    // XP2 declaration 0x2202860
    void SetBackgroundTexture(const char * backgroundTexture);
    // XP2 declaration 0x22028c0
    void SetCommemorationType(const char * commemorationType);
    // XP2 declaration 0x2202920
    void SetDescription(const char * description);
    // XP2 declaration 0x2202940
    void SetIconTexture(const char * iconTexture);
    // XP2 declaration 0x22029a0
    void SetInstanceDescription(const char * instanceDescription);
    // XP2 declaration 0x2202a10
    void SetMaximumGameEra(const char * maximumGameEra);
    // XP2 declaration 0x2202a70
    void SetMinimumGameEra(const char * minimumGameEra);
    // XP2 declaration 0x2202ad0
    void SetMomentIllustrationType(const char * momentIllustrationType);
    // XP2 declaration 0x2202b40
    void SetMomentType(const char * momentType);
    // XP2 declaration 0x2202b80
    void SetName(const char * name);
    // XP2 declaration 0x2202ba0
    void SetObsoleteEra(const char * obsoleteEra);
    // XP2 declaration 0x223ed30
    static void Construct();
    // XP2 declaration 0x223eee0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223eef0
    // DWARF: void SetEraScore(const GameCore::Optional<int> & eraScore);
    void SetEraScore(const ::xp2::Type<"GameCore::Optional<int>"> & eraScore);
    // XP2 declaration 0x223ef00
    void SetInterestLevel(int32_t interestLevel);
    // XP2 declaration 0x223ef10
    // DWARF: void SetRepeatTurnCooldown(const GameCore::Optional<int> & repeatTurnCooldown);
    void SetRepeatTurnCooldown(const ::xp2::Type<"GameCore::Optional<int>"> & repeatTurnCooldown);
    // XP2 declaration 0x227df80
    // XP2 declaration 0x227e010
    void Destruct();
    // XP2 declaration 0x2299d30
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2299d50
    void SetCommemorationReference(const GameCore::Definition::CommemorationType * commemorationReference);
    // XP2 declaration 0x2299d80
    void SetMaximumGameEraReference(const GameCore::Definition::Era * maximumGameEraReference);
    // XP2 declaration 0x2299db0
    void SetMinimumGameEraReference(const GameCore::Definition::Era * minimumGameEraReference);
    // XP2 declaration 0x2299de0
    void SetObsoleteEraReference(const GameCore::Definition::Era * obsoleteEraReference);
    // XP2 declaration 0x22e6490
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cf40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231cf70
    const char * GetTypeName() const;
    // XP2 declaration 0x242fb40
    const char * GetCommemorationType() const;
    // XP2 declaration 0x2792100
    int32_t GetInterestLevel() const;
    // XP2 declaration 0x2792530
    const char * GetMomentType() const;
    // XP2 declaration 0x295be90
    uint32_t GetCollectionIndex() const;
};
}
