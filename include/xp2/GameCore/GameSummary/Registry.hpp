#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GameSummary {

template<> class Registry<xp2::Type<"GameCore::GameSummary::IDataProvider">> {
public:
    // XP2 declaration 0x2645910
    // DWARF: static void Register<GameCore::GameSummary::GeneralPlayerDataProvider>();
    static void Register(xp2::Specialization<"GameCore::GameSummary::GeneralPlayerDataProvider">);
    // XP2 declaration 0x2645980
    // DWARF: static GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Types & GetTypes();
    static xp2::Type<"GameCore::GameSummary::Registry<GameCore::GameSummary::IDataProvider>::Types"> & GetTypes();
    // XP2 declaration 0x2dcba40
    // DWARF: static void Register<GameCore::GameSummary::XP1PlayerDataProvider>();
    static void Register(xp2::Specialization<"GameCore::GameSummary::XP1PlayerDataProvider">);
    // XP2 declaration 0x2dd1960
    // DWARF: static void Register<GameCore::GameSummary::XP2PlayerDataProvider>();
    static void Register(xp2::Specialization<"GameCore::GameSummary::XP2PlayerDataProvider">);
};

} // namespace xp2::GameCore::GameSummary
