#include "CivTech/Libs/AutoVariable/ToString_CommonTypes.h"

#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"

#include "CivTech/Libs/AutoVariable/FAutoVariable.h"

#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"

#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.h"

#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"

#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"

#include <memory>

#include <string>

#include <vector>

// Linux XP2 RVA 0x233ca50
AutoVariableString & operator<<(AutoVariableString & saveTo, const std::shared_ptr<GameEffects::IModifierDefinition> & readFrom) {
    saveTo.reserve(saveTo.size() + 256);
    saveTo.append_sprintf(
        "id=%s, typeId=%u, permanent=%i, runOnce=%i, ownerRequirementSetId=%s, subjectRequirementSetId=%s",
        readFrom->GetId().c_str(), readFrom->GetTypeId(), readFrom->IsPermanent(), readFrom->IsRunOnce(),
        readFrom->GetOwnerRequirementSetId().c_str(), readFrom->GetSubjectRequirementSetId().c_str());
    return saveTo;
}

// Linux XP2 RVA 0x233cb40
AutoVariableString & operator<<(AutoVariableString & saveTo, const std::shared_ptr<GameEffects::IModifierObject> & readFrom) {
    saveTo.reserve(saveTo.size() + 256);
    if (readFrom) {
        if (readFrom->IsTemporary()) saveTo += "IsTemporary, ";
        saveTo += "typeId=";
        saveTo << readFrom->GetTypeId();
        saveTo += ", ";
        saveTo += readFrom->ToString().c_str();
    } else {
        saveTo.append("NULL ModifierObjectReference");
    }
    return saveTo;
}

// Linux XP2 RVA 0x233ccb0
AutoVariableString & operator<<(AutoVariableString & saveTo,
        const std::vector<std::shared_ptr<GameEffects::IModifierObject>, GameEffects::Memory::Allocator<std::shared_ptr<GameEffects::IModifierObject>>> & readFrom) {
    AutoVariable::toStringVec(saveTo, readFrom);
    return saveTo;
}

// Linux XP2 RVA 0x233cc20
AutoVariableString & operator<<(AutoVariableString & saveTo, const Types::guid_t & readFrom) {
    saveTo.reserve(saveTo.size() + 64);
    saveTo.append_sprintf("{%08lX-%04hX-%04hX-%02hhX%02hhX-%02hhX%02hhX%02hhX%02hhX%02hhX%02hhX}",
        readFrom.data1, readFrom.data2, readFrom.data3, readFrom.data4[0], readFrom.data4[1],
        readFrom.data4[2], readFrom.data4[3], readFrom.data4[4], readFrom.data4[5],
        readFrom.data4[6], readFrom.data4[7]);
    return saveTo;
}
