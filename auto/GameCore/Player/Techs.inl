#pragma once
#include "GameCore/Player/Techs.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Techs.hpp"
#include "GameCore/Player/ResearchedTechs.inl"
#include "c6elems.hpp"
#include "GameCore/Player/DiplomaticModifierTracker.hpp"
#include "GameCore/Player/CityWarWeariness.hpp"
#include "GameCore/Player/GovernmentSlot.hpp"
#include "GameCore/Player/GovernmentSlotReplacement.hpp"
#include "GameCore/Player/GovernmentTypeSlotModifier.hpp"
#include "GameCore/Player/MessageData.hpp"
#include "FixedPointT.inl"
#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "FAutoArchiveClassContainer.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "RecycledIDContainer.inl"
#include "GameCore/Types/Functions.hpp"
#include "GameAttribute.hpp"
#include "GameCore/AI/GlobalAi.hpp"
#include "GameCore/AI/Functions.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Era.inl"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/GreatPeoplePoints.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Processor.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "Data/TypedVariantVectorMap.hpp"
#include "fastdelegate/MakeDelegate.inl"
#include "Localization/Functions.hpp"
#include "TrackedValue.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Technology.inl"
#include "GameCore/Definition/TechnologyReferences.inl"
#include "GameCore/Definition/Technology_XP2.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
namespace GameCore::Player {
inline const GameCore::Player::Techs::ResearchQueue & Techs::GetResearchQueue() const {
    return m_kResearchQueue.get();
}
}
namespace GameCore::Player {
inline void Techs::ChangeFreeTechBoostWonderEra(int iChange) {
    m_iFreeTechBoostWonderEra.edit() += iChange;
}
}
namespace GameCore::Player {
inline void Techs::ChangeModifiedBoost(int iBoost) {
    m_iModifiedBoost.edit() += iBoost;
}
}
namespace GameCore::Player {
inline void Techs::ChangeScienceRateChange(GameCore::FixedPoint xDelta) {
    SetScienceRateChange(GetScienceRateChange() + xDelta);
}
}
namespace GameCore::Player {
inline void Techs::OnBuildingConstructed(GameCore::City::Instance* city, GameCore::BuildingTypes building,
                                 int, bool originalConstruction) {
    if (city->GetOwner() != GetPlayer().GetID() || originalConstruction != true) return;
    if (GetFreeTechBoostWonderEra() <= 0) return;
    const auto* definition = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(building));
    if (!definition || !definition->IsIsWonder() || !definition->IsIsWonder()) return;
    const auto era = GameCore::Rules::Era::Get().GetEraOfPrereqs(building);
    if (era == GameCore::EraTypes::NO_ERA) return;
    GrantRandomBoostsByEra(GetFreeTechBoostWonderEra(), era, era);
}
}
namespace GameCore::Player {
inline const GameCore::Player::Instance & Techs::GetPlayer() const {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline GameCore::Player::Instance & Techs::EditPlayer() {
    return *m_pPlayer;
}
}
namespace GameCore::Player {
inline GameCore::FixedPoint Techs::GetScienceRateChange() const {
    return m_xScienceRateChange.get();
}
}
namespace GameCore::Player {
inline int Techs::GetModifiedBoost() const {
    return m_iModifiedBoost.get();
}
}
namespace GameCore::Player {
inline int Techs::GetFreeTechBoostWonderEra() const {
    return m_iFreeTechBoostWonderEra.get();
}
}
namespace GameCore::Player {
inline void Techs::NotifyIfTechChange() const {
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), 0x592df4c8u);
}
}
namespace GameCore::Player {
inline int Techs::GetTurnsLeft(GameCore::TechTypes eTech) const {
    return GetTurnsLeft(eTech, GetScienceYield());
}
}
