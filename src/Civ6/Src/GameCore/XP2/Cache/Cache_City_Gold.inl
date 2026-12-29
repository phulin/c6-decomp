#pragma once

#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_Instance.h"
namespace GameCore::Cache::City {
inline void Gold::Fill(const GameCore::City::Gold *, GameCore::Cache::City::Gold::Values &) {}
}
namespace GameCore::Cache::City {
inline void Gold::Check(const GameCore::City::Gold *, const GameCore::Cache::City::Gold::Values &) {}
}
namespace GameCore::Cache::City {
inline GameCore::Cache::City::Instance * Gold::GetCity() const {
    return m_pkParent;
}
}
namespace GameCore::Cache::City {
inline void Gold::Update(const GameCore::City::Gold *, bool, bool) {}
}
