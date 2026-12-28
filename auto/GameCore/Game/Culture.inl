#pragma once
#include "GameCore/Game/Culture.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/GreatWork.inl"
#include "c6elems.hpp"
#include "GameCore/Definition/GreatWorkIndex.inl"
#include "GameCore/Definition/Civic.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/Utilities/WeightedVector.inl"
#include "Types/Vector.inl"
#include "String/BasicT.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/CivicCosts.inl"
#include "GameCore/Definition/CivicPrereq.inl"
#include "GameCore/Definition/CivicRandomCost.inl"
#include "GameCore/Definition/Civic_XP2.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/GreatWorkHash.inl"
#include "GameCore/Definition/GreatWork_MODE.hpp"
#include "GameCore/Definition/GreatWork_ValidSubType.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/RelicSource.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Random.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "FixedPointT.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Game/Component/IInstance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
namespace GameCore::Game {
inline void Culture::ClearCivics() {
    m_vCivicNodes.edit().clear();
    m_vActiveCivics.edit().clear();
}
}
namespace GameCore::Game {
inline void Culture::InitializePostLoad() {
    if (m_vActiveCivics.get().empty() || m_vCivicNodes.get().empty()) BuildCivics();
}
}
namespace GameCore::Game {
inline uint Culture::GetNumCivics() const {
    return Definitions::GetCivicDefinitions().GetCount();
}
}
namespace GameCore::Game {
inline eastl::vector<CivicTypes, eastl::allocator>::const_iterator Culture::begin() const {
    return m_vActiveCivics.get().begin();
}
}
namespace GameCore::Game {
inline eastl::vector<CivicTypes, eastl::allocator>::const_iterator Culture::end() const {
    return m_vActiveCivics.get().end();
}
}
namespace GameCore::Game {
inline const GreatWorkList & Culture::GetGreatWorks() const {
    return m_kGreatWorks.get();
}
}
namespace GameCore::Game {
inline void Culture::InitializeNewGame() {
    BuildCivics();
}
}
namespace GameCore::Game {
inline const CivicList & Culture::GetActiveCivics() const {
    return m_vActiveCivics.get();
}
}
namespace GameCore::Game {
inline int Culture::FindOrAddGreatWork(GreatWorkTypes eGreatWorkType) {
    int i;
    for (i = 0; i < static_cast<int>(m_kGreatWorks.get().size()); ++i) {
        if (m_kGreatWorks.get()[static_cast<uint>(i)].m_eType == eGreatWorkType) return i;
    }
    GreatWork kWork;
    kWork.m_eType = eGreatWorkType;
    kWork.m_iTurnCreated = Game::Instance::Get().GetCurrentGameTurn();
    m_kGreatWorks.edit().push_back(kWork);
    return static_cast<int>(m_kGreatWorks.edit().size()) - 1;
}
}
