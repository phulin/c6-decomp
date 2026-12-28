#pragma once
#include "GameCore/Diplomacy/Statement/DeclareWar.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Statement {
inline DeclareWar::DeclareWar(Types::Type eType)
    : Instance(eType) {}
}
