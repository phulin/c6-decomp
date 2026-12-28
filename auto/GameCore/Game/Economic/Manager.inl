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
namespace GameCore::Game::Economic {
inline void Manager::RecalculateValues() {
    if (!IsActive()) return;
    CalculatePlayerControlledResources();
    CalculateResourceMonopolies();
}
}
namespace GameCore::Game::Economic {
inline bool Manager::HasResourceMonopoly(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    const eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator> & controlled =
        m_aPlayerControlledResources.get();
    const unsigned int playerIndex = static_cast<unsigned int>(player);
    if (playerIndex >= controlled.size()) return false;
    const eastl::vector<int, eastl::allocator> & resources = controlled[playerIndex];
    for (unsigned int i = 0; i < resources.size(); ++i) {
        if (i >= m_aMapResources.get().size()) continue;
        const FixedPointT<8> worldAmount(m_aMapResources.get()[i]);
        if (!(worldAmount > FixedPointT<8>(0))) continue;
        int requiredAmount = 1;
        if (worldAmount > FixedPointT<8>(1)) {
            const float requiredPercent = static_cast<float>(
                Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE()) * 0.01f;
            requiredAmount = (worldAmount * FixedPointT<8>(requiredPercent)).AsInt();
        }
        if (resources[i] >= requiredAmount) return true;
    }
    return false;
}
}
namespace GameCore::Game::Economic {
inline bool Manager::HasResourceMonopolyOf(GameCore::PlayerTypes player,
                                    GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return false;
    const int resourceIndex = static_cast<int>(resource);
    if (resourceIndex < m_iNumResources) {
        const GameCore::Definition::Resource * definition =
            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resourceIndex));
        const unsigned int luxuryClassHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
        if (definition && definition->GetResourceClassTypeHash() != luxuryClassHash) return false;
        const FixedPointT<8> worldAmount(m_aMapResources.get()[static_cast<unsigned int>(resourceIndex)]);
        if (worldAmount > FixedPointT<8>(0)) {
            int minimumControlledAmount = 1;
            if (worldAmount > FixedPointT<8>(1)) {
                const float requiredPercent = static_cast<float>(
                    Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE()) * 0.01f;
                minimumControlledAmount = (worldAmount * FixedPointT<8>(requiredPercent)).Ceil();
            }
            if (static_cast<unsigned int>(player) < m_aPlayerControlledResources.get().size()) {
                const auto& resources = m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)];
                if (static_cast<unsigned int>(resourceIndex) < resources.size()) {
                    if (resources[static_cast<unsigned int>(resourceIndex)] >= minimumControlledAmount)
                        return true;
                }
            }
        }
    }
    return false;
}
}
namespace GameCore::Game::Economic {
inline bool Manager::IsResourceMonopoly(GameCore::ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    return index < m_aResourceMonopolies.get().size() &&
        m_aResourceMonopolies.get()[index].m_ePlayer != GameCore::PlayerTypes::NO_PLAYER;
}
}
namespace GameCore::Game::Economic {
inline GameCore::PlayerTypes Manager::GetResourceMonopolyPlayer(GameCore::ResourceTypes resource) {
    const int index = static_cast<int>(resource);
    return index < m_aResourceMonopolies.get().size()
        ? m_aResourceMonopolies.get()[index].m_ePlayer : GameCore::PlayerTypes::NO_PLAYER;
}
}
namespace GameCore::Game::Economic {
inline void Manager::GetPlayerControlledResources(PlayerResourceArray & buffer) const {
    buffer.clear();
    const eastl::vector<eastl::vector<int, eastl::allocator>, eastl::allocator> & controlled =
        m_aPlayerControlledResources.get();
    buffer.resize(static_cast<unsigned int>(controlled.size()));
    for (uint i = 0; i < controlled.size(); ++i) {
        buffer[i].resize(static_cast<unsigned int>(controlled[i].size()));
        for (uint j = 0; j < controlled[i].size(); ++j)
            buffer[i][j] = controlled[i][j];
    }
}
}
namespace GameCore::Game::Economic {
inline void Manager::GetPlayerCorporations(PlayerCorporationArray & buffer) const {
    buffer.clear();
    for (PlayerCorporation itr : m_aPlayerCorporations.get()) {
        PlayerCorporation corp;
        corp.m_ePlayer = itr.m_ePlayer;
        corp.m_eResource = itr.m_eResource;
        corp.m_bDisabled = itr.m_bDisabled;
        corp.m_kLocation = itr.m_kLocation;
        corp.m_sName = itr.m_sName;
        buffer.push_back(corp);
    }
}
}
namespace GameCore::Game::Economic {
inline bool Manager::HasIndustry(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerIndustry & industry : m_aPlayerIndustries.get())
        if (industry.m_ePlayer == player) return true;
    return false;
}
}
namespace GameCore::Game::Economic {
inline bool Manager::HasCorporation(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerCorporation & corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player) return true;
    return false;
}
}
namespace GameCore::Game::Economic {
inline bool Manager::HasCorporationOf(GameCore::PlayerTypes player, GameCore::ResourceTypes resource) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return false;
    for (const PlayerCorporation & corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource) return true;
    return false;
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetGoldFromMonopolies(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return 0;
    int goldAmount = 0;
    for (uint i = 0; i < m_aResourceMonopolies.get().size(); ++i) {
        const ResourceMonopolySummary & summary =
            m_aResourceMonopolies.get()[i];
        if (summary.m_ePlayer != player) continue;
        int baseAmount = Context::Globals::GetParameters()->MONOPOLY_GOLD_BASE_AMOUNT();
        const int resourceAmount = m_aResourceMonopolies.get()[i].m_iResourceAmount;
        const int worldAmount = GetNumResourceType(static_cast<GameCore::ResourceTypes>(i));
        if (worldAmount <= 0) continue;
        const int percent = resourceAmount * 100 / worldAmount;
        if (percent >= Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MED())
            baseAmount = Context::Globals::GetParameters()->MONOPOLY_GOLD_MED_AMOUNT();
        if (percent >= Context::Globals::GetParameters()->MONOPOLY_REQUIRED_RESOURCE_CONTROL_PERCENTAGE_MAX())
            baseAmount = Context::Globals::GetParameters()->MONOPOLY_GOLD_MAX_AMOUNT();
        goldAmount += baseAmount;
    }
    int partners = 0;
    const GameCore::Player::Manager & players = GameCore::Player::Manager::GetInstance();
    for (GameCore::PlayerTypes major : players.GetAliveMajorIDs())
        if (major != player && GameCore::Trade::Manager::Get().HasRouteTo(player, major)) ++partners;
    if (goldAmount > 0)
        goldAmount += partners * Context::Globals::GetParameters()->MONOPOLY_GOLD_FROM_FOREIGN_TRADE();
    return goldAmount;
}
}
namespace GameCore::Game::Economic {
inline int Manager::GetTourismFromMonopolies(GameCore::PlayerTypes player) const {
    if (player == GameCore::PlayerTypes::NO_PLAYER) return 0;
    int tourismAmount = 0;
    for (uint i = 0; i < m_aResourceMonopolies.get().size(); ++i) {
        const ResourceMonopolySummary & summary =
            m_aResourceMonopolies.get()[i];
        if (summary.m_ePlayer != player) continue;
        const int resourceAmount = m_aResourceMonopolies.get()[i].m_iResourceAmount;
        int multiplier = 1;
        if (HasIndustryOf(player, static_cast<GameCore::ResourceTypes>(i))) multiplier += 2;
        if (HasCorporationOf(player, static_cast<GameCore::ResourceTypes>(i))) multiplier += 2;
        const int amount = multiplier * resourceAmount;
        int foreignCivs = 0;
        const GameCore::Player::Manager & players = GameCore::Player::Manager::GetInstance();
        for (GameCore::PlayerTypes major : players.GetAliveMajorIDs())
            if (major != player &&
                GetNumControlledResources(major, static_cast<GameCore::ResourceTypes>(i)) == 0)
                ++foreignCivs;
        tourismAmount += amount * foreignCivs;
    }
    return tourismAmount;
}
}
namespace GameCore::Game::Economic {
inline const ::String::BasicU8 Manager::GetCorporationName(GameCore::PlayerTypes player,
                                                    GameCore::ResourceTypes resource) const {
    for (PlayerCorporation corporation : m_aPlayerCorporations.get())
        if (corporation.m_ePlayer == player && corporation.m_eResource == resource &&
            corporation.m_sName != String::Base<String::UTF8>::EmptyString)
            return corporation.m_sName;
    return ::String::BasicU8(String::Base<String::UTF8>::EmptyString);
}
}
namespace GameCore::Game::Economic {
inline void Manager::OnImprovementDestroyedByUnit(GameCore::ImprovementTypes improvementType,
                                           const GameCore::Unit::Instance * unit) {
    RecalculateValues();
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    if (!unit || !improvement) return;
    const GameCore::PlayerTypes player = unit->GetOwner();
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(unit->GetLocation());
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode) return;
    if (mode->IsIndustry()) {
        if (!CanHaveIndustry(player, resource, nullptr))
            RemoveIndustry(player, plot->GetLocation());
    } else if (mode->IsCorporation()) {
        if (!CanHaveCorporation(player, resource, nullptr))
            RemoveCorporation(player, plot->GetLocation());
    }
}
}
namespace GameCore::Game::Economic {
inline bool Manager::CanHaveCorporation(GameCore::PlayerTypes player, GameCore::ResourceTypes resource,
                                 GameCore::Unit::Operations::ResultsType * results) const {
    if (player != GameCore::PlayerTypes::NO_PLAYER && resource != GameCore::ResourceTypes::NO_RESOURCE &&
        IsAllowedToUse(player)) {
        for (const PlayerCorporation & corporation : m_aPlayerCorporations.get()) {
            if (corporation.m_eResource != resource) continue;
            if (corporation.m_ePlayer == player) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_ALREADY_HAVE_RESOURCE_CORPORATION");
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }

            const int iCurrentOwnerControlled = GetNumControlledResources(corporation.m_ePlayer, resource);
            const int iPotentialOwnerControlled = GetNumControlledResources(player, resource);
            if (iCurrentOwnerControlled >= iPotentialOwnerControlled) {
                if (results) {
                    Localization::String message = Localization::Lookup(
                        "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_RESOURCE_AMOUNT_TO_STEAL");
                    message << iCurrentOwnerControlled;
                    message << iPotentialOwnerControlled;
                    Reporting::AddString(*results, 0x87150719u, message);
                }
                return false;
            }
        }
        bool bHasIndustry = false;
        for (const PlayerIndustry & industry : m_aPlayerIndustries.get()) {
            if (industry.m_ePlayer == player && industry.m_eResource == resource) {
                bHasIndustry = true;
                break;
            }
        }
        if (!bHasIndustry) {
            if (results) {
                Localization::String message = Localization::Lookup(
                    "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_NEED_RESOURCE_INDUSTRY");
                Reporting::AddString(*results, 0x87150719u, message);
            }
            return false;
        }
        const auto& resourceInfo =
            Definitions::GetResourceDefinitions().At(static_cast<unsigned int>(resource));
        const GameCore::Player::Instance & kPlayer = Context::Globals::GetPlayer(player);
        const GameCore::Player::Techs & kPlayerTechs = kPlayer.GetTechs();
        if (!resourceInfo) return false;
        const GameCore::Definition::TechnologyCollection & technologies =
            Definitions::GetTechnologyDefinitions();
        const unsigned int requiredCorporationTechHash = Utilities::MakeHash("TECH_ECONOMICS");
        auto requiredTech = std::find_if(technologies.begin(), technologies.end(),
            [&requiredCorporationTechHash](const GameCore::Definition::Technology * const & technology) {
                return technology->GetTypeHash() == requiredCorporationTechHash;
            });
        bool bHasTech = false;
        if (requiredTech != technologies.end())
            bHasTech = kPlayerTechs.HasTech(
                static_cast<GameCore::TechTypes>((*requiredTech)->GetCollectionIndex()));
        if (bHasTech) {
            const auto & controlledResources = m_aPlayerControlledResources.get()[static_cast<unsigned int>(player)];
            const unsigned int resourceIndex = static_cast<unsigned int>(resource);
            if (resourceIndex < controlledResources.size()) {
                const unsigned int luxuryHash = Utilities::MakeHash("RESOURCECLASS_LUXURY");
                const unsigned int classHash = Utilities::MakeHash(resourceInfo->GetResourceClassType());
                if (luxuryHash == classHash) {
                    int iNumResourcesRequired = Context::Globals::GetParameters()->CORPORATION_NUM_REQUIRED_RESOURCES();
                    if (GetNumResourceType(resource) < iNumResourcesRequired)
                        iNumResourcesRequired = GetNumResourceType(resource);
                    if (controlledResources[resourceIndex] >= iNumResourcesRequired) return true;
                    if (results) {
                        Localization::String message = Localization::Lookup(
                            "LOC_HUD_UNIT_ACTION_CORPORATION_INVALID_RESOURCE_AMOUNT");
                        message << iNumResourcesRequired;
                        message << controlledResources[resourceIndex];
                        Reporting::AddString(*results, 0x87150719u, message);
                    }
                }
            }
        }
    }
    return false;
}
}
namespace GameCore::Game::Economic {
inline void Manager::OnCityTransferred(const GameCore::City::Instance * city,
                                GameCore::PlayerTypes player,
                                GameCore::CityTransferTypes) {
    if (!city || player == GameCore::PlayerTypes::NO_PLAYER) return;
    const int numPlots = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
    for (int i = 0; i < numPlots; ++i) {
        const GameCore::Map::Plot::Instance * plot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
        if (!plot) continue;
        const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
        if (owningCity.GetPlayer() == player) continue;
        const GameCore::ImprovementTypes improvementType = plot->GetImprovementType();
        if (improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT) continue;
        const GameCore::Definition::Improvement * improvement =
            Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
        const GameCore::Definition::Improvement_MODE * mode =
            Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
        if (mode && mode->IsIndustry() && HasIndustryOf(player, plot->GetResourceType()))
            Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
                plot->GetLocation().x, plot->GetLocation().y,
                GameCore::ImprovementTypes::NO_IMPROVEMENT, player,
                GameCore::DirectionTypes::NO_DIRECTION, false);
    }
}
}
namespace GameCore::Game::Economic {
inline void Manager::OnPlotAnnexed(GameCore::PlayerTypes player, GameCore::City::Instance *,
                            GameCore::Map::Plot::Instance * plot, GameCore::Player::CityID) {
    if (player == GameCore::PlayerTypes::NO_PLAYER || !plot) return;
    const GameCore::Player::CityID owningCity = plot->GetCityAttributes().GetOwningCity();
    if (owningCity.GetPlayer() == player) return;
    const GameCore::ImprovementTypes improvementType = plot->GetImprovementType();
    if (improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT) return;
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode || !mode->IsIndustry() || !HasIndustryOf(player, plot->GetResourceType())) return;
    return Context::Globals::EditMap()->GetImprovementBuilder().SetImprovementType(
        plot->GetLocation().x, plot->GetLocation().y,
        GameCore::ImprovementTypes::NO_IMPROVEMENT, player,
        GameCore::DirectionTypes::NO_DIRECTION, false);
}
}
namespace GameCore::Game::Economic {
inline bool Manager::CityHasImprovementType(const GameCore::City::Instance * city,
                                     GameCore::ImprovementTypes improvement) const {
    const int count = static_cast<int>(GameCore::City::CityHexspace::GetNumPlots());
    for (int i = 0; i < count; ++i) {
        const GameCore::Map::Plot::Instance * plot =
            GameCore::City::CityHexspace::GetPlotFromCityIndex(city, i);
        if (!plot) continue;
        const GameCore::ImprovementTypes plotImprovement = plot->GetImprovementType();
        if (plotImprovement == improvement)
            if (plotImprovement != GameCore::ImprovementTypes::NO_IMPROVEMENT) return true;
    }
    return false;
}
}
namespace GameCore::Game::Economic {
inline bool Manager::CityHasResourceCorporation(
    const GameCore::City::Instance * city, GameCore::ResourceTypes resource, bool finalCheck,
    GameCore::City::Operations::ResultsType * results) const {
    if (city) {
        const GameCore::Map::Instance & map = Map::GetInstance();
        const GameCore::Map::CityPlots & cityPlots = map.GetCityPlots();
        GameCore::Map::CityPlotArray plots;
        GameCore::Player::CityID cityID(city->GetOwner(), city->GetID());
        cityPlots.GetPurchasedPlots(cityID, plots);
        const uint corporationHash = Utilities::MakeHash("IMPROVEMENT_CORPORATION");
        const GameCore::ImprovementTypes corporationImprovement =
            GameCore::Types::GetIndexT<GameCore::ImprovementTypes>(GameCore::HashID(corporationHash));
        for (int plotIndex : plots) {
            const GameCore::Map::Plot::Instance * plot = map.GetPlot(plotIndex);
            if (plot) {
                const GameCore::Map::Improvement::Instance improvement = plot->GetImprovement();
                if (improvement.GetType() == corporationImprovement) {
                    const GameCore::ResourceTypes plotResource = plot->GetResourceType();
                    if (resource != GameCore::ResourceTypes::NO_RESOURCE && plotResource == resource) {
                        if (finalCheck && improvement.IsPillaged()) {
                            if (results) {
                                Localization::String message = Localization::Lookup(
                                    "LOC_PROJECT_FAILED_PRODUCT_CORPORATION_PILLAGED");
                                Reporting::AddString(*results, 0x87150719u, message);
                            }
                            return false;
                        }
                        return true;
                    }
                }
            }
        }
    }
    return false;
}
}
namespace GameCore::Game::Economic {
inline void Manager::RemoveCorporation(GameCore::PlayerTypes player, GameCore::PlotCoord location) {
    const GameCore::Map::Instance * map = Context::Globals::GetMap();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (player == GameCore::PlayerTypes::NO_PLAYER || !location.IsValid()) return;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (resource == GameCore::ResourceTypes::NO_RESOURCE) return;
    for (auto iterator = m_aPlayerCorporations.edit().begin();
         iterator != m_aPlayerCorporations.edit().end(); ++iterator) {
        if (iterator->m_ePlayer == player && iterator->m_eResource == resource) {
            m_aPlayerCorporations.edit().erase(iterator);
            return;
        }
    }
}
}
namespace GameCore::Game::Economic {
inline bool Manager::CanFoundCorporationAt(
    GameCore::PlayerTypes player, GameCore::ImprovementTypes improvementType,
    const GameCore::Map::Plot::Instance * plot,
    GameCore::Unit::Operations::ResultsType * results) const {
    if (!IsAllowedToUse(player)) return false;
    if (player == GameCore::PlayerTypes::NO_PLAYER || !plot) return false;
    const GameCore::ResourceTypes resource = plot->GetResourceType();
    if (!CanHaveCorporation(player, resource, results)) return false;
    const GameCore::ImprovementTypes currentImprovement = plot->GetImprovementType();
    if (currentImprovement == GameCore::ImprovementTypes::NO_IMPROVEMENT ||
        plot->IsImprovementPillaged()) return false;
    const GameCore::Definition::Improvement * currentDefinition =
        Definitions::GetImprovementDefinitions().Find(static_cast<unsigned int>(currentImprovement));
    if (!currentDefinition) return false;
    const GameCore::Definition::Improvement_MODE * currentMode =
        Definitions::GetImprovement_MODEDefinitions().Find(currentDefinition->GetTypeHash());
    if (!currentMode || !currentMode->IsIndustry() ||
        improvementType == GameCore::ImprovementTypes::NO_IMPROVEMENT) return false;
    const GameCore::Definition::Improvement * improvement =
        Definitions::GetImprovementDefinitions().At(static_cast<unsigned int>(improvementType));
    const GameCore::Definition::Improvement_MODE * mode =
        Definitions::GetImprovement_MODEDefinitions().Find(improvement->GetTypeHash());
    if (!mode || !mode->IsCorporation()) return false;
    for (const GameCore::Definition::Improvement_ValidResource * validResource : improvement->GetValidResources())
        if (validResource->GetResourceReference()->GetCollectionIndex() ==
            static_cast<unsigned int>(resource)) return true;
    return false;
}
}
