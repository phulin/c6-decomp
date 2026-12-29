#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/ProtoSignal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Civ6/Src/GameCore/Shared/Tag_Repository.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "au/GameCore/AI/Control/UnitRequestContract.cpp.h"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x2009890
UnitRequestContract::UnitRequestContract()
    : m_desiredUnit("m_desiredUnit", m_syncArchive, static_cast<GameCore::UnitTypes>(-1), false),
      m_desiredBuilding("m_desiredBuilding", m_syncArchive, static_cast<GameCore::BuildingTypes>(-1), false),
      m_desiredDistrict("m_desiredDistrict", m_syncArchive, static_cast<GameCore::DistrictTypes>(-1), false),
      m_desiredLocation("m_desiredLocation", m_syncArchive, GameCore::PlotCoord{}, false),
      m_requiredCity("m_requiredCity", m_syncArchive, GameCore::INVALID_ID, false),
      m_keepControl("m_keepControl", m_syncArchive, false, false) {}

// Linux XP2 RVA 0x2009b70
UnitRequestContract::~UnitRequestContract() {
    if (GetPlayer() != GameCore::PlayerTypes::NO_PLAYER) {
        auto& player = Context::Globals::GetPlayer(GetPlayer());
        player.GetSignals().OnBuildingCreatedInCity.Unsubscribe(m_buildingCreatedHandle);
        player.GetSignals().OnDistrictCreatedInCity.Unsubscribe(m_districtCreatedHandle);
        player.GetSignals().OnUnitCreatedInCity.Unsubscribe(m_unitCreatedHandle);
    }
}

// Linux XP2 RVA 0x2009d10
void UnitRequestContract::InitializePostLoad() {
    if (m_requiredCity != GameCore::INVALID_ID &&
        GetProgress() == ContractProgress::CP_IN_PROGRESS) {
        auto& player = Context::Globals::GetPlayer(GetPlayer());
        if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1) && !m_buildingCreatedHandle.get()) {
            m_buildingCreatedHandle = player.GetSignals().OnBuildingCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::BuildingCreated));
        }
        if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1) && !m_unitCreatedHandle.get()) {
            m_unitCreatedHandle = player.GetSignals().OnUnitCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::UnitCreated));
        }
        if (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1) && !m_districtCreatedHandle.get()) {
            m_districtCreatedHandle = player.GetSignals().OnDistrictCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::DistrictCreated));
        }
    }
    Contract::InitializePostLoad();
}

// Linux XP2 RVA 0x2009f70
void UnitRequestContract::BuildingCreated(GameCore::BuildingTypes building, unsigned cityId) {
    if (building == m_desiredBuilding.get() && m_requiredCity == cityId) CompleteContract();
}

// Linux XP2 RVA 0x200a0a0
void UnitRequestContract::DistrictCreated(GameCore::DistrictTypes district, unsigned cityId) {
    if (district == m_desiredDistrict.get() && m_requiredCity == cityId) CompleteContract();
}

// Linux XP2 RVA 0x200a210
GameCore::AI::Control::Handle UnitRequestContract::Initialize(
    GameCore::BuildingTypes building, GameCore::PlotCoord location, GameCore::PlayerTypes player,
    unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue,
    unsigned requiredCity) {
    m_desiredUnit = static_cast<GameCore::UnitTypes>(-1);
    m_desiredBuilding = building;
    m_desiredDistrict = static_cast<GameCore::DistrictTypes>(-1);
    m_desiredLocation = location;
    m_requiredCity = requiredCity;
    SetPresentValue(FixedPointT<8>(presentValue));
    return InitializeBase(player, owner, static_cast<int>(priority));
}

// Linux XP2 RVA 0x200a2e0
GameCore::AI::Control::Handle UnitRequestContract::Initialize(
    GameCore::DistrictTypes district, GameCore::PlotCoord location, GameCore::PlayerTypes player,
    unsigned owner, GameCore::AI::Control::ControlPriority priority, int presentValue,
    unsigned requiredCity) {
    m_desiredUnit = static_cast<GameCore::UnitTypes>(-1);
    m_desiredBuilding = static_cast<GameCore::BuildingTypes>(-1);
    m_desiredDistrict = district;
    m_desiredLocation = location;
    m_requiredCity = requiredCity;
    SetPresentValue(FixedPointT<8>(presentValue));
    return InitializeBase(player, owner, static_cast<int>(priority));
}

