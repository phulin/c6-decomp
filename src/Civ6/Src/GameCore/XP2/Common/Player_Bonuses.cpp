#include <EASTL/vector.h>
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentBonusName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/Libs/Database/include/Database_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2a562e0
OStream& operator<<(OStream& stream, const GameCore::Player::Bonuses& value) {
    stream << CurrentVersion;
    WriteIndexHashArray(stream, &value.m_iFlatBonuses.get().front(),
                        GameCore::Definitions::GetGovernmentBonusNameDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2a56330
IStream& operator>>(IStream& stream, GameCore::Player::Bonuses& value) {
    int iVersion;
    stream >> iVersion;
    value.Reset();

    if (iVersion <= 3) {
        stream >> value.m_iFlatBonuses;
        value.m_iFlatBonuses.edit().resize(
            GameCore::Definitions::GetGovernmentBonusNameDefinitions().size(), 0);
        if (iVersion > 2) return stream;
    } else {
        ReadIndexHashArray(
            stream, &value.m_iFlatBonuses.edit().front(),
            GameCore::Definitions::GetGovernmentBonusNameDefinitions());
        if (iVersion > 2) return stream;
    }

    eastl::vector<int> throwawayloader;
    stream >> throwawayloader;
    stream >> throwawayloader;
    stream >> throwawayloader;
    stream >> throwawayloader;
    ReadVersioned(stream, throwawayloader, iVersion, 2, throwawayloader);
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitOperation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a56540
void Bonuses::Register(const char * pszComponentID, GameCore::Player::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Manager::GetInstance().RegisterComponent(pszComponentID, kFunc);
}

// Linux XP2 RVA 0x2a56620
Bonuses::Bonuses()
    : m_syncArchive(*this, "PlayerBonuses", AutoVariable::GetSyncManager()),
      m_iFlatBonuses("m_iFlatBonuses", m_syncArchive) {
    Reset();
}

// Linux XP2 RVA 0x2a56710
// Linux XP2 RVA 0x2a56780
Bonuses::~Bonuses() {
    Uninitialize();
}

// Linux XP2 RVA 0x2a565b0
GameCore::Player::Bonuses * Bonuses::Create() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Common\Player_Bonuses.cpp)", "XP2/Common/Player_Bonuses.cpp"),
        72, 51, 0) Bonuses;
}

// Linux XP2 RVA 0x2a56840
void Bonuses::Uninitialize() { m_syncArchive.SetID(UINT32_MAX); }

// Linux XP2 RVA 0x2a56900
int Bonuses::GetTotalBonus(GameCore::GovernmentBonusTypes type) const { return GetFlatBonus(type); }

// Linux XP2 RVA 0x2a56460
const GameCore::Player::Bonuses & Bonuses::Get(GameCore::PlayerTypes ePlayer) {
    return *static_cast<const Bonuses *>(Manager::GetInstance().GetPlayer(ePlayer).GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a564b0
const GameCore::Player::Bonuses & Bonuses::Get(const GameCore::Player::IInstance & kPlayer) {
    return *static_cast<const Bonuses *>(kPlayer.GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a56500
GameCore::Player::Bonuses & Bonuses::Edit(GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<Bonuses *>(pkPlayer->EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a56520
GameCore::Player::Bonuses & Bonuses::Edit(GameCore::Player::IInstance & kPlayer) {
    return *static_cast<Bonuses *>(kPlayer.EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x2a567a0
GameCore::Player::Bonuses & Bonuses::operator=(const GameCore::Player::Bonuses & rhs) {
    CopyAssignment(m_iFlatBonuses, rhs.m_iFlatBonuses.get());
    return *this;
}

// Linux XP2 RVA 0x2a56850
void Bonuses::Reset() {
    m_iFlatBonuses.edit().clear();
    m_iFlatBonuses.edit().resize(Definitions::GetGovernmentBonusNameDefinitions().size(), 0);
}

// Linux XP2 RVA 0x2a568b0
int Bonuses::GetFlatBonus(GameCore::GovernmentBonusTypes eBonus) const {
    const int index = static_cast<int>(Types::GetIndex(eBonus));
    if (index == -1) return 0;
    if (m_pPlayer->GetCulture().IsInAnarchy()) return 0;
    return m_iFlatBonuses.get()[index];
}

// Linux XP2 RVA 0x2a56910
void Bonuses::ChangeFlatBonus(GameCore::GovernmentBonusTypes eBonus, int iDelta) {
    const int index = static_cast<int>(Types::GetIndex(eBonus));
    if (index != -1) m_iFlatBonuses.edit()[index] += iDelta;
}

// Linux XP2 RVA 0x2a567c0
void Bonuses::Initialize(GameCore::Player::IInstance* player) {
    m_pPlayer = static_cast<Instance*>(player);
    m_syncArchive.SetID(!m_pPlayer->IsScratch() ?
        ComponentID(m_pPlayer->GetID(), 0, ComponentID::PLAYER_BONUSES).GetBits() : UINT32_MAX);
    Reset();
}

uint Bonuses::ms_uiComponentIndex = ~0u;

} // namespace GameCore::Player

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"
#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"
#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

namespace GameCore::Player {

const GameCore::Player::Bonuses & Bonuses::Get(const GameCore::Player::IInstance * pkPlayer) {
    return *static_cast<const Bonuses *>(pkPlayer->GetComponentByIndex(ms_uiComponentIndex));
}

GameCore::Player::Bonuses & Bonuses::Edit(GameCore::PlayerTypes ePlayer) {
    return *static_cast<Bonuses *>(Manager::GetInstance().GetPlayer(ePlayer).EditComponentByIndex(ms_uiComponentIndex));
}

} // namespace GameCore::Player
