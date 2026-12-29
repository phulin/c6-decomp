#pragma once

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

template const GameCore::PlayerTypes& FAutoVariable<GameCore::PlayerTypes, GameCore::Unit::IInstance>::get() const;
