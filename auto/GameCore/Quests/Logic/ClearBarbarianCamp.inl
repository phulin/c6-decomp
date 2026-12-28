#pragma once
#include "GameCore/Quests/Logic/ClearBarbarianCamp.hpp"
#include "GameCore/Quests/Logic/ClearBarbarianCamp.inl"
namespace GameCore::Quests::Logic {
inline ClearBarbarianCamp::~ClearBarbarianCamp() {
    m_OnImprovementDestroyedByUnit.Unsubscribe();
}
}
#include "GameCore/Quests/QuestData.hpp"
#include "Serialization/OStream.hpp"
#include "Serialization/IStream.hpp"
namespace GameCore::Quests::Logic {
inline void ClearBarbarianCamp::StartQuest_Impl(GameCore::Quests::QuestData &, GameCore::PlayerTypes, GameCore::PlayerTypes) {}
}
namespace GameCore::Quests::Logic {
inline void ClearBarbarianCamp::CancelQuest_Impl(GameCore::Quests::QuestData &) {}
}
namespace GameCore::Quests::Logic {
inline void ClearBarbarianCamp::WriteParameterData(::Serialization::OStream &, const GameCore::Quests::QuestData &) {}
}
namespace GameCore::Quests::Logic {
inline void ClearBarbarianCamp::ReadParameterData(::Serialization::IStream &, GameCore::Quests::QuestData &) {}
}
