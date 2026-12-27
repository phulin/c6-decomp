#pragma once
#include "GameCore/Player/Eras.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/ParentPtr.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/IInstance.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Signals.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Era/Instance.hpp"
#include "GameCore/Rules/Era/Shared/Instance.hpp"
#include "GameCore/Types/Functions.hpp"
#include "FAutoVariableAccess.inl"
namespace GameCore::Player {
inline GameCore::EraTypes Eras::GetGameEra() const {
    return m_eGameEra.get();
}
}
namespace GameCore::Player {
inline void Eras::Reset() {
    m_eEra = EraTypes::NO_ERA;
}
}
namespace GameCore::Player {
inline bool Eras::HasGoldenAge() const {
    if (!Context::Globals::GetGame()) return false;
    if (!(m_pkPlayer != nullptr)) return false;
    return Game::Eras::Get().HasGoldenAge(m_pkPlayer->GetID());
}
}
