#include "GameCore/Definition/DefinitionCollection.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "Serialization/FieldStreams.inl"
#include "FAutoVariableAccess.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/CityBuild.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/AI/Economic.hpp"
#include "GameCore/AI/GrandStrategic.hpp"
#include "GameCore/AI/Military.hpp"
#include "GameCore/AI/Religious.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Tag/Repository.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200b7f0
bool UnitRequestContract::Update(const GameCore::AI::Economic &) { return true; }

// Linux XP2 RVA 0x200bd40
bool UnitRequestContract::Update(const GameCore::AI::Religious &) { return true; }

} // namespace GameCore::AI::Control

namespace GameCore::AI::Control {

// Linux XP2 RVA 0x200b800
bool UnitRequestContract::Validate(const GameCore::AI::Economic & controller) const {
    if (GetDistrict() != DistrictTypes{-1} || !Context::Globals::GetContext() ||
        !Context::Globals::GetDefinitions()) return false;
    constexpr unsigned gold = 0xb761634a;
    if (GetUnit() != UnitTypes{-1}) {
        const auto* unit = Definitions::GetUnitDefinitions().At(unsigned(GetUnit()));
        return unit && unit->GetPurchaseYieldHash() == gold;
    }
    if (GetBuilding() == BuildingTypes{-1}) return false;
    const auto* building = Definitions::GetBuildingDefinitions().At(unsigned(GetBuilding()));
    return building && !building->IsRequiresPlacement() && building->GetPurchaseYieldHash() == gold;
}

} // namespace GameCore::AI::Control

// Linux XP2 RVA 0x1fe4c10
GameCore::UnitTypes GameCore::AI::Control::UnitRequestContract::GetUnit() const { return m_desiredUnit.get(); }

// Linux XP2 RVA 0x1fe4c40
GameCore::BuildingTypes GameCore::AI::Control::UnitRequestContract::GetBuilding() const { return m_desiredBuilding.get(); }

// Linux XP2 RVA 0x1fe4c60
GameCore::DistrictTypes GameCore::AI::Control::UnitRequestContract::GetDistrict() const { return m_desiredDistrict.get(); }

namespace GameCore::AI::Control {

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
