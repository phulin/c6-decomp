#pragma once

#include "c6/requirements.hpp"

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

#if 0 // XP2 scaffold
// GameEffects::Requirements::GameEraAtLeast
namespace GameEffects::Requirements {
class GameEraAtLeast : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x237a240
    // XP2 declaration 0x237a2a0
    virtual ~GameEraAtLeast();  // virtual slot 0
    // XP2 declaration 0x237a000
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x237a010
    virtual void PushTextArguments(GameEffects::LocalizedString & str) const;  // virtual slot 21
private:
    GameCore::Message::Handle m_OnPlayerChangeEraEventHandle;  // offset 0x88
    GameCore::EraTypes m_eraDefIndex;  // offset 0x98
    int m_minGameEraChronIndex;  // offset 0x9c
};
}
#endif // XP2 scaffold
