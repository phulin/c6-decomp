#pragma once

#include "GameEffects/Requirements/City.hpp"

namespace c6::requirements {

struct PlayerQueries;

class PlayerHasFeature final : public SimpleRequirement {
public:
    // Linux XP2 RVA 0x2524050
    PlayerHasFeature() = default;
    ~PlayerHasFeature() override;
    // Linux XP2 RVA 0x2381a30
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_PLAYER_HAS_FEATURE"; }
    static void GetTypeInfo(GameEffects::TypeInfo&);
    void Bind(const PlayerQueries&, const CityQueries&);
    bool OnInitialize(const Parameters&) override;
    State Test() override;
    void OnFeatureChanged(const Map::Plot*, std::int32_t feature);

private:
    void Disconnect();
    const initialization::Player* Subject() const;
    const PlayerQueries* players_ = nullptr;
    const CityQueries* cities_ = nullptr;
    Unsubscribe m_OnFeaturePlacedHandle{};
    Unsubscribe m_OnFeatureRemovedHandle{};
    Unsubscribe m_OnPlotAnnexedHandle{};
    std::int32_t m_PlayerId = -1;
    std::int32_t m_Feature = -1;
};

} // namespace c6::requirements
