#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateDataModel.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "au/GameCore/Game/Climate/ClimateDataHandler.cpp.h"

namespace GameCore::Game::Climate {

// Linux XP2 RVA 0x296aad0
void ClimateDataHandler::SetStormInactive(const GameCore::StormID kID) {
    if (GameCore::Game::Climate::Storm * pStorm = EditStormByID(kID))
        pStorm->m_bActive = false;

    for (auto it = m_aActiveStorms.begin(); it != m_aActiveStorms.end(); ++it) {
        if (*it == kID) {
            m_aActiveStorms.erase(it);
            break;
        }
    }
}

// Linux XP2 RVA 0x296acb0
void ClimateDataHandler::SetDroughtInactive(const GameCore::DroughtID kID) {
    if (GameCore::Game::Climate::Drought * pDrought = EditDroughtByID(kID))
        pDrought->m_bActive = false;

    for (auto it = m_aActiveDroughts.begin(); it != m_aActiveDroughts.end(); ++it) {
        if (*it == kID) {
            m_aActiveDroughts.erase(it);
            break;
        }
    }
}

// Linux XP2 RVA 0x296add0
void ClimateDataHandler::SetOneOffInactive(const GameCore::OneOffID kID) {
    if (EditOneOffByID(kID)) {
        for (auto it = m_aActiveOneOffs.begin(); it != m_aActiveOneOffs.end(); ++it) {
            if (*it == kID) {
                m_aActiveOneOffs.erase(it);
                break;
            }
        }
    }
}

} // namespace GameCore::Game::Climate
