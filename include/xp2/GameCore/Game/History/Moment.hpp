#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game::History {

class Moment {
public:
    // XP2 declaration 0x29dfba0
    // DWARF: AutoVariableString toString() const;
    xp2::Type<"AutoVariableString"> toString() const;
    // XP2 declaration 0x29dfe70
    // DWARF: Localization::String GenerateInstanceDescription() const;
    xp2::Type<"Localization::String"> GenerateInstanceDescription() const;
private:
    GameCore::MomentTypes m_eTypeHash;  // 0x0
    GameCore::PlayerTypes m_eActingPlayerID;  // 0x4
    GameCore::PlotCoord m_kActionPlot;  // 0x8
    int m_iTurn;  // 0x10
    GameCore::EraTypes m_eGameEra;  // 0x14
    int m_iID;  // 0x18
    int m_iEraScore;  // 0x1c
    bool m_bHasEverBeenCommemorated;  // 0x20
    xp2::Type<"GameCore::Game::History::Moment::MomentDataVector"> m_vExtraData;  // 0x28
    GameCore::LocalizationString m_kCityName;  // 0x48
    GameCore::LocalizationString m_kOtherCityName;  // 0x50
    xp2::Type<"GameCore::Unit::Experience::NameString"> m_kUnitCitizenName;  // 0x58
};

} // namespace xp2::GameCore::Game::History
