#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Autoplay_Manager.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/src/GameCore/Lua/Utility/Events.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Platform/Functions.inl"

namespace GameCore::Game::Autoplay {

int Manager::m_iTurns = 0;
GameCore::PlayerTypes Manager::m_eLocalPlayerResumeAs =
    static_cast<GameCore::PlayerTypes>(-1);
GameCore::PlayerTypes Manager::m_eLocalObserveAs =
    static_cast<GameCore::PlayerTypes>(-1);
bool Manager::m_bActive = false;
bool Manager::m_bHasPendingStateChange = false;
bool Manager::m_bPendingState = false;
bool Manager::m_bDisableAssertsWhileActive = false;
bool Manager::m_bEndTurnSignaled = false;

// Linux XP2 RVA 0x2824790
void Manager::Initialize(GameCore::Game::Instance *) {
    m_iTurns = -1;
    m_eLocalPlayerResumeAs = static_cast<GameCore::PlayerTypes>(-1);
    m_bActive = false;
    m_bHasPendingStateChange = false;
    m_bPendingState = false;
    m_bEndTurnSignaled = false;

    Context::Globals::GetLogging()->SetLogFileName(
        0x210c6103u, L"Autoplay.log", 0, nullptr);
    Context::Globals::GetLogging()->SetTypeEnabled(0x210c6103u, true);
}

// Linux XP2 RVA 0x2824820
void Manager::SetTurns(int turns) {
    if (auto* log = Context::Globals::GetLogging()->GetLogFile(0x210c6103u))
        log->Message("Autoplay Turn Limit set to %i.", turns);
    m_iTurns = turns;
}

// Linux XP2 RVA 0x2824860
void Manager::SetReturnAsPlayer(GameCore::PlayerTypes player) {
    m_eLocalPlayerResumeAs = player;
}

// Linux XP2 RVA 0x2824870
void Manager::SetObserveAsPlayer(GameCore::PlayerTypes player) {
    m_eLocalObserveAs = player;
}

// Linux XP2 RVA 0x2824880
void Manager::SetActive(bool active) {
    if (active != m_bActive) {
        if (auto* log = Context::Globals::GetLogging()->GetLogFile(0x210c6103u)) {
            if (active)
                log->Message("Autoplay Active");
            else
                log->Message("Autoplay Inactive");
        }
        m_bHasPendingStateChange = true;
        m_bPendingState = active;
    }
}

// Linux XP2 RVA 0x2824910
void Manager::EndTurn() {
    if (m_bActive) {
        if (m_iTurns >= 0 && --m_iTurns <= 0) {
            if (auto* log = Context::Globals::GetLogging()->GetLogFile(0x210c6103u))
                log->Message("Autoplay Turn Limit Hit.  Deactivating.");
            SetActive(false);
            m_iTurns = 0;
        }
        bool stop = false;
        Lua::Utility::CallTestAny(
            Context::Globals::GetScriptSystem(), "AutoPlayEndTurn", nullptr, stop);
        if (stop) SetActive(false);
    }
    m_bEndTurnSignaled = true;
}

// Linux XP2 RVA 0x28249b0
void Manager::Update() {
    if (m_bEndTurnSignaled) {
        CheckStateChange();
    } else {
        const auto local_player = Game::GetInstance().GetLocalPlayer();
        if (Player::Manager::GetInstance().IsValid(local_player)) {
            if (Player::Manager::GetInstance().GetPlayer(local_player).IsTurnActive())
                CheckStateChange();
        } else if (m_bHasPendingStateChange && m_bPendingState) {
            CheckStateChange();
        }
    }
    m_bEndTurnSignaled = false;
}

// Linux XP2 RVA 0x2824a30
void Manager::CheckStateChange() {
    if (!m_bHasPendingStateChange) return;
    m_bHasPendingStateChange = false;
    const bool starting = m_bPendingState;
    if (starting == m_bActive) return;

    if (starting) {
        const auto local_player = Game::GetInstance().GetLocalPlayer();
        if (local_player != static_cast<GameCore::PlayerTypes>(-1)) {
            Player::Manager::GetInstance().SetAsAI(local_player);
        } else {
            for (const auto player : Player::Manager::GetInstance().GetAliveIDs()) {
                if (Player::Manager::GetInstance().IsHuman(player))
                    Player::Manager::GetInstance().SetAsAI(player);
            }
        }
        if (m_bDisableAssertsWhileActive) Platform::AssertEnable(false);
        Player::Manager::GetInstance().SetLocalPlayerAndObserver(
            static_cast<GameCore::PlayerTypes>(-1), m_eLocalObserveAs, true);
        Lua::Utility::SendLuaEvent(
            Context::Globals::GetScriptSystem(),
            GameCore::Interfaces::IScriptSystem1::EventTarget::UI,
            "AutoPlayStart", nullptr);
    } else {
        if (Player::Manager::GetInstance().IsAlive(m_eLocalPlayerResumeAs)) {
            Player::Manager::GetInstance().SetAsHuman(m_eLocalPlayerResumeAs);
            Player::Manager::GetInstance().SetLocalPlayerTo(m_eLocalPlayerResumeAs);
        } else if (Player::Manager::GetInstance().GetLocalObserver() ==
                   static_cast<GameCore::PlayerTypes>(-1)) {
            // XP2 reads the configured observer before GetInstance(), then may read it again.
            auto& observer = m_eLocalObserveAs;
            auto& players = Player::Manager::GetInstance();
            if (observer == static_cast<GameCore::PlayerTypes>(-1))
                players.SetLocalObserverTo(static_cast<GameCore::PlayerTypes>(1000));
            else
                players.SetLocalObserverTo(observer);
        }
        if (m_bDisableAssertsWhileActive) Platform::AssertEnable(true);
        Lua::Utility::SendLuaEvent(
            Context::Globals::GetScriptSystem(),
            GameCore::Interfaces::IScriptSystem1::EventTarget::UI,
            "AutoPlayEnd", nullptr);
    }

    m_bActive = m_bPendingState;
    if (m_bActive && m_iTurns == 0) {
        m_bHasPendingStateChange = true;
        m_bPendingState = false;
    }
}

// Linux XP2 RVA 0x2824c20
void Manager::OnPostGameInitialize(bool) {
    CheckStateChange();
}

} // namespace GameCore::Game::Autoplay

namespace GameCore::Game::Autoplay {

// Linux XP2 RVA 0x28248f0
void Manager::SetDisableAssertsForAutoplay(bool bState) {
    if (m_bActive) return;
    m_bDisableAssertsWhileActive = bState;
}

} // namespace GameCore::Game::Autoplay

namespace GameCore::Game::Autoplay {

void Manager::Uninitialize() {}

} // namespace GameCore::Game::Autoplay

namespace GameCore::Game::Autoplay {

// Linux XP2 RVA 0x2ca07d0
GameCore::PlayerTypes Manager::GetObserveAsPlayer() {
    return m_eLocalObserveAs;
}

// Linux XP2 RVA 0x2ca07c0
GameCore::PlayerTypes Manager::GetReturnAsPlayer() {
    return m_eLocalPlayerResumeAs;
}

// Linux XP2 RVA 0x2ca07b0
int Manager::GetTurns() {
    return m_iTurns;
}

} // namespace GameCore::Game::Autoplay
