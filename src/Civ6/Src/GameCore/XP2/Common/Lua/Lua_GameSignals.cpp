#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Lua/Lua_GameSignals.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Reconstruction/auto/GameCore/Types/Functions.inl"

#include <utility>

GameCore::Message::Handle g_OnGameTurnStarted;
GameCore::Message::Handle g_OnGameTurnEnded;
GameCore::Message::Handle g_OnPlayerTurnActivated;
GameCore::Message::Handle g_OnPlayerTurnStartComplete;
GameCore::Message::Handle g_OnCityAddedToMap;
GameCore::Message::Handle g_OnCityConquered;
GameCore::Message::Handle g_OnGreatPersonActivated;
GameCore::Message::Handle g_OnPillage;
GameCore::Message::Handle g_OnCityPopulationChanged;
GameCore::Message::Handle g_OnNewMajorityReligion;
GameCore::Message::Handle g_OnFaithEarned;
GameCore::Message::Handle g_OnUnitCreated;
GameCore::Message::Handle g_OnUnitInitialized;
GameCore::Message::Handle g_OnUnitRetreated;
GameCore::Message::Handle g_OnDistrictConstructed;
GameCore::Message::Handle g_OnTechResearched;
GameCore::Message::Handle g_OnCivicCulturevated;
GameCore::Message::Handle g_OnPlayerGaveInfluenceToken;
GameCore::Message::Handle g_OnBuildingPillageChanged;
GameCore::Message::Handle g_OnBuildingConstructed;
GameCore::Message::Handle g_OnPolicyEnacted;
GameCore::Message::Handle g_OnPolicyRetracted;
GameCore::Message::Handle g_OnPolicyObsoleted;
GameCore::Message::Handle g_OnPlotPropertyChanged;
GameCore::Message::Handle g_OnNuclearWeaponDetonated;
GameCore::Message::Handle g_OnWMDCountChanged;
GameCore::Message::Handle g_OnUnitMoved;
GameCore::Message::Handle g_OnUnitTriggerGoodyHut;
GameCore::Message::Handle g_PostUnitPromotionEarned;
GameCore::Message::Handle g_OnCombatOccurred;
GameCore::Message::Handle g_OnTradeRoutePlundered;
GameCore::Message::Handle g_OnImprovementPillaged;
GameCore::Message::Handle g_OnPlayerTurnEnded;

