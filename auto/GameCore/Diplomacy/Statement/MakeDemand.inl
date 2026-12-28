#pragma once
#include "GameCore/Diplomacy/Statement/MakeDemand.hpp"
namespace GameCore::Diplomacy::Statement {
inline MakeDemand::MakeDemand(Types::Type eType)
    : MakeDeal(eType) {}
}
