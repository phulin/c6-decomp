#pragma once

#include "c6/requirements.hpp"

namespace c6::requirements {

class PlayerHasFeature : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2524050
    PlayerHasFeature() = default;
    // Linux XP2 RVA 0x2381a30
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_FEATURE"; }
private:
    Unsubscribe m_OnFeaturePlacedHandle{};
    Unsubscribe m_OnFeatureRemovedHandle{};
    Unsubscribe m_OnPlotAnnexedHandle{};
    std::int32_t m_PlayerId{};
    std::int32_t m_Feature{};
};

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlayerHasFeature
namespace GameEffects::Requirements {
class PlayerHasFeature : public GameEffects::Requirements::SimpleRequirement {
public:
    // XP2 declaration 0x2381cd0
    // XP2 declaration 0x2381d80
    virtual ~PlayerHasFeature();  // virtual slot 0
    // XP2 declaration 0x2381a40
    static void GetTypeInfo(GameEffects::TypeInfo & info);
private:
    // XP2 declaration 0x2381a50
    virtual bool OnInitialize(const GameEffects::RequirementParameters & parameters);  // virtual slot 22
    // XP2 declaration 0x2381da0
    virtual GameEffects::RequirementState Test();  // virtual slot 23
    // XP2 declaration 0x2381f40
    void OnFeatureChanged(GameCore::Map::Plot::Instance * plot, GameCore::FeatureTypes Feature);
    GameCore::Message::Handle m_OnFeaturePlacedHandle;  // offset 0x88
    GameCore::Message::Handle m_OnFeatureRemovedHandle;  // offset 0x98
    GameCore::Message::Handle m_OnPlotAnnexedHandle;  // offset 0xa8
    GameCore::PlayerTypes m_PlayerId;  // offset 0xb8
    GameCore::FeatureTypes m_Feature;  // offset 0xbc
};
}
#endif // XP2 scaffold