namespace GameCore::Lua {
namespace {

} // namespace

// Linux XP2 RVA 0x2c9b320
void GameSignals::Subscribe() {
    Game::Instance* game = Context::Globals::GetGame();
    if (!game) return;
    Game::Signals& signals = game->GetSignals();

    // Linux XP2 RVA 0x2c9c5b0
    g_OnGameTurnStarted = signals.OnGameTurnStarted.Subscribe([](unsigned int turn) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(turn));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnGameTurnStarted", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9c6c0
    g_OnGameTurnEnded = signals.OnGameTurnEnded.Subscribe([](unsigned int turn) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(turn));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnGameTurnEnded", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9c7d0
    g_OnPlayerTurnActivated = signals.OnPlayerTurnStarted.Subscribe([](Player::Instance* player) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "PlayerTurnStarted", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9c8f0
    g_OnPlayerTurnStartComplete = signals.OnPlayerTurnInitializationComplete.Subscribe([](Player::Instance* player) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "PlayerTurnStartComplete", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9ca10
    g_OnCityAddedToMap = signals.OnCityBuilt.Subscribe([](City::Instance* city, bool) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(city->GetOwner()));
                    pushedArgs.Push(static_cast<int>(city->GetID()));
                    pushedArgs.Push(city->GetX());
                    pushedArgs.Push(city->GetY());
        bool dummy = false;
        Utility::CallHook(scriptSystem, "CityBuilt", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9cb70
    g_OnCityConquered = signals.OnCityConquered.Subscribe([](PlayerTypes previous, const City::Instance* city) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(city->GetOwner()));
                    pushedArgs.Push(static_cast<int>(previous));
                    pushedArgs.Push(static_cast<int>(city->GetID()));
                    pushedArgs.Push(city->GetX());
                    pushedArgs.Push(city->GetY());
        bool dummy = false;
        Utility::CallHook(scriptSystem, "CityConquered", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9cce0
    g_OnGreatPersonActivated = signals.OnGreatPersonActivated.Subscribe([](Unit::Instance* unit, GreatPersonIndividualTypes individual) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(unit->GetOwner()));
                    pushedArgs.Push(static_cast<int>(unit->GetID()));
                    pushedArgs.Push(static_cast<int>(individual));
                    pushedArgs.Push(static_cast<int>(unit->GetGreatPerson().GetClass()));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnGreatPersonActivated", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9ce60
    g_OnPillage = signals.OnPillage.Subscribe([](const Unit::Instance* unit, ImprovementTypes improvement, BuildingTypes building, DistrictTypes district, int amount) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(unit->GetOwner()));
                    pushedArgs.Push(static_cast<int>(unit->GetID()));
                    pushedArgs.Push(static_cast<int>(improvement));
                    pushedArgs.Push(static_cast<int>(building));
                    pushedArgs.Push(static_cast<int>(district));
                    pushedArgs.Push(amount);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnPillage", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9cfe0
    g_OnCityPopulationChanged = signals.OnCityPopulationChanged.Subscribe([](const City::Instance* city, int population) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(city->GetOwner()));
                    pushedArgs.Push(static_cast<int>(city->GetID()));
                    pushedArgs.Push(population);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnCityPopulationChanged", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9d130
    g_OnNewMajorityReligion = signals.OnNewMajorityReligion.Subscribe([](PlayerTypes player, ReligionTypes religion) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player));
                    pushedArgs.Push(static_cast<int>(religion));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnNewMajorityReligion", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9d270
    g_OnFaithEarned = signals.OnFaithEarned.Subscribe([](PlayerTypes player, FixedPointT<8> faith) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player));
                    pushedArgs.Push(faith.AsInt());
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnFaithEarned", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9d3a0
    g_OnUnitCreated = signals.OnUnitCreated.Subscribe([](Unit::Instance* unit, const City::Instance* city) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(unit->GetOwner()));
                    pushedArgs.Push(static_cast<int>(unit->GetID()));
                    if (city) {
                        pushedArgs.Push(static_cast<int>(city->GetOwner()));
                        pushedArgs.Push(static_cast<int>(city->GetID()));
                    }
        bool dummy = false;
        Utility::CallHook(scriptSystem, "UnitCreated", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9d510
    g_OnUnitInitialized = signals.OnUnitInitialized.Subscribe([](Unit::Instance* unit, const City::Instance* city) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(unit->GetOwner()));
                    pushedArgs.Push(static_cast<int>(unit->GetID()));
                    if (city) {
                        pushedArgs.Push(static_cast<int>(city->GetOwner()));
                        pushedArgs.Push(static_cast<int>(city->GetID()));
                    }
        bool dummy = false;
        Utility::CallHook(scriptSystem, "UnitInitialized", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9d680
    g_OnUnitRetreated = signals.OnUnitRetreated.Subscribe([](const Unit::Instance* unit) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(unit->GetOwner()));
                    pushedArgs.Push(static_cast<int>(unit->GetID()));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnUnitRetreated", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9d7c0
    g_OnDistrictConstructed = signals.OnDistrictConstructed.Subscribe([](const District::Instance* district, bool notify) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(district->GetOwner()));
                    pushedArgs.Push(static_cast<int>(district->GetType()));
                    pushedArgs.Push(district->GetX());
                    pushedArgs.Push(district->GetY());
                    pushedArgs.Push(notify);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnDistrictConstructed", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9d940
    g_OnTechResearched = signals.OnTechnologyResearched.Subscribe([](const Player::Instance* player, TechTypes tech) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
                    pushedArgs.Push(static_cast<int>(tech));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnTechnologyResearched", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9da70
    g_OnCivicCulturevated = signals.OnCivicCulturevated.Subscribe([](const Player::Instance* player, CivicTypes civic) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
                    pushedArgs.Push(static_cast<int>(civic));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnCivicCulturevated", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9dbb0
    g_OnPlayerGaveInfluenceToken = signals.OnPlayerGaveInfluenceToken.Subscribe([](Player::Instance* giver, Player::Instance* recipient, int amount, PlayerTypes previous, bool flag) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(giver->GetID()));
                    pushedArgs.Push(static_cast<int>(recipient->GetID()));
                    pushedArgs.Push(amount);
                    pushedArgs.Push(static_cast<int>(previous));
                    pushedArgs.Push(flag);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnPlayerGaveInfluenceToken", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9dd20
    g_OnBuildingPillageChanged = signals.OnBuildingPillageChanged.Subscribe([](const City::Instance* city, BuildingTypes building, bool pillaged) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(city->GetOwner()));
                    pushedArgs.Push(static_cast<int>(city->GetID()));
                    pushedArgs.Push(static_cast<int>(building));
                    pushedArgs.Push(pillaged);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "BuildingPillageStateChanged", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9de80
    g_OnBuildingConstructed = signals.OnBuildingConstructed.Subscribe([](City::Instance* city, BuildingTypes building, int plot, bool notify) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(city->GetOwner()));
                    pushedArgs.Push(static_cast<int>(city->GetID()));
                    pushedArgs.Push(static_cast<int>(building));
                    pushedArgs.Push(plot);
                    pushedArgs.Push(notify);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "BuildingConstructed", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9dff0
    g_OnPolicyEnacted = signals.OnPolicyEnacted.Subscribe([](Player::Instance* player, PolicyTypes policy) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
                    pushedArgs.Push(static_cast<int>(policy));
                    pushedArgs.Push(true);
                    pushedArgs.Push(false);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "PolicyChanged", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9e140
    g_OnPolicyRetracted = signals.OnPolicyRetracted.Subscribe([](Player::Instance* player, PolicyTypes policy) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
                    pushedArgs.Push(static_cast<int>(policy));
                    pushedArgs.Push(false);
                    pushedArgs.Push(false);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "PolicyChanged", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9e290
    g_OnPolicyObsoleted = signals.OnPolicyObsoleted.Subscribe([](Player::Instance* player, PolicyTypes policy) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
                    pushedArgs.Push(static_cast<int>(policy));
                    pushedArgs.Push(false);
                    pushedArgs.Push(true);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "PolicyChanged", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9e410
    g_OnPlotPropertyChanged = signals.OnPlotPropertyChanged.Subscribe([](PlotCoord plot, unsigned int key, int change) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(plot.x);
                    pushedArgs.Push(plot.y);
                    pushedArgs.Push(static_cast<int>(key));
                    pushedArgs.Push(change);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "PlotPropertyChanged", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9e550
    g_OnNuclearWeaponDetonated = signals.OnNuclearWeaponDetonated.Subscribe([](const Player::Instance* player, const PlotCoord& location, WMDTypes type) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
                    pushedArgs.Push(location.x);
                    pushedArgs.Push(location.y);
                    pushedArgs.Push(static_cast<int>(type));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnNuclearWeaponDetonated", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9e6a0
    g_OnWMDCountChanged = signals.OnWMDCountChanged.Subscribe([](const Player::Instance* player, int first, int second) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
                    pushedArgs.Push(first);
                    pushedArgs.Push(second);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnWMDCountChanged", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9e7e0
    g_OnUnitMoved = signals.OnUnitMoved.Subscribe([](const Unit::Instance* unit, const PlotCoord& from, const PlotCoord& to) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(unit->GetOwner()));
                    pushedArgs.Push(static_cast<int>(unit->GetID()));
                    pushedArgs.Push(from.x);
                    pushedArgs.Push(from.y);
                    pushedArgs.Push(to.x);
                    pushedArgs.Push(to.y);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnUnitMoved", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9e950
    g_OnUnitTriggerGoodyHut = signals.OnUnitTriggerGoodyHut.Subscribe([](const Unit::Instance* unit, GoodyHutTypes hut) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(unit->GetOwner()));
                    pushedArgs.Push(static_cast<int>(unit->GetID()));
                    pushedArgs.Push(static_cast<int>(hut));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "UnitTriggerGoodyHut", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9eaa0
    g_PostUnitPromotionEarned = signals.PostUnitPromotionEarned.Subscribe([](const Unit::Instance* unit, UnitPromotionTypes promotion) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(unit->GetOwner()));
                    pushedArgs.Push(static_cast<int>(unit->GetID()));
                    pushedArgs.Push(static_cast<int>(promotion));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "PostUnitPromotionEarned", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9ebf0
    g_OnCombatOccurred = signals.OnCombatOccurred.Subscribe([](const Combat::Results& results) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        GameCore::PlayerTypes attackerID = static_cast<GameCore::PlayerTypes>(-1);
        int attackerUnitID = -1;
        int defenderUnitID = -1;
        GameCore::PlayerTypes defenderID = static_cast<GameCore::PlayerTypes>(-1);
        const Unit::Instance* attackingUnit = results.GetUnit(Combat::MEMBER_ATTACKER);
        if (attackingUnit) {
            attackerID = attackingUnit->GetOwner();
            attackerUnitID = attackingUnit->GetID();
        }
        const Unit::Instance* defendingUnit = results.GetUnit(Combat::MEMBER_DEFENDER);
        if (defendingUnit) {
            defenderID = defendingUnit->GetOwner();
            defenderUnitID = defendingUnit->GetID();
        }
        args->Push(static_cast<int>(attackerID));
        args->Push(attackerUnitID);
        args->Push(static_cast<int>(defenderID));
        args->Push(defenderUnitID);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnCombatOccurred", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9edd0
    g_OnTradeRoutePlundered = signals.TradeRoutePlundered.Subscribe([](const Unit::Instance* first, const Unit::Instance* second, PlotCoord location) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(first->GetOwner()));
                    pushedArgs.Push(static_cast<int>(first->GetID()));
                    pushedArgs.Push(static_cast<int>(second->GetOwner()));
                    pushedArgs.Push(static_cast<int>(second->GetID()));
                    pushedArgs.Push(location.x);
                    pushedArgs.Push(location.y);
        bool dummy = false;
        Utility::CallHook(scriptSystem, "TradeRoutePlundered", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9ef50
    g_OnImprovementPillaged = signals.OnImprovementPillaged.Subscribe([](const Map::Plot::Instance* plot, ImprovementTypes type) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        int plotIndex = -1;
        if (plot) {
            plotIndex = plot->GetIndex();
        }
        args->Push(plotIndex);
        args->Push(static_cast<int>(type));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnImprovementPillaged", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
    // Linux XP2 RVA 0x2c9f080
    g_OnPlayerTurnEnded = signals.OnPlayerTurnEnded.Subscribe([](const Player::Instance* player) {
                auto* scriptSystem = Context::Globals::GetScriptSystem();
        auto* args = scriptSystem->CreateArgs();
        auto& pushedArgs = *args;
                    pushedArgs.Push(static_cast<int>(player->GetID()));
        bool dummy = false;
        Utility::CallHook(scriptSystem, "OnPlayerTurnEnded", args, dummy);
        scriptSystem->DestroyArgs(args);
    });
}

// Linux XP2 RVA 0x2c9c370
void GameSignals::Unsubscribe() {
    g_OnGameTurnStarted.Unsubscribe();
    g_OnGameTurnEnded.Unsubscribe();
    g_OnPlayerTurnActivated.Unsubscribe();
    g_OnPlayerTurnStartComplete.Unsubscribe();
    g_OnCityAddedToMap.Unsubscribe();
    g_OnCityConquered.Unsubscribe();
    g_OnGreatPersonActivated.Unsubscribe();
    g_OnPillage.Unsubscribe();
    g_OnCityPopulationChanged.Unsubscribe();
    g_OnNewMajorityReligion.Unsubscribe();
    g_OnFaithEarned.Unsubscribe();
    g_OnUnitCreated.Unsubscribe();
    g_OnUnitInitialized.Unsubscribe();
    g_OnUnitRetreated.Unsubscribe();
    g_OnDistrictConstructed.Unsubscribe();
    g_OnCivicCulturevated.Unsubscribe();
    g_OnTechResearched.Unsubscribe();
    g_OnPlayerGaveInfluenceToken.Unsubscribe();
    g_OnBuildingPillageChanged.Unsubscribe();
    g_OnBuildingConstructed.Unsubscribe();
    g_OnPolicyEnacted.Unsubscribe();
    g_OnPolicyRetracted.Unsubscribe();
    g_OnPolicyObsoleted.Unsubscribe();
    g_OnPlotPropertyChanged.Unsubscribe();
    g_OnNuclearWeaponDetonated.Unsubscribe();
    g_OnWMDCountChanged.Unsubscribe();
    g_OnUnitMoved.Unsubscribe();
    g_OnUnitTriggerGoodyHut.Unsubscribe();
    g_PostUnitPromotionEarned.Unsubscribe();
    g_OnCombatOccurred.Unsubscribe();
    g_OnTradeRoutePlundered.Unsubscribe();
    g_OnImprovementPillaged.Unsubscribe();
    g_OnPlayerTurnEnded.Unsubscribe();
}

} // namespace GameCore::Lua
