#pragma once
#include "GameCore/Diplomacy/Statement/Warning.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Statement {
inline Warning::Warning(Types::Type eType)
    : Instance(eType) {}
}
