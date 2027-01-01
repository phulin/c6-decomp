#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"

#include "Civ6/Src/GameCore/Shared/Random.h"

#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"

#include "CivTech/Libs/AutoVariable/FAutoArchive.h"

#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/Types/Types_Array.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_Pair.h"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Database/include/Database_Interfaces.h"

#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

namespace Serialization {

static const int CurrentVersion = 5;

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ILogging.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include <climits>

#include <EASTL/algorithm.h>

#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWorkObjectType.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map_GreatPersonClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartEra.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedGreatPersonClass.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Converter.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"

#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"

#include "Civ6/Src/GameCore/Shared/Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Event.h"

#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"

#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"

#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"

#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCoreTypes_Conversion.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"

#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"

#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"

#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"

#include "CivTech/Libs/Types/Types_FastDelegate.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"

#include "CivTech/Libs/Localization/include/Localization.h"

#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"

#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"

#include "Civ6/Src/GameCore/Shared/Utilities.h"

#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"

#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era_XP2.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"

#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/SharedParameters.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "CivTech/Libs/FileSystem/Common/Path_Buffer.h"

#include "CivTech/Libs/Platform/Common/Platform_Atomics.h"

#include "CivTech/Libs/Types/Types_BaseMath.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

#include "CivTech/Libs/String/Common/String_Palette.h"

#include "CivTech/Libs/Types/Types_BlockAllocator.h"

#include "CivTech/Libs/Types/Types_HashTable.h"

#include "CivTech/Libs/Types/Types_List.h"

#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"

#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"

#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"

#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"

#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"

#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"

namespace GameCore {

 extern YieldTypes YIELD_FAITH, YIELD_GOLD;

} // namespace GameCore

namespace GameCore::AI {

 extern AiEvent AI_EVENT_MANAGE_GREAT_PERSON;

} // namespace GameCore::AI

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"

#include "Civ6/Src/GameCore/Shared/Serialization_STL.h"

#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesArray.h"

#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"

namespace Serialization {

// Linux XP2 RVA 0x29cdd50
OStream& operator<<(OStream& stream, const GameCore::Game::GreatPeople::TimelineEntry& value) {
    stream << CurrentVersion;
    stream << value.m_eIndividual;
    stream << value.m_eClass;
    stream << value.m_eEra;
    stream << value.m_iCost;
    stream << value.m_eClaimant;
    stream << value.m_iTurnGranted;
    return stream;
}

// Linux XP2 RVA 0x29cddc0
IStream& operator>>(IStream& stream, GameCore::Game::GreatPeople::TimelineEntry& value) {
    int version;
    stream >> version;
    stream >> value.m_eIndividual;
    stream >> value.m_eClass;
    stream >> value.m_eEra;
    stream >> value.m_iCost;
    stream >> value.m_eClaimant;
    ReadVersioned(stream, value.m_iTurnGranted, version, 3, -1);
    return stream;
}

// Linux XP2 RVA 0x29cde50
OStream& operator<<(OStream& stream, const GameCore::Game::GreatPeople::RejectionEntry& value) {
    stream << CurrentVersion;
    stream << value.m_eIndividual;
    stream << value.m_eRejectingPlayer;
    return stream;
}

// Linux XP2 RVA 0x29cde90
IStream& operator>>(IStream& stream, GameCore::Game::GreatPeople::RejectionEntry& value) {
    int version;
    stream >> version;
    stream >> value.m_eIndividual;
    stream >> value.m_eRejectingPlayer;
    return stream;
}

// Linux XP2 RVA 0x29cded0
OStream& operator<<(OStream& stream, const GameCore::Game::GreatPeople::GuaranteeEntry& value) {
    stream << CurrentVersion;
    stream << value.m_eClass;
    stream << value.m_ePlayer;
    stream << value.m_eEra;
    return stream;
}

// Linux XP2 RVA 0x29cdf20
IStream& operator>>(IStream& stream, GameCore::Game::GreatPeople::GuaranteeEntry& value) {
    int version;
    stream >> version;
    stream >> value.m_eClass;
    stream >> value.m_ePlayer;
    ReadVersioned(stream, value.m_eEra, version, 5, static_cast<GameCore::EraTypes>(-1));
    return stream;
}

// Linux XP2 RVA 0x29cdf90
OStream& operator<<(OStream& stream, const GameCore::Game::GreatPeople& value) {
    stream << CurrentVersion;
    stream << value.m_bTimelineInitialized;
    stream << value.m_vPastTimeline;
    WriteIndexHashArray(stream, value.m_vPresentTimeline.get().begin(),
                        GameCore::Definitions::GetGreatPersonClassDefinitions());
    stream << value.m_vRejectionList;
    stream << value.m_vGuaranteeList;
    return stream;
}

// Linux XP2 RVA 0x29ce020
IStream& operator>>(IStream& stream, GameCore::Game::GreatPeople& value) {
    int iVersion;
    stream >> iVersion;
    stream >> value.m_bTimelineInitialized;
    stream >> value.m_vPastTimeline;
    ReadIndexHashArray(stream, value.m_vPresentTimeline.edit().begin(),
                       GameCore::Definitions::GetGreatPersonClassDefinitions());
    if (iVersion < 4) {
        uint uiNumGreatPersonClasses =
            GameCore::Definitions::GetGreatPersonClassDefinitions().GetCount();
        GameCore::Game::GreatPeople::Timeline vUnused;
        vUnused.resize(uiNumGreatPersonClasses, GameCore::Game::GreatPeople::TimelineEntry{});
        ReadIndexHashArray(stream, vUnused.begin(),
                           GameCore::Definitions::GetGreatPersonClassDefinitions());
    }
    stream >> value.m_vRejectionList;
    if (iVersion >= 2) {
        stream >> value.m_vGuaranteeList;
    }
    return stream;
}

} // namespace Serialization

namespace GameCore::Game {

// Linux XP2 RVA 0x29ce140
const GameCore::Game::GreatPeople & GreatPeople::Get() {
    return *static_cast<const GreatPeople*>(Game::GetInstance().GetComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ce160
GameCore::Game::GreatPeople & GreatPeople::Edit() {
    return *static_cast<GreatPeople*>(Game::GetInstance().EditComponentByIndex(ms_uiComponentIndex));
}

// Linux XP2 RVA 0x29ce180
void GreatPeople::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    ms_uiComponentIndex = Game::GetInstance().RegisterComponent(pszComponentID, kFunc);
    ms_uiComponentID = Utilities::MakeHash(pszComponentID);
}

// Linux XP2 RVA 0x29ce200
GreatPeople * GreatPeople::CreateComponent() {
    return new (Platform::GetMemBlockType(),
        C6_GAME_FILE(R"(XP2\Common\Game_GreatPeople.cpp)", "XP2/Common/Game_GreatPeople.cpp"),
        184, 51, 0) GreatPeople();
}

// Linux XP2 RVA 0x29ce270
GreatPeople::TimelineEntry::TimelineEntry()
    : m_eIndividual(GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL),
      m_eClass(GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS),
      m_eEra(GameCore::EraTypes::NO_ERA), m_iCost(INT_MAX),
      m_eClaimant(GameCore::PlayerTypes::NO_PLAYER), m_iTurnGranted(-1) {}

// Linux XP2 RVA 0x29ce290
GreatPeople::TimelineEntry::TimelineEntry(GameCore::GreatPersonIndividualTypes eIndividual,
                                          GameCore::GreatPersonClassTypes eClass,
                                          GameCore::EraTypes eEra, int iCost)
    : m_eIndividual(eIndividual), m_eClass(eClass), m_eEra(eEra), m_iCost(iCost),
      m_eClaimant(GameCore::PlayerTypes::NO_PLAYER), m_iTurnGranted(-1) {}

// Linux XP2 RVA 0x29ce2b0
bool GreatPeople::TimelineEntry::IsValid() const {
    if (m_eIndividual == GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL ||
        m_eClass == GreatPersonClassTypes::NO_GREAT_PERSON_CLASS || m_eEra == EraTypes::NO_ERA) return false;
    return true;
}

// Linux XP2 RVA 0x29ce2d0
AutoVariableString GreatPeople::TimelineEntry::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eIndividual = %i, m_eClass = %i, m_eEra = %i, m_iCost = %i, m_eClaimant = %i, m_iTurnGranted = %i",
        m_eIndividual, m_eClass, m_eEra, m_iCost, m_eClaimant, m_iTurnGranted);
    return text;
}

// Linux XP2 RVA 0x29ce340
String::Basic GreatPeople::TimelineEntry::toLogString() const {
    String::Basic returnVal("");
    returnVal.Format("%s, %s, %s, %d, %d, %d",
        m_eIndividual != static_cast<GreatPersonIndividualTypes>(-1) ?
            Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(m_eIndividual))->GetGreatPersonIndividualType() : "No one",
        m_eClass != static_cast<GreatPersonClassTypes>(-1) ?
            Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(m_eClass))->GetGreatPersonClassType() : "No class",
        m_eEra != EraTypes::NO_ERA ? Definitions::GetEraDefinitions().At(static_cast<uint>(m_eEra))->GetEraType() : "Unknown era",
        m_iCost, static_cast<int>(m_eClaimant), m_iTurnGranted);
    return returnVal;
}

// Linux XP2 RVA 0x29ce430
GreatPeople::RejectionEntry::RejectionEntry()
    : m_eIndividual(GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL),
      m_eRejectingPlayer(GameCore::PlayerTypes::NO_PLAYER) {}

// Linux XP2 RVA 0x29ce440
GreatPeople::RejectionEntry::RejectionEntry(GameCore::GreatPersonIndividualTypes eIndividual,
                                            GameCore::PlayerTypes eRejectingPlayer)
    : m_eIndividual(eIndividual), m_eRejectingPlayer(eRejectingPlayer) {}

// Linux XP2 RVA 0x29ce450
AutoVariableString GreatPeople::RejectionEntry::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eIndividual = %i, m_eRejectingPlayer = %i", m_eIndividual, m_eRejectingPlayer);
    return text;
}

// Linux XP2 RVA 0x29ce4b0
GreatPeople::GuaranteeEntry::GuaranteeEntry()
    : m_eClass(GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS),
      m_ePlayer(GameCore::PlayerTypes::NO_PLAYER), m_eEra(GameCore::EraTypes::NO_ERA) {}

// Linux XP2 RVA 0x29ce4c0
GreatPeople::GuaranteeEntry::GuaranteeEntry(GameCore::GreatPersonClassTypes eClass,
                                            GameCore::PlayerTypes ePlayer,
                                            GameCore::EraTypes eEra)
    : m_eClass(eClass), m_ePlayer(ePlayer), m_eEra(eEra) {}

