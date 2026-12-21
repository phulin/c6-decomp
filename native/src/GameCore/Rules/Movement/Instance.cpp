#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Formation/Instance.hpp"
#include "GameCore/Formation/MovementCost/Values.hpp"
#include "GameCore/LayeredPlotCoord.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/ExpelOptions.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2becf00
void GameCore::Rules::Movement::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2bece70
bool Instance::IsKindOf(uint type) const {
    if (type == 0xcd11f644) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2bece90
bool Instance::IsFinalKindOf(uint type) const {
    return type == 0xcd11f644;
}

// Linux XP2 RVA 0x2bef000
uint Instance::GetID() const { return 0xcd11f644; }

} // namespace GameCore::Rules::Movement

namespace GameCore::Rules::Movement {

// Linux XP2 RVA 0x2becea0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Movement

// Linux XP2 RVA 0x2becee0
void GameCore::Rules::Movement::Instance::Write(::Serialization::OStream &) {}

namespace GameCore::Rules::Movement {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2becde0
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Movement.cpp",
            48, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bece60
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2beced0
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2becef0
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2becf10
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Movement
