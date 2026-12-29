#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Rules_Appeal.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Appeal::Instance::InitializePostLoad() {
}
inline void GameCore::Rules::Appeal::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Appeal {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
namespace GameCore::Rules::Appeal {
inline uint Instance::GetID() const { return 0x997e7b28; }
}
