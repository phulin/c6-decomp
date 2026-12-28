#pragma once

#include "Libraries.hpp"

namespace GameCore { struct ImprovementInitializationParameters; }
namespace GameCore::Map::Plot { class Instance; }

#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameEffects/PlotIndex.hpp"

namespace GameEffects {

struct ImprovementReference {
    GameCore::Player::CityID CityId;
    int PlotIndex;
    GameCore::ImprovementTypes eImprovement;
    GameCore::PlayerTypes ePlayerId;
    // XP2 declaration 0x23ddeb0
    ImprovementReference();
    // XP2 declaration 0x23dded0
    ImprovementReference(const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement);
    // XP2 declaration 0x23ddfa0
    ImprovementReference(const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x23ddf40
    ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes eImprovement);
    // XP2 declaration 0x23de010
    ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer);
    // XP2 declaration 0x242ea20
    static GameEffects::ImprovementReference Create(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & kParams);
    // XP2 declaration 0x23de050
    bool operator==(const GameEffects::ImprovementReference & other) const;
    // XP2 declaration 0x23de0a0
    bool operator<(const GameEffects::ImprovementReference & other) const;
};

} // namespace GameEffects

namespace GameEffects {

// Linux XP2 RVA 0x23de010
inline ImprovementReference::ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer)
    : CityId(owner), PlotIndex(-1), eImprovement(improvement), ePlayerId(ePlayer) {
    if (plot) {
        PlotIndex = plot->GetIndex();
    }
}

} // namespace GameEffects
