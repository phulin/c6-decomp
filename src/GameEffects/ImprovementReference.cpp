#include "GameCore/Player/ComponentID.inl"
#include "GameEffects/ImprovementReference.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Belief.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Functions.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/Requirements/PlayerHasImprovement.hpp"

namespace GameEffects {

// Linux XP2 RVA 0x23ddeb0
ImprovementReference::ImprovementReference() {
    PlotIndex = -1;
    eImprovement = static_cast<GameCore::ImprovementTypes>(-1);
    ePlayerId = static_cast<GameCore::PlayerTypes>(-1);
}

// Linux XP2 RVA 0x23dded0
ImprovementReference::ImprovementReference(const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement)
    : PlotIndex(-1), eImprovement(improvement), ePlayerId(static_cast<GameCore::PlayerTypes>(-1)) {
    if (plot) {
        PlotIndex = plot->GetIndex();
        CityId = plot->GetCityAttributes().GetOwningCity();
        ePlayerId = plot->GetImprovementOwner();
    }
}

// Linux XP2 RVA 0x23ddf40
ImprovementReference::ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement)
    : CityId(owner), PlotIndex(-1), eImprovement(improvement) {
    if (plot) {
        PlotIndex = plot->GetIndex();
        ePlayerId = plot->GetImprovementOwner();
    } else {
        ePlayerId = owner.GetOwner();
    }
}

// Linux XP2 RVA 0x23ddfa0
ImprovementReference::ImprovementReference(const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer)
    : PlotIndex(-1), eImprovement(improvement), ePlayerId(ePlayer) {
    if (plot) {
        PlotIndex = plot->GetIndex();
        CityId = plot->GetCityAttributes().GetOwningCity();
    }
}

// Linux XP2 RVA 0x23de010
ImprovementReference::ImprovementReference(const GameCore::Player::CityID owner, const GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementTypes improvement, const GameCore::PlayerTypes ePlayer)
    : CityId(owner), PlotIndex(-1), eImprovement(improvement), ePlayerId(ePlayer) {
    if (plot) {
        PlotIndex = plot->GetIndex();
    }
}

// Linux XP2 RVA 0x242ea20
GameEffects::ImprovementReference ImprovementReference::Create(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & kParams) {
    return ImprovementReference(plot, kParams.m_eType);
}

// Linux XP2 RVA 0x23de050
bool ImprovementReference::operator==(const GameEffects::ImprovementReference & other) const {
    return other.PlotIndex == PlotIndex && other.CityId == CityId &&
           other.eImprovement == eImprovement && other.ePlayerId == ePlayerId;
}

// Linux XP2 RVA 0x23de0a0
bool ImprovementReference::operator<(const GameEffects::ImprovementReference & other) const {
    return std::make_tuple(PlotIndex, eImprovement, CityId, ePlayerId) <
           std::make_tuple(other.PlotIndex, other.eImprovement, other.CityId, other.ePlayerId);
}

} // namespace GameEffects
