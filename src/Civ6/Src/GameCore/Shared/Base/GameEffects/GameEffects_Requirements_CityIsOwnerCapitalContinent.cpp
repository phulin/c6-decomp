#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityIsOwnerCapitalContinent.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasAnyWonder.h"
#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_CityHasResourceTypeImproved.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "au/GameEffects/Requirements/CityIsOwnerCapitalContinent.cpp.h"

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2377270
const char * CityIsOwnerCapitalContinent::GetTypeName() { return "REQUIREMENT_CITY_IS_OWNER_CAPITAL_CONTINENT"; }

// Linux XP2 RVA 0x2377280
void CityIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2377360
// Linux XP2 RVA 0x23773c0
CityIsOwnerCapitalContinent::~CityIsOwnerCapitalContinent() {
    m_OnCapitalChangedHandle.Unsubscribe();
}

// Linux XP2 RVA 0x2377290
bool CityIsOwnerCapitalContinent::OnInitialize(const GameEffects::RequirementParameters& parameters) {
    ArgumentProcessor arguments(parameters);
    auto& signals = parameters.GameEffects.GetSignals();
    m_OnCapitalChangedHandle = signals.OnCapitalCityChanged.Subscribe(
        // Linux XP2 RVA 0x23fec10
        [this](const GameCore::City::Instance* city) {
            OnCapitalChanged(city->GetOwner());
        });
    return true;
}

// Linux XP2 RVA 0x2377490
void CityIsOwnerCapitalContinent::OnCapitalChanged(GameCore::PlayerTypes player) {
    if (GetSubject()->QueryInterface<GameEffects::IPlayerInterface>()->GetPlayer()->GetID() == player) {
        Invalidate();
    }
}

// Linux XP2 RVA 0x23773e0
RequirementState CityIsOwnerCapitalContinent::Test() {
    RequirementState state = RequirementState::NotMet;
    const auto* cityInterface = GetSubject()->QueryInterface<ICityInterface>();
    if (!cityInterface) cityInterface = GetContext()->QueryInterface<ICityInterface>();
    const auto* myCity = cityInterface ? cityInterface->GetCity() : nullptr;
    if (myCity) {
        const auto ePlayer = myCity->GetOwner();
        if (ePlayer != GameCore::PlayerTypes::NO_PLAYER) {
            const auto& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
            if (kPlayer.GetCities().GetCapitalCity()) {
                if (kPlayer.GetCapitalContinent() == myCity->GetPlot()->GetContinentType())
                    state = RequirementState::Met;
            } else {
                state = RequirementState::Met;
            }
        }
    }
    return state;
}

} // namespace GameEffects::Requirements

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.parts/AutoRegister.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.parts/RequirementFactory.inl"
namespace {
GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::CityIsOwnerCapitalContinent>> autoregCityIsOwnerCapitalContinent;
}
