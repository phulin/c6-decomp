#include "GameCore/Game/History/DistrictConstructedMomentDispatcher.hpp"

#include "GameCore/Configuration/Player/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/CivilizationCollection.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Leader.hpp"
#include "GameCore/Definition/LeaderCollection.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/History/IHistoricMomentDispatcher.inl"
#include "GameCore/Game/History/Moment.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/YieldTypes.hpp"
#include "au/GameCore/Game/History/DistrictConstructedMomentDispatcher.cpp.h"

namespace GameCore {
extern YieldTypes YIELD_CULTURE, YIELD_FAITH, YIELD_GOLD, YIELD_PRODUCTION, YIELD_SCIENCE;
}

namespace GameCore::Game::History {

// Linux XP2 RVA 0x29e59a0
bool DistrictConstructedMomentDispatcher::Initialize() {
    const auto& definitions = GameCore::Definitions::GetDistrictDefinitions();
    const int campus = definitions.FindIndex("DISTRICT_CAMPUS");
    const int commercial_hub = definitions.FindIndex("DISTRICT_COMMERCIAL_HUB");
    const int harbor = definitions.FindIndex("DISTRICT_HARBOR");
    const int holy_site = definitions.FindIndex("DISTRICT_HOLY_SITE");
    const int industrial_zone = definitions.FindIndex("DISTRICT_INDUSTRIAL_ZONE");
    const int neighborhood = definitions.FindIndex("DISTRICT_NEIGHBORHOOD");
    const int theater = definitions.FindIndex("DISTRICT_THEATER");
    const int canal = definitions.FindIndex("DISTRICT_CANAL");

    if (auto* game = GameCore::Context::Globals::EditGame()) {
        Listen(game->GetSignals().OnDistrictConstructed,
            // Linux XP2 RVA 0x29e9c00
            [this, campus, commercial_hub, harbor, holy_site, industrial_zone, theater, neighborhood, canal]
            (const GameCore::District::Instance* district, bool built) {
                if (!district || !built) return;

                const int type = static_cast<int>(district->GetType());
                const auto* definition = GameCore::Definitions::GetDistrictDefinitions().Find(
                    static_cast<uint32_t>(type));
                if (!definition) return;

                const auto owner = district->GetOwner();
                if (definition->GetTraitReference()) {
                    auto& player = GameCore::Context::Globals::GetPlayer(owner);
                    const auto civilization_type = player.GetConfiguration().GetCivilizationTypeID();
                    const auto* civilization = GameCore::Definitions::GetCivilizationDefinitions().Find(
                        static_cast<uint32_t>(civilization_type));
                    const auto leader_type = player.GetConfiguration().GetLeaderTypeID();
                    const auto* leader = GameCore::Definitions::GetLeaderDefinitions().Find(
                        static_cast<uint32_t>(leader_type));
                    if (civilization && leader &&
                        (civilization->GetTraitCollection().Contains(definition->GetTraitReference()) ||
                            leader->GetTraitCollection().Contains(definition->GetTraitReference())) &&
                        !HasMomentWithData(static_cast<GameCore::MomentTypes>(0x0ee0af24),
                            static_cast<GameCore::MomentDataTypes>(0xb68a2b28), type, owner)) {
                        Moment moment(static_cast<GameCore::MomentTypes>(0x0ee0af24), owner,
                            district->GetLocation());
                        moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xb68a2b28), type);
                        if (district->GetCity())
                            moment.SetCityName(district->GetCity()->GetName());
                        HandleMoment(moment);
                    }
                }

                GameCore::MomentTypes moment_type;
                if (type == campus && district->GetAdjacencyYield(GameCore::YIELD_SCIENCE, false) > 2)
                    moment_type = static_cast<GameCore::MomentTypes>(0x675dbc7a);
                else if (type == commercial_hub && district->GetAdjacencyYield(GameCore::YIELD_GOLD, false) > 3)
                    moment_type = static_cast<GameCore::MomentTypes>(0x7369db2b);
                else if (type == harbor && district->GetAdjacencyYield(GameCore::YIELD_GOLD, false) > 3)
                    moment_type = static_cast<GameCore::MomentTypes>(0xdd68b623);
                else if (type == holy_site && district->GetAdjacencyYield(GameCore::YIELD_FAITH, false) > 2)
                    moment_type = static_cast<GameCore::MomentTypes>(0xfff1742e);
                else if (type == industrial_zone && district->GetAdjacencyYield(GameCore::YIELD_PRODUCTION, false) > 3)
                    moment_type = static_cast<GameCore::MomentTypes>(0x6a0af64d);
                else if (type == theater && district->GetAdjacencyYield(GameCore::YIELD_CULTURE, false) > 2)
                    moment_type = static_cast<GameCore::MomentTypes>(0xd286dae5);
                else if (type == neighborhood) {
                    moment_type = static_cast<GameCore::MomentTypes>(0x9e852eed);
                    if (HasMoment(moment_type, static_cast<GameCore::PlayerTypes>(-1))) {
                        if (HasMoment(moment_type, owner)) return;
                        moment_type = static_cast<GameCore::MomentTypes>(0x21bc8721);
                        if (HasMoment(static_cast<GameCore::MomentTypes>(0x21bc8721), owner)) return;
                    }
                } else if (type == canal &&
                    !HasMoment(static_cast<GameCore::MomentTypes>(0x47cb51a0), owner))
                    moment_type = static_cast<GameCore::MomentTypes>(0x47cb51a0);
                else
                    return;

                if (!HasMoment(moment_type, owner)) {
                    Moment moment(moment_type, owner, district->GetLocation());
                    moment.SetExtraData(static_cast<GameCore::MomentDataTypes>(0xb68a2b28), type);
                    if (district->GetCity())
                        moment.SetCityName(district->GetCity()->GetName());
                    HandleMoment(moment);
                }
            });
    }
    return true;
}

} // namespace GameCore::Game::History

#include "GameCore/AutoRegister.inl"
namespace {
GameCore::AutoRegister<GameCore::Game::History::IHistoricMomentDispatcher, GameCore::Game::History::DistrictConstructedMomentDispatcher> autoregDistrictConstructedMomentDispatcher;
}
