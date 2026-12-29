#pragma once
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Hero_DestroyDevelopment.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.parts/Type.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Reconstruction/src/Platform/Memory.hpp"
namespace GameCore::Unit::Commands {
inline void HeroDestroyDevelopment::Register() {
    Manager{}.Edit().Register(Create());
}
}
namespace GameCore::Unit::Commands {
inline HeroDestroyDevelopment* HeroDestroyDevelopment::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_SHARED_BASE_UNIT_COMMANDS("Unit_Commands_Hero_DestroyDevelopment.cpp"),
        36, 51, 0) HeroDestroyDevelopment();
}
}
namespace GameCore::Unit::Commands {
inline HeroDestroyDevelopment::HeroDestroyDevelopment() {
    m_uiCommandTypeHash = Types::DESTROY_DEVELOPMENT;
    Initialize();
}
}
