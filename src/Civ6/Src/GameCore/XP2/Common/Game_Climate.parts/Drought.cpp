#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "au/GameCore/Game/Climate/Drought.cpp.h"

// Linux XP2 RVA 0x2972a90
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::Drought & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent_PillagedImprovement.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "au/GameCore/Game/Climate/OneOff.cpp.h"

// Linux XP2 RVA 0x2972ae0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::Climate::OneOff & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