// Linux XP2 RVA 0x29ce4d0
AutoVariableString GreatPeople::GuaranteeEntry::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eClass = %i, m_ePlayer = %i, m_eEra=%i", m_eClass, m_ePlayer, m_eEra);
    return text;
}

// Linux XP2 RVA 0x29ce530
GreatPeople::GreatPeople()
    : m_syncArchive(*this, AutoVariableString("Game::GreatPeople"), AutoVariable::GetSyncManager()),
      m_bTimelineInitialized(AutoVariableString("m_bTimelineInitialized"), m_syncArchive, false, false),
      m_vPastTimeline(AutoVariableString("m_vPastTimeline"), m_syncArchive),
      m_vPresentTimeline(AutoVariableString("m_vPresentTimeline"), m_syncArchive),
      m_vRejectionList(AutoVariableString("m_vRejectionList"), m_syncArchive),
      m_vGuaranteeList(AutoVariableString("m_vGuaranteeList"), m_syncArchive) {
    m_syncArchive.SetID(GameCore::Player::ComponentID(
        GameCore::PlayerTypes::NO_PLAYER, 0,
        GameCore::Player::ComponentID::GAME_GREATPEOPLE).GetBits());
}

// Linux XP2 RVA 0x29ce8c0
void GreatPeople::Initialize(Game::IInstance* parent) {
    m_pkParent = parent;
    Reset();
    SubscribeToSignals();
    InitializeLogging();
}

uint GreatPeople::ms_uiComponentIndex = ~0u;

uint GreatPeople::ms_uiComponentID = 0;

// Linux XP2 RVA 0x29ceb30
void GreatPeople::Uninitialize() {
    Reset();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x29ceb80
bool GreatPeople::IsClassAvailable(GreatPersonClassTypes type) const {
    const auto* person = GetAvailablePerson(type);
    return person && person->IsValid();
}

// Linux XP2 RVA 0x29cebe0
GameCore::GreatPersonIndividualTypes GreatPeople::GetAvailablePersonByClass(GameCore::GreatPersonClassTypes eClass) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eClass);
    return pEntry && pEntry->IsValid() ? pEntry->m_eIndividual : GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL;
}

// Linux XP2 RVA 0x29cec10
GameCore::EraTypes GreatPeople::GetAvailablePersonEraByClass(GameCore::GreatPersonClassTypes eClass) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eClass);
    return pEntry && pEntry->IsValid() ? pEntry->m_eEra : GameCore::EraTypes::NO_ERA;
}

// Linux XP2 RVA 0x29cec40
int GreatPeople::GetNumPeopleReceived(GameCore::PlayerTypes ePlayer) const {
    return CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS, ePlayer);
}

// Linux XP2 RVA 0x29cecb0
int GreatPeople::GetNumActiveClaims(GameCore::PlayerTypes ePlayer) const {
    int iClaims = 0;
    for (const TimelineEntry & kEntry : m_vPresentTimeline.get()) {
        if (kEntry.m_eClaimant == ePlayer) ++iClaims;
    }
    return iClaims;
}

// Linux XP2 RVA 0x29ced00
bool GreatPeople::CanClaimPerson(GameCore::PlayerTypes ePlayer,
                                 GameCore::GreatPersonIndividualTypes eIndividual) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid() || !CanRecruitPerson(ePlayer, eIndividual)) return false;
    if (pEntry->m_eClaimant != GameCore::PlayerTypes::NO_PLAYER) return false;
    return true;
}

// Linux XP2 RVA 0x29cee30
int GreatPeople::GetRecruitCost(GameCore::PlayerTypes ePlayer,
                                GameCore::GreatPersonIndividualTypes eIndividual) const {
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return 0x7fffffff;
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return 0x7fffffff;
    return pEntry->m_iCost;
}

// Linux XP2 RVA 0x29cedb0
bool GreatPeople::CanRecruitPerson(GameCore::PlayerTypes ePlayer,
                                   GameCore::GreatPersonIndividualTypes eIndividual) const {
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    const int iPoints = kPlayer.GetGreatPeoplePoints().GetPointsTotal(eClass).Floor();
    return iPoints >= GetRecruitCost(ePlayer, eIndividual);
}

// Linux XP2 RVA 0x29cf080
int GreatPeople::GetRejectCost(GameCore::PlayerTypes ePlayer,
                               GameCore::GreatPersonIndividualTypes eIndividual) const {
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return 0x7fffffff;
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return 0x7fffffff;
    return pEntry->m_iCost * 20 / 100;
}

// Linux XP2 RVA 0x29cf0e0
bool GreatPeople::CanRejectPerson(GameCore::PlayerTypes ePlayer,
                                  GameCore::GreatPersonIndividualTypes eIndividual) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid() || pEntry->m_eClaimant != ePlayer) return false;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    const int iPoints = kPlayer.GetGreatPeoplePoints().GetPointsTotal(eClass).Floor();
    if (iPoints < GetRejectCost(ePlayer, eIndividual)) return false;
    return GetRecruitCost(ePlayer, eIndividual) > 0;
}

// Linux XP2 RVA 0x29cf190
int GreatPeople::GetPatronizeCost(GameCore::PlayerTypes ePlayer,
                                  GameCore::GreatPersonIndividualTypes eIndividual,
                                  GameCore::YieldTypes eYield) const {
    if (eYield != GameCore::YIELD_GOLD && eYield != GameCore::YIELD_FAITH) return 0x7fffffff;
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return 0x7fffffff;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    const int iPatronageCostBase = eYield == GameCore::YIELD_GOLD ? 200 : 150;
    const int iPatronageCostPerMissingPoint = eYield == GameCore::YIELD_GOLD ? 15 : 10;
    int iPatronageCost = iPatronageCostBase;
    const int iPoints = kPlayer.GetGreatPeoplePoints().GetPointsTotal(eClass).Floor();
    const int iMissingPoints = GetRecruitCost(ePlayer, eIndividual) - iPoints;
    if (iMissingPoints > 0)
        iPatronageCost += iPatronageCostPerMissingPoint * iMissingPoints;
    if (kPlayer.GetGreatPeoplePoints().GetPatronageDiscountPercent(eYield) > 0) {
        const GameCore::FixedPoint xDiscount = GameCore::FixedPoint(iPatronageCost) *
            (GameCore::FixedPoint(kPlayer.GetGreatPeoplePoints().GetPatronageDiscountPercent(eYield)) /
             GameCore::FixedPoint(100));
        iPatronageCost -= xDiscount.Floor();
    }
    return iPatronageCost > 1 ? iPatronageCost : 1;
}

// Linux XP2 RVA 0x29cf310
bool GreatPeople::CanPatronizePerson(GameCore::PlayerTypes ePlayer,
                                     GameCore::GreatPersonIndividualTypes eIndividual,
                                     GameCore::YieldTypes eYield) const {
    if (!CanEverEarnIndividual(ePlayer, eIndividual, nullptr)) return false;
    const TimelineEntry * const pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return false;
    if (pEntry->m_eClaimant == ePlayer) return false;
    if (eYield == GameCore::YIELD_GOLD) {
        const Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        if (kPlayer.GetTreasury().GetGoldBalance() < GameCore::FixedPoint(GetPatronizeCost(ePlayer, eIndividual, eYield)) ||
            kPlayer.GetGreatPeoplePoints().IsNoPatronageWith(GameCore::YIELD_GOLD)) {
            return false;
        }
    } else if (eYield == GameCore::YIELD_FAITH) {
        const Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        if (kPlayer.GetReligion().GetFaithBalance() < GameCore::FixedPoint(GetPatronizeCost(ePlayer, eIndividual, eYield)) ||
            kPlayer.GetGreatPeoplePoints().IsNoPatronageWith(GameCore::YIELD_FAITH)) {
            return false;
        }
    } else {
        return false;
    }
    return true;
}

// Linux XP2 RVA 0x29cf480
void GreatPeople::DoTurn() {
    if (!m_bTimelineInitialized.get()) {
        InitializeTimeline();
        m_bTimelineInitialized = true;
    }
    CheckGuarantees(GameCore::EraTypes::NO_ERA, GameCore::PlayerTypes::NO_PLAYER);
    CheckLapsedClaims();
}

// Linux XP2 RVA 0x29cf8f0
void GreatPeople::ClaimPerson(GameCore::PlayerTypes ePlayer,
                              GameCore::GreatPersonIndividualTypes eIndividual) {
    if (!CanClaimPerson(ePlayer, eIndividual)) return;
    TimelineEntry *const pEntry = EditAvailablePerson(eIndividual);
    if (pEntry && pEntry->IsValid()) {
        pEntry->m_eClaimant = ePlayer;
        GameCore::Reporting::Notification::Send(ePlayer,
            0xeb9cfe56);
        if (!GameCore::Context::Globals::GetPlayer(ePlayer).IsHuman())
            RecruitPerson(ePlayer, eIndividual);
        GameCore::Reporting::Event::Send(0x49ebbfc5);
    }
}

// Linux XP2 RVA 0x29cf9f0
void GreatPeople::RecruitPerson(GameCore::PlayerTypes ePlayer,
                                GameCore::GreatPersonIndividualTypes eIndividual) {
    eIndividual = static_cast<GameCore::GreatPersonIndividualTypes>(
        GameCore::Types::GetIndex(eIndividual));
    if (eIndividual == GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL ||
        !CanRecruitPerson(ePlayer, eIndividual)) return;
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    TimelineEntry *const pEntry = EditAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return;
    const int iRecruitCost = GetRecruitCost(ePlayer, eIndividual);
    NewPersonInitializationParameters kParams;
    if (!GrantPerson(*pEntry, ePlayer, kParams)) return;
    GameCore::FixedPoint xPointsChange(-iRecruitCost);
    if (kPlayer.GetGreatPeoplePoints().GetPointsRefundPercent() > 0)
        xPointsChange += GameCore::FixedPoint(static_cast<float>(
            kPlayer.GetGreatPeoplePoints().GetPointsRefundPercent() * iRecruitCost) / 100.0f);
    kPlayer.EditGreatPeoplePoints().ChangePointsTotal(eClass, xPointsChange);
}

