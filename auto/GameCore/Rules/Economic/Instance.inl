#pragma once
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Context/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/Configuration/Game/Instance.hpp"
#include "GameCore/Game/BuyPlotRange.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "Types/VectorCapacity.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definition/Happiness_XP1.hpp"
#include "GameCore/Optional.inl"
#include "GameCore/Player/Congress.hpp"
#include "GameCore/Player/Manager.hpp"
#include "FixedPointT.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Rules/Appeal/Functions.hpp"
#include "GameCore/Rules/Buildings/Functions.hpp"
#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Civics/Functions.hpp"
#include "GameCore/Rules/Civilizations/Functions.hpp"
#include "GameCore/Rules/Combat/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Districts/Functions.hpp"
#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Era/Functions.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Governments/Functions.hpp"
#include "GameCore/Rules/Improvements/Functions.hpp"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Rules/Religions/Functions.hpp"
#include "GameCore/Rules/Techs/Functions.hpp"
#include "GameCore/Rules/Units/Functions.hpp"
#include "GameCore/Rules/Yields/Functions.hpp"
#include "GameCore/Types/Functions.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Parameters.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Diplomacy/Manager.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/Capabilities/Manager.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Economic/Manager.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Fallout/Manager.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Game/Gossip/Manager.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "GameCore/Game/History/Manager.hpp"
#include "GameCore/Game/NameManager.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Game/SecretSocietyManager.hpp"
#include "GameCore/Game/Stats.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "Platform/Memory.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"
#include "GameCore/Definition/GameSpeed.hpp"
#include "GameCore/Definition/GameSpeed_Duration.hpp"
#include "GameCore/Definition/GameSpeed_Scaling.hpp"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Trade/Manager.hpp"
#include "GameCore/Rules/Functions.hpp"
#include "GameCore/Message/Signal.inl"
#include "GameCore/Reporting/Notification/Functions.hpp"
#include "GameCore/Reporting/Notification/Type.inl"
#include "Localization/Functions.hpp"
#include "Types/BufferVector.inl"
#include "Types/Vector.inl"
#include "GameCore/Game/Signals.hpp"
namespace GameCore::Rules::Economic {
inline void Instance::InitializePostLoad() {}
}
namespace GameCore::Rules::Economic {
inline int Instance::GetFavorForEmergency() {
    return GameCore::Context::Globals::GetParameters()->EMERGENCY_FAVOR();
}
}
namespace GameCore::Rules::Economic {
inline uint Instance::GetID() const { return 0xe2d56ff4; }
}
namespace GameCore::Rules::Economic {
inline bool Instance::IsPopulationDistrict(GameCore::DistrictTypes eDistrict) {
    const auto* row = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(eDistrict));
    return row && (row->GetHousing() > 0 || row->IsAqueduct() || row->IsCityCenter());
}
}
namespace GameCore::Rules::Economic {
inline Instance::Instance() : m_uiLastReadVersion(0) {}
}
inline void GameCore::Rules::Economic::Instance::Write(::Serialization::OStream &) {}
namespace GameCore::Rules::Economic {
inline int Instance::GetPlayerFavorForMemberSucceedEmergency(PlayerTypes player) {
    const int favor = GetFavorForEmergency();
    if (!Player::Manager::HasInstance()) return favor;
    const int modifier = Player::Congress::Get(player).GetEmergencyMemberFavorModifier();
    return static_cast<int>(static_cast<uint>(favor) * (100u + modifier)) / 100;
}
}
namespace GameCore::Rules::Economic {
inline int Instance::GetPlayerFavorForTargetSucceedEmergency(PlayerTypes player) {
    if (player == PlayerTypes::NO_PLAYER) return 0;
    const int favor = GetFavorForEmergency();
    if (!Player::Manager::HasInstance()) return favor;
    const int modifier = Player::Congress::Get(player).GetEmergencyTargetFavorModifier();
    return static_cast<int>(static_cast<uint>(favor) * (100u + modifier)) / 100;
}
}
namespace GameCore::Rules::Economic {
inline GameCore::FixedPoint Instance::GetGoldPerPlayerForEmergency() {
    const auto& eras = Definitions::GetEraDefinitions();
    const auto currentEra = Game::Eras::Get().GetCurrentEra();
    const auto* era = eras.At(static_cast<uint>(currentEra));
    if (currentEra == GameCore::EraTypes::NO_ERA || !era) return GameCore::FixedPoint(0);
    const int gold = era->GetChronologyIndex() * Context::Globals::GetParameters()->EMERGENCY_GOLD_PER_MEMBER_PER_ERA();
    return GameCore::FixedPoint(gold);
}
}
namespace GameCore::Rules::Economic {
inline int Instance::AdjustForGameSpeedInverted(int value) {
    const auto speed = Types::GetIndex(Context::Globals::GetConfiguration()->GetGameSpeedType());
    const int multiplier = Definitions::GetGameSpeedDefinitions().At(static_cast<uint>(speed))->GetCostMultiplier();
    return multiplier > 0 ? Utilities::ScaleByPercentageInvertedClamped(value, multiplier) : value;
}
}
