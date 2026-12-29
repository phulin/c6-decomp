#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Rules_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
inline void GameCore::Rules::Cities::Instance::InitializePostLoad() {
}
namespace GameCore::Rules::Cities {
inline uint Instance::GetID() const { return 0xd65a8912; }
}
inline void GameCore::Rules::Cities::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Cities {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
namespace GameCore::Rules::Cities {
inline void Instance::UnsubscribeFromSignals() {
    m_plotCityOwnershipChanged.Unsubscribe();
    m_plotSubmergedStateChanged.Unsubscribe();
}
}
