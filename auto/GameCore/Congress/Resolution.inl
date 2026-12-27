#pragma once
#include "GameCore/Congress/Resolution.hpp"
#include "GameCore/Congress/Resolution.inl"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Definition/Resolution.inl"
inline GameCore::PlayerTypes GameCore::Congress::Resolution::GetWinningPlayer() const { return eWinningPlayer; }
