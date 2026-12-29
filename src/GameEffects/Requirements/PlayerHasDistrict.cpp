#include "GameEffects/Requirements/PlayerHasDistrict.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/Instance.hpp"
#include "GameEffects/RequirementParameters.hpp"
#include "GameEffects/Requirements/PlayerDistrictThreshold.hpp"
#include "GameEffects/Requirements/PlayerTypeMatches.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"
#include "GameEffects/IModifierObject.hpp"
#include "GameEffects/IPlayerInterface.hpp"
#include "GameCore/Player/Districts.hpp"
#include "au/GameEffects/Requirements/PlayerHasDistrict.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x23bcd50
const char * PlayerHasDistrict::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_DISTRICT"; }

// Linux XP2 RVA 0x23bcd60
void PlayerHasDistrict::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23bcd70
bool PlayerHasDistrict::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    m_eDistrict = static_cast<GameCore::DistrictTypes>(args.GetDefinitionIndex(
        "DistrictType", GameCore::Definitions::GetDistrictDefinitions(), UINT32_MAX));
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnDistrictConstructedHandle = signals.OnDistrictConstructed.Subscribe(
        // Linux XP2 RVA 0x2413fa0
        [this](const GameCore::District::Instance* district, bool) {
#ifdef _MSC_VER
            OnDistrictCompleted(district, true);
#else
            OnDistrictCompleted(district, false);
#endif
        });
    return true;
}

// Linux XP2 RVA 0x23bce80
// Linux XP2 RVA 0x23bcee0
PlayerHasDistrict::~PlayerHasDistrict() {
    m_OnDistrictConstructedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23bcf00
RequirementState PlayerHasDistrict::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        const auto* player = view->GetPlayer();
        if (player && m_eDistrict != GameCore::DistrictTypes::NO_DISTRICT) {
            if (player->GetDistricts().GetNumDistrictsOfType(m_eDistrict, false, false) > 0)
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x23bcf70
void PlayerHasDistrict::OnDistrictCompleted(const GameCore::District::Instance* district, bool) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    const auto* player = view->GetPlayer();
    if (player && player->GetID() == district->GetOwner()) Invalidate();
}

} // namespace GameEffects::Requirements

#include "GameEffects/IRequirementFactory.hpp"
#include "GameEffects/AutoRegister.inl"
#include "GameEffects/Factories/RequirementFactory.inl"
#include "GameEffects/Requirements/PlayerHasDistrict.hpp"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasDistrict>> autoregPlayerHasDistrict;
}
