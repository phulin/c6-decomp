#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Rules_Civilizations.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Civilizations::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Civilizations {
inline uint Instance::GetID() const { return 0x2ea66215; }
}
inline void GameCore::Rules::Civilizations::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Civilizations {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
