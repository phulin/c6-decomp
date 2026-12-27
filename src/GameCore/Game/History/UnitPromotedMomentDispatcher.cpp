#include "GameCore/Game/History/UnitPromotedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/Game/History/UnitPromotedMomentDispatcher.cpp.h"

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e7650
bool UnitPromotedMomentDispatcher::Initialize() {
    const int spy = Definitions::GetUnitDefinitions().FindIndex("UNIT_SPY");
    if (auto* game = Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnUnitPromoted,
               // Linux XP2 RVA 0x29eb350
               [spy, this](const Unit::Instance* unit, int level) {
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
               });
    }
    return true;
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::UnitPromotedMomentDispatcher> autoregUnitPromotedMomentDispatcher;
}