// Linux XP2 RVA 0x2009fb0
void UnitRequestContract::UnitCreated(GameCore::Unit::Instance* unit, unsigned cityId) {
    if (unit->GetType() != m_desiredUnit.get()) return;
    if (!(m_requiredCity == GameCore::INVALID_ID || m_requiredCity == cityId)) return;
    if (GetProgress() != ContractProgress::CP_IN_PROGRESS &&
        GetProgress() != ContractProgress::CP_ACCEPTED) return;
    CompleteContract();
    auto& player = Context::Globals::GetPlayer(GetPlayer());
    auto& manager = player.GetAiControlManager();
    auto* control = manager.Find(GetOwner());
    if (control && m_keepControl.get() && GetOwner() == control->GetID())
        unit->SetAiController(GetOwner());
}

// Linux XP2 RVA 0x200a0e0
GameCore::AI::Control::Handle UnitRequestContract::Initialize(
    GameCore::UnitTypes unit, GameCore::PlayerTypes player, unsigned owner,
    GameCore::AI::Control::ControlPriority priority, int presentValue, unsigned requiredCity,
    bool keepControl) {
    m_desiredUnit = unit;
    m_desiredBuilding = static_cast<GameCore::BuildingTypes>(-1);
    m_desiredDistrict = static_cast<GameCore::DistrictTypes>(-1);
    m_requiredCity = requiredCity;
    m_keepControl = keepControl;
    SetPresentValue(FixedPointT<8>(presentValue));
    const auto& playerInstance = Context::Globals::GetPlayer(player);
    int revisedPriority = static_cast<int>(static_cast<unsigned>(priority) +
        playerInstance.GetGrandStrategicAI().GetUnitPriorityBoost(unit));
    if (!playerInstance.GetMilitaryAI().CanConstructUnits())
        m_desiredUnit = static_cast<GameCore::UnitTypes>(-1);
    return InitializeBase(player, owner, revisedPriority);
}

// Linux XP2 RVA 0x200b7f0
bool UnitRequestContract::Update(const GameCore::AI::Economic &) { return true; }

// Linux XP2 RVA 0x200bd40
bool UnitRequestContract::Update(const GameCore::AI::Religious &) { return true; }

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200b800
bool UnitRequestContract::Validate(const GameCore::AI::Economic & controller) const {
    if (m_desiredDistrict != static_cast<DistrictTypes>(-1)) return false;
    if (m_desiredUnit != static_cast<UnitTypes>(-1)) {
        const auto* unit = Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()));
        return unit->GetPurchaseYieldHash() == 0xb761634a;
    }
    if (m_desiredBuilding != static_cast<BuildingTypes>(-1)) {
        if (Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->IsRequiresPlacement()) return false;
        return Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetPurchaseYieldHash() ==
               0xb761634a;
    }
    return false;
}

