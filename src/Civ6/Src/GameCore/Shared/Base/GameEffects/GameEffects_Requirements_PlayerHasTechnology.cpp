#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerHasTechnology.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include <cstdint>

#include <functional>

#include <memory>

#include <type_traits>

struct TechTypesHash {
    // XP2 declaration 0x252b1b0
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

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/XP1/GameEffects/GameEffects_Requirements_PlayerDistrictThreshold.h"

#include "Civ6/Src/GameCore/Shared/Base/GameEffects/GameEffects_Requirements_PlayerTypeMatches.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_Interfaces_Objects.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

struct TechTypesHash;

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

using TechTypesSet = std::MSVC2012::unordered_set<GameCore::TechTypes, TechTypesHash, std::equal_to<GameCore::TechTypes>, std::allocator<GameCore::TechTypes> >;

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Utilities.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Registry.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Factories_SimpleRequirementFactory.h"

// Linux XP2 RVA 0x252b1b0
template<class T>
typename std::underlying_type<T>::type TechTypesHash::operator()(T value) const {
    return static_cast<typename std::underlying_type<T>::type>(value);
}

template int TechTypesHash::operator()(GameCore::TechTypes) const;

namespace GameEffects::Requirements {

// Linux XP2 RVA 0x2385370
const char * PlayerHasTechnology::GetTypeName() { return "REQUIREMENT_PLAYER_HAS_TECHNOLOGY"; }

// Linux XP2 RVA 0x2385380
void PlayerHasTechnology::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2385390
bool PlayerHasTechnology::OnInitialize(const GameEffects::RequirementParameters & parameters) {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (!view) return false;
    if (!view->GetPlayer()) return false;
    m_PlayerId = view->GetPlayer()->GetID();

    const GameEffects::ArgumentProcessor args(parameters);
    m_Technology = GameCore::TechTypes(args.GetDefinitionIndex(
        "TechnologyType", GameCore::Definitions::GetTechnologyDefinitions(), UINT32_MAX));

    if (m_PlayerId != GameCore::PlayerTypes::NO_PLAYER &&
        m_Technology != GameCore::TechTypes::NO_TECH) {
        auto& signals = parameters.GameEffects.GetSignals();
        m_OnTechnologyResearchedEventHandle = signals.OnTechnologyResearched.Subscribe(
            // Linux XP2 RVA 0x2403bf0
            [this](GameCore::Player::Instance* player, GameCore::TechTypes tech) {
                OnTechnologyResearched(player, tech);
            });
    }
    return true;
}

// Linux XP2 RVA 0x2385500
bool PlayerHasTechnology::GetProgress(int & current, int & total) const {
    if (m_PlayerId == GameCore::PlayerTypes::NO_PLAYER ||
        m_Technology == GameCore::TechTypes::NO_TECH) return false;

    total = 0;
    current = 0;
    auto& players = GameCore::Context::Globals::GetPlayerManager();
    const auto& techs = players.GetPlayer(m_PlayerId).GetTechs();
    TechTypesSet visited;
    std::function<void(GameCore::TechTypes)> visitTech =
        // Linux XP2 RVA 0x2403cf0
        [&visited, &total, &techs, &current, &visitTech](GameCore::TechTypes tech) {
            visited.insert(tech);
            total += techs.GetResearchCost(tech);
            current += techs.GetResearchProgress(tech).AsInt();

            const auto* definition = GameCore::Definitions::GetTechnologyDefinitions().At(
                static_cast<uint32_t>(tech));
            if (!definition) return;

            for (const auto* prerequisite : definition->GetPrereqTechCollection()) {
                const auto prerequisiteTech = GameCore::TechTypes(
                    prerequisite->GetPrereqTechReference()->GetCollectionIndex());
                if (visited.find(prerequisiteTech) == visited.end()) visitTech(prerequisiteTech);
            }
        };
    visitTech(m_Technology);
    return true;
}

// Linux XP2 RVA 0x2385670
void PlayerHasTechnology::PushTextArguments(LocalizedString& str) const {
    if (m_PlayerId != GameCore::PlayerTypes::NO_PLAYER && m_Technology != GameCore::TechTypes::NO_TECH) {
        int total = 0;
        int current = 0;
        auto& players = GameCore::Context::Globals::GetPlayerManager();
        const auto& techs = players.GetPlayer(m_PlayerId).GetTechs();
        TechTypesSet visited;
        std::function<void(GameCore::TechTypes)> visitTech =
            // Linux XP2 RVA 0x2403ee0
            [&visited, &total, &techs, &current, &visitTech](GameCore::TechTypes tech) {
            visited.insert(tech);
            ++total;
            if (techs.HasTech(tech)) ++current;

            const auto* definition = GameCore::Definitions::GetTechnologyDefinitions().At(
                static_cast<uint32_t>(tech));
            if (!definition) return;

            for (const auto* prerequisite : definition->GetPrereqTechCollection()) {
                const auto prerequisiteTech = GameCore::TechTypes(
                    prerequisite->GetPrereqTechReference()->GetCollectionIndex());
                if (visited.find(prerequisiteTech) == visited.end()) visitTech(prerequisiteTech);
            }
        };
        visitTech(m_Technology);
        str.PushArgument(techs.EstimateTurnsTo(m_Technology));
        str.NameArgument(str.GetArgumentCount(), "EstimatedTurns");
        str.PushArgument(current);
        str.NameArgument(str.GetArgumentCount(), "NumCompleted");
        str.PushArgument(total);
        str.NameArgument(str.GetArgumentCount(), "NumTotal");
    }
}

// Linux XP2 RVA 0x2385850
// Linux XP2 RVA 0x23858b0
PlayerHasTechnology::~PlayerHasTechnology() {
    m_OnTechnologyResearchedEventHandle.Unsubscribe();
}

// Linux XP2 RVA 0x23858d0
RequirementState PlayerHasTechnology::Test() {
    const auto* view = GetSubject()->QueryInterface<IPlayerInterface>();
    if (view) {
        if (const auto* player = view->GetPlayer()) {
            if (m_Technology != GameCore::TechTypes::NO_TECH &&
                player->GetTechs().HasTech(m_Technology))
                return RequirementState::AlwaysMet;
        }
    }
    return RequirementState::NotMet;
}

// Linux XP2 RVA 0x2385930
void PlayerHasTechnology::OnTechnologyResearched(const GameCore::Player::Instance* player, GameCore::TechTypes tech) {
    if (m_Technology == tech && m_PlayerId == player->GetID()) Invalidate();
}

} // namespace GameEffects::Requirements

namespace {

GameEffects::AutoRegister<GameEffects::IRequirementFactory, GameEffects::Factories::RequirementFactory<GameEffects::Requirements::PlayerHasTechnology>> autoregPlayerHasTechnology;

} // namespace
