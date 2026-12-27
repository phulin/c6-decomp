#include "String/BasicT.inl"
#include "GameCore/Optional.inl"
#include "GameCore/Utilities/Functions.hpp"
#include "GameCore/Definition/UnitOperation.inl"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/IndexList.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Operations/CoastalRaid.hpp"
#include "GameCore/Unit/Operations/Deploy.hpp"
#include "GameCore/Unit/Operations/FoundCity.hpp"
#include "GameCore/Unit/Operations/FoundReligion.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Unit/Operations/MakeTradeRoute.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"
#include "GameCore/Unit/Operations/RestRepair.hpp"
#include "GameCore/Unit/Operations/SpyZombify.hpp"
#include "GameCore/Unit/Operations/TeleportTo.hpp"
#include "GameCore/Unit/Operations/WMDStrike.hpp"
#include "GameCore/Unit/Operations/XP2/Pillage.hpp"
#include "GameCore/Unit/Operations/XP2/Repair.hpp"
#include "GameCore/Unit/Operations/XP3/CauseDisaster.hpp"
#include "GameCore/Unit/Operations/XP3/SacrificeUnit.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "au/GameCore/Definition/UnitOperation.cpp.h"

namespace GameCore::Definition {



// Linux XP2 RVA 0x22816d0
// Linux XP2 RVA 0x2281770
UnitOperation::~UnitOperation() = default;













// No XP2 copy: DWARF declares this getter but the library never emits it.
// The C++ World Congress script reads it in place of GameInfo.UnitOperations.
const char * UnitOperation::GetCategoryInUI() const {
    return m_CategoryInUI.IsValid() ? m_CategoryInUI.Get().c_str() : nullptr;
}



// Linux XP2 RVA 0x221cfe0
void UnitOperation::SetCategoryInUI(const char * categoryInUI) {
    if (categoryInUI) m_CategoryInUI = ::String::Basic(categoryInUI);
    else m_CategoryInUI.Clear();
}





// Linux XP2 RVA 0x221d060
void UnitOperation::SetDisabledHelp(const char * disabledHelp) {
    if (disabledHelp) m_DisabledHelp = ::String::Basic(disabledHelp);
    else m_DisabledHelp.Clear();
}









// Linux XP2 RVA 0x221d0c0
void UnitOperation::SetHelp(const char * help) {
    if (help) m_Help = ::String::Basic(help);
    else m_Help.Clear();
}





// Linux XP2 RVA 0x221d120
void UnitOperation::SetHotkeyId(const char * hotkeyId) {
    if (hotkeyId) m_HotkeyId = ::String::Basic(hotkeyId);
    else m_HotkeyId.Clear();
}



// Linux XP2 RVA 0x221d1a0
void UnitOperation::SetInterfaceMode(const char * interfaceMode) {
    if (interfaceMode) m_InterfaceMode = ::String::Basic(interfaceMode);
    else m_InterfaceMode.Clear();
}













// Linux XP2 RVA 0x221d210
void UnitOperation::SetOperationType(const char * operationType) {
    if (operationType) m_OperationType = operationType;
    else m_OperationType.Empty();
    m_OperationTypeHash = operationType ? GameCore::Utilities::MakeHash(operationType) : 0;
}

// Linux XP2 RVA 0x221d250
void UnitOperation::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = ::String::Basic(prereqCivic);
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x221d2c0
void UnitOperation::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = ::String::Basic(prereqTech);
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x221d330
void UnitOperation::SetSound(const char * sound) {
    if (sound) m_Sound = ::String::Basic(sound);
    else m_Sound.Clear();
}

// Linux XP2 RVA 0x221d3a0
void UnitOperation::SetTargetDistrict(const char * targetDistrict) {
    if (targetDistrict) m_TargetDistrict = ::String::Basic(targetDistrict);
    else m_TargetDistrict.Clear();
}













} // namespace GameCore::Definition
