#pragma once
#include "GameCore/Game/Economic/Manager.hpp"
#include "FAutoVariableAccess.inl"
#include "String/Base.inl"
#include "c6elems.hpp"
#include "GameCore/Game/GrievanceLogItem.hpp"
#include "GameCore/Player/CityResource.hpp"
#include "GameCore/Unit/Sight/PlotEntry.hpp"
#include "GameCore/Definition/ImprovementHash.inl"
#include "GameCore/Game/Signals.inl"
#include "GameCore/Definition/GreatWorkIndex.inl"
#include "GameCore/Map/Plot/Instance.inl"
#include "GameCore/Definition/Improvement.inl"
#include "GameCore/Definition/Improvement_ValidResource.inl"
#include "GameCore/Definition/Resource.inl"
#include "GameCore/Definition/GreatWork.inl"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Player/Instance.inl"
#include "RecycledIDContainer.inl"
#include "GameCore/Definition/GreatWork_ImprovementType.inl"
#include "GameCore/Definition/Improvement_MODE.inl"
#include "GameCore/Game/EconomicParameters.inl"
#include "GameCore/Game/Economic/PlayerCorporation.hpp"
#include "GameCore/Game/Economic/PlayerIndustry.hpp"
#include "FAutoVariableAccess.inl"
#include "FAutoVariableConstructor.inl"
#include "FAutoVariableDestructor.inl"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/CityHexspace.hpp"
#include "Data/TypedVariantVectorMap.hpp"
#include "GameCore/Definition/TechnologyCollection.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/ResourceMonopolySummary.hpp"
#include "GameCore/Game/IInstance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/ImprovementInitializationParameters.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "FAutoArchiveClassContainer.inl"
#include "GameCore/Context/Globals.hpp"
#include "FixedPointT.inl"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_MODE.hpp"
#include "GameCore/Definition/Improvement_ValidResource.hpp"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definition/GreatWork_ImprovementType.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/HashID.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Signals.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Types/Functions.inl"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "GameCore/Reporting/Functions.hpp"
#include "GameCore/Map/CityPlots.hpp"
#include "GameCore/Map/Functions.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/Message/Functions.inl"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Resources.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/GreatWorkCollection.hpp"
#include "GameCore/Definition/GreatWork_ImprovementTypeCollection.hpp"
#include "GameCore/Definition/Utility.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Reporting/Event/Functions.hpp"
#include "GameCore/Reporting/Event/Type.inl"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Utilities/WeightedVector.inl"
#include "AutoVariable/Functions.hpp"
#include "Localization/Functions.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "String/BasicT.hpp"
#include "GameCore/Context/Logging.inl"
#include "Types/Vector.inl"
#include "fastdelegate/MakeDelegate.inl"
namespace GameCore::Game::Economic {
inline const GameCore::Game::Economic::Manager & Manager::Get() {
    return *static_cast<const Manager*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}
}
namespace GameCore::Game::Economic {
inline bool Manager::IsActive() const {
    return Capabilities::Manager::Get().HasCapability(0x10c40410u);
}
}
namespace GameCore::Game::Economic {
inline void Manager::UnsubscribeFromSignals() {
    m_kOnImprovementConstructedHandle.Unsubscribe();
    m_kOnImprovementPillagedHandle.Unsubscribe();
    m_kOnImprovementRepairedHandle.Unsubscribe();
    m_kOnImprovementDestroyedHandle.Unsubscribe();
    m_kOnImprovementDestroyedByUnitHandle.Unsubscribe();
    m_kOnTechResearchedHandle.Unsubscribe();
    m_kOnCityTransferredHandle.Unsubscribe();
    m_kOnResourceVisibilityChanged.Unsubscribe();
}
}
namespace GameCore::Game::Economic {
inline void Manager::OnResourceVisibilityChanged(GameCore::Player::Instance * player,
                                          GameCore::ResourceTypes resource) {
    if (player && resource != GameCore::ResourceTypes::NO_RESOURCE) RecalculateValues();
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetNumControlledResources(GameCore::PlayerTypes player,
                                       GameCore::ResourceTypes resource) const {
    return m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)]
        [static_cast<unsigned int>(resource)];
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetNumResourceType(GameCore::ResourceTypes resource) const {
    return m_aMapResources.get()[static_cast<unsigned int>(resource)];
}
}
namespace GameCore::Game::Economic {
inline void Manager::GetMapResources(eastl::vector<int, eastl::allocator> & buffer) const {
    for (int i = 0; i < m_iNumResources; ++i) {
        int resource = m_aMapResources.get()[static_cast<unsigned int>(i)];
        buffer.push_back(std::move(resource));
    }
}
}
namespace GameCore::Game::Economic {
inline void Manager::GetResourceMonopolies(
    eastl::vector<ResourceMonopolySummary, eastl::allocator> & buffer) const {
    for (unsigned int i = 0; i < m_aResourceMonopolies.get().size(); ++i)
        buffer.push_back(m_aResourceMonopolies.get()[i]);
}
}
namespace GameCore::Game::Economic {
inline void Manager::GetPlayerIndustries(PlayerIndustryArray & buffer) const {
    buffer.clear();
    for (const PlayerIndustry & source : m_aPlayerIndustries.get()) {
        const GameCore::PlayerTypes player = source.m_ePlayer;
        const GameCore::ResourceTypes resource = source.m_eResource;
        unsigned char disabled = *reinterpret_cast<const unsigned char *>(&source.m_bDisabled);
        PlayerIndustry industry;
        industry.m_ePlayer = player;
        industry.m_eResource = resource;
        disabled &= 1;
        *reinterpret_cast<unsigned char *>(&industry.m_bDisabled) = disabled;
        buffer.push_back(industry);
    }
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetNumIndustries(GameCore::PlayerTypes player, bool activeOnly) const {
    int count = 0;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player) ++count;
    return count;
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetNumCorporations(GameCore::PlayerTypes player, bool activeOnly) const {
    int count = 0;
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player) ++count;
    return count;
}
}
namespace GameCore::Game::Economic {
inline GameCore::PlayerTypes Manager::GetCorporationPlayer(GameCore::ResourceTypes resource) {
    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_eResource == resource) player = corporation.m_ePlayer;
    return player;
}
}
namespace GameCore::Game::Economic {
inline bool Manager::HasIndustryOf(GameCore::PlayerTypes player, GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player && industry.m_eResource == resource) return true;
    return false;
}
}
namespace GameCore::Game::Economic {
inline void Manager::SetCorporationName(GameCore::PlayerTypes player,
                                 GameCore::ResourceTypes resource,
                                 ::String::BasicU8 name) {
    for (PlayerCorporation & corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer != player || corporation.m_eResource != resource) continue;
        corporation.m_sName = name;
        Reporting::Event::Send(Reporting::Event::Type(0xd924d25eu), corporation.m_kLocation,
                               static_cast<int>(player), static_cast<int>(resource));
        return;
    }
}
}
namespace GameCore::Game::Economic {
inline bool Manager::IsAllowedToUse(GameCore::PlayerTypes player) const {
    if (!IsActive()) return false;
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer()) {
        if (!Player::Manager::Get().IsHuman(player)) return true;
        const GameCore::AllowanceTypes allowance =
            Capabilities::Manager::Get().GetAllowance(player, 0x10c40410u);
        return allowance == GameCore::AllowanceTypes::Full ||
               allowance == GameCore::AllowanceTypes::View;
    }
    const GameCore::PlayerTypes local = Game::GetInstance().GetLocalPlayer();
    if (local == GameCore::PlayerTypes::NO_PLAYER) return true;
    return Capabilities::Manager::Get().GetAllowance(local, 0x10c40410u) ==
        GameCore::AllowanceTypes::Full;
}
}
namespace GameCore::Game::Economic {
inline void Manager::OnImprovementPillaged(GameCore::Map::Plot::Instance * plot,
                                    GameCore::ImprovementTypes improvementType) {
    RecalculateValues();
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (!plot || !improvement) return;
    const GameCore::PlayerTypes player = plot->GetOwner();
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode) return;
    if (mode->IsIndustry()) DeactivateIndustry(player, plot->GetLocation());
    else if (mode->IsCorporation()) DeactivateCorporation(player, plot->GetLocation());
}
}
namespace GameCore::Game::Economic {
inline void Manager::OnImprovementRepaired(GameCore::Map::Plot::Instance * plot,
                                    GameCore::ImprovementTypes improvementType) {
    RecalculateValues();
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (!plot || !improvement) return;
    const GameCore::PlayerTypes player = plot->GetOwner();
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode) return;
    if (mode->IsIndustry()) ReactivateIndustry(player, plot->GetLocation());
    else if (mode->IsCorporation()) ReactivateCorporation(player, plot->GetLocation());
}
}
namespace GameCore::Game::Economic {
inline void Manager::OnImprovementDestroyed(GameCore::Map::Plot::Instance * plot,
                                     GameCore::PlayerTypes,
                                     GameCore::ImprovementTypes improvementType, bool) {
    RecalculateValues();
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (!plot || !improvement) return;
    const GameCore::PlayerTypes player = plot->GetOwner();
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    (void)resource;
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode) return;
    if (mode->IsIndustry()) RemoveIndustry(player, plot->GetLocation());
    else if (mode->IsCorporation()) RemoveCorporation(player, plot->GetLocation());
}
}
namespace GameCore::Game::Economic {
inline void Manager::EstablishIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource != GameCore::ResourceTypes::NO_RESOURCE) {
        PlayerIndustry industry;
        industry.m_ePlayer = player;
        industry.m_eResource = resource;
        industry.m_bDisabled = false;
        m_aPlayerIndustries.edit().push_back(industry);
    }
    HandleLogging(::String::Basic("Industry Established"), resource, 2, player);
}
}
namespace GameCore::Game::Economic {
inline void Manager::DeactivateIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerIndustry & industry : m_aPlayerIndustries.edit())
        if (industry.m_ePlayer == player && industry.m_eResource == resource)
            return;
}
}
namespace GameCore::Game::Economic {
inline void Manager::DeactivateCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerCorporation corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
            corporation.m_bDisabled = true;
            return;
        }
    }
}
}
namespace GameCore::Game::Economic {
inline void Manager::ReactivateIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerIndustry & industry : m_aPlayerIndustries.edit())
        if (industry.m_ePlayer == player && industry.m_eResource == resource)
            return;
}
}
namespace GameCore::Game::Economic {
inline void Manager::ReactivateCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::ImprovementTypes improvement = plot->GetImprovementType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE ||
        improvement == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    for (PlayerCorporation corporation : m_aPlayerCorporations.edit()) {
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) {
            corporation.m_bDisabled = false;
            return;
        }
    }
}
}
namespace GameCore::Game::Economic {
inline void Manager::RemoveIndustry(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    for (auto iterator = m_aPlayerIndustries.edit().begin();
         iterator != m_aPlayerIndustries.edit().end(); ++iterator) {
        if (iterator->m_ePlayer == player && iterator->m_eResource == resource) {
            m_aPlayerIndustries.edit().erase(iterator);
            return;
        }
    }
}
}
