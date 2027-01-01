#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include <functional>

#include <memory>

#include <type_traits>

struct CivicTypesHash {
    // XP2 declaration 0x2520560
    template<class MethodT0>
    typename std::underlying_type<MethodT0>::type operator()(MethodT0 t) const;
};

#include "WIP/ASL.Shared/Public/Emu/MSVC/Override/unordered_set"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

struct CivicTypesHash;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

using CivicTypesSet = std::MSVC2012::unordered_set<GameCore::CivicTypes, CivicTypesHash, std::equal_to<GameCore::CivicTypes>, std::allocator<GameCore::CivicTypes> >;

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

// Linux XP2 RVA 0x2520560
template<class T>
typename std::underlying_type<T>::type CivicTypesHash::operator()(T value) const {
    return static_cast<typename std::underlying_type<T>::type>(value);
}

template int CivicTypesHash::operator()(GameCore::CivicTypes) const;

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x237fc90
const char * PlayerHasCivic::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_CIVIC"; }

// Linux XP2 RVA 0x237fca0
void PlayerHasCivic::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x237fcb0
bool PlayerHasCivic::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const GameEffects::ArgumentProcessor args(parameters);
    const auto * view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view) return false;
    m_PlayerId = view->GetPlayerId();
    m_eCivic = GameCore::CivicTypes(args.GetDefinitionIndex(
        "CivicType", GameCore::Definitions::GetCivicDefinitions(), UINT32_MAX));
    if (m_PlayerId != GameCore::PlayerTypes::NO_PLAYER && m_eCivic != GameCore::CivicTypes::NO_CIVIC) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnCivicCompletedEventHandle = signals.OnCivicCulturevated.Subscribe(
            // Linux XP2 RVA 0x2401310
            [this](GameCore::Player::Instance * player, GameCore::CivicTypes eCivic) {
                OnCivicCompleted(player, eCivic);
            });
    }
    return true;
}

// Linux XP2 RVA 0x237fe00
bool PlayerHasCivic::GetProgress(int & current, int & total) const {
    if (m_PlayerId == GameCore::PlayerTypes::NO_PLAYER || m_eCivic == GameCore::CivicTypes::NO_CIVIC)
        return false;
    total = 0;
    current = 0;
    auto & players = GameCore::Context::Globals::GetPlayerManager();
    const auto & culture = players.GetPlayer(m_PlayerId).GetCulture();
    CivicTypesSet seen;
    std::function<void(GameCore::CivicTypes)> visit =
    // Linux XP2 RVA 0x2401410
    [&seen, &total, &culture, &current, &visit](GameCore::CivicTypes civic) {
        seen.insert(civic);
        total += culture.GetCultureCost(civic);
        current += culture.GetCulturalProgress(civic).AsInt();
        const auto * definition = GameCore::Definitions::GetCivicDefinitions().At(
            static_cast<unsigned int>(civic));
        if (!definition) return;
        const auto & prerequisites = definition->GetPrereqCivicCollection();
        auto it = prerequisites.begin();
        const auto end = prerequisites.end();
        for (; it != end; ++it) {
            const auto prerequisite = (*it)->GetPrereqCivicReference()->GetCollectionIndex();
            const auto prerequisiteCivic = static_cast<GameCore::CivicTypes>(prerequisite);
            if (seen.find(prerequisiteCivic) == seen.end()) visit(prerequisiteCivic);
        }
    };
    visit(m_eCivic);
    return true;
}

// Linux XP2 RVA 0x237ff70
void PlayerHasCivic::PushTextArguments(LocalizedString& str) const {
    if (m_PlayerId != GameCore::PlayerTypes::NO_PLAYER && m_eCivic != GameCore::CivicTypes::NO_CIVIC) {
        int total = 0;
        int current = 0;
        auto & players = GameCore::Context::Globals::GetPlayerManager();
        const auto & culture = players.GetPlayer(m_PlayerId).GetCulture();
        CivicTypesSet seen;
        std::function<void(GameCore::CivicTypes)> visit =
        // Linux XP2 RVA 0x2401600
        [&seen, &total, &culture, &current, &visit](GameCore::CivicTypes civic) {
            seen.insert(civic);
            ++total;
            if (culture.HasCivic(civic)) ++current;
            const auto * definition = GameCore::Definitions::GetCivicDefinitions().At(
                static_cast<unsigned int>(civic));
            if (!definition) return;
            const auto & prerequisites = definition->GetPrereqCivicCollection();
            auto it = prerequisites.begin();
            const auto end = prerequisites.end();
            for (; it != end; ++it) {
                const auto prerequisite = (*it)->GetPrereqCivicReference()->GetCollectionIndex();
                const auto prerequisiteCivic = static_cast<GameCore::CivicTypes>(prerequisite);
                if (seen.find(prerequisiteCivic) == seen.end()) visit(prerequisiteCivic);
            }
        };
        visit(m_eCivic);
        str.PushArgument(culture.EstimateTurnsTo(m_eCivic));
        str.NameArgument(str.GetArgumentCount(), "EstimatedTurns");
        str.PushArgument(current);
        str.NameArgument(str.GetArgumentCount(), "NumCompleted");
        str.PushArgument(total);
        str.NameArgument(str.GetArgumentCount(), "NumTotal");
    }
}

// Linux XP2 RVA 0x2380150
// Linux XP2 RVA 0x23801b0
PlayerHasCivic::~PlayerHasCivic() {
    m_OnCivicCompletedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23801d0
RequirementState PlayerHasCivic::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (const auto* player = view->GetPlayer()) {
            if (m_eCivic != GameCore::CivicTypes::NO_CIVIC &&
                player->GetCulture().HasCivic(m_eCivic))
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2380230
void PlayerHasCivic::OnCivicCompleted(const GameCore::Player::Instance* player, GameCore::CivicTypes eCivic) {
    if (m_eCivic == eCivic && m_PlayerId == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasCivic>> autoregPlayerHasCivic;

} // namespace
