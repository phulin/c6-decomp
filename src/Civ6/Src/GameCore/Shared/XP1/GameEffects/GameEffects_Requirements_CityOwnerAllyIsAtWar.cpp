#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_CityOwnerAllyIsAtWar.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Agreements.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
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

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityOwnerAllyIsAtWar>> autoregCityOwnerAllyIsAtWar;
}
