#include "FixedPointT.hpp"
#include "GameCore/PlotCoord.hpp"
#include "AutoVariableString.hpp"
#include "String/Basic.hpp"
#include "GameCore/AgendaTypes.hpp"
#include "GameCore/BeliefTypes.hpp"
#include "GameCore/BeliefYieldTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "GameCore/CityTransferTypes.hpp"
#include "GameCore/CivicTypes.hpp"
#include "GameCore/CommemorationTypes.hpp"
#include "GameCore/ContinentTypes.hpp"
#include "GameCore/DeforestationEffectTypes.hpp"
#include "GameCore/DeforestationTypes.hpp"
#include "GameCore/DiplomaticVisibilitySources.hpp"
#include "GameCore/DiplomaticVisibilityTypes.hpp"
#include "GameCore/DirectionTypes.hpp"
#include "GameCore/DistrictTypes.hpp"
#include "GameCore/DomainTypes.hpp"
#include "GameCore/EndTurnBlockingTypes.hpp"
#include "GameCore/EraTypes.hpp"
#include "GameCore/FreePowerSourceTypes.hpp"
#include "GameCore/GossipTypes.hpp"
#include "GameCore/GovernmentSlotTypes.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "GameCore/GreatWorkListIndex.hpp"
#include "GameCore/GreatWorkTypes.hpp"
#include "GameCore/HandicapTypes.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "GameCore/LoyaltyLevels.hpp"
#include "GameCore/MapSizeTypes.hpp"
#include "GameCore/MilitaryFormationTypes.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "GameCore/PromiseTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "GameCore/SecretSocietyTypes.hpp"
#include "GameCore/TechTypes.hpp"
#include "GameCore/TerrainClassTypes.hpp"
#include "GameCore/UnitAITypes.hpp"
#include "GameCore/UnitAbilityTypes.hpp"
#include "GameCore/UnitActivityTypes.hpp"
#include "GameCore/UnitAutomateTypes.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "GameCore/UnitTypes.hpp"
#include "GameCore/YieldTypes.hpp"

// Linux XP2 RVA 0x1fcc9b0
AutoVariableString::AutoVariableString() = default;

// Linux XP2 RVA 0x1fe2b40
AutoVariableString::AutoVariableString(const char* s) : eastl::string(s) {}

// Linux XP2 RVA 0x1fe8dc0
AutoVariableString::AutoVariableString(const AutoVariableString&) = default;

// Linux XP2 RVA 0x2ab1280
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PromiseTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2ab12c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GossipTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d556e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55720
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PlayerTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55760
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitAITypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d557a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::MilitaryFormationTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d557e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DirectionTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55820
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitActivityTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55860
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DomainTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d558a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitAutomateTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d558e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::EndTurnBlockingTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55920
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::EraTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55960
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatPersonClassTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d559a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatPersonIndividualTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d559e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GovernmentTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55a20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GovernmentSlotTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55a60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::CivicTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55aa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AgendaTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ae0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::BeliefTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55b20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::BeliefYieldTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55b60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DiplomaticVisibilityTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ba0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DiplomaticVisibilitySources & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55be0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ReligionTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55c20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::TechTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55c60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::MapSizeTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ca0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ContinentTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ce0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ImprovementTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55d20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DistrictTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55d60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::BuildingTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55da0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatWorkListIndex & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55de0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GreatWorkTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55e20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::HandicapTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55e60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ResourceTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55ea0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::GovernorTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55f20
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::CityTransferTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55f60
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::CommemorationTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55fa0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::LoyaltyLevels & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d55fe0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::SecretSocietyTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56020
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::RandomEventTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56060
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::TerrainClassTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d560a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::ProjectTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d560e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DeforestationTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56120
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::DeforestationEffectTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56160
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::YieldTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d561a0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitPromotionClassTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d561e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::FreePowerSourceTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2d56220
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::UnitAbilityTypes & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x2c9b120
AutoVariableString & operator<<(AutoVariableString & saveTo, const FixedPointT<8> & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%i", readFrom.AsInt());
    return saveTo;
}

// Linux XP2 RVA 0x2d55560
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::PlotCoord & readFrom) {
    saveTo.reserve(saveTo.size() + 64);
    saveTo.append_sprintf("x: %i, y: %i", readFrom.x, readFrom.y);
    return saveTo;
}

// Linux XP2 RVA 0x2d342c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const String::Basic & readFrom) {
    saveTo.append(readFrom.c_str());
    return saveTo;
}