// Linux XP2 RVA 0x29cfe60
void GreatPeople::RejectPerson(GameCore::PlayerTypes ePlayer,
                               GameCore::GreatPersonIndividualTypes eIndividual) {
    if (CanRejectPerson(ePlayer, eIndividual)) {
        GameCore::Player::Instance& kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
        const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
        TimelineEntry *const pEntry = EditAvailablePerson(eIndividual);
        if (pEntry && pEntry->IsValid()) {
            const int iCost = GetRejectCost(ePlayer, eIndividual);
            pEntry->m_eClaimant = GameCore::PlayerTypes::NO_PLAYER;
            m_vRejectionList.edit().push_back(RejectionEntry(eIndividual, ePlayer));
            kPlayer.EditGreatPeoplePoints().ChangePointsTotal(eClass, GameCore::FixedPoint(-iCost));
            pEntry->m_iCost = std::max(pEntry->m_iCost - iCost, 0);
            GameCore::FixedPoint xBestPoints(-1);
            GameCore::PlayerTypes eBestPlayer = GameCore::PlayerTypes::NO_PLAYER;
            for (const GameCore::Player::Instance *const pCandidate :
                    GameCore::Context::Globals::GetPlayerManager().GetAlive()) {
                if (pCandidate && CanClaimPerson(pCandidate->GetID(), eIndividual)) {
                    const GameCore::FixedPoint xPoints =
                        pCandidate->GetGreatPeoplePoints().GetPointsTotal(eClass);
                    if (xPoints > xBestPoints) {
                        xBestPoints = xPoints;
                        eBestPlayer = pCandidate->GetID();
                    }
                }
            }
            if (eBestPlayer != GameCore::PlayerTypes::NO_PLAYER) {
                ClaimPerson(eBestPlayer, eIndividual);
            } else {
                bool bNobodyCanEarn = true;
                for (const GameCore::PlayerTypes eAlivePlayer :
                        GameCore::Context::Globals::GetPlayerManager().GetAliveIDs()) {
                    if (CanEverEarnIndividual(eAlivePlayer, eIndividual, nullptr)) {
                        bNobodyCanEarn = false;
                        break;
                    }
                }
                if (bNobodyCanEarn) {
                    pEntry->m_eClaimant = GameCore::PlayerTypes::NO_PLAYER;
                    auto* const pGame = GameCore::Context::Globals::GetGame();
                    if (pGame) pEntry->m_iTurnGranted = pGame->GetCurrentGameTurn();
                    RemoveAndReplacePerson(*pEntry);
                }
            }
            GameCore::Reporting::Event::Send(0x49ebbfc5);
        }
    }
}

// Linux XP2 RVA 0x29d0240
void GreatPeople::PatronizePerson(GameCore::PlayerTypes ePlayer,
        GameCore::GreatPersonIndividualTypes eIndividual, GameCore::YieldTypes eYield) {
    if ((eYield != GameCore::YIELD_GOLD && eYield != GameCore::YIELD_FAITH) ||
        !CanPatronizePerson(ePlayer, eIndividual, eYield)) return;
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    const GameCore::GreatPersonClassTypes eClass = GetClassOfIndividual(eIndividual);
    TimelineEntry *const pEntry = EditAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return;
    const int iBalance = kPlayer.GetGreatPeoplePoints().GetPointsTotal(eClass).Floor();
    const int iPrice = GetPatronizeCost(ePlayer, eIndividual, eYield);
    const int iRecruitCost = GetRecruitCost(ePlayer, eIndividual);
    NewPersonInitializationParameters kParams;
    kParams.bDepleteMovement = true;
    kParams.ePatronageYield = eYield;
    if (0 != iRecruitCost)
        kParams.iPatronagePercent =
            (GameCore::FixedPoint(iRecruitCost - iBalance) /
             GameCore::FixedPoint(iRecruitCost) * GameCore::FixedPoint(100)).AsInt();
    if (!GrantPerson(*pEntry, ePlayer, kParams)) return;
    GameCore::FixedPoint xDelta(kPlayer.GetGreatPeoplePoints().GetFreeGreatPersonPoints() - iBalance);
    if (kPlayer.GetGreatPeoplePoints().GetPointsRefundPercent() > 0)
        xDelta += GameCore::FixedPoint(static_cast<float>(
            kPlayer.GetGreatPeoplePoints().GetPointsRefundPercent() * iRecruitCost) / 100.0f);
    kPlayer.EditGreatPeoplePoints().ChangePointsTotal(eClass, xDelta);
    if (eYield == GameCore::YIELD_GOLD)
        kPlayer.EditTreasury().ChangeGoldBalance(GameCore::FixedPoint(-iPrice));
    else if (eYield == GameCore::YIELD_FAITH)
        kPlayer.EditReligion().ChangeFaithBalance(GameCore::FixedPoint(-iPrice));
}

// Linux XP2 RVA 0x29d04c0
bool GreatPeople::AwardFreePersonByClass(GameCore::PlayerTypes ePlayer,
                                          GameCore::GreatPersonClassTypes eClass) {
    bool bSuccess = false;
    (void)GameCore::Context::Globals::GetPlayer(ePlayer);
    TimelineEntry * pEntry = EditAvailablePerson(eClass);
    if (pEntry != nullptr && pEntry->IsValid()) {
        bSuccess = GrantPerson(*pEntry, ePlayer, NewPersonInitializationParameters());
    }
    return bSuccess;
}

// Linux XP2 RVA 0x29d0570
void GreatPeople::AddGuarantee(GameCore::PlayerTypes ePlayer,
                               GameCore::GreatPersonClassTypes eClass,
                               GameCore::EraTypes eEra) {
    if (ePlayer == GameCore::PlayerTypes::NO_PLAYER ||
        eClass == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS) return;
    GuaranteeEntry kEntry(eClass, ePlayer, eEra);
    m_vGuaranteeList.edit().push_back(kEntry);
}

// Linux XP2 RVA 0x29ced60
const GreatPeople::TimelineEntry * GreatPeople::GetAvailablePerson(GameCore::GreatPersonIndividualTypes eIndividual) const {
    for (const TimelineEntry & kTimelineEntry : m_vPresentTimeline.get()) {
        if (eIndividual == kTimelineEntry.m_eIndividual) return &kTimelineEntry;
    }
    return nullptr;
}

// Linux XP2 RVA 0x29ceba0
const GreatPeople::TimelineEntry * GreatPeople::GetAvailablePerson(GameCore::GreatPersonClassTypes eClass) const {
    const int iIndex = static_cast<int>(eClass);
    if (iIndex < 0) return nullptr;
    if (iIndex >= static_cast<int>(m_vPresentTimeline.get().size())) return nullptr;
    return &m_vPresentTimeline.get().at(static_cast<uint>(iIndex));
}

// Linux XP2 RVA 0x29d0530
GreatPeople::TimelineEntry * GreatPeople::EditAvailablePerson(GameCore::GreatPersonClassTypes eClass) {
    const int iIndex = static_cast<int>(eClass);
    if (iIndex < 0 || iIndex >= static_cast<int>(m_vPresentTimeline.get().size())) return nullptr;
    return &m_vPresentTimeline.edit().at(static_cast<uint>(iIndex));
}

// Linux XP2 RVA 0x29cf040
GameCore::GreatPersonClassTypes GreatPeople::GetClassOfIndividual(GameCore::GreatPersonIndividualTypes eIndividual) const {
    const auto * pIndividualInfo = GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pIndividualInfo) return GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS;
    const auto * pClassInfo = pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS;
    return static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
}

// Linux XP2 RVA 0x29cee80
bool GreatPeople::CanEverEarnIndividual(GameCore::PlayerTypes ePlayer,
                                        GameCore::GreatPersonIndividualTypes eIndividual,
                                        ::String::Basic * pText) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eIndividual);
    if (!pEntry || !pEntry->IsValid()) return false;
    bool bCanEverEarn = true;
    const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pIndividualInfo) return false;
    const GameCore::Definition::GreatPersonClass *const pClassInfo = pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return false;
    const GameCore::GreatPersonClassTypes eClass =
        static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
    if (!CanEverEarnClass(ePlayer, eClass, true, pText)) bCanEverEarn = false;
    if (pEntry->m_eClaimant != GameCore::PlayerTypes::NO_PLAYER && pEntry->m_eClaimant != ePlayer) {
        if (pText) {
            if (!pText->IsEmpty()) *pText += "[NEWLINE]";
            *pText += Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_CLAIMED_BY_OTHER").toUTF8();
        }
        bCanEverEarn = false;
    }
    for (const RejectionEntry & kRejection : m_vRejectionList.get()) {
        if (kRejection.m_eRejectingPlayer == ePlayer && kRejection.m_eIndividual == eIndividual) {
            if (pText) {
                if (!pText->IsEmpty()) *pText += "[NEWLINE]";
                *pText += Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_ALREADY_REJECTED").toUTF8();
            }
            bCanEverEarn = false;
        }
    }
    return bCanEverEarn;
}

// Linux XP2 RVA 0x29d05c0
bool GreatPeople::CanEverEarnClass(GameCore::PlayerTypes ePlayer,
                                   GameCore::GreatPersonClassTypes eClass,
                                   bool bCheckSpawnLocations, ::String::Basic * pText) const {
    const TimelineEntry * pEntry = GetAvailablePerson(eClass);
    if (!pEntry || !pEntry->IsValid()) return false;
    bool bCanEverEarn = true;
    const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(ePlayer);
    if (!kPlayer.GetGreatPeoplePoints().CanEarnPoints()) bCanEverEarn = false;
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        GameCore::Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
    if (!pClassInfo) return false;
    for (const GameCore::Definition::ExcludedGreatPersonClass *const & pExclusionTraitInfo :
            pClassInfo->GetExclusionReference()) {
        if (!pExclusionTraitInfo) continue;
        const GameCore::Definition::Trait *const pTraitInfo = pExclusionTraitInfo->GetTraitReference();
        if (!pTraitInfo) continue;
        const auto leaderType = kPlayer.GetConfiguration().GetLeaderTypeID();
        const auto* pPlayerLeaderInfo =
            GameCore::Definitions::GetLeaderDefinitions().Find(static_cast<uint>(leaderType));
        const auto civType = kPlayer.GetConfiguration().GetCivilizationTypeID();
        const auto* pPlayerCivInfo =
            GameCore::Definitions::GetCivilizationDefinitions().Find(static_cast<uint>(civType));
        if (!pPlayerLeaderInfo || !pPlayerCivInfo) continue;
        const bool bRestrictedByCivTrait = pPlayerCivInfo->GetTraitCollection().Contains(pTraitInfo);
        if (bRestrictedByCivTrait) {
            bCanEverEarn = false;
            if (pText) {
                if (!pText->IsEmpty()) *pText += "[NEWLINE]";
                Localization::String sLoc = Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_DISALLOWED_BY_CIV_TRAIT");
                sLoc << pTraitInfo->GetName();
                *pText += sLoc.toUTF8();
            }
        }
        const bool bRestrictedByLeaderTrait = pPlayerLeaderInfo->GetTraitCollection().Contains(pTraitInfo);
        if (bRestrictedByLeaderTrait) {
            bCanEverEarn = false;
            if (pText) {
                if (!pText->IsEmpty()) *pText += "[NEWLINE]";
                Localization::String sLoc = Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_DISALLOWED_BY_LEADER_TRAIT");
                sLoc << pTraitInfo->GetName();
                *pText += sLoc.toUTF8();
            }
        }
    }
    if (pClassInfo->GetMaxPlayerInstances().IsValid()) {
        const int iMaxInstances = pClassInfo->GetMaxPlayerInstances().Get();
        const int iCount = CountPeopleReceivedByPlayer(
            static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex()), ePlayer);
        if (iCount >= iMaxInstances) {
            if (pText) {
                if (!pText->IsEmpty()) *pText += "[NEWLINE]";
                *pText += Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_ALREADY_EARNED_MAXIMUM").toUTF8();
            }
            bCanEverEarn = false;
        }
    }
    if (bCheckSpawnLocations) {
        const GameCore::PlotCoord kSpawnLocation = GetBestSpawnLocation(eClass, ePlayer);
        if (!kSpawnLocation.IsValid()) {
            if (pText) {
                const auto* pUnitInfo = pClassInfo->GetUnitReference();
                if (pUnitInfo && GameCore::Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash()) ==
                                     GameCore::DomainTypes::DOMAIN_SEA) {
                    if (!pText->IsEmpty()) *pText += "[NEWLINE]";
                    *pText += Localization::Lookup("LOC_GREAT_PEOPLE_CANNOT_EARN_PERSON_NO_VALID_SPAWN_SEA").toUTF8();
                }
            }
            bCanEverEarn = false;
        }
    }
    return bCanEverEarn;
}

