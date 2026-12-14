#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/SimpleRequirement.hpp"

namespace c6::requirements {

struct GameConditions;

class GameEraAtLeast : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x250ebd0
    explicit GameEraAtLeast(GameConditions& data) : data_(&data) {}
    // Linux XP2 RVA 0x237a240
    // Linux XP2 RVA 0x237a2a0
    ~GameEraAtLeast() override { if (m_OnPlayerChangeEraEventHandle) m_OnPlayerChangeEraEventHandle(); }
    // Linux XP2 RVA 0x2379ff0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_GAME_ERA_ATLEAST"; }
    bool OnInitialize(const Parameters& p) override;
    bool IsEraReached() const;
    State Test() override;
    void OnPlayerChangeEra(std::int32_t, std::int32_t, std::int32_t next);
private:
    GameConditions* data_;
    Unsubscribe m_OnPlayerChangeEraEventHandle{};
    std::int32_t m_eraDefIndex{};
    std::int32_t m_minGameEraChronIndex{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a010
    void PushTextArguments(GameEffects::LocalizedString & str) const;
};

} // namespace c6::requirements
