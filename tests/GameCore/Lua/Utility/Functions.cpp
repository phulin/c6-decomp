#include "GameCore/Lua/Utility/Functions.hpp"

// XP2 test 0x2ce78a0 DumpCallStack
// XP2 test 0x2ce7ab0 CallAccumulator
// XP2 test 0x2ce7b30 CallAccumulator
// XP2 test 0x2ce7c40 GetPlotInstance
// XP2 test 0x2ce7c50 GetUnitInstance
// XP2 test 0x2ce7d10 GetUnitID
// XP2 test 0x2ce7e30 GetDistrictInstance
// XP2 test 0x2ce7ef0 GetDistrictID
// XP2 test 0x2ce8210 GetPlayerInstance
// XP2 test 0x2ce8360 GetNumberOrHash
// XP2 test 0x2ce84c0 TableToTypedVariantMap
// XP2 test 0x2ce84f0 TableToTypedVariantMap
// XP2 test 0x2ce8600 StringParamEquals
// XP2 test 0x2ce8660 AnyStringParamEquals
// XP2 test 0x2ce86c0 GetTableNumberOrHashValue
// XP2 test 0x2ce8750 GetTableValue
// XP2 test 0x2ce87a0 GetTableValue
// XP2 test 0x2ce8800 GetTableValue
// XP2 test 0x2ce8c60 RegisterScriptDataForUI

void checkLuaUtility(GameCore::Interfaces::IScriptSystem1& scripts) {
    using namespace GameCore::Lua::Utility;
    using Target = GameCore::Interfaces::IScriptSystem1::EventTarget;
    auto* args = scripts.CreateArgs();
    Data::TypedVariantMap value;
    value.SetVariant(1, 9);
    bool veto = true;
    bool stop = false;
    if (CallProcessor(&scripts, "Targets", args, value) || !value.FindVariant(2) ||
        !CallTestAll(&scripts, "Gate", args, veto) || veto ||
        CallTestAny(&scripts, "AutoPlayEndTurn", nullptr, stop) || !stop ||
        !SendLuaEvent(&scripts, Target::ALL, "Changed", args))
        throw std::logic_error("script return status and output must remain independent");
    scripts.DestroyArgs(args);
}
