#pragma once
#include "GameCore/Diplomacy/Statement/Defeat.hpp"
#include "GameCore/Diplomacy/Statement/Instance.inl"
#include "GameCore/Player/Instance.hpp"
namespace GameCore::Diplomacy::Statement {
inline Action::Types::Type Defeat::GetActionType() const { return Action::Types::Type::NO_DIPLOMACY_ACTION_TYPE; }
}
namespace GameCore::Diplomacy::Statement {
inline Defeat::Defeat(Types::Type eType)
    : Instance(eType) {}
}
