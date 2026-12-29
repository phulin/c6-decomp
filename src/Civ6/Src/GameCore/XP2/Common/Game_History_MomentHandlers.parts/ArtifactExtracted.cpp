#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/ArtifactExtracted.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/Game/History/ArtifactExtracted.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e39d0
bool ArtifactExtracted::Initialize() {
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnArtifactExtracted,
               Message::Slot(this, &ArtifactExtracted::OnSignal));
    }
    return true;
}

// Linux XP2 RVA 0x29e3a40
void ArtifactExtracted::OnSignal(const GameCore::Unit::Instance* pkUnit,
                                 const GameCore::Map::Plot::Instance* pkPlot,
                                 GameCore::GreatWorkTypes eGreatWork) {
    if (!pkUnit || !pkPlot || eGreatWork == GameCore::GreatWorkTypes::NO_GREATWORK) return;

    GameCore::MomentTypes type = GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED;
    if (pkPlot->IsWater()) {
        type = GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED_SHIPWRECK_FIRST_IN_WORLD;
        if (HasMoment(type, GameCore::PlayerTypes::NO_PLAYER)) {
            type = GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED;
            if (!HasMoment(GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED_SHIPWRECK_FIRST_IN_WORLD,
                           pkUnit->GetOwner()) &&
                !HasMoment(GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED_SHIPWRECK_FIRST,
                           pkUnit->GetOwner())) {
                type = GameCore::MomentTypes::MOMENT_ARTIFACT_EXTRACTED_SHIPWRECK_FIRST;
            }
        }
    }

    Moment moment(type, pkUnit->GetOwner(), pkPlot->GetLocation());
    moment.SetExtraData(GameCore::MomentDataTypes::MOMENT_DATA_GREAT_WORK,
                        static_cast<int>(eGreatWork));
    HandleMoment(moment);
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::ArtifactExtracted> autoregArtifactExtracted;
}
