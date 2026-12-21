#include "GameCore/Game/History/UnitPromotedMomentDispatcher.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/GetUnitDefinitions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"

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
                   if (level != 5) goto check_spy;
                   if (type == spyType) goto check_spy;
                   {
                       constexpr MomentTypes initial = static_cast<MomentTypes>(0x078c91b9);
                       constexpr MomentTypes repeat = static_cast<MomentTypes>(0xdf3ac57b);
                       Moment moment(HasMoment(initial, player) ? repeat : initial,
                                     player, PlotCoord());
                       moment.SetExtraData(static_cast<MomentDataTypes>(0xa136e882),
                                           static_cast<int>(unit->GetType()));
                       HandleMoment(moment);
                   }
                   goto done;

               check_spy:
                   if (level != 4) goto done;
                   if (type != spyType) goto done;
                   {
                       constexpr MomentTypes initial = static_cast<MomentTypes>(0x382c8608);
                       constexpr MomentTypes repeat = static_cast<MomentTypes>(0xa91f8d0f);
                       Moment moment(HasMoment(initial, player) ? repeat : initial,
                                     player, PlotCoord());
                       moment.SetExtraData(static_cast<MomentDataTypes>(0xa136e882),
                                           static_cast<int>(unit->GetType()));

                       const auto& name = unit->GetExperience().GetVeteranName();
                       if (name.Compare("") != 0) moment.SetUnitCitizenName(name);
                       HandleMoment(moment);
                   }
               done:
                   ;
               });
    }
    return true;
}

} // namespace GameCore::Game::History