// Linux XP2 RVA 0x200bd50
bool UnitRequestContract::Validate(const GameCore::AI::Religious& controller) const {
    if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        const auto* unit = Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()));
        if (unit->GetPurchaseYieldHash() == 0x7f0f8e76) return true;
        if (unit->GetBuildCharges() > 0) return false;
        if (unit->IsMakeTradeRoute()) return false;
        const auto& owner = Player::Manager::GetInstance().GetPlayer(controller.GetOwner());
        for (const auto& city : owner.GetCities()) {
            if (city.GetGold().IsUnitFaithPurchaseEnabled(m_desiredUnit.get())) return true;
        }
        return false;
    }
    if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        const auto* building =
            Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()));
        if (building->GetPurchaseYieldHash() == 0x7f0f8e76) return true;
        const auto& owner = Player::Manager::GetInstance().GetPlayer(controller.GetOwner());
        for (const auto& city : owner.GetCities()) {
            if (city.GetGold().IsBuildingFaithPurchaseEnabled(m_desiredBuilding.get())) return true;
        }
        return false;
    }
    return false;
}

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200aa00
bool UnitRequestContract::Update(const GameCore::AI::CityBuild& controller) {
    if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        SetPresentValue(std::max(GetPresentValue(), controller.PresentValueOf(
            m_desiredBuilding.get(),
            Context::Globals::GetMap()->GetPlot(m_desiredLocation.get()))));
        SetEstimate(controller.GetCity()->GetBuildQueue().GetTurnsLeft(
            m_desiredBuilding.get(), FixedPointT<8>(0), static_cast<GameCore::FeatureTypes>(-1),
            static_cast<GameCore::ResourceTypes>(-1)));
    } else if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        SetPresentValue(std::max(GetPresentValue(), controller.PresentValueOf(
            m_desiredUnit.get())));
        SetEstimate(controller.GetCity()->GetBuildQueue().GetTurnsLeft(
            m_desiredUnit.get(), static_cast<GameCore::MilitaryFormationTypes>(0), FixedPointT<8>(0)));
    } else if (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
        SetPresentValue(std::max(GetPresentValue(), controller.PresentValueOf(
            m_desiredDistrict.get(),
            Context::Globals::GetMap()->GetPlot(m_desiredLocation.get()))));
        SetEstimate(controller.GetCity()->GetBuildQueue().GetTurnsLeft(
            m_desiredDistrict.get(), static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::ResourceTypes>(-1),
            FixedPointT<8>(0), nullptr));
    }
    if ((m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
         m_desiredBuilding != controller.GetCity()->GetBuildQueue().GetCurrentProductionBuilding()) ||
        (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1) &&
         m_desiredUnit != controller.GetCity()->GetBuildQueue().GetCurrentProductionUnit()))
        return false;
    return true;
}

