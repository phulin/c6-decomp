#pragma once
#include "GameCore/Diplomacy/Action/StatementResult.hpp"
#include "GameCore/Diplomacy/Statement/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Action {
inline StatementResult::StatementResult(Types::Type eType)
    : Instance(eType) {}
}
