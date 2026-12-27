#include "GameEffects/Requirements/CityOccupied.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "au/GameEffects/Requirements/CityOccupied.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b3850
void CityOccupied::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b3b60
// Linux XP2 RVA 0x23b3c50
CityOccupied::~CityOccupied() {
    m_OnCityOccupiedHandle.Unsubscribe();
    m_OnLastCityOccupiedHandle.Unsubscribe();
    m_OnCityBuiltHandle.Unsubscribe();
    m_OnCityDestroyedHandle.Unsubscribe();
    m_OnCityLoyaltyChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b3840
const char* CityOccupied::GetTypeName() {
    return "REQUIREMENT_CITY_OCCUPIED";
}

// Linux XP2 RVA 0x23b3860
bool CityOccupied::OnInitialize(const RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    m_onlyOwnersCity = arguments.GetBooleanValue("OnlyOwnersCity", true);

    auto& signals = parameters.GameEffects.GetSignals();
    // Linux XP2 RVA 0x2410c00
    const auto onCityOccupied = [this](GameCore::PlayerTypes previousOwner,
                                       const GameCore::City::Instance* city) {
        OnCityOccupied(previousOwner, city);
    };
    m_OnCityOccupiedHandle = signals.OnCityOccupied.Subscribe(onCityOccupied);
    m_OnLastCityOccupiedHandle = signals.OnLastCityOccupied.Subscribe(onCityOccupied);
    m_OnCityBuiltHandle = signals.OnCityBuilt.Subscribe(
        // Linux XP2 RVA 0x2410ce0
        [this](GameCore::City::Instance* city, bool) { OnCityBuilt(city); });
    m_OnCityDestroyedHandle = signals.OnCityDestroyed.Subscribe(
        // Linux XP2 RVA 0x2410dc0
        [this](GameCore::City::Instance* city) { OnCityDestroyed(city); });
    m_OnCityLoyaltyChangedHandle = signals.OnCityLoyaltyChanged.Subscribe(
        // Linux XP2 RVA 0x2410ea0
        [this](GameCore::PlayerTypes previousOwner, const GameCore::City::Instance* city) {
            OnCityLoyaltyChanged(previousOwner, city);
        });
    return true;
}

// Linux XP2 RVA 0x23b3c70
RequirementState CityOccupied::Test() {
    auto* ownerPlayerInterface = GetContext()->QueryInterface<IPlayerInterface>();
    auto* opponentPlayerInterface = GetSubject()->QueryInterface<IPlayerInterface>();
    if (ownerPlayerInterface && opponentPlayerInterface) {
        const auto* playerOwner = ownerPlayerInterface->GetPlayer();
        const auto* playerOpponent = opponentPlayerInterface->GetPlayer();
        const auto ownerId = playerOwner->GetID();
        const auto opponentId = playerOpponent->GetID();
        for (auto playerId : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
            if (playerId != opponentId && (!m_onlyOwnersCity || playerId == ownerId)) {
                if (playerOpponent->GetDiplomacy().IsOccupyingOriginalCity(playerId))
                    return RequirementState::Met;
            }
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b3d80
void CityOccupied::OnCityOccupied(GameCore::PlayerTypes oldOwner,
                                  const GameCore::City::Instance* city) {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        auto* player = context->EditPlayer();
        player->GetDiplomacy();
        const auto subjectId = subject->GetPlayerId();
        const auto cityOwner = city->GetOwner();
        if ((subjectId == oldOwner || subjectId == cityOwner) &&
            (!m_onlyOwnersCity || player->GetID() == oldOwner)) {
            Invalidate();
        }
    }
}

// Linux XP2 RVA 0x23b3e20
void CityOccupied::OnCityLoyaltyChanged(
    GameCore::PlayerTypes turnPlayer, const GameCore::City::Instance* city) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (context && subject) {
        const auto subjectId = subject->GetPlayerId();
        if (subjectId == turnPlayer || subjectId == city->GetOwner()) Invalidate();
    }
}

// Linux XP2 RVA 0x23b3ea0
void CityOccupied::OnCityBuilt(GameCore::City::Instance* city) {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>();
    if (context) {
        context->EditPlayer()->GetDiplomacy();
        if (context->GetPlayerId() == city->GetOwner()) Invalidate();
    }
}

// Linux XP2 RVA 0x23b3f00
void CityOccupied::OnCityDestroyed(GameCore::City::Instance* city) {
    const auto* subject = GetSubject()->QueryInterface<IPlayerInterface>();
    if (subject) {
        auto* context = GetContext()->QueryInterface<IPlayerInterface>();
        context->EditPlayer()->GetDiplomacy();
        if (subject->GetPlayerId() == city->GetOwner()) Invalidate();
    }
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityOccupied.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOccupied>> autoregCityOccupied;
}
