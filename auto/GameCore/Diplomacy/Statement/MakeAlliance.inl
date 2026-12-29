#pragma once
#include "GameCore/Diplomacy/Statement/MakeAlliance.hpp"
#include "GameCore/Diplomacy/Action/SetAllied.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "Platform/Memory.hpp"
namespace GameCore::Diplomacy::Statement {
inline MakeAlliance* MakeAlliance::Create(PlayerTypes eFromPlayer, PlayerTypes eToPlayer) {
    return new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Diplomacy_Statement_MakeAlliance.cpp"),
        64, 51, 0) MakeAlliance(Types::Type::MAKE_ALLIANCE, eFromPlayer, eToPlayer);
}
}
