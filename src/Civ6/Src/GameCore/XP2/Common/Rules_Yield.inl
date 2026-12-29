#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Rules_Yield.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Improvement_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Yields::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Yields {
inline uint Instance::GetID() const { return 0x83626bbf; }
}
namespace GameCore::Rules::Yields {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
inline void GameCore::Rules::Yields::Instance::Write(::Serialization::OStream &) {}
