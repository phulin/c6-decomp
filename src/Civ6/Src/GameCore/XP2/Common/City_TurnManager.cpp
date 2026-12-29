#include "Civ6/Src/GameCore/XP2/Common/City_TurnManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "au/GameCore/City/TurnManager.cpp.h"

namespace GameCore::City {

// Linux XP2 RVA 0x28c8f30
void TurnManager::Initialize(GameCore::City::Instance * city) { m_pCity = city; }

} // namespace GameCore::City

namespace GameCore::City {

// Linux XP2 RVA 0x28c8f50
void TurnManager::DoTurnActivate() {
    if (!m_pCity) return;
    m_pCity->EditBuildQueue().DoTurnActivate();
    m_pCity->EditGrowth().DoCityGrowth();
    m_pCity->EditCulture().DoBorderExpansion();
    m_pCity->EditCulturalIdentity().DoTurnActivate();
    m_pCity->EditCitizens().AssignCitizens();
    m_pCity->EditCombat().Restore();
    m_pCity->SetProjectProduction(false);
    m_pCity->EditPower().DoTurnActivate();
}

} // namespace GameCore::City
