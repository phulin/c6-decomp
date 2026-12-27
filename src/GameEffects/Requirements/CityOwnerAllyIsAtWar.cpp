#include "GameEffects/Requirements/CityOwnerAllyIsAtWar.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/RequirementSystem.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameEffects/IAllianceInterface.hpp"
#include "GameEffects/ICityInterface.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/Instance.hpp"
#include "au/GameEffects/Requirements/CityOwnerAllyIsAtWar.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23b3f80
void CityOwnerAllyIsAtWar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23b3f90
bool CityOwnerAllyIsAtWar::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    GameEffects::ArgumentProcessor arguments(parameters);
    auto* alliance = GetContext()->QueryInterface<GameEffects::IAllianceInterface>();
    auto* cityInterface = GetSubject()->QueryInterface<GameEffects::ICityInterface>();
    if (alliance && cityInterface && cityInterface->GetCity()) {
        const auto  c6b38 = alliance->GetAlliance(); auto& first = std::get<0>(c6b38); (void)first; auto& second = std::get<1>(c6b38); (void)second; auto& allianceType = std::get<2>(c6b38); (void)allianceType;
        (void)allianceType;
        const auto owner = cityInterface->GetCity()->GetOwner();
        if (owner == first) {
            m_Ally = second;
        } else {
            if (cityInterface->GetCity()->GetOwner() == second) {
                m_Ally = first;
            }
        }
        if (m_Ally == first || m_Ally == second) {
            auto& signals = parameters.GameEffects.GetSignals();
            m_OnWarDeclaredHandle = signals.OnWarDeclared.Subscribe(
                // Linux XP2 RVA 0x2410f80
                [this](GameCore::Player::Instance* const& a,
                       GameCore::Player::Instance* const& b,
                       GameCore::WarTypes,
                       bool) {
                    OnWar(a, b);
                });
            m_OnPeaceDeclaredHandle = signals.OnPeaceDeclared.Subscribe(
                // Linux XP2 RVA 0x2411060
                [this](GameCore::Player::Instance* const& a,
                       GameCore::Player::Instance* const& b) {
                    OnWar(a, b);
                });
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x23b41a0
// Linux XP2 RVA 0x23b4220
CityOwnerAllyIsAtWar::~CityOwnerAllyIsAtWar() {
    m_OnWarDeclaredHandle.Unsubscribe();
    m_OnPeaceDeclaredHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23b3f70
const char* CityOwnerAllyIsAtWar::GetTypeName() {
    return "REQUIREMENT_CITY_OWNER_ALLY_AT_WAR";
}

// Linux XP2 RVA 0x23b4240
RequirementState CityOwnerAllyIsAtWar::Test() {
    return GameCore::Context::Globals::GetPlayer(m_Ally).GetDiplomacy().IsAtWarWithAnyMajorCiv()
        ? RequirementState::Met : RequirementState::NotMet;
}

// Linux XP2 RVA 0x23b4270
void CityOwnerAllyIsAtWar::OnWar(const PlayerReference& a, const PlayerReference& b) {
    if (a->GetID() == m_Ally || b->GetID() == m_Ally) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/CityOwnerAllyIsAtWar.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOwnerAllyIsAtWar>> autoregCityOwnerAllyIsAtWar;
}
