#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"

namespace GameCore::AI {
inline uint ArmyKnowledge::size() const {
    return m_armySize.size();
}
}
namespace GameCore::AI {
inline GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::begin() const {
    return m_armySize.begin();
}
}
namespace GameCore::AI {
inline GameCore::AI::ArmyKnowledge::const_iterator ArmyKnowledge::end() const {
    return m_armySize.end();
}
}
