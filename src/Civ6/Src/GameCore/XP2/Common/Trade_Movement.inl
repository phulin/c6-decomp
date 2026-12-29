#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
namespace GameCore::Trade {
inline Movement & Movement::GetInstance() {
    return ms_kInstance;
}
}
namespace GameCore::Trade {
inline Movement & Movement::Edit() {
    return ms_kInstance;
}
}
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Feature_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Trade_MovementPathfinder.h"
namespace GameCore::Trade {
inline Movement::Movement() : m_pkParent(nullptr), m_uiMaxPathFinders(1) {}
}

namespace GameCore::Trade {
inline Movement::~Movement() = default;
}
