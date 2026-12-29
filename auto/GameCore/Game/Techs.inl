#pragma once
#include "GameCore/Game/Techs.hpp"
#include "FAutoVariableAccess.inl"
#include "c6elems.hpp"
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
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/TechnologyCosts.inl"
#include "GameCore/Definition/Technology_XP2.inl"
#include "GameCore/Definition/TechnologyPrereq.inl"
#include "GameCore/Definition/TechnologyRandomCost.inl"
#include "GameCore/Definition/Era.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Random.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "FixedPointT.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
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
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
namespace GameCore::Game {
inline void Techs::ClearTechs() {
    m_vTechNodes.edit().clear();
    m_vActiveTechs.edit().clear();
}
}
namespace GameCore::Game {
inline void Techs::InitializePostLoad() {
    if (m_vActiveTechs.get().empty() || m_vTechNodes.get().empty()) BuildTechs();
}
}
namespace GameCore::Game {
#ifdef _MSC_VER
__declspec(noinline)
#endif
inline uint Techs::GetNumTechs() const {
    return Definitions::GetTechnologyDefinitions().GetCount();
}
}
namespace GameCore::Game {
inline TechList::const_iterator Techs::begin() const {
    return m_vActiveTechs.get().begin();
}
}
namespace GameCore::Game {
inline TechList::const_iterator Techs::end() const {
    return m_vActiveTechs.get().end();
}
}
namespace GameCore::Game {
inline void Techs::InitializeNewGame() {
    BuildTechs();
}
}
namespace GameCore::Game {
inline const TechList& Techs::GetActiveTechs() const {
    return m_vActiveTechs.get();
}
}
