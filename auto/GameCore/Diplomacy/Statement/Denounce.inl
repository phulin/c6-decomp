#pragma once
#include "GameCore/Diplomacy/Statement/Denounce.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Statement {
inline Denounce::Denounce(Types::Type eType)
    : Instance(eType) {}
}
