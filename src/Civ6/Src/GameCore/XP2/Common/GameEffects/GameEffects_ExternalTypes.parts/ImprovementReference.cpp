#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasImprovement.h"
#include "au/GameEffects/ImprovementReference.cpp.h"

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

// Linux XP2 RVA 0x242ea20
GameEffects::ImprovementReference ImprovementReference::Create(GameCore::Map::Plot::Instance * plot, const GameCore::ImprovementInitializationParameters & kParams) {
    return ImprovementReference(plot, kParams.m_eType);
}

} // namespace GameEffects

namespace GameEffects {

bool ImprovementReference::operator<(const GameEffects::ImprovementReference & other) const {
    return std::make_tuple(PlotIndex, eImprovement, CityId, ePlayerId) <
           std::make_tuple(other.PlotIndex, other.eImprovement, other.CityId, other.ePlayerId);
}

} // namespace GameEffects