// Linux XP2 RVA 0x200a3b0
bool UnitRequestContract::Execute(GameCore::AI::CityBuild& controller) {
    SetStatus(ContractProgress::CP_IN_PROGRESS);
    const auto reserved = controller.GetReservedPlot(GetOwner(), 0);
    const bool started =
        (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1) &&
         controller.BuildUnit(m_desiredUnit.get(), GetPresentValue())) ||
        (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1) &&
         controller.BuildBuilding(m_desiredBuilding.get(), GetPresentValue(), m_desiredLocation.get())) ||
        (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1) &&
         controller.BuildDistrict(m_desiredDistrict.get(), GetPresentValue(), reserved));
    if (!started) {
        SetStatus(ContractProgress::CP_FAILED);
        return false;
    }
    m_requiredCity = controller.GetCity()->GetID();
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
    if (log) {
        auto& cityOwner = Context::Globals::GetPlayer(controller.GetCity()->GetOwner());
        auto* control = cityOwner.GetAiControlManager().Find(GetOwner());
        if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
            auto& signals = cityOwner.GetSignals();
            m_unitCreatedHandle = signals.OnUnitCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::UnitCreated));
            log->Message("%d, %d, %s, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetCity()->GetOwner(),
                         controller.GetCity()->GetName(),
                         Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetUnitType(),
                         control ? control->GetCallbacks().GetName().c_str() : "Unknown", GetId());
        } else if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
            auto& signals = cityOwner.GetSignals();
            m_buildingCreatedHandle = signals.OnBuildingCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::BuildingCreated));
            log->Message("%d, %d, %s, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetCity()->GetOwner(),
                         controller.GetCity()->GetName(),
                         Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetBuildingType(),
                         control ? control->GetCallbacks().GetName().c_str() : "Unknown", GetId());
        } else if (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
            auto& signals = cityOwner.GetSignals();
            m_districtCreatedHandle = signals.OnDistrictCreatedInCity.Subscribe(
                GameCore::Message::Slot(this, &UnitRequestContract::DistrictCreated));
            log->Message("%d, %d, %s, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetCity()->GetOwner(),
                         controller.GetCity()->GetName(),
                         Definitions::GetDistrictDefinitions().At(unsigned(m_desiredDistrict.get()))->GetDistrictType(),
                         control ? control->GetCallbacks().GetName().c_str() : "Unknown", GetId());
        }
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x200b480
bool UnitRequestContract::Execute(GameCore::AI::Economic& controller) {
    if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        GameCore::City::Instance* city = nullptr;
        if (m_requiredCity != GameCore::INVALID_ID) {
            auto& player = Context::Globals::GetPlayer(controller.GetOwner());
            city = player.GetCities().Find(m_requiredCity.get());
        }
        if (!controller.TryPurchaseUnit(city, m_desiredUnit.get(), static_cast<GameCore::MilitaryFormationTypes>(0)))
            return false;
        SetStatus(ContractProgress::CP_COMPLETED);
        auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
        if (!log) return true;
        const auto& contractOwner = Context::Globals::GetPlayer(controller.GetOwner());
        const auto* controlInstance = contractOwner.GetAiControlManager().Find(GetOwner());
        if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
            log->Message("%d, %d, PURCHASE, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetOwner(),
                         Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetUnitType(),
                         controlInstance ? controlInstance->GetCallbacks().GetName().c_str() : "Unknown",
                         GetId());
        }
        return true;
    }
    if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        GameCore::City::Instance* city = nullptr;
        if (m_requiredCity != GameCore::INVALID_ID) {
            auto& player = Context::Globals::GetPlayer(controller.GetOwner());
            city = player.GetCities().Find(m_requiredCity.get());
        }
        if (!controller.TryPurchaseBuilding(city, m_desiredBuilding.get())) return false;
        SetStatus(ContractProgress::CP_COMPLETED);
        auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
        if (!log) return true;
        const auto& contractOwner = Context::Globals::GetPlayer(controller.GetOwner());
        const auto* controlInstance = contractOwner.GetAiControlManager().Find(GetOwner());
        if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
            log->Message("%d, %d, PURCHASE, , , %s, %s, CONTRACT %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetOwner(),
                         Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetBuildingType(),
                         controlInstance ? controlInstance->GetCallbacks().GetName().c_str() : "Unknown",
                         GetId());
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x200b8d0
bool UnitRequestContract::Execute(GameCore::AI::Religious& controller) {
    if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        GameCore::City::Instance* city = nullptr;
        auto& player = Context::Globals::GetPlayer(controller.GetOwner());
        if (m_requiredCity != GameCore::INVALID_ID)
            city = player.GetCities().Find(m_requiredCity.get());

        GameCore::Message::Handle unitCreatedHandle;
        unitCreatedHandle = player.GetSignals().OnUnitCreated.Subscribe(
            [this](GameCore::Unit::Instance* unit) { UnitCreated(unit, GameCore::INVALID_ID); });
        if (controller.TryPurchaseUnit(city, m_desiredUnit.get(), static_cast<GameCore::MilitaryFormationTypes>(0))) {
            SetStatus(ContractProgress::CP_COMPLETED);
            player.GetSignals().OnUnitCreated.Unsubscribe(unitCreatedHandle);
            auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
            if (log) {
                const auto& contractOwner = Context::Globals::GetPlayer(controller.GetOwner());
                const auto* controlInstance = contractOwner.GetAiControlManager().Find(GetOwner());
                if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
                    log->Message("%d, %d, FAITH PURCHASE, , , %s, %s, CONTRACT %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetOwner(),
                                 Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetUnitType(),
                                 controlInstance ? controlInstance->GetCallbacks().GetName().c_str() : "Unknown",
                                 GetId());
                }
            }
            return true;
        }
        player.GetSignals().OnUnitCreated.Unsubscribe(unitCreatedHandle);
    } else if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        GameCore::City::Instance* city = nullptr;
        if (m_requiredCity != GameCore::INVALID_ID)
            city = Context::Globals::GetPlayer(controller.GetOwner()).GetCities().Find(m_requiredCity.get());
        if (controller.TryPurchaseBuilding(city, m_desiredBuilding.get())) {
            SetStatus(ContractProgress::CP_COMPLETED);
            auto* log = Context::Globals::GetLogging()->GetLogFile(0xcbf885ac);
            if (log) {
                const auto& contractOwner = Context::Globals::GetPlayer(controller.GetOwner());
                const auto* controlInstance = contractOwner.GetAiControlManager().Find(GetOwner());
                if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
                    log->Message("%d, %d, FAITH PURCHASE, , , %s, %s, CONTRACT %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), controller.GetOwner(),
                                 Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetBuildingType(),
                                 controlInstance ? controlInstance->GetCallbacks().GetName().c_str() : "Unknown",
                                 GetId());
                }
            }
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x200ad20
bool UnitRequestContract::Validate(const GameCore::AI::CityBuild& controller) const {
    if (m_requiredCity != GameCore::INVALID_ID) {
        const auto cityId = controller.GetCity()->GetID();
        if (cityId != m_requiredCity.get()) return false;
    }
    if (m_desiredBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
        if (controller.DefensiveBuildsOnly()) {
            if (!Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetDefenseModifier() &&
                !Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->GetOuterDefenseStrength())
                return false;
        }
        if (GetProgress() == ContractProgress::CP_IN_PROGRESS) {
            if (controller.GetCity()->GetBuildQueue().GetCurrentProductionBuilding() != m_desiredBuilding.get())
                return false;
        }
        if (GetTimeLimit() > 0) {
            if (controller.GetCity()->GetBuildQueue().GetTurnsLeft(
                    m_desiredBuilding.get(), FixedPointT<8>(0), static_cast<GameCore::FeatureTypes>(-1),
                    static_cast<GameCore::ResourceTypes>(-1)) > GetTimeLimit()) return false;
        }
        GameCore::Requirements::Results results;
        controller.GetCity()->GetBuildQueue().CanConstruct(
            m_desiredBuilding.get(), results, false, false, false, false, false);
        if (GetProgress() == ContractProgress::CP_COMPLETED) return true;
        if (results.FullFailure) return false;
        return !Definitions::GetBuildingDefinitions().At(unsigned(m_desiredBuilding.get()))->IsMustPurchase();
    }
    if (m_desiredDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
        if (controller.DefensiveBuildsOnly()) {
            if (!Definitions::GetDistrictDefinitions().At(unsigned(m_desiredDistrict.get()))->GetHitPoints().IsValid() ||
                Definitions::GetDistrictDefinitions().At(unsigned(m_desiredDistrict.get()))->GetHitPoints().Get() == 0)
                return false;
        }
        if (GetProgress() == ContractProgress::CP_IN_PROGRESS) {
            if (controller.GetCity()->GetBuildQueue().GetCurrentProductionDistrict() != m_desiredDistrict.get())
                return false;
        }
        if (GetTimeLimit() > 0) {
            if (controller.GetCity()->GetBuildQueue().GetTurnsLeft(
                    m_desiredDistrict.get(), static_cast<GameCore::FeatureTypes>(-1), static_cast<GameCore::ResourceTypes>(-1),
                    FixedPointT<8>(0), nullptr) > GetTimeLimit()) return false;
        }
        GameCore::Requirements::Results results;
        controller.GetCity()->GetBuildQueue().CanZone(
            m_desiredDistrict.get(), m_desiredLocation.get(), results, false, false, false);
        if (GetProgress() == ContractProgress::CP_COMPLETED) return true;
        return !results.FullFailure && results.NeededPopulation == 0;
    }
    if (m_desiredUnit != static_cast<GameCore::UnitTypes>(-1)) {
        if (GetProgress() == ContractProgress::CP_SUBMITTED) {
            if (Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetCombat() == 0 &&
                controller.GetCity()->GetBuildQueue().GetCurrentProductionUnit() == m_desiredUnit.get()) return false;
        }
        if (controller.DefensiveBuildsOnly()) {
            if (Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetCombat() == 0) return false;
            if (Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetBombard() > 0) return false;
            if (Context::Globals::GetTags()->HasTag(
                    Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetTypeHash(),
                    "CLASS_RECON")) return false;
        }
        if (Definition::Utility::NameToDomainType(
                Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->GetDomainHash()) ==
            static_cast<GameCore::DomainTypes>(0)) {
            const GameCore::PlotCoord location = controller.GetCity()->GetLocation();
            bool hasWaterAccess = false;
            auto checkWater = [&hasWaterAccess](const GameCore::Map::Plot::Instance* plot) {
                if (plot->IsWater() && !plot->IsLake()) hasWaterAccess = true;
            };
            Context::Globals::GetMap()->IterateNeighbors(location, 1, checkWater);
            if (!hasWaterAccess) {
                const auto& districtDefinitions = Definitions::GetDistrictDefinitions();
                auto& owner = Player::Manager::GetInstance().GetPlayer(controller.GetCity()->GetOwner());
                const auto& ownerDistricts = owner.GetDistricts();
                for (const auto& districtId : controller.GetCity()->GetDistricts()) {
                    auto* district = ownerDistricts.Find(districtId);
                    if (!district || !district->IsComplete()) continue;
                    if (Definition::Utility::NameToDomainType(
                            districtDefinitions.At(unsigned(district->GetType()))->GetMilitaryDomainHash()) !=
                        static_cast<GameCore::DomainTypes>(0)) continue;
                    const auto* plot = Context::Globals::GetMap()->GetPlot(district->GetLocation());
                    if (plot->IsWater() && !plot->IsLake()) hasWaterAccess = true;
                }
            }
            if (!hasWaterAccess) return false;
        }
        if (GetProgress() == ContractProgress::CP_IN_PROGRESS &&
            controller.GetCity()->GetBuildQueue().GetCurrentProductionUnit() != m_desiredUnit.get()) return false;
        if (GetTimeLimit() > 0 &&
            controller.GetCity()->GetBuildQueue().GetTurnsLeft(
                m_desiredUnit.get(), static_cast<GameCore::MilitaryFormationTypes>(0), FixedPointT<8>(0)) > GetTimeLimit()) return false;
        if (GetProgress() == ContractProgress::CP_COMPLETED) return true;
        if (Definitions::GetUnitDefinitions().At(unsigned(m_desiredUnit.get()))->IsMustPurchase()) return false;
        return controller.GetCity()->GetBuildQueue().CanTrain(
            m_desiredUnit.get(), false, nullptr, static_cast<GameCore::MilitaryFormationTypes>(0), false, false);
    }
    return false;
}

