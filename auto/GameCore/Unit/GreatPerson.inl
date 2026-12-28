#pragma once
#include "GameCore/Unit/GreatPerson.hpp"
#include "GameCore/Unit/GreatPerson.inl"
#include "GameCore/Definition/UnitTypeHash.inl"
#include "GameCore/ParentPtr.inl"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Requirements/Results.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkObjectType.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/UnitMeleeStrength.inl"
#include "GameCore/Definition/Unit_XP2.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/IInstance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/UnitContainer.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Movement/PlotEntry.inl"
#include "FixedPointT.inl"
#include "Types/Vector.inl"
inline int GameCore::Unit::GreatPerson::GetActionCharges() const {
    return m_iActionCharges;
}
namespace GameCore::Unit {
inline bool GreatPerson::IsGreatPerson() const {
    return m_eIndividual != GreatPersonIndividualTypes(-1) && m_eClass != GreatPersonClassTypes(-1);
}
}
namespace GameCore::Unit {
inline bool GreatPerson::HasUsedActionCharges() const {
    if (GetIndividualDefinition()) {
        const int maxActionCharges = GetIndividualDefinition()->GetActionCharges();
        const int actionCharges = GetActionCharges();
        return actionCharges < maxActionCharges;
    }
    return false;
}
}
namespace GameCore::Unit {
inline AutoVariableString GreatPerson::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eIndividual: %i, m_eClass: %i, m_iActionCharges: %i",
        m_eIndividual, m_eClass, m_iActionCharges);
    return text;
}
}
namespace GameCore::Unit {
inline void GreatPerson::GetActivationPlots(
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > & plotIndices,
    int range) const {
    GameCore::Unit::Movement::PlotList plotList;
    GetActivationPlots(plotList, range);
    plotIndices.clear();
    for (int i = 0; i < static_cast<int>(plotList.size()); ++i) {
        unsigned int plotIndex = static_cast<unsigned int>(plotList[i].plotIndex);
        plotIndices.push_back(std::move(plotIndex));
    }
}
}
