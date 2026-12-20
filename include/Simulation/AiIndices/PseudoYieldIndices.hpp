#pragma once

namespace GameCore {
enum class PseudoYieldTypes : int;
}

namespace Simulation {

struct PseudoYieldIndices {
    GameCore::PseudoYieldTypes PSEUDOYIELD_CLEAR_BANDIT_CAMPS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_BASE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_DEFENSES{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_DEFENDING_UNITS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_ORIGINAL_CAPITAL{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CITY_POPULATION{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_FAVOR{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_GRIEVANCE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GOLDENAGE_POINT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GOVERNOR{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_GENERAL{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_ADMIRAL{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_ENGINEER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_MERCHANT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_PROPHET{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_SCIENTIST{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_WRITER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_ARTIST{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GPP_MUSICIAN{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_HAPPINESS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_INFLUENCE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_IMPROVEMENT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_ENVIRONMENT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_ARCHAEOLOGIST{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_COMBAT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_NAVAL_COMBAT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_AIR_COMBAT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_EXPLORER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_SETTLER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_RELIGIOUS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_TRADE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_UNIT_SPY{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DISTRICT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_WONDER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_SCULPTURE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_PORTRAIT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_LANDSCAPE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_RELIGIOUS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_ARTIFACT{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_WRITING{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_MUSIC{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_GREATWORK_RELIC{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_DIPLOMATIC_BONUS{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_NUCLEAR_WEAPON{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_RESOURCE_LUXURY{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_CIVIC{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_SPACE_RACE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_STANDING_ARMY_NUMBER{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_STANDING_ARMY_VALUE{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_TECHNOLOGY{-1};
    GameCore::PseudoYieldTypes PSEUDOYIELD_TOURISM{-1};
};

} // namespace Simulation
