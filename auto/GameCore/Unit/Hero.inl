#pragma once
#include "GameCore/Unit/Hero.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Player/ComponentID.inl"
#include "GameCore/ParentPtr.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/UnitID.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Unit/CManager.hpp"
#include "GameCore/Unit/CombatModifiers.hpp"
#include "Data/TypedVariant.hpp"
#include "FixedPointT.inl"
#include "Localization/Functions.hpp"
namespace GameCore::Unit {
inline Player::CityID Hero::GetOriginCityID() const {
    return m_kOriginCityID;
}
}
namespace GameCore::Unit {
inline bool Hero::IsHero() const {
    return m_eClass != HeroClassTypes::NO_HERO_CLASS;
}
}
namespace GameCore::Unit {
inline const Instance* Hero::GetUnit() const {
    return m_pUnit.get();
}
}
namespace GameCore::Unit {
inline GameCore::Definition::HeroClassReference Hero::GetClassDefinition() const {
    return GameCore::Definitions::GetHeroClassDefinitions().At(static_cast<uint32_t>(GetClass()));
}
}
namespace GameCore::Unit {
inline AutoVariableString Hero::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_eClass: %i", m_eClass);
    return text;
}
}
