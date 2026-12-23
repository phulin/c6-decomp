#include <climits>
#include "GameCore/Context/Globals.hpp"
#include "GameCore/ParentPtr.inl"
#include "FAutoArchiveClassContainer.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "AutoVariable/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/Game/Eras.hpp"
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
#include "GameCore/Player/Eras.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2aee4c0
Eras::Eras(GameCore::Player::Instance * pkPlayer)
    : m_syncArchive(*this, "PlayerEras", AutoVariable::GetSyncManager()),
      m_pkPlayer(pkPlayer),
      m_eEra("m_eEra", m_syncArchive, EraTypes::NO_ERA, false),
      m_eGameEra("m_eGameEra", m_syncArchive, EraTypes::NO_ERA, false) {}

// Linux XP2 RVA 0x2aee600
Eras::~Eras() {
    Uninitialize();
}

// Linux XP2 RVA 0x2aee680
void Eras::Uninitialize() {
    m_syncArchive.SetID(UINT32_MAX);
    m_eEra = EraTypes::NO_ERA;
}

// Linux XP2 RVA 0x2aee6c0
void Eras::Initialize(GameCore::Player::Instance * pkPlayer) {
    {
        const GameCore::ParentPtr<GameCore::Player::Instance> player(pkPlayer);
        m_pkPlayer = player;
    }
    if (pkPlayer->IsParticipant()) {
        const ComponentID id(m_pkPlayer->GetID(), 0, ComponentID::PLAYER_ERAS);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2036940
GameCore::EraTypes Eras::GetGameEra() const {
    return m_eGameEra.get();
}

// Linux XP2 RVA 0x24235f0
GameCore::EraTypes Eras::GetEra() const {
    return m_eEra.get();
}

// Linux XP2 RVA 0x2aee750
void Eras::Reset() {
    m_eEra = EraTypes::NO_ERA;
}

// Linux XP2 RVA 0x2aee770
void Eras::SetEra(GameCore::EraTypes eEra) {
    const auto era = Types::GetIndex(eEra);
    if (m_eEra != era) {
        const auto oldEra = m_eEra.get();
        CopyAssignment(m_eEra, era);

        m_pkPlayer->GetSignals().OnPlayerEraChanged.Dispatch(m_pkPlayer.edit(),
                                                              static_cast<EraTypes>(era));
        if (auto* game = Context::Globals::EditGame()) {
            game->GetSignals().OnPlayerChangeEra.Dispatch(m_pkPlayer->GetID(), oldEra,
                                                           static_cast<EraTypes>(era));
        }

        const auto& cities = m_pkPlayer->GetCities();
        for (auto city = cities.begin(); city != cities.end(); ++city) {
            Reporting::Event::Send(Reporting::Event::Type(0x8d005711u),
                                   city->GetComponentID(), static_cast<int>(era));
        }

        Reporting::Event::Send(Reporting::Event::Type(0x8152eau),
                               static_cast<int>(m_pkPlayer->GetID()), static_cast<int>(era));
    }
}

// Linux XP2 RVA 0x2aee920
void Eras::SetStartingEra(GameCore::EraTypes eEra) {
    auto era = eEra;
    const HashID id(static_cast<uint>(eEra));
    if (id.IsHash()) {
        const auto* definition = Definitions::GetEraDefinitions().Find(id.ID);
        era = definition ? static_cast<EraTypes>(definition->GetCollectionIndex()) : EraTypes::NO_ERA;
    }
    SetEra(era);
}

// Linux XP2 RVA 0x2aee980
bool Eras::HasGoldenAge() const {
    if (!Context::Globals::GetGame()) return false;
    if (!(m_pkPlayer != nullptr)) return false;
    return Game::Eras::Get().HasGoldenAge(m_pkPlayer->GetID());
}

// Linux XP2 RVA 0x2aeea00
bool Eras::HasDarkAge() const {
    if (!Context::Globals::GetGame()) return false;
    if (!(m_pkPlayer != nullptr)) return false;
    return Game::Eras::Get().HasDarkAge(m_pkPlayer->GetID());
}

// Linux XP2 RVA 0x2aeea80
void Eras::DoTurnActivate() {
    SetEra(CalculateEra());
    m_eGameEra = Game::Eras::Get().GetCurrentEra();
}

// Linux XP2 RVA 0x2aeead0
GameCore::EraTypes Eras::CalculateEra() {
    const bool hasPlayer = m_pkPlayer != nullptr;
    auto techEra = Rules::Era::Get().GetFirstEra();
    if (!hasPlayer) return techEra;

    int highestTechChronology = INT_MIN;
    for (const auto* technology : Definitions::GetTechnologyDefinitions()) {
        if (!technology) continue;
        const auto technologyType = static_cast<TechTypes>(technology->GetCollectionIndex());
        if (!m_pkPlayer->GetTechs().HasTech(technologyType)) continue;
        const auto* era = technology->GetEraReference();
        if (!era) continue;
        if (era->GetChronologyIndex() <= highestTechChronology) continue;
        highestTechChronology = era->GetChronologyIndex();
        techEra = static_cast<EraTypes>(era->GetCollectionIndex());
    }

    auto civicEra = Rules::Era::Get().GetFirstEra();
    int highestCivicChronology = INT_MIN;
    for (const auto* civic : Definitions::GetCivicDefinitions()) {
        if (!civic) continue;
        const auto civicType = static_cast<CivicTypes>(civic->GetCollectionIndex());
        if (!m_pkPlayer->GetCulture().HasCivic(civicType)) continue;
        const auto* era = civic->GetEraReference();
        if (!era) continue;
        if (era->GetChronologyIndex() <= highestCivicChronology) continue;
        highestCivicChronology = era->GetChronologyIndex();
        civicEra = static_cast<EraTypes>(era->GetCollectionIndex());
    }

    return Rules::Era::Get().GetMaxEra(techEra, civicEra);
}

} // namespace GameCore::Player
