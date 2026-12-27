#pragma once

#include "Libraries.hpp"

namespace hks {

enum AllocTypes { Alloc_Table_Hdr = 0, Alloc_Table_Hash = 1, Alloc_Table_Array = 2, Alloc_CClosure = 3, Alloc_Closure = 4, Alloc_IFunction_Hdr = 5, Alloc_IFunction_Constants = 6, Alloc_IFunction_Debug_LineInfo = 7, Alloc_IFunction_Debug_LocalInfo = 8, Alloc_IFunction_Debug_UpvalInfo = 9, Alloc_IFunction_Instructions = 10, Alloc_IFunction_Children = 11, Alloc_ByteCodeReader_Data = 12, Alloc_CharacterBuffer = 13, Alloc_State = 14, Alloc_State_APIStack = 15, Alloc_State_CallStack = 16, Alloc_State_Globals = 17, Alloc_Upvalue = 18, Alloc_Struct_Proto_List = 19, Alloc_Struct_Instance = 20, Alloc_Serialize_MemBuffer = 21, Alloc_Serialize_StringReader = 22, Alloc_GC_VisitStack = 23, Alloc_GC_WeakStack = 24, Alloc_GC_GreyStack = 25, Alloc_GC_GreyStack_RemarkStack = 26, Alloc_UserData = 27, Alloc_String = 28, Alloc_String_Table = 29, Alloc_String_Pinner = 30, Alloc_String_Pinner_Node = 31, Alloc_Script_Profiler = 32, Alloc_Dynamic_Buffer = 33, Alloc_Bytecode_Optimizer = 34, Alloc_Compiler_Preprocessor = 35, Alloc_Compiler_Func_Object = 36, Alloc_IFunction_DebugInfo = 37, };

} // namespace hks
