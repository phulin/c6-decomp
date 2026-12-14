#pragma once

#include "c6/requirements/requirements.hpp"

namespace c6::requirements {

struct GameConditions;

class GameEraAtLeast : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x250ebd0
    explicit GameEraAtLeast(GameConditions& data) : data_(&data) {}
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
};

} // namespace c6::requirements
