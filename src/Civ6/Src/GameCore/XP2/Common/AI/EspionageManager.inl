#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"

namespace GameCore::AI {
inline const Espionage& EspionageManager::GetEspionageAi(GameCore::PlayerTypes player) const {
    for (const auto& pkReligion : m_aPlayerEspionage) {
        if (pkReligion->GetOwner() == player) return *pkReligion;
    }
    return *m_aPlayerEspionage[0];
}
}
