#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Citizens.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Utilities/WeightedVector.hpp"
#include "FAutoVariableAccess.inl"

namespace GameCore::Game {

// Linux XP2 RVA 0x29ceb50
void GreatPeople::UnsubscribeFromSignals() {
    m_onGreatPersonPointsChanged.Unsubscribe();
    m_onGameEraChanged.Unsubscribe();
    m_onPlayerChangeEra.Unsubscribe();
}

// Linux XP2 RVA 0x29ceb80
bool GreatPeople::IsClassAvailable(GreatPersonClassTypes type) const {
    const auto* person = GetAvailablePerson(type);
    return person && person->IsValid();
}

// Linux XP2 RVA 0x29cf880
void GreatPeople::CheckLapsedClaims() {
    for (const auto& person : m_vPresentTimeline.edit()) {
        if (person.IsValid() && person.m_eClaimant != PlayerTypes::NO_PLAYER)
            RecruitPerson(person.m_eClaimant, person.m_eIndividual);
    }
}

uint GreatPeople::ms_uiComponentIndex = ~0u;
uint GreatPeople::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29ceb30
void GreatPeople::Uninitialize() {
    Reset();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x29ce140
const GameCore::Game::GreatPeople & GreatPeople::Get() {
    return *static_cast<const GreatPeople*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ce160
GameCore::Game::GreatPeople & GreatPeople::Edit() {
    return *static_cast<GreatPeople*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ce180
void GreatPeople::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

} // namespace GameCore::Game

namespace GameCore::Game {

// Linux XP2 RVA 0x29ce8c0
void GreatPeople::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    Reset();
    SubscribeToSignals();
    InitializeLogging();
}

// Linux XP2 RVA 0x29d2d50
void GreatPeople::Reset() {
    m_bTimelineInitialized = false;
    const unsigned count = Definitions::GetGreatPersonClassDefinitions().GetCount();
    m_vPastTimeline.edit().clear();
    m_vPresentTimeline.edit().clear();
    m_vPresentTimeline.edit().resize(count, TimelineEntry{});
    for (unsigned i = 0; i < count; ++i)
        m_vPresentTimeline.edit().at(i).m_eClass = static_cast<GreatPersonClassTypes>(i);
    m_vRejectionList.edit().clear();
    m_vGuaranteeList.edit().clear();
}

} // namespace GameCore::Game
