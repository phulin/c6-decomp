#include "GameCore/Rules/Economic/Functions.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/GlobalParameters.hpp"
#include "GameCore/Rules/Diplomacy/Functions.hpp"
#include "GameCore/Rules/Diplomacy/Instance.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Diplomacy/Deal/Item/Agreements.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/Religion.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Player/Visibility/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/ComponentID.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2be2710
void GameCore::Rules::Diplomacy::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Diplomacy {

// Linux XP2 RVA 0x2be2680
bool Instance::IsKindOf(uint type) const {
    if (type == 0xfc731e25) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2be26a0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xfc731e25; }

// Linux XP2 RVA 0x2be2b80
uint Instance::GetID() const { return 0xfc731e25; }

} // namespace GameCore::Rules::Diplomacy

// Linux XP2 RVA 0x2be26f0
void GameCore::Rules::Diplomacy::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Diplomacy {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2be25f0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Diplomacy.cpp",
            33, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2be2670
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2be26b0
Instance::Instance() : m_uiLastReadVersion(0) {}

// Linux XP2 RVA 0x2be26e0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2be2700
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2be2720
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Diplomacy

namespace GameCore::Rules::Diplomacy {

// Linux XP2 RVA 0x2be2ae0
int Instance::GetWorldCongressTurnsBetweenSessions() {
    auto& economy = Economic::Get();
    const int turns = Context::Globals::GetParameters()->WORLD_CONGRESS_MAX_TIME_BETWEEN_MEETINGS();
    return economy.AdjustForGameSpeed(turns, GameSpeed_ScalingTypes::SCALING_HALF);
}

// Linux XP2 RVA 0x2be2b10
int Instance::GetWorldCongressTurnsBetweenSpecialSessions() {
    auto& economy = Economic::Get();
    const int turns = Context::Globals::GetParameters()->WORLD_CONGRESS_MIN_TIME_BETWEEN_SPECIAL_SESSIONS();
    return economy.AdjustForGameSpeed(turns, GameSpeed_ScalingTypes::SCALING_HALF);
}

} // namespace GameCore::Rules::Diplomacy
