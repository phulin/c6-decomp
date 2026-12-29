#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/UnitPromotedMomentDispatcher.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_MomentHandlers.parts/IHistoricMomentDispatcher.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "au/GameCore/Game/History/UnitPromotedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7650
bool UnitPromotedMomentDispatcher::Initialize() {
    const int spy = Definitions::GetUnitDefinitions().FindIndex("UNIT_SPY");
    // Linux XP2 RVA 0x29eb350
    auto handler = [spy, this](const Unit::Instance* unit, int level) {
        if (!unit) return;

        const int type = static_cast<int>(unit->GetType());
        const auto player = unit->GetOwner();
        const int spyType = spy;
        if (level == 5 && type != spyType) {
            constexpr MomentTypes initial = MomentTypes::MOMENT_UNIT_HIGH_LEVEL_FIRST;
            constexpr MomentTypes repeat = MomentTypes::MOMENT_UNIT_HIGH_LEVEL;
            Moment moment(HasMoment(initial, player) ? repeat : initial,
                          player, PlotCoord());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_UNIT,
                                static_cast<int>(unit->GetType()));
            HandleMoment(moment);
        } else if (level == 4 && type == spyType) {
            constexpr MomentTypes initial = MomentTypes::MOMENT_SPY_MAX_LEVEL_FIRST;
            constexpr MomentTypes repeat = MomentTypes::MOMENT_SPY_MAX_LEVEL;
            Moment moment(HasMoment(initial, player) ? repeat : initial,
                          player, PlotCoord());
            moment.SetExtraData(MomentDataTypes::MOMENT_DATA_UNIT,
                                static_cast<int>(unit->GetType()));

            const auto& name = unit->GetExperience().GetVeteranName();
            if (name.Compare("") != 0) moment.SetUnitCitizenName(name);
            HandleMoment(moment);
        }
    };
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitPromoted, handler);
    }
    return true;
}

} // namespace GameCore::Game::History

#include "Civ6/Src/GameCore/Core/Common/StaticRegistry.parts/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitPromotedMomentDispatcher> autoregUnitPromotedMomentDispatcher;
}
