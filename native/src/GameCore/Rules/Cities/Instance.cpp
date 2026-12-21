#include "GameCore/Rules/Cities/Functions.hpp"
#include "GameCore/Rules/Cities/Instance.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bd4320
void GameCore::Rules::Cities::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Cities {

// Linux XP2 RVA 0x2bd40e0
bool Instance::IsKindOf(uint type) const {
    if (type == 0xd65a8912) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2bd4100
bool Instance::IsFinalKindOf(uint type) const { return type == 0xd65a8912; }

// Linux XP2 RVA 0x2bd7c30
uint Instance::GetID() const { return 0xd65a8912; }

} // namespace GameCore::Rules::Cities

// Linux XP2 RVA 0x2bd4190
void GameCore::Rules::Cities::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Cities {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bd4050
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Cities.cpp",
            59, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bd40d0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bd4110
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2bd4180
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bd41a0
void Instance::Initialize() {
    m_uiLastReadVersion = 0;
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2bd4330
void Instance::Uninitialize() {
    UnsubscribeFromSignals();
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bd4360
void Instance::UnsubscribeFromSignals() {
    m_plotCityOwnershipChanged.Unsubscribe();
    m_plotSubmergedStateChanged.Unsubscribe();
}

} // namespace GameCore::Rules::Cities
