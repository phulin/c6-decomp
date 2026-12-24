#pragma once

#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/IInstance.hpp"

template const GameCore::PlayerTypes& FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance>::get() const;
