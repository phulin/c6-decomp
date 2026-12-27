#pragma once
#include "GameCore/City/CulturalIdentity.hpp"
#include "FAutoVariableAccess.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Governor/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CulturalIdentity.inl"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Player/Instance.inl"
namespace GameCore::City {
inline const GameCore::City::Instance & CulturalIdentity::GetCity() const {
    return *m_pCity;
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetLoyalty() const {
    return m_xLoyalty.get();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetLastLoyaltyChnage() const {
    return m_xLastLoyaltyChange.get();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetExtraIdentityPerTurnPerCitizen() const {
    return m_xExtraIdentityPerTurnPerCitizen.get();
}
}
namespace GameCore::City {
inline GameCore::FixedPoint CulturalIdentity::GetIdentityPerTurnFromModifiers() const {
    return m_xIdentityPerTurnFromModifiers.get();
}
}
namespace GameCore::City {
inline GameCore::PlayerTypes CulturalIdentity::GetMartialLawTarget() const {
    return m_eMartialLawTarget.get();
}
}
namespace GameCore::City {
inline GameCore::PlayerTypes CulturalIdentity::GetTransferPlayer() const {
    return m_eTransferTo.get();
}
}
namespace GameCore::City {
inline const GameCore::IdentityConversionOutcome CulturalIdentity::GetConversionOutcome() const {
    return m_eConversionOutcome;
}
}
namespace GameCore::City {
inline const int CulturalIdentity::GetTurnsToConversion() const {
    return m_iTurnsToConversion;
}
}
namespace GameCore::City {
inline bool CulturalIdentity::HasBeenRejectedByPlayer(GameCore::PlayerTypes ePlayer) const {
    const auto it = eastl::find_if(m_aIdentitiesPresent.get().begin(), m_aIdentitiesPresent.get().end(),
        [ePlayer](const PlayerIdentityPresence& identity) {
        return identity.ePlayer == ePlayer;
    });
    return it && it != m_aIdentitiesPresent.get().end() && it->bRejectedCity;
}
}
