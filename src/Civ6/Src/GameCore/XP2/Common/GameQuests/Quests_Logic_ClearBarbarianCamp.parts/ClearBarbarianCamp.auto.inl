#pragma once
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ClearBarbarianCamp.h"
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_Logic_ClearBarbarianCamp.parts/ClearBarbarianCamp.inl"
namespace GameCore::Quests::Logic {
inline ClearBarbarianCamp::~ClearBarbarianCamp() {
    m_OnImprovementDestroyedByUnit.Unsubscribe();
}
}
#include "Civ6/Src/GameCore/XP2/Common/GameQuests/Quests_QuestData.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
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
