#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerMilitaryStrengthLead.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameEffects/Requirements/PlayerMilitaryStrengthLead.cpp.h"

#include <cstdlib>

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2387ed0
const char * PlayerMilitaryStrengthLead::GetTypeName() { return "REQUIREMENT_PLAYER_MILITARY_STRENGTH_LEAD"; }

// Linux XP2 RVA 0x2387ee0
void PlayerMilitaryStrengthLead::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2387ef0
bool PlayerMilitaryStrengthLead::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_MinimumDelta = std::abs(
        args.GetNumericValue("MinimumDelta", GameEffects::ArgumentNumeric(5)).AsInt());
    m_StrengthRatio = args.GetNumericValue(
        "StrengthRatio", GameEffects::ArgumentNumeric(0)).AsFloat();
    m_MilitaryType = GameCore::Definition::Utility::NameToDomainType(
        GameCore::Utilities::MakeHash(args.GetStringValue("DomainType", "").c_str()));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnTurnStartedHandle = signals.OnPlayerTurnStarted.Subscribe(
        // Linux XP2 RVA 0x2404c20
        [this](GameCore::Player::Instance * player) {
            OnTurnStarted(player);
        });
    return true;
}

// Linux XP2 RVA 0x23880e0
// Linux XP2 RVA 0x2388140
PlayerMilitaryStrengthLead::~PlayerMilitaryStrengthLead() {
    m_OnTurnStartedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2388240
void PlayerMilitaryStrengthLead::OnTurnStarted(const GameEffects::PlayerReference player) {
    const auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    if (context->GetID() == player->GetID()) Invalidate();
}

// Linux XP2 RVA 0x2388160
RequirementState PlayerMilitaryStrengthLead::Test() {
    auto* context = GetContext()->QueryInterface<IPlayerInterface>()->GetPlayer();
    auto* subject = GetSubject()->QueryInterface<IPlayerInterface>()->GetPlayer();
    const auto a = context->GetStats().GetMilitaryStrength(m_MilitaryType, false);
    const auto b = subject->GetStats().GetMilitaryStrength(m_MilitaryType, false);
    const auto delta = static_cast<unsigned>(a) - b;
    const int magnitude = static_cast<int>(static_cast<int>(delta) < 0 ? 0u - delta : delta);
    if ((a > 0 || b > 0) && magnitude >= m_MinimumDelta &&
        (m_StrengthRatio > 0 ? b >= a * m_StrengthRatio : a >= -(b * m_StrengthRatio)))
        return RequirementState::Met;
    return RequirementState::NotMet;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerMilitaryStrengthLead>> autoregPlayerMilitaryStrengthLead;
}
