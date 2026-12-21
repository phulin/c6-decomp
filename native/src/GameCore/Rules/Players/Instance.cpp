#include "GameCore/WorldBuilder/Manager.hpp"
#include "GameCore/Rules/Players/Functions.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameCore/Rules/Players/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Instance.hpp"
#include "Localization/String.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bf1410
void GameCore::Rules::Players::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Players {

// Linux XP2 RVA 0x2bf13b0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Players

// Linux XP2 RVA 0x2bf13f0
void GameCore::Rules::Players::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Players {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bf12f0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Player.cpp",
            55, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bf1370
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bf1380
bool Instance::IsKindOf(uint type) const {
    if (type == 0xe6f44243) return true;
    if (!type) return true;
    return false;
}

// Linux XP2 RVA 0x2bf13a0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xe6f44243; }

// Linux XP2 RVA 0x2bf13e0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bf1400
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bf1420
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2bf2020
uint Instance::GetID() const { return 0xe6f44243; }

} // namespace GameCore::Rules::Players

// Linux XP2 RVA 0x2bf1450
void GameCore::Rules::Players::Instance::CityDestroyed(Player::Instance*, const City::Instance*) {
    WorldBuilder::Manager::GetInstance().IsActive();
}
