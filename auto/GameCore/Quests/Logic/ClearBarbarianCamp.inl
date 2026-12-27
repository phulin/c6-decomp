#pragma once
#include "GameCore/Quests/Logic/ClearBarbarianCamp.hpp"
#include "GameCore/Quests/Logic/ClearBarbarianCamp.inl"
namespace GameCore::Quests::Logic {
inline ClearBarbarianCamp::~ClearBarbarianCamp() {
    m_OnImprovementDestroyedByUnit.Unsubscribe();
}
}
