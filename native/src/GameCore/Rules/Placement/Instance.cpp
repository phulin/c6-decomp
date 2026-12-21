#include "GameCore/Rules/Placement/Functions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.inl"

namespace GameCore::Rules::Placement {

static const uint kSerializedVersion = 1;

// Linux XP2 RVA 0x2bef0f0
bool Instance::IsKindOf(uint type) const {
    if (type == 0xf3e6941e) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2bef110
bool Instance::IsFinalKindOf(uint type) const { return type == 0xf3e6941e; }

} // namespace GameCore::Rules::Placement

namespace GameCore::Rules::Placement {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2889810
Instance& GetInstance() { return Get(); }

// Linux XP2 RVA 0x2bef060
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Placement.cpp",
            55, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bef0e0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bef120
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bef150
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bef160
void Instance::Write(::Serialization::OStream& stream) {
    stream << GetID();
    stream << kSerializedVersion;
}

// Linux XP2 RVA 0x2bef1a0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bef330
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bf10c0
uint Instance::GetID() const { return 0xf3e6941e; }

} // namespace GameCore::Rules::Placement

namespace GameCore::Rules::Placement {

// Linux XP2 RVA 0x2befcf0
void Instance::GetExpelFailedFunction(ExpelOptions* options) {
    if (options) options->ExpelFailedHandler = GetExpelFailedFunction(options->eReason);
}

// Linux XP2 RVA 0x2befd40
void Instance::InitializeToDefault(ExpelOptions* options, Player::Diplomacy::ExpelReason reason) {
    if (!options) return;
    options->Clear();
    options->eReason = reason;
    GetExpelFailedFunction(options);
}

// Linux XP2 RVA 0x2befdc0
void Instance::GetExpelPlayerTerritoryCheckFunction(ExpelOptions* options) {
    if (options) options->ExpelTerrioryCheckHandler = GetExpelPlayerTerritoryCheckFunction(options->eReason);
}

// Linux XP2 RVA 0x2befe50
void Instance::GetExpelCityTerritoryCheckFunction(ExpelOptions* options) {
    if (options) options->ExpelTerrioryCheckHandler = GetExpelCityTerritoryCheckFunction(options->eReason);
}

} // namespace GameCore::Rules::Placement
