#include "Reconstruction/inc/GameEffects/Logging/Functions.hpp"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Objects_CombatResults.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include <sstream>
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "au/GameEffects/Objects/CombatResults.cpp.h"

// Linux XP2 RVA 0x2434eb0
bool GameEffects::Objects::CombatResults::IsFixedLocation() const {
    return true;
}

// Linux XP2 RVA 0x2373020
bool GameEffects::Objects::CombatResults::IsTemporary() const { return true; }

// Linux XP2 RVA 0x2373030
const GameCore::Combat::Results * GameEffects::Objects::CombatResults::GetCombatResults() const { return m_CombatResults; }

namespace GameEffects::Objects {

// Linux XP2 RVA 0x2373120
int CombatResults::GetRandomValue(int index) const {
    return static_cast<unsigned>(index) < 3 ? m_RandNumbers[index] : 100;
}

// Linux XP2 RVA 0x2372c80
std::string CombatResults::GetTypeName() const {
    return "LOC_MODIFIER_OBJECT_COMBAT_RESULTS";
}

// Linux XP2 RVA 0x2372cc0
std::string CombatResults::GetName() const {
    return "CombatResults";
}

// Linux XP2 RVA 0x2372c60
static const GameEffects::ModifierObjectTypeId CombatResults_TypeId = {0x00a1ee72, 0x82db, 0x4599, {0x89, 0x18, 0x49, 0x0b, 0x9e, 0x95, 0x2e, 0xde}};
GameEffects::ModifierObjectTypeId CombatResults::GetTypeId() const {
    return CombatResults_TypeId;
}

// Linux XP2 RVA 0x2372df0
std::string CombatResults::ToString() const {
    std::stringstream stream;
    stream << "CombatResults";
    return stream.str();
}

// Linux XP2 RVA 0x2372d00
IModifierObjectInterface* CombatResults::QueryInterface(const ModifierObjectTypeId& type, bool report) {
    if (type == ICombatResultsInterface::GetInterfaceTypeId())
        return static_cast<ICombatResultsInterface*>(this);
    if (type == IPlotInterface::GetInterfaceTypeId())
        return static_cast<IPlotInterface*>(this);
    if (type == IRandomInterface::GetInterfaceTypeId())
        return static_cast<IRandomInterface*>(this);
    if (report) Logging::ObjectDoesNotSupportInterface(CombatResults::ToString(), type);
    return nullptr;
}

// Linux XP2 RVA 0x2372f30
bool CombatResults::operator<(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == CombatResults::GetTypeId()))
        return rhs.GetTypeId() < CombatResults::GetTypeId();
    return ModifierObject::GetInstanceId() < static_cast<const CombatResults&>(rhs).ModifierObject::GetInstanceId();
}

// Linux XP2 RVA 0x2372fc0
bool CombatResults::operator==(const IModifierObject& rhs) const {
    if (!(rhs.GetTypeId() == CombatResults::GetTypeId()))
        return false;
    return ModifierObject::GetInstanceId() == static_cast<const CombatResults&>(rhs).ModifierObject::GetInstanceId();
}

// Linux XP2 RVA 0x2373050
const GameEffects::PlotReference CombatResults::GetPlot() const {
    return const_cast<GameCore::Map::Plot::Instance *>(
        GameCore::Context::Globals::GetMap()->GetPlot(m_CombatResults->GetLocation()));
}

// Linux XP2 RVA 0x23730a0
const GameEffects::PlotIndex CombatResults::GetPlotIndex() const {
    return CombatResults::GetPlot() ? CombatResults::GetPlot()->GetIndex() : -1;
}

// Linux XP2 RVA 0x23730e0
const GameCore::PlotCoord CombatResults::GetPlotLocation() const {
    return m_CombatResults->GetLocation();
}

} // namespace GameEffects::Objects

namespace GameEffects::Objects {

CombatResults::CombatResults(const GameCore::Combat::Results * results)
    : m_CombatResults(results) {
    for (int & randomNumber : m_RandNumbers) {
        randomNumber = GameCore::Context::Globals::GetGame()->GetRandNum(
            100, "Random value for CombatResults Object");
    }
}

} // namespace GameEffects::Objects