GreatPeople::~GreatPeople() = default;

// Linux XP2 RVA 0x29d0d70
void GreatPeople::GetEarnConditionsText(GameCore::PlayerTypes ePlayer, GameCore::GreatPersonIndividualTypes eIndividual, ::String::Basic & sText) const {
    sText.Empty();
    if (eIndividual != static_cast<GameCore::GreatPersonIndividualTypes>(-1)) {
        CanEverEarnIndividual(ePlayer, eIndividual, &sText);
        return;
    }
}

// Linux XP2 RVA 0x29cec50
int GreatPeople::CountPeopleReceivedByPlayer(GameCore::GreatPersonClassTypes eClassFilter,
                                             GameCore::PlayerTypes eRecipient) const {
    int iCount = 0;
    for (const TimelineEntry & kTimelineEntry : m_vPastTimeline.get()) {
        if ((eClassFilter == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS ||
             kTimelineEntry.m_eClass == eClassFilter) && kTimelineEntry.m_eClaimant == eRecipient)
            ++iCount;
    }
    return iCount;
}

// Linux XP2 RVA 0x29d0e10
void GreatPeople::GetActionNameText(GreatPersonIndividualTypes eIndividual, String::Basic& sText,
                                    bool bIncludePastGreatWorks) const {
    sText = "";
    if (eIndividual == static_cast<GreatPersonIndividualTypes>(-1)) return;

    auto* game = Context::Globals::GetGame();
    const auto* individual = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!game || !individual) return;

    if (individual->GetActionNameTextOverride()) {
        sText = Localization::Lookup(individual->GetActionNameTextOverride()).toUTF8();
        return;
    }
    const auto* personClass = individual->GetGreatPersonClassReference();
    if (!personClass) return;
    const auto* unit = personClass->GetUnitReference();
    if (!unit) return;

    if (unit->IsFoundReligion()) {
        sText = Localization::Lookup("LOC_GREATPERSON_ACTION_NAME_FOUND_RELIGION").toUTF8();
    } else if (individual->GetGreatWorkCollection().GetCount()) {
        if (bIncludePastGreatWorks || Culture::Get().CanAddGreatWork(eIndividual))
            sText = Localization::Lookup("LOC_GREATPERSON_ACTION_NAME_CREATE_GREAT_WORK").toUTF8();
    } else if (individual->GetActionCharges() > 0) {
        sText = Localization::Lookup("LOC_GREATPERSON_ACTION_NAME_DEFAULT").toUTF8();
    }
}

