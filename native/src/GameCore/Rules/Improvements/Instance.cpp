#include "GameCore/Definitions/Functions.hpp"
#include "Platform/Memory.hpp"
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
#include "GameCore/Rules/Improvements/Instance.hpp"
#include "GameCore/AI/BehaviorTree/Factory.hpp"
#include "GameCore/AI/Governors.hpp"
#include "GameCore/Analysis/Manager.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/City/Commands/Manager.hpp"
#include "GameCore/City/Operations/Manager.hpp"
#include "GameCore/Congress/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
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
#include "GameCore/GameSummary/Instance.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/River/Manager.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Player/Bonuses.hpp"
#include "GameCore/Player/Component/IInstance.hpp"
#include "GameCore/Player/Governors.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Religion.hpp"
#include "GameCore/Player/Trade.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Quests/Manager.hpp"
#include "GameCore/Rules/Districts/Instance.hpp"
#include "GameCore/Rules/Economic/Instance.hpp"
#include "GameCore/Rules/Manager.hpp"
#include "GameCore/Rules/Placement/Instance.hpp"
#include "GameCore/Rules/Units/Instance.hpp"
#include "GameCore/Rules/Yields/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/XP2/Context/Instance.hpp"
#include "GameCore/XP2/Game/Instance.hpp"
#include "GameCore/XP2/Map/Instance.hpp"
#include "GameCore/XP2/Reporting/Notification/Manager.hpp"
#include "GameEffects/ProposedCombat.hpp"
#include "Serialization/IStream.inl"
#include "Serialization/OStream.hpp"

// Linux XP2 RVA 0x2bea950
void GameCore::Rules::Improvements::Instance::InitializePostLoad() {
}

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea8c0
bool Instance::IsKindOf(uint type) const {
    if (type == 0xd23c514a) return true;
    if (type) return false;
    return true;
}

// Linux XP2 RVA 0x2bea8e0
bool Instance::IsFinalKindOf(uint type) const { return type == 0xd23c514a; }

// Linux XP2 RVA 0x2bec1b0
uint Instance::GetID() const { return 0xd23c514a; }

} // namespace GameCore::Rules::Improvements

namespace GameCore::Rules::Improvements {

// Linux XP2 RVA 0x2bea8f0
Instance::Instance() : m_uiLastReadVersion(0) {}

} // namespace GameCore::Rules::Improvements

// Linux XP2 RVA 0x2bea930
void GameCore::Rules::Improvements::Instance::Write(::Serialization::OStream &) {}

// Linux XP2 RVA 0x2bebea0
void GameCore::Rules::Improvements::Instance::HandleImprovementVisResets(GameCore::PlayerTypes) {}

namespace GameCore::Rules::Improvements {

static Instance* ms_pkInstance = nullptr;

// Linux XP2 RVA 0x2bea830
IInstance* Create() {
    if (!ms_pkInstance) {
        ms_pkInstance = new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/XP2/Common/Rules_Improvement.cpp",
            55, 51, 0) Instance;
    }
    return ms_pkInstance;
}

// Linux XP2 RVA 0x2bea8b0
Instance& Get() { return *ms_pkInstance; }

// Linux XP2 RVA 0x2bea920
void Instance::Read(::Serialization::IStream& stream) { stream >> m_uiLastReadVersion; }

// Linux XP2 RVA 0x2bea940
void Instance::Initialize() { m_uiLastReadVersion = 0; }

// Linux XP2 RVA 0x2bea960
void Instance::Uninitialize() {
    delete ms_pkInstance;
    ms_pkInstance = nullptr;
}

} // namespace GameCore::Rules::Improvements
