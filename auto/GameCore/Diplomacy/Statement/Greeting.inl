#pragma once
#include "GameCore/Diplomacy/Statement/Greeting.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
namespace GameCore::Diplomacy::Statement {
inline Action::Types::Type Greeting::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }
}
namespace GameCore::Diplomacy::Statement {
inline Greeting::Greeting(Types::Type eType)
    : Instance(eType) {}
}
