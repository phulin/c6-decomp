#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameSummary {

template<> class AutoRegister<xp2::Type<"GameCore::GameSummary::IDataProvider, GameCore::GameSummary::GeneralPlayerDataProvider">> {
public:
    // XP2 declaration 0x2645760
    AutoRegister();
};

template<> class AutoRegister<xp2::Type<"GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP1PlayerDataProvider">> {
public:
    // XP2 declaration 0x2dcba10
    AutoRegister();
};

template<> class AutoRegister<xp2::Type<"GameCore::GameSummary::IDataProvider, GameCore::GameSummary::XP2PlayerDataProvider">> {
public:
    // XP2 declaration 0x2dd1930
    AutoRegister();
};

} // namespace xp2::GameCore::GameSummary
