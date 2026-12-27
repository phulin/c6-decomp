#pragma once
#include "GameEffects/TextProvider.hpp"
#include "GameEffects/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
namespace GameEffects {
inline TextProvider::TextProvider(Instance& gameEffects) : m_GameEffects(gameEffects) {}
}