// Linux XP2 RVA 0x29d0fb0
void GreatPeople::GetActionUsageText(GreatPersonIndividualTypes eIndividual, String::Basic& sText,
                                     bool bIncludePastGreatWorks) const {
    sText = "";
    if (eIndividual != static_cast<GreatPersonIndividualTypes>(-1)) {
        const auto* pkGame = Context::Globals::GetGame();
        const auto* pkIndividual = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
        if (!pkGame || !pkIndividual) return;
        const auto* pkClass = pkIndividual->GetGreatPersonClassReference();
        if (pkClass) {
            const auto* pkUnit = pkClass->GetUnitReference();
            if (pkUnit) {
                if (pkUnit->IsFoundReligion()) {
                    sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_FOUND_RELIGION").toUTF8();
                    return;
                }
                if (pkIndividual->GetGreatWorkCollection().GetCount()) {
                    if (bIncludePastGreatWorks || Culture::Get().CanAddGreatWork(eIndividual))
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_CREATE_GREAT_WORK").toUTF8();
                    return;
                }
                if (pkIndividual->GetActionCharges() > 0) {
                    if (pkIndividual->IsActionRequiresUnownedTile()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNOWNED_TILE").toUTF8();
                    } else if (!pkIndividual->IsActionRequiresOwnedTile()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_DOES_NOT_NEED_OWNED_TILE").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresEnemyTerritory()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ENEMY_TERRITORY").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresNonHostileTerritory()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_NONHOSTILE_TERRITORY").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresCityStateTerritory()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_CITY_STATE_TERRITORY").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresSuzerainTerritory()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_SUZERAIN_TERRITORY").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresAdjacentBarbarianUnit()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ADJACENT_BARBARIAN_UNIT").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresAdjacentMountain()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ADJACENT_MOUNTAIN").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresAdjacentOwnedTile()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ADJACENT_TO_OWNED_TILE").toUTF8();
                    }
                    if (pkIndividual->GetActionRequiresCityGreatWorkObjectType() && pkIndividual->GetActionRequiresCityGreatWorkObjectTypeReference()) {
                        if (sText != "") sText += " ";
                        auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_CITY_GREAT_WORK_OBJECT");
                        kText << pkIndividual->GetActionRequiresCityGreatWorkObjectTypeReference()->GetName();
                        kText << pkIndividual->GetActionRequiresCityGreatWorkObjectTypeReference()->GetIconString();
                        sText += kText.toUTF8();
                    }
                    if (pkIndividual->GetActionRequiresCompletedDistrictType() && pkIndividual->GetActionRequiresCompletedDistrictReference()) {
                        if (sText != "") sText += " ";
                        auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_COMPLETED_DISTRICT");
                        kText << pkIndividual->GetActionRequiresCompletedDistrictReference()->GetName();
                        sText += kText.toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresIncompleteSpaceRaceProject()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_INCOMPLETE_SPACE_RACE_PROJECT").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresIncompleteWonder()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_INCOMPLETE_WONDER").toUTF8();
                    }
                    if (pkIndividual->GetActionRequiresMilitaryUnitDomain()) {
                        if (sText != "") sText += " ";
                        const auto eDomain = Definition::Utility::NameToDomainType(pkIndividual->GetActionRequiresMilitaryUnitDomainHash());
                        switch (eDomain) {
                        case static_cast<DomainTypes>(2):
                            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_MILITARY_LAND_UNIT").toUTF8();
                            break;
                        case static_cast<DomainTypes>(1):
                            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_MILITARY_AIR_UNIT").toUTF8();
                            break;
                        case static_cast<DomainTypes>(0):
                            sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_MILITARY_SEA_UNIT").toUTF8();
                            break;
                        }
                    }
                    if (pkIndividual->IsActionRequiresNoMilitaryUnit()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_NO_MILITARY_UNIT").toUTF8();
                    }
                    if (pkIndividual->GetActionRequiresOnOrAdjacentFeatureType() && pkIndividual->GetActionRequiresOnOrAdjacentFeatureTypeReference()) {
                        if (sText != "") sText += " ";
                        auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_OR_ADJACENT_TO_FEATURE");
                        kText << pkIndividual->GetActionRequiresOnOrAdjacentFeatureTypeReference()->GetName();
                        sText += kText.toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresOnOrAdjacentNaturalWonder()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_OR_ADJACENT_TO_NATURAL_WONDER").toUTF8();
                    }
                    if (pkIndividual->GetActionRequiresUnitMilitaryFormation()) {
                        if (sText != "") sText += " ";
                        const auto eFormation = Definition::Utility::NameToMilitaryFormationType(pkIndividual->GetActionRequiresUnitMilitaryFormationHash());
                        const auto eDomain = Definition::Utility::NameToDomainType(pkIndividual->GetActionRequiresMilitaryUnitDomainHash());
                        if (eDomain == static_cast<DomainTypes>(0)) {
                            switch (eFormation) {
                            case static_cast<MilitaryFormationTypes>(0):
                                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_STANDARD_MILITARY_FORMATION_SEA").toUTF8();
                                break;
                            case static_cast<MilitaryFormationTypes>(1):
                                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_CORPS_MILITARY_FORMATION_SEA").toUTF8();
                                break;
                            case static_cast<MilitaryFormationTypes>(2):
                                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_ARMY_MILITARY_FORMATION_SEA").toUTF8();
                                break;
                            }
                        } else {
                            switch (eFormation) {
                            case static_cast<MilitaryFormationTypes>(0):
                                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_STANDARD_MILITARY_FORMATION").toUTF8();
                                break;
                            case static_cast<MilitaryFormationTypes>(1):
                                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_CORPS_MILITARY_FORMATION").toUTF8();
                                break;
                            case static_cast<MilitaryFormationTypes>(2):
                                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_UNIT_ARMY_MILITARY_FORMATION").toUTF8();
                                break;
                            }
                        }
                    }
                    if (pkIndividual->GetActionRequiresLandMilitaryUnitWithinXTiles()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_NEARBY_VALID_UNIT").toUTF8();
                    }
                    if (pkIndividual->GetActionRequiresNearbyUnitWithTagA() || pkIndividual->GetActionRequiresNearbyUnitWithTagB()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_UNITCOMMAND_ACTIVATE_GREAT_PERSON_REQUIRES_NEARBY_VALID_UNIT").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresVisibleLuxury()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_LUXURY_RESOURCE").toUTF8();
                    }
                    if (pkIndividual->IsActionRequiresPlayerRelicSlot()) {
                        if (sText != "") sText += " ";
                        sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_OPEN_PLAYER_RELIC_SLOT").toUTF8();
                    }
                    if (pkIndividual->GetActionRequiresMissingBuildingType() && pkIndividual->GetActionRequiresMissingBuildingTypeReference()) {
                        if (sText != "") sText += " ";
                        auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ON_MISSING_BUILDING");
                        kText << pkIndividual->GetActionRequiresMissingBuildingTypeReference()->GetName();
                        sText += kText.toUTF8();
                    }
                    if (sText == "") sText += Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_ANYWHERE").toUTF8();
                    if (pkIndividual->GetActionRequiresGoldCost().IsValid()) {
                        if (sText != "") sText += " ";
                        auto kText = Localization::Lookup("LOC_GREATPERSON_ACTION_USAGE_GOLD_COST");
                        kText << pkIndividual->GetActionRequiresGoldCost().Get();
                        sText += kText.toUTF8();
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x29d1c90
void GreatPeople::GetActionEffectText(GreatPersonIndividualTypes eIndividual, String::Basic& sText,
                                      bool bIncludePastGreatWorks) const {
    sText = "";
    if (eIndividual != static_cast<GreatPersonIndividualTypes>(-1)) {
        Game::Instance* const pkGame = Context::Globals::GetGame();
        const auto* const pkIndividualInfo = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
        if (pkGame != nullptr && pkIndividualInfo != nullptr) {
            if (pkIndividualInfo->GetActionEffectTextOverride() != nullptr) {
                sText = Localization::Lookup(pkIndividualInfo->GetActionEffectTextOverride()).toUTF8();
                return;
            }

            const auto* const pkClassInfo = pkIndividualInfo->GetGreatPersonClassReference();
            if (pkClassInfo == nullptr) return;
            const auto* const pkUnitInfo = pkClassInfo->GetUnitReference();
            if (pkUnitInfo == nullptr) return;
            auto* const pkGameEffects = pkGame->GetGameEffects();
            if (pkGameEffects == nullptr) return;

            if (pkUnitInfo->IsFoundReligion()) {
                sText += Localization::Lookup("LOC_GREATPERSON_ACTION_EFFECT_FOUND_RELIGION").toUTF8();
            }

            if (pkIndividualInfo->GetGreatWorkCollection().GetCount() != 0) {
                if (bIncludePastGreatWorks || Culture::Get().CanAddGreatWork(eIndividual)) {
                    for (const auto* const pkGreatWorkInfo : pkIndividualInfo->GetGreatWorkCollection()) {
                        if (pkGreatWorkInfo != nullptr) {
                            const GreatWorkTypes eGreatWork = static_cast<GreatWorkTypes>(pkGreatWorkInfo->GetCollectionIndex());
                            const bool bAlreadyCreated = Culture::Get().HasGreatWorkBeenCreated(eGreatWork);
                            if (bIncludePastGreatWorks || !bAlreadyCreated) {
                                const auto* const pkGreatWorkObjectInfo = pkGreatWorkInfo->GetGreatWorkObjectReference();
                                if (pkGreatWorkObjectInfo == nullptr) continue;
                                if (sText.GetLength() > 0) {
                                    sText += "[NEWLINE]";
                                }
                                Localization::String sTemp = Localization::Lookup("LOC_GREATPERSON_ACTION_EFFECT_GREAT_WORK_OBJECT");
                                sTemp << pkGreatWorkInfo->GetName();
                                sTemp << pkGreatWorkObjectInfo->GetIconString();
                                sTemp << pkGreatWorkObjectInfo->GetName();
                                sText += sTemp.toUTF8();
                            }
                        }
                    }
                }
            }

            const auto& kTextProvider = pkGameEffects->GetTextProvider();
            const auto& kDatabaseUtility = pkGameEffects->GetDatabaseUtility();
            auto modifiers = kDatabaseUtility.GetModifierDefinitions(
                GameEffects::DatabaseUtility::GetGreatPersonIndividualActionModifiersSql(), pkIndividualInfo->GetGreatPersonIndividualType());
            for (auto& kModifierInfo : modifiers) {
                String::Basic sModifierText(kTextProvider.GetSummary(kModifierInfo->GetId()).toUTF8());
                if (sModifierText.GetLength() > 0) {
                    if (sText.GetLength() > 0) {
                        sText += " ";
                    }
                    sText += sModifierText;
                }
            }
        }
    }
}

// Linux XP2 RVA 0x29d2040
bool GreatPeople::HasPassiveEffect(GameCore::GreatPersonIndividualTypes eIndividual) const {
    if (eIndividual != GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL) {
        Game::Instance * const pkGame = Context::Globals::GetGame();
        const auto * const pkIndividualInfo = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
        if (pkGame && pkIndividualInfo) {
            GameEffects::Instance * const pkGameEffects = pkGame->GetGameEffects();
            if (pkGameEffects) {
                const GameEffects::DatabaseUtility & kDatabaseUtility = pkGameEffects->GetDatabaseUtility();
                const auto kModifiers = kDatabaseUtility.GetModifierDefinitions(
                    GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql(),
                    pkIndividualInfo->GetGreatPersonIndividualType());
                if (!kModifiers.empty()) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Linux XP2 RVA 0x29d20e0
void GreatPeople::GetPassiveNameText(GreatPersonIndividualTypes eIndividual, String::Basic& sText) const {
    sText = "";
    if (eIndividual != static_cast<GreatPersonIndividualTypes>(-1)) {
        Game::Instance * const pkGame = Context::Globals::GetGame();
        const auto * const pkIndividualInfo = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
        if (pkGame && pkIndividualInfo) {
            if (pkIndividualInfo->GetBirthNameTextOverride()) {
                sText = Localization::Lookup(pkIndividualInfo->GetBirthNameTextOverride()).toUTF8();
            } else {
                GameEffects::Instance * const pkGameEffects = pkGame->GetGameEffects();
                if (pkGameEffects) {
                    const GameEffects::DatabaseUtility & kDatabaseUtility = pkGameEffects->GetDatabaseUtility();
                    const auto kModifiers = kDatabaseUtility.GetModifierDefinitions(
                        GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql(),
                        pkIndividualInfo->GetGreatPersonIndividualType());
                    if (!kModifiers.empty()) {
                        sText = Localization::Lookup("LOC_GREATPERSON_PASSIVE_NAME_DEFAULT").toUTF8();
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x29d2240
void GreatPeople::GetPassiveEffectText(GreatPersonIndividualTypes eIndividual, String::Basic& sText) const {
    sText = "";
    if (eIndividual != static_cast<GreatPersonIndividualTypes>(-1)) {
        auto* const pkGame = Context::Globals::GetGame();
        const auto* const pkIndividualInfo = Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
        if (pkGame && pkIndividualInfo) {
            if (pkIndividualInfo->GetBirthEffectTextOverride()) {
                sText = Localization::Lookup(pkIndividualInfo->GetBirthEffectTextOverride()).toUTF8();
            } else {
                auto* const pkGameEffects = pkGame->GetGameEffects();
                if (pkGameEffects) {
                    const auto& kTextProvider = pkGameEffects->GetTextProvider();
                    const auto& kDatabaseUtility = pkGameEffects->GetDatabaseUtility();
                    auto kModifiers = kDatabaseUtility.GetModifierDefinitions(GameEffects::DatabaseUtility::GetGreatPersonIndividualBirthModifiersSql(), pkIndividualInfo->GetGreatPersonIndividualType());
                    for (auto& kModifierInfo : kModifiers) {
                        String::Basic sModifierText(kTextProvider.GetSummary(kModifierInfo->GetId()).toUTF8());
                        if (sModifierText.GetLength() > 0) {
                            if (sText.GetLength() > 0) {
                                sText += " ";
                            }
                            sText += sModifierText;
                        }
                    }
                }
            }
        }
    }
}

// Linux XP2 RVA 0x29d0a00
GameCore::PlotCoord GreatPeople::GetBestSpawnLocation(
        GameCore::GreatPersonClassTypes eClass, GameCore::PlayerTypes eRecipient) const {
    GameCore::PlotCoord kResult;
    kResult.SetInvalid();
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        GameCore::Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
    if (pClassInfo) {
        const GameCore::Definition::Unit *const pUnitInfo = pClassInfo->GetUnitReference();
        const GameCore::Definition::District *const pDistrictInfo = pClassInfo->GetDistrictReference();
        if (pUnitInfo && pDistrictInfo) {
            const GameCore::DomainTypes eDomain =
                GameCore::Definition::Utility::NameToDomainType(pUnitInfo->GetDomainHash());
            const GameCore::DistrictTypes eRequiredDistrict =
                static_cast<GameCore::DistrictTypes>(pDistrictInfo->GetCollectionIndex());
            const GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(eRecipient);
            if (eDomain == GameCore::DomainTypes::DOMAIN_LAND) {
                int iHighestPopulation = (-2147483647 - 1);
                for (const GameCore::City::Instance &kCity : kPlayer.GetCities()) {
                    if (!kCity.GetDistricts().HasDistrict(eRequiredDistrict, true, false)) continue;
                    if (kCity.GetPopulation() <= iHighestPopulation) continue;
                    iHighestPopulation = kCity.GetPopulation();
                    kResult = kCity.GetLocation();
                }
                if (!kResult.IsValid()) {
                    const GameCore::City::Instance *const pCapital = kPlayer.GetCities().GetCapitalCity();
                    if (pCapital)
                        kResult = pCapital->GetLocation();
                    else
                        kResult = GameCore::Context::Globals::GetPlayer(eRecipient).GetStartingValues().GetLocation();
                }
            } else if (eDomain == GameCore::DomainTypes::DOMAIN_SEA) {
                int iHighestPopulation = (-2147483647 - 1);
                GameCore::PlotCoord kBestHarbor;
                kBestHarbor.SetInvalid();
                GameCore::PlotCoord kBestOther;
                kBestOther.SetInvalid();
                for (const GameCore::District::Instance &kDistrict : kPlayer.GetDistricts()) {
                    const GameCore::Map::Plot::Instance *const pPlot = kDistrict.GetPlot();
                    const GameCore::Definition::District *const pDistrictDefinition =
                        GameCore::Definitions::GetDistrictDefinitions().At(static_cast<uint>(kDistrict.GetType()));
                    if (pPlot && pDistrictDefinition && !pDistrictDefinition->IsInternalOnly()) {
                        if (!pPlot->GetCityAttributes().IsDomainValid(static_cast<GameCore::DomainMask>(1))) continue;
                        const GameCore::City::Instance *const pCity = kDistrict.GetCity();
                        if (!pCity) continue;
                        if (kDistrict.GetMilitaryDomain() == GameCore::DomainTypes::DOMAIN_SEA) {
                            if (pCity->GetPopulation() > iHighestPopulation) {
                                iHighestPopulation = pCity->GetPopulation();
                                kBestHarbor = pPlot->GetLocation();
                            }
                        } else {
                            kBestOther = pPlot->GetLocation();
                        }
                    }
                }
                if (kBestHarbor.IsValid()) kResult = kBestHarbor;
                else if (kBestOther.IsValid()) kResult = kBestOther;
            }
        }
    }
    return kResult;
}

// Linux XP2 RVA 0x29d2450
GameCore::GreatPersonClassTypes GreatPeople::GreatPersonClassTypeForUnitHash(uint32 unitHash) const {
    const auto & greatClassDefs = GameCore::Definitions::GetGreatPersonClassDefinitions();
    auto iter = greatClassDefs.begin();
    while (iter != greatClassDefs.end()) {
        if ((*iter)->GetUnitTypeHash() == unitHash)
            return static_cast<GameCore::GreatPersonClassTypes>((*iter)->GetCollectionIndex());
        ++iter;
    }
    return GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS;
}

// Linux XP2 RVA 0x29d24b0
GameCore::PlayerTypes GreatPeople::GetPersonBeenRecruitedBy(GameCore::GreatPersonIndividualTypes eIndividual) const {
    for (const TimelineEntry & kEntry : m_vPastTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual) return kEntry.m_eClaimant;
    }
    return GameCore::PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x29d2500
bool GreatPeople::IsPersonAnywhereInTimeline(GameCore::GreatPersonIndividualTypes eIndividual) const {
    for (const TimelineEntry & kEntry : m_vPastTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual) return true;
    }
    for (const TimelineEntry & kEntry : m_vPresentTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29d2580
bool GreatPeople::IsPersonClaimedAnywhereInTimeline(GameCore::GreatPersonIndividualTypes eIndividual,
                                                     GameCore::PlayerTypes ePlayer) const {
    for (const TimelineEntry & kEntry : m_vPastTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual && kEntry.m_eClaimant == ePlayer) return true;
    }
    for (const TimelineEntry & kEntry : m_vPresentTimeline.get()) {
        if (kEntry.m_eIndividual == eIndividual && kEntry.m_eClaimant == ePlayer) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29d2620
int GreatPeople::CountPeopleAnywhereInTimeline(GameCore::GreatPersonClassTypes eClassFilter) const {
    int iCount = 0;
    for (const TimelineEntry & kEntry : m_vPastTimeline.get()) {
        if (kEntry.IsValid() && (eClassFilter == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS ||
                                 kEntry.m_eClass == eClassFilter)) ++iCount;
    }
    for (const TimelineEntry & kEntry : m_vPresentTimeline.get()) {
        if (kEntry.IsValid() && (eClassFilter == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS ||
                                 kEntry.m_eClass == eClassFilter)) ++iCount;
    }
    return iCount;
}

// Linux XP2 RVA 0x29d26f0
int GreatPeople::GetMaximumPeopleAllowedInTimeline(GameCore::GreatPersonClassTypes eClass,
                                                    bool bIgnoreClassMaximums) const {
    int iMaximum = 0x7fffffff;
    if (!bIgnoreClassMaximums) {
        const GameCore::Map::Instance *const pMap = GameCore::Context::Globals::GetMap();
        if (!pMap) return 0;
        const GameCore::Definition::Map *const pMapSizeInfo =
            GameCore::Definitions::GetMapDefinitions().At(static_cast<uint>(pMap->GetMapSize()));
        if (!pMapSizeInfo) return 0;
        for (const GameCore::Definition::Map_GreatPersonClass *const pMapClassInfo :
                pMapSizeInfo->GetGreatPersonClassesReference()) {
            if (!pMapClassInfo || !pMapClassInfo->GetMaxWorldInstances().IsValid()) continue;
            const GameCore::Definition::GreatPersonClass *const pClassInfo =
                pMapClassInfo->GetGreatPersonClassReference();
            if (pClassInfo) {
                const GameCore::GreatPersonClassTypes eRestrictedClass =
                    static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
                if (eRestrictedClass == eClass) {
                    const int iMaximumByMap = pMapClassInfo->GetMaxWorldInstances().Get();
                    if (iMaximumByMap < iMaximum) iMaximum = iMaximumByMap;
                }
            }
        }
    }
    const GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
    if (!pGame) return 0;

    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        GameCore::Definitions::GetGreatPersonClassDefinitions().At(static_cast<uint>(eClass));
    if (!pClassInfo) return 0;
    const GameCore::Definition::Unit *const pUnitInfo = pClassInfo->GetUnitReference();
    if (!pUnitInfo) return 0;

    if (pUnitInfo->IsFoundReligion()) {
        int iTotalFollowerBeliefs = 0;
        int iTotalOtherBeliefs = 0;
        for (const GameCore::Definition::Belief *const pBeliefInfo :
                GameCore::Definitions::GetBeliefDefinitions()) {
            const GameCore::BeliefClassTypes eBeliefClass =
                GameCore::Definition::Utility::NameToBeliefClassType(pBeliefInfo->GetBeliefClassTypeHash());
            if (eBeliefClass == GameCore::BeliefClassTypes::BELIEF_CLASS_FOLLOWER) ++iTotalFollowerBeliefs;
            else if (eBeliefClass != GameCore::BeliefClassTypes::NO_BELIEF_CLASS) ++iTotalOtherBeliefs;
        }

        const int iMaximumByBeliefs = std::min(iTotalOtherBeliefs, iTotalFollowerBeliefs);
        iMaximum = std::min(iMaximum, iMaximumByBeliefs);
    }
    return iMaximum;
}

// Linux XP2 RVA 0x29d28d0
void GreatPeople::FindNewPeopleCandidates(GameCore::GreatPersonClassTypes eClass,
        GameCore::EraTypes eEra, bool bIgnoreClassMaximums,
        GameCore::PlayerTypes eIntendedRecipient, CandidateList & vCandidates) const {
    vCandidates.clear();
    if (eClass == GameCore::GreatPersonClassTypes::NO_GREAT_PERSON_CLASS ||
        eEra == GameCore::EraTypes::NO_ERA) return;
    if (CountPeopleAnywhereInTimeline(eClass) >=
        GetMaximumPeopleAllowedInTimeline(eClass, bIgnoreClassMaximums)) return;
    for (const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo :
            GameCore::Definitions::GetGreatPersonIndividualDefinitions()) {
        if (!pIndividualInfo) continue;
        const GameCore::Definition::GreatPersonClass *const pClassInfo =
            pIndividualInfo->GetGreatPersonClassReference();
        if (!pClassInfo || static_cast<uint>(eClass) != pClassInfo->GetCollectionIndex()) continue;
        if (!pIndividualInfo->GetEraReference() ||
            static_cast<uint>(eEra) != pIndividualInfo->GetEraReference()->GetCollectionIndex()) continue;
        const GameCore::GreatPersonIndividualTypes eIndividual =
            static_cast<GameCore::GreatPersonIndividualTypes>(pIndividualInfo->GetCollectionIndex());
        if (pClassInfo->IsGenerateDuplicateIndividuals()) {
            if (eIntendedRecipient == GameCore::PlayerTypes::NO_PLAYER) continue;
            if (IsPersonClaimedAnywhereInTimeline(eIndividual, eIntendedRecipient)) continue;
        } else {
            if (IsPersonAnywhereInTimeline(eIndividual)) continue;
        }
        vCandidates.push_back(eIndividual, 1);
    }
}

// Linux XP2 RVA 0x29d2a30
const GreatPeople::TimelineEntry GreatPeople::RollNewPerson(
        GameCore::GreatPersonClassTypes eClass, GameCore::EraTypes eMinimumEra,
        bool bIgnoreClassMaximums, GameCore::PlayerTypes eIntendedRecipient) {
    CandidateList vCandidates;
    GameCore::EraTypes eCandidateEra = eMinimumEra;
    GameCore::EraTypes ePreviousEra = GameCore::EraTypes::NO_ERA;
    while (vCandidates.size() == 0 && eCandidateEra != GameCore::EraTypes::NO_ERA &&
           eCandidateEra != ePreviousEra) {
        FindNewPeopleCandidates(eClass, eCandidateEra, bIgnoreClassMaximums,
                                eIntendedRecipient, vCandidates);
        ePreviousEra = eCandidateEra;
        eCandidateEra = GameCore::Rules::Era::Get().GetNextEra(eCandidateEra);
    }
    if (vCandidates.size() <= 0) return TimelineEntry();
    GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
    auto kRandomDelegate = fastdelegate::MakeDelegate(pGame, &GameCore::Game::Instance::GetRandNum);
    const GameCore::GreatPersonIndividualTypes eIndividual =
        vCandidates.ChooseAtRandom(&kRandomDelegate, "Generating a random new Great Person");
    const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pIndividualInfo) return TimelineEntry();
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return TimelineEntry();
    const GameCore::GreatPersonClassTypes eActualClass =
        static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
    const GameCore::EraTypes eEra = static_cast<GameCore::EraTypes>(
        pIndividualInfo->GetEraReference()->GetCollectionIndex());
    return TimelineEntry(eIndividual, eActualClass, eEra, CalculatePersonCost(eActualClass, eEra));
}

// Linux XP2 RVA 0x29d2bb0
int GreatPeople::CalculatePersonCost(GameCore::GreatPersonClassTypes, GameCore::EraTypes eEra) const {
    int iCost = 0x7fffffff;
    const GameCore::Definition::Era *const pEraInfo =
        GameCore::Definitions::GetEraDefinitions().At(static_cast<uint>(eEra));
    if (pEraInfo) iCost = pEraInfo->GetGreatPersonBaseCost();
    GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
    const GameCore::Configuration::Game::Instance & kGameConfig =
        GameCore::Context::Globals::GetContext()->GetConfiguration();
    const GameCore::Definition::Era *const pGameStartEraInfo =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(kGameConfig.GetStartEra()));
    if (pGame && pGameStartEraInfo) {
        const GameCore::EraTypes eGameCurrentEra = GameCore::Game::Eras::Get().GetCurrentEra();
        const GameCore::EraTypes eGameStartEra =
            static_cast<GameCore::EraTypes>(pGameStartEraInfo->GetCollectionIndex());
        if (eGameCurrentEra != GameCore::EraTypes::NO_ERA &&
            eGameStartEra != GameCore::EraTypes::NO_ERA && eGameCurrentEra != eGameStartEra &&
            eEra != eGameCurrentEra &&
            GameCore::Rules::Era::Get().GetMaxEra(eEra, eGameCurrentEra) == eEra) {
            uint32 iEraDifference = 0;
            GameCore::EraTypes eEraCheck = eGameCurrentEra;
            while (eEraCheck != eEra && eEraCheck != GameCore::Rules::Era::Get().GetLastEra() &&
                   iEraDifference <= GameCore::Definitions::GetEraDefinitions().GetCount()) {
                ++iEraDifference;
                eEraCheck = GameCore::Rules::Era::Get().GetNextEra(eEraCheck);
            }
            const int iPercentIncreasePerEra = 30;
            for (uint i = 0; i < iEraDifference; ++i)
                iCost += static_cast<int>((iCost * iEraDifference * iPercentIncreasePerEra) / 100);
        }
    }
    iCost = GameCore::Rules::Economic::Get().AdjustForGameSpeed(iCost);
    const int iPurchaseDivisor = GameCore::Context::Globals::GetParameters()->PURCHASE_DIVISOR();
    return iCost - iCost % iPurchaseDivisor;
}

// Linux XP2 RVA 0x29d2d30
GameCore::EraTypes GreatPeople::CalculateNewPersonEra() const {
    if (!GameCore::Context::Globals::GetGame()) return GameCore::EraTypes::NO_ERA;
    return GameCore::Game::Eras::Get().GetCurrentEra();
}

// Linux XP2 RVA 0x29d2d50
void GreatPeople::Reset() {
    m_bTimelineInitialized = false;
    const unsigned count = Definitions::GetGreatPersonClassDefinitions().GetCount();
    m_vPastTimeline.edit().clear();
    m_vPresentTimeline.edit().clear();
    m_vPresentTimeline.edit().resize(count, TimelineEntry{});
    for (unsigned i = 0; i < count; ++i)
        m_vPresentTimeline.edit().at(i).m_eClass = static_cast<GreatPersonClassTypes>(i);
    m_vRejectionList.edit().clear();
    m_vGuaranteeList.edit().clear();
}

// Linux XP2 RVA 0x29cf4e0
void GreatPeople::InitializeTimeline() {
    if (m_bTimelineInitialized.get()) return;
    const GameCore::Configuration::Game::Instance & kGameConfig =
        GameCore::Context::Globals::GetContext()->GetConfiguration();
    const GameCore::Definition::Era *const pGameStartEraInfo =
        GameCore::Definitions::GetEraDefinitions().Find(static_cast<uint>(kGameConfig.GetStartEra()));
    if (!pGameStartEraInfo) return;
    const GameCore::EraTypes eGameStartEra = static_cast<GameCore::EraTypes>(pGameStartEraInfo->GetCollectionIndex());
    if (eGameStartEra == GameCore::EraTypes::NO_ERA) return;
    for (GameCore::Definition::GreatPersonClass *const pClassInfo :
            GameCore::Definitions::GetGreatPersonClassDefinitions()) {
        if (!pClassInfo->IsAvailableInTimeline()) continue;
        const GameCore::GreatPersonClassTypes eClass =
            static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
        const TimelineEntry kPerson = RollNewPerson(eClass, eGameStartEra, false,
            GameCore::PlayerTypes::NO_PLAYER);
        if (!kPerson.IsValid()) continue;
        LogPersonAddedToPresentTimeline(kPerson);
        m_vPresentTimeline.edit()[static_cast<uint>(eClass)] = kPerson;
    }
    GameCore::Reporting::Event::Send(0x49ebbfc5);
}

// Linux XP2 RVA 0x29d2e60
void GreatPeople::OnGreatPersonPointsChanged(GameCore::Player::Instance *pPlayer,
        GameCore::GreatPersonClassTypes eClass, GameCore::FixedPoint, GameCore::FixedPoint) {
    if (!pPlayer || !pPlayer->GetGreatPeoplePoints().CanEarnPoints()) return;
    TimelineEntry *const pEntry = EditAvailablePerson(eClass);
    if (!pEntry || !pEntry->IsValid()) return;
    GameCore::FixedPoint xBestPoints(-1);
    GameCore::PlayerTypes eBestPlayer = GameCore::PlayerTypes::NO_PLAYER;
    const GameCore::Player::List & kAlivePlayers = GameCore::Context::Globals::GetPlayerManager().GetAlive();
    for (GameCore::Player::Instance *const pCandidate : kAlivePlayers) {
        if (!CanClaimPerson(pCandidate->GetID(), pEntry->m_eIndividual)) continue;
        const GameCore::FixedPoint xPoints =
            pCandidate->GetGreatPeoplePoints().GetPointsTotal(eClass);
        if (xPoints > xBestPoints) {
            xBestPoints = xPoints;
            eBestPlayer = pCandidate->GetID();
        }
    }
    if (eBestPlayer == pPlayer->GetID()) ClaimPerson(pPlayer->GetID(), pEntry->m_eIndividual);
}

// Linux XP2 RVA 0x29d2fc0
void GreatPeople::OnGameEraChanged(GameCore::EraTypes, GameCore::EraTypes eNewEra) {
    if (eNewEra != GameCore::EraTypes::NO_ERA)
        CheckGuarantees(eNewEra, GameCore::PlayerTypes::NO_PLAYER);
}

// Linux XP2 RVA 0x29d2fe0
void GreatPeople::OnPlayerEraChanged(GameCore::PlayerTypes ePlayer, GameCore::EraTypes,
                                     GameCore::EraTypes eNewEra) {
    if (ePlayer != GameCore::PlayerTypes::NO_PLAYER && eNewEra != GameCore::EraTypes::NO_ERA)
        CheckGuarantees(eNewEra, ePlayer);
}

// Linux XP2 RVA 0x29d00f0
bool GreatPeople::RemoveAndReplacePerson(TimelineEntry & kPersonEntry) {
    if (!kPersonEntry.IsValid()) return false;

    const auto eIndividual = kPersonEntry.m_eIndividual;
    const auto eClass = kPersonEntry.m_eClass;
    const auto eEra = kPersonEntry.m_eEra;
    m_vPastTimeline.edit().push_back(kPersonEntry);
    TimelineEntry kVacantEntry;
    kVacantEntry.m_eClass = eClass;
    m_vPresentTimeline.edit()[static_cast<uint>(eClass)] = kVacantEntry;
    const auto eNextPersonEra = GameCore::Rules::Era::Get().GetMaxEra(CalculateNewPersonEra(), eEra);
    const TimelineEntry kNextPerson = RollNewPerson(eClass, eNextPersonEra, false, GameCore::PlayerTypes::NO_PLAYER);
    if (kNextPerson.IsValid()) {
        LogPersonAddedToPresentTimeline(kNextPerson);
        m_vPresentTimeline.edit()[static_cast<uint>(eClass)] = kNextPerson;
    }
    // XP2 compacts the rejections without erasing the tail.
    eastl::remove_if(m_vRejectionList.edit().begin(), m_vRejectionList.edit().end(),
        // Linux XP2 RVA 0x29d3580
        [eIndividual](RejectionEntry& entry) {
            return eIndividual == entry.m_eIndividual;
        });
    return true;
}

// Linux XP2 RVA 0x29cfb30
bool GreatPeople::GrantPerson(TimelineEntry & kPersonEntry, GameCore::PlayerTypes eRecipient,
        const NewPersonInitializationParameters kParams) {
    if (!kPersonEntry.IsValid()) return false;
    bool bSuccess = false;
    GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
    if (!pGame) return false;
    kPersonEntry.m_eClaimant = eRecipient;
    kPersonEntry.m_iTurnGranted = pGame->GetCurrentGameTurn();
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(eRecipient);
    const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(
            static_cast<uint>(kPersonEntry.m_eIndividual));
    if (!pIndividualInfo) return false;
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return false;
    const GameCore::Definition::Unit *const pUnitInfo = pClassInfo->GetUnitReference();
    if (!pUnitInfo) return false;
    const GameCore::UnitTypes eUnitType =
        static_cast<GameCore::UnitTypes>(pUnitInfo->GetCollectionIndex());
    const GameCore::PlotCoord kLocation = GetBestSpawnLocation(kPersonEntry.m_eClass, eRecipient);
    if (!kLocation.IsValid()) return false;
    GameCore::Unit::Instance *const pUnit = GameCore::Unit::Manager::Edit().InitUnit(
        &kPlayer, eUnitType, GameCore::PlotCoord());
    if (pUnit) {
        const GameCore::GreatPersonIndividualTypes eIndividual = kPersonEntry.m_eIndividual;
        const GameCore::GreatPersonClassTypes eClass = kPersonEntry.m_eClass;
        const int iActionCharges = pIndividualInfo->GetActionCharges();
        bSuccess = true;
        pUnit->EditGreatPerson().Set(kPersonEntry.m_eIndividual, kPersonEntry.m_eClass, iActionCharges);
        GameCore::Unit::Placement::Set(pUnit, kLocation, 1, 0);
        if (kParams.bDepleteMovement) pUnit->FinishMoves();
        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitInitialized.Dispatch(pUnit, nullptr);
        GameCore::AI::GameModifierAnalysis treeTrigger;
        treeTrigger.UnitList.push_back(pUnit->GetID());
        LogPersonGrantedToPlayer(kPersonEntry);
        if (kParams.bBypassPresentTimeline) m_vPastTimeline.edit().push_back(kPersonEntry);
        else RemoveAndReplacePerson(kPersonEntry);
        GameCore::Game::Signals& kGameSignals = GameCore::Context::Globals::GetGame()->GetSignals();
        kGameSignals.OnGreatPersonCreated.Dispatch(
            pUnit, eIndividual, kParams.ePatronageYield, kParams.iPatronagePercent);
        if (!(pUnit->GetGreatPerson().HasPassiveEffect() &&
              pUnit->GetGreatPerson().GetGreatPersonEra() != GameCore::EraTypes::NO_ERA &&
              pUnit->GetGreatPerson().GetGreatPersonEraChronologyIndex() + 1 >=
                  static_cast<int>(kPlayer.GetEra()))) {
            kPlayer.GetSignals().OnAiUnitEvent.Dispatch(
                GameCore::AI::AI_EVENT_MANAGE_GREAT_PERSON, &treeTrigger);
        }
        GameCore::Reporting::Event::Send(0x8dfa08b7u,
            pUnit->GetComponentID(), static_cast<int>(eClass),
            static_cast<int>(eIndividual));
        GameCore::Reporting::Event::Send(0x49ebbfc5);
        CheckGuarantees(GameCore::EraTypes::NO_ERA, GameCore::PlayerTypes::NO_PLAYER);
    }
    return bSuccess;
}

// Linux XP2 RVA 0x29d3060
bool GreatPeople::CreatePerson(GameCore::PlayerTypes eRecipient,
        GameCore::GreatPersonIndividualTypes eIndividual, const GameCore::PlotCoord &kLocation) {
    eIndividual = GameCore::Types::GetIndex(eIndividual);
    if (eIndividual == GameCore::GreatPersonIndividualTypes::NO_GREAT_PERSON_INDIVIDUAL) return false;
    GameCore::Context::Globals::GetGame();
    GameCore::Player::Instance & kPlayer = GameCore::Context::Globals::GetPlayer(eRecipient);
    const GameCore::Definition::GreatPersonIndividual *const pIndividualInfo =
        GameCore::Definitions::GetGreatPersonIndividualDefinitions().At(static_cast<uint>(eIndividual));
    if (!pIndividualInfo) return false;
    const GameCore::Definition::GreatPersonClass *const pClassInfo =
        pIndividualInfo->GetGreatPersonClassReference();
    if (!pClassInfo) return false;
    const GameCore::Definition::Unit *const pUnitInfo = pClassInfo->GetUnitReference();
    if (!pUnitInfo) return false;
    const GameCore::UnitTypes eUnitType =
        static_cast<GameCore::UnitTypes>(pUnitInfo->GetCollectionIndex());
    GameCore::Unit::Instance *const pUnit = GameCore::Unit::Manager::Edit().InitUnit(
        &kPlayer, eUnitType, GameCore::PlotCoord());
    if (!pUnit) return false;
    (void)kPlayer.GetEra();
    const GameCore::GreatPersonClassTypes eClass =
        static_cast<GameCore::GreatPersonClassTypes>(pClassInfo->GetCollectionIndex());
    const int iActionCharges = pIndividualInfo->GetActionCharges();
    pUnit->EditGreatPerson().Set(eIndividual, eClass, iActionCharges);
    if (GameCore::Unit::Placement::Set(pUnit, kLocation, 1, 0)) {
        GameCore::AI::GameModifierAnalysis treeTrigger;
        treeTrigger.UnitList.push_back(pUnit->GetID());
        GameCore::Game::Signals& kSignals = GameCore::Context::Globals::GetGame()->GetSignals();
        kSignals.OnUnitInitialized.Dispatch(pUnit, nullptr);
        kSignals.OnGreatPersonCreated.Dispatch(pUnit, eIndividual, GameCore::YieldTypes::NO_YIELD, 0);
        if (!(pUnit->GetGreatPerson().HasPassiveEffect() &&
              pUnit->GetGreatPerson().GetGreatPersonEra() != GameCore::EraTypes::NO_ERA &&
              pUnit->GetGreatPerson().GetGreatPersonEraChronologyIndex() + 1 >=
                  static_cast<int>(kPlayer.GetEra()))) {
            kPlayer.GetSignals().OnAiUnitEvent.Dispatch(
                GameCore::AI::AI_EVENT_MANAGE_GREAT_PERSON, &treeTrigger);
        }
        GameCore::Reporting::Event::Send(0x8dfa08b7u,
            pUnit->GetComponentID(), static_cast<int>(eClass), static_cast<int>(eIndividual));
        return true;
    }
    GameCore::Unit::Manager::Edit().DestroyUnit(pUnit, false);
    return false;
}

// Linux XP2 RVA 0x29cf630
void GreatPeople::CheckGuarantees(GameCore::EraTypes eNewEra,
                                  GameCore::PlayerTypes ePlayerFilter) {
    GuaranteeList aTempList = m_vGuaranteeList.edit();
    m_vGuaranteeList.edit().clear();
    for (GuaranteeEntry kGuarantee : aTempList) {
        bool bIsMatch = eNewEra == kGuarantee.m_eEra;
        bool bKeepInList = true;
        if (bIsMatch) {
            if (ePlayerFilter == GameCore::PlayerTypes::NO_PLAYER ||
                ePlayerFilter == kGuarantee.m_ePlayer) {
                if (kGuarantee.m_eEra == GameCore::EraTypes::NO_ERA &&
                    CountPeopleReceivedByPlayer(kGuarantee.m_eClass, kGuarantee.m_ePlayer) > 0) {
                    bKeepInList = false;
                } else if (!IsClassAvailable(kGuarantee.m_eClass)) {
                    const GameCore::EraTypes eEra = GameCore::Types::GetIndex(
                        GameCore::Context::Globals::GetConfiguration()->GetStartEra());
                    const GameCore::Definition::StartEra *const pStartEra =
                        GameCore::Definitions::GetStartEraDefinitions().At(static_cast<uint>(eEra));
                    const GameCore::Definition::GreatPersonClass *const pClassInfo =
                        GameCore::Definitions::GetGreatPersonClassDefinitions().At(
                            static_cast<uint>(kGuarantee.m_eClass));
                    if (pStartEra && pStartEra->IsObsoleteReligion() && pClassInfo &&
                        pClassInfo->GetUnitReference()->IsFoundReligion()) {
                        bKeepInList = false;
                    } else {
                        TimelineEntry kNewPerson = RollNewPerson(kGuarantee.m_eClass,
                            GameCore::Rules::Era::Get().GetFirstEra(), true, kGuarantee.m_ePlayer);
                        if (kNewPerson.IsValid()) {
                            NewPersonInitializationParameters kParams;
                            kParams.bBypassPresentTimeline = true;
                            const bool bPersonAwarded =
                                GrantPerson(kNewPerson, kGuarantee.m_ePlayer, kParams);
                            if (bPersonAwarded) bKeepInList = false;
                        }
                    }
                } else {
                    const int iMaxAllowedInGame =
                        GetMaximumPeopleAllowedInTimeline(kGuarantee.m_eClass, false);
                    if (iMaxAllowedInGame == CountPeopleAnywhereInTimeline(kGuarantee.m_eClass)) {
                        const bool bPersonAwarded =
                            AwardFreePersonByClass(kGuarantee.m_ePlayer, kGuarantee.m_eClass);
                        if (bPersonAwarded) bKeepInList = false;
                    }
                }
            }
        }
        if (bKeepInList) {
            m_vGuaranteeList.edit().push_back(kGuarantee);
        }
    }
}

// Linux XP2 RVA 0x29cf880
void GreatPeople::CheckLapsedClaims() {
    for (const auto& person : m_vPresentTimeline.edit()) {
        if (person.IsValid() && person.m_eClaimant != PlayerTypes::NO_PLAYER)
            RecruitPerson(person.m_eClaimant, person.m_eIndividual);
    }
}

// Linux XP2 RVA 0x29ce8e0
void GreatPeople::SubscribeToSignals() {
    GameCore::Game::Instance *const pGame = GameCore::Context::Globals::GetGame();
    if (!pGame) return;
    GameCore::Game::Signals & kSignals = pGame->GetSignals();
    m_onGreatPersonPointsChanged = kSignals.OnGreatPersonPointsChanged.Subscribe(
        GameCore::Message::Slot(this, &GreatPeople::OnGreatPersonPointsChanged));
    if (pGame->GetComponentByName("GameEras")) {
        m_onGameEraChanged = kSignals.OnGameEraChanged.Subscribe(
            GameCore::Message::Slot(this, &GreatPeople::OnGameEraChanged));
    } else {
        m_onPlayerChangeEra = kSignals.OnPlayerChangeEra.Subscribe(
            GameCore::Message::Slot(this, &GreatPeople::OnPlayerEraChanged));
    }
}

// Linux XP2 RVA 0x29ceb50
void GreatPeople::UnsubscribeFromSignals() {
    m_onGreatPersonPointsChanged.Unsubscribe();
    m_onGameEraChanged.Unsubscribe();
    m_onPlayerChangeEra.Unsubscribe();
}

// Linux XP2 RVA 0x29ceaa0
void GreatPeople::InitializeLogging() const {
    constexpr unsigned int logType = 0xcfaa18f0u;
    ::String::Basic sLogHeader(
        "Turn, Event, GP Individual, GP Class, GP Era, GP Cost, Recipient Player, Timeline Index");
    Context::Globals::GetLogging()->SetLogFileName(logType, L"Game_GreatPeople.csv", 0, sLogHeader.c_str());
    Context::Globals::GetLogging()->SetTypeEnabled(logType, true);
}

// Linux XP2 RVA 0x29d3040
void GreatPeople::LogPersonGrantedToPlayer(const TimelineEntry& entry) const {
    LogEvent("Granted to Player", entry);
}

// Linux XP2 RVA 0x29d2e40
void GreatPeople::LogPersonAddedToPresentTimeline(const TimelineEntry& entry) const {
    LogEvent("Added to Present Timeline", entry);
}

// Linux XP2 RVA 0x29d32c0
void GreatPeople::LogEvent(const char* sEvent, const TimelineEntry& entry) const {
    auto* log = Context::Globals::GetLogging()->GetLogFile(0xcfaa18f0u);
    if (!log || !log->IsEnabled()) return;
    const int turn = Context::Globals::GetGame()->GetCurrentGameTurn();
    ::String::Basic line("");
    line.Format("%d, %s, %s", turn, sEvent, entry.toLogString().c_str());
    log->Message(line.c_str());
}

} // namespace GameCore::Game

// Linux XP2 RVA 0x29d33c0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatPeople::TimelineEntry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x29d3410
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatPeople::RejectionEntry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// Linux XP2 RVA 0x29d3460
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Game::GreatPeople::GuaranteeEntry & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Game {

GreatPeople::TimelineEntry * GreatPeople::EditAvailablePerson(GameCore::GreatPersonIndividualTypes eIndividual) {
    for (TimelineEntry & kTimelineEntry : m_vPresentTimeline.edit()) {
        if (eIndividual == kTimelineEntry.m_eIndividual) return &kTimelineEntry;
    }
    return nullptr;
}

int GreatPeople::CountPeopleReceivedByPlayer(GameCore::EraTypes eEraFilter,
                                             GameCore::PlayerTypes eRecipient) const {
    int iCount = 0;
    for (const TimelineEntry & kTimelineEntry : m_vPastTimeline.get()) {
        if ((eEraFilter == GameCore::EraTypes::NO_ERA || kTimelineEntry.m_eEra == eEraFilter) &&
            kTimelineEntry.m_eClaimant == eRecipient)
            ++iCount;
    }
    return iCount;
}

} // namespace GameCore::Game
