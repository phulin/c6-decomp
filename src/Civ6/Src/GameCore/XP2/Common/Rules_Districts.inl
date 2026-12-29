#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Yield.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Target/Target_Map_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Districts::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Districts {
inline uint Instance::GetID() const { return 0xd3def9cc; }
}
namespace GameCore::Rules::Districts {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
inline void GameCore::Rules::Districts::Instance::Write(::Serialization::OStream &) {}