// Linux XP2 RVA 0x200c1a0
void UnitRequestContract::Read(Serialization::IStream& stream) {
    Contract::Read(stream);
    unsigned version;
    stream >> version;
    m_desiredUnit = UnitTypes(Serialization::ReadHashToIndex(stream, Definitions::GetUnitDefinitions()));
    m_desiredBuilding = BuildingTypes(Serialization::ReadHashToIndex(stream, Definitions::GetBuildingDefinitions()));
    m_desiredDistrict = DistrictTypes(Serialization::ReadHashToIndex(stream, Definitions::GetDistrictDefinitions()));
    stream >> m_desiredLocation;
    stream >> m_requiredCity;
    stream >> m_keepControl;
}

// Linux XP2 RVA 0x200c260
void UnitRequestContract::Write(Serialization::OStream& stream) const {
    Contract::Write(stream);
    stream << 1u;
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_desiredUnit.get()), Definitions::GetUnitDefinitions());
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_desiredBuilding.get()), Definitions::GetBuildingDefinitions());
    Serialization::WriteIndexToHash(stream, static_cast<unsigned>(m_desiredDistrict.get()), Definitions::GetDistrictDefinitions());
    stream << m_desiredLocation;
    stream << m_requiredCity;
    stream << m_keepControl;
}

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200bf70
void UnitRequestContract::LogContract(Interfaces::ILogFile1* log, const CityBuild& controller) const {
    if (!log) return;
    const auto* city = controller.GetCity();
    if (!city) return;
    const auto* player = Player::Manager::GetInstance().GetValidPlayer(city->GetOwner());
    if (!player) return;
    const auto* owner = player->GetAiControlManager().Find(GetOwner());
    if (!owner) return;
    log->Message("%d, %d, %s, , CONTRACT %d, %s, %s, %s, %s, VALUE %3.1f, %s",
                 Context::Globals::GetGame()->GetCurrentGameTurn(), city->GetOwner(), city->GetName(), GetId(),
                 GetStatusString(GetProgress()),
                 m_desiredUnit != UnitTypes::NO_UNIT ? Definitions::GetUnitDefinitions().At(uint(m_desiredUnit.get()))->GetUnitType() : "NO_UNIT",
                 m_desiredBuilding != BuildingTypes::NO_BUILDING ? Definitions::GetBuildingDefinitions().At(uint(m_desiredBuilding.get()))->GetBuildingType() : "NO_BUILDING",
                 m_desiredDistrict != DistrictTypes::NO_DISTRICT ? Definitions::GetDistrictDefinitions().At(uint(m_desiredDistrict.get()))->GetDistrictType() : "NO_DISTRICT",
                 GetPresentValue().AsFloat(), owner->GetCallbacks().GetName().c_str());
}

} // namespace GameCore::AI::Control

#include "Reconstruction/inc/AutoVariableBodies.hpp"
