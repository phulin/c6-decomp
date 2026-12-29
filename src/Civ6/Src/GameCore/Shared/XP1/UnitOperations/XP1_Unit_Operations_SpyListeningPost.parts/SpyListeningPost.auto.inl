#pragma once
#include "Civ6/Src/GameCore/Shared/XP1/UnitOperations/XP1_Unit_Operations_SpyListeningPost.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Rules/Espionage/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Operations::XP1 {
inline SpyListeningPost * SpyListeningPost::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_XP1_UNIT_OPERATIONS("XP1_Unit_Operations_SpyListeningPost.cpp"),
        32, 51, 0) SpyListeningPost();
}
}
namespace GameCore::Unit::Operations::XP1 {
inline UnitOperationTypes SpyListeningPost::GetOperationType() {
    return Manager::Get().GetHandlerIDFromHash(GetOperationHash());
}
}
namespace GameCore::Unit::Operations::XP1 {
inline SpyListeningPost::SpyListeningPost() {
    m_uiOperationTypeHash = GetOperationHash();
}
}
