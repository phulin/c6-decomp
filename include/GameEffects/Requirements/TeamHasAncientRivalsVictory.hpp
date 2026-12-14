#pragma once

#include "XP2/Types.hpp"

#include "GameEffects/Requirements/ScenarioVictory.hpp"

namespace c6::requirements {

class TeamHasAncientRivalsVictory final : public ScenarioRequirement {
public:
    // Linux XP2 RVA 0x2550f80
    explicit TeamHasAncientRivalsVictory(ScenarioBindings& data) : ScenarioRequirement(data) {}
    // Linux XP2 RVA 0x23922a0
    static constexpr std::string_view GetTypeName() { return "REQUIREMENT_TEAM_HAS_ANCIENT_RIVALS_VICTORY"; }
private:
    std::array<Unsubscribe, 1> handles_{};

public:
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x23922c0
    void PushTextArguments(GameEffects::LocalizedString & str) const;
    static int GetNumRevealedHexes(const ScenarioBindings&, int player);
    static int GetNumTilesPillaged(const ScenarioBindings&, int player);
    static int GetNumCivicsCompleted(const ScenarioBindings&, int player);
    static int GetNumWonders(const ScenarioBindings&, int player);
    bool OnInitialize(const Parameters&) override;
    ~TeamHasAncientRivalsVictory() override;
    State Test() override;
    static int GetScore(const ScenarioBindings&, int player);
    static int GetPlayerID(const ScenarioBindings&, int player);
    void OnGameTurnStarted();
};

} // namespace c6::requirements
