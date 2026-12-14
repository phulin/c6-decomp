
#if 0 // XP2 scaffold
// GameCore::Reporting::Value
// XP2 pending 0x2d4c920
GameCore::Reporting::Value::~Value() {
    /* XP2 assembly
    0x2d4c920: push   r14
    0x2d4c922: push   rbx
    0x2d4c923: push   rax
    0x2d4c924: mov    r14,rdi
    0x2d4c927: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d4c92c: lea    rbx,[r14+0x8]
    0x2d4c930: mov    rdi,rax
    0x2d4c933: mov    rsi,rbx
    0x2d4c936: call   1f165c0 <Data::TypedVariantManager::DestroyVariant(Data::TypedVariant&)@plt>
    0x2d4c93b: mov    rdi,rbx
    0x2d4c93e: add    rsp,0x8
    0x2d4c942: pop    rbx
    0x2d4c943: pop    r14
    0x2d4c945: jmp    1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4c94a: mov    rbx,rax
    0x2d4c94d: add    r14,0x8
    0x2d4c951: mov    rdi,r14
    0x2d4c954: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4c959: mov    rdi,rbx
    0x2d4c95c: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2d4c920";
}
// XP2 pending 0x2d4c970
GameCore::Reporting::Value::Value(uint key, bool bValue) {
    /* XP2 assembly
    0x2d4c970: push   rbp
    0x2d4c971: push   rbx
    0x2d4c972: push   rax
    0x2d4c973: mov    ebp,edx
    0x2d4c975: mov    rbx,rdi
    0x2d4c978: mov    DWORD PTR [rbx],esi
    0x2d4c97a: add    rbx,0x8
    0x2d4c97e: mov    rdi,rbx
    0x2d4c981: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4c986: mov    rdi,rbx
    0x2d4c989: mov    esi,ebp
    0x2d4c98b: call   1dff580 <Data::TypedVariant::Set(bool)@plt>
    0x2d4c990: add    rsp,0x8
    0x2d4c994: pop    rbx
    0x2d4c995: pop    rbp
    0x2d4c996: ret
    0x2d4c997: mov    rbp,rax
    0x2d4c99a: mov    rdi,rbx
    0x2d4c99d: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4c9a2: mov    rdi,rbp
    0x2d4c9a5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4c970";
}
// XP2 pending 0x2d4c9b0
GameCore::Reporting::Value::Value(uint key, int32 iValue) {
    /* XP2 assembly
    0x2d4c9b0: push   rbp
    0x2d4c9b1: push   rbx
    0x2d4c9b2: push   rax
    0x2d4c9b3: mov    ebp,edx
    0x2d4c9b5: mov    rbx,rdi
    0x2d4c9b8: mov    DWORD PTR [rbx],esi
    0x2d4c9ba: add    rbx,0x8
    0x2d4c9be: mov    rdi,rbx
    0x2d4c9c1: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4c9c6: mov    rdi,rbx
    0x2d4c9c9: mov    esi,ebp
    0x2d4c9cb: call   1e97920 <Data::TypedVariant::Set(int)@plt>
    0x2d4c9d0: add    rsp,0x8
    0x2d4c9d4: pop    rbx
    0x2d4c9d5: pop    rbp
    0x2d4c9d6: ret
    0x2d4c9d7: mov    rbp,rax
    0x2d4c9da: mov    rdi,rbx
    0x2d4c9dd: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4c9e2: mov    rdi,rbp
    0x2d4c9e5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4c9b0";
}
// XP2 pending 0x2d4c9f0
GameCore::Reporting::Value::Value(uint key, uint32 uiValue) {
    /* XP2 assembly
    0x2d4c9f0: push   rbp
    0x2d4c9f1: push   rbx
    0x2d4c9f2: push   rax
    0x2d4c9f3: mov    ebp,edx
    0x2d4c9f5: mov    rbx,rdi
    0x2d4c9f8: mov    DWORD PTR [rbx],esi
    0x2d4c9fa: add    rbx,0x8
    0x2d4c9fe: mov    rdi,rbx
    0x2d4ca01: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4ca06: mov    rdi,rbx
    0x2d4ca09: mov    esi,ebp
    0x2d4ca0b: call   1f4bc90 <Data::TypedVariant::Set(unsigned int)@plt>
    0x2d4ca10: add    rsp,0x8
    0x2d4ca14: pop    rbx
    0x2d4ca15: pop    rbp
    0x2d4ca16: ret
    0x2d4ca17: mov    rbp,rax
    0x2d4ca1a: mov    rdi,rbx
    0x2d4ca1d: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4ca22: mov    rdi,rbp
    0x2d4ca25: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4c9f0";
}
// XP2 pending 0x2d4ca30
GameCore::Reporting::Value::Value(uint key, float fValue) {
    /* XP2 assembly
    0x2d4ca30: push   r14
    0x2d4ca32: push   rbx
    0x2d4ca33: push   rax
    0x2d4ca34: movss  DWORD PTR [rsp+0x4],xmm0
    0x2d4ca3a: mov    rbx,rdi
    0x2d4ca3d: mov    DWORD PTR [rbx],esi
    0x2d4ca3f: add    rbx,0x8
    0x2d4ca43: mov    rdi,rbx
    0x2d4ca46: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4ca4b: mov    rdi,rbx
    0x2d4ca4e: movss  xmm0,DWORD PTR [rsp+0x4]
    0x2d4ca54: call   1f82d10 <Data::TypedVariant::Set(float)@plt>
    0x2d4ca59: add    rsp,0x8
    0x2d4ca5d: pop    rbx
    0x2d4ca5e: pop    r14
    0x2d4ca60: ret
    0x2d4ca61: mov    r14,rax
    0x2d4ca64: mov    rdi,rbx
    0x2d4ca67: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4ca6c: mov    rdi,r14
    0x2d4ca6f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4ca30";
}
// XP2 pending 0x2d4ca80
GameCore::Reporting::Value::Value(uint key, int64 iValue) {
    /* XP2 assembly
    0x2d4ca80: push   r14
    0x2d4ca82: push   rbx
    0x2d4ca83: push   rax
    0x2d4ca84: mov    r14,rdx
    0x2d4ca87: mov    rbx,rdi
    0x2d4ca8a: mov    DWORD PTR [rbx],esi
    0x2d4ca8c: add    rbx,0x8
    0x2d4ca90: mov    rdi,rbx
    0x2d4ca93: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4ca98: mov    rdi,rbx
    0x2d4ca9b: mov    rsi,r14
    0x2d4ca9e: call   1f300f0 <Data::TypedVariant::Set(long)@plt>
    0x2d4caa3: add    rsp,0x8
    0x2d4caa7: pop    rbx
    0x2d4caa8: pop    r14
    0x2d4caaa: ret
    0x2d4caab: mov    r14,rax
    0x2d4caae: mov    rdi,rbx
    0x2d4cab1: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4cab6: mov    rdi,r14
    0x2d4cab9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4ca80";
}
// XP2 pending 0x2d4cac0
GameCore::Reporting::Value::Value(uint key, uint64 uiValue) {
    /* XP2 assembly
    0x2d4cac0: push   r14
    0x2d4cac2: push   rbx
    0x2d4cac3: push   rax
    0x2d4cac4: mov    r14,rdx
    0x2d4cac7: mov    rbx,rdi
    0x2d4caca: mov    DWORD PTR [rbx],esi
    0x2d4cacc: add    rbx,0x8
    0x2d4cad0: mov    rdi,rbx
    0x2d4cad3: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4cad8: mov    rdi,rbx
    0x2d4cadb: mov    rsi,r14
    0x2d4cade: call   1e60a20 <Data::TypedVariant::Set(unsigned long)@plt>
    0x2d4cae3: add    rsp,0x8
    0x2d4cae7: pop    rbx
    0x2d4cae8: pop    r14
    0x2d4caea: ret
    0x2d4caeb: mov    r14,rax
    0x2d4caee: mov    rdi,rbx
    0x2d4caf1: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4caf6: mov    rdi,r14
    0x2d4caf9: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4cac0";
}
// XP2 pending 0x2d4cb00
GameCore::Reporting::Value::Value(uint key, const char * pszString) {
    /* XP2 assembly
    0x2d4cb00: push   r14
    0x2d4cb02: push   rbx
    0x2d4cb03: push   rax
    0x2d4cb04: mov    r14,rdx
    0x2d4cb07: mov    rbx,rdi
    0x2d4cb0a: mov    DWORD PTR [rbx],esi
    0x2d4cb0c: add    rbx,0x8
    0x2d4cb10: mov    rdi,rbx
    0x2d4cb13: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4cb18: mov    rdi,rbx
    0x2d4cb1b: mov    rsi,r14
    0x2d4cb1e: call   1e08990 <Data::TypedVariant::Set(char const*)@plt>
    0x2d4cb23: add    rsp,0x8
    0x2d4cb27: pop    rbx
    0x2d4cb28: pop    r14
    0x2d4cb2a: ret
    0x2d4cb2b: mov    r14,rax
    0x2d4cb2e: mov    rdi,rbx
    0x2d4cb31: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4cb36: mov    rdi,r14
    0x2d4cb39: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4cb00";
}
// XP2 pending 0x2d4cb40
GameCore::Reporting::Value::Value(uint key, const char16 * pszString) {
    /* XP2 assembly
    0x2d4cb40: push   r14
    0x2d4cb42: push   rbx
    0x2d4cb43: push   rax
    0x2d4cb44: mov    r14,rdx
    0x2d4cb47: mov    rbx,rdi
    0x2d4cb4a: mov    DWORD PTR [rbx],esi
    0x2d4cb4c: add    rbx,0x8
    0x2d4cb50: mov    rdi,rbx
    0x2d4cb53: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4cb58: xor    esi,esi
    0x2d4cb5a: test   r14,r14
    0x2d4cb5d: setne  sil
    0x2d4cb61: mov    rdi,rbx
    0x2d4cb64: call   1dff580 <Data::TypedVariant::Set(bool)@plt>
    0x2d4cb69: add    rsp,0x8
    0x2d4cb6d: pop    rbx
    0x2d4cb6e: pop    r14
    0x2d4cb70: ret
    0x2d4cb71: mov    r14,rax
    0x2d4cb74: mov    rdi,rbx
    0x2d4cb77: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4cb7c: mov    rdi,r14
    0x2d4cb7f: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4cb40";
}
// XP2 pending 0x2d4cb90
GameCore::Reporting::Value::Value(uint key, const bool * pbValue, uint uiElementCount) {
    /* XP2 assembly
    0x2d4cb90: push   rbp
    0x2d4cb91: push   r14
    0x2d4cb93: push   rbx
    0x2d4cb94: mov    r14d,ecx
    0x2d4cb97: mov    rbp,rdx
    0x2d4cb9a: mov    rbx,rdi
    0x2d4cb9d: mov    DWORD PTR [rbx],esi
    0x2d4cb9f: add    rbx,0x8
    0x2d4cba3: mov    rdi,rbx
    0x2d4cba6: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4cbab: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d4cbb0: mov    rdi,rax
    0x2d4cbb3: mov    rsi,rbx
    0x2d4cbb6: mov    rdx,rbp
    0x2d4cbb9: mov    ecx,r14d
    0x2d4cbbc: call   1edb620 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, bool const*, unsigned int)@plt>
    0x2d4cbc1: pop    rbx
    0x2d4cbc2: pop    r14
    0x2d4cbc4: pop    rbp
    0x2d4cbc5: ret
    0x2d4cbc6: mov    rbp,rax
    0x2d4cbc9: mov    rdi,rbx
    0x2d4cbcc: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4cbd1: mov    rdi,rbp
    0x2d4cbd4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4cb90";
}
// XP2 pending 0x2d4cbe0
GameCore::Reporting::Value::Value(uint key, const int32 * piValue, uint uiElementCount) {
    /* XP2 assembly
    0x2d4cbe0: push   rbp
    0x2d4cbe1: push   r14
    0x2d4cbe3: push   rbx
    0x2d4cbe4: mov    r14d,ecx
    0x2d4cbe7: mov    rbp,rdx
    0x2d4cbea: mov    rbx,rdi
    0x2d4cbed: mov    DWORD PTR [rbx],esi
    0x2d4cbef: add    rbx,0x8
    0x2d4cbf3: mov    rdi,rbx
    0x2d4cbf6: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4cbfb: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d4cc00: mov    rdi,rax
    0x2d4cc03: mov    rsi,rbx
    0x2d4cc06: mov    rdx,rbp
    0x2d4cc09: mov    ecx,r14d
    0x2d4cc0c: call   1f1a0a0 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, int const*, unsigned int)@plt>
    0x2d4cc11: pop    rbx
    0x2d4cc12: pop    r14
    0x2d4cc14: pop    rbp
    0x2d4cc15: ret
    0x2d4cc16: mov    rbp,rax
    0x2d4cc19: mov    rdi,rbx
    0x2d4cc1c: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4cc21: mov    rdi,rbp
    0x2d4cc24: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4cbe0";
}
// XP2 pending 0x2d4cc30
GameCore::Reporting::Value::Value(uint key, const uint32 * puiValue, uint uiElementCount) {
    /* XP2 assembly
    0x2d4cc30: push   rbp
    0x2d4cc31: push   r14
    0x2d4cc33: push   rbx
    0x2d4cc34: mov    r14d,ecx
    0x2d4cc37: mov    rbp,rdx
    0x2d4cc3a: mov    rbx,rdi
    0x2d4cc3d: mov    DWORD PTR [rbx],esi
    0x2d4cc3f: add    rbx,0x8
    0x2d4cc43: mov    rdi,rbx
    0x2d4cc46: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4cc4b: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d4cc50: mov    rdi,rax
    0x2d4cc53: mov    rsi,rbx
    0x2d4cc56: mov    rdx,rbp
    0x2d4cc59: mov    ecx,r14d
    0x2d4cc5c: call   1e62b80 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, unsigned int const*, unsigned int)@plt>
    0x2d4cc61: pop    rbx
    0x2d4cc62: pop    r14
    0x2d4cc64: pop    rbp
    0x2d4cc65: ret
    0x2d4cc66: mov    rbp,rax
    0x2d4cc69: mov    rdi,rbx
    0x2d4cc6c: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4cc71: mov    rdi,rbp
    0x2d4cc74: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4cc30";
}
// XP2 pending 0x2d4cc80
GameCore::Reporting::Value::Value(uint key, const int64 * piValue, uint uiElementCount) {
    /* XP2 assembly
    0x2d4cc80: push   rbp
    0x2d4cc81: push   r14
    0x2d4cc83: push   rbx
    0x2d4cc84: mov    r14d,ecx
    0x2d4cc87: mov    rbp,rdx
    0x2d4cc8a: mov    rbx,rdi
    0x2d4cc8d: mov    DWORD PTR [rbx],esi
    0x2d4cc8f: add    rbx,0x8
    0x2d4cc93: mov    rdi,rbx
    0x2d4cc96: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4cc9b: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d4cca0: mov    rdi,rax
    0x2d4cca3: mov    rsi,rbx
    0x2d4cca6: mov    rdx,rbp
    0x2d4cca9: mov    ecx,r14d
    0x2d4ccac: call   1f1a290 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, long const*, unsigned int)@plt>
    0x2d4ccb1: pop    rbx
    0x2d4ccb2: pop    r14
    0x2d4ccb4: pop    rbp
    0x2d4ccb5: ret
    0x2d4ccb6: mov    rbp,rax
    0x2d4ccb9: mov    rdi,rbx
    0x2d4ccbc: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4ccc1: mov    rdi,rbp
    0x2d4ccc4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4cc80";
}
// XP2 pending 0x2d4ccd0
GameCore::Reporting::Value::Value(uint key, const uint64 * puiValue, uint uiElementCount) {
    /* XP2 assembly
    0x2d4ccd0: push   rbp
    0x2d4ccd1: push   r14
    0x2d4ccd3: push   rbx
    0x2d4ccd4: mov    r14d,ecx
    0x2d4ccd7: mov    rbp,rdx
    0x2d4ccda: mov    rbx,rdi
    0x2d4ccdd: mov    DWORD PTR [rbx],esi
    0x2d4ccdf: add    rbx,0x8
    0x2d4cce3: mov    rdi,rbx
    0x2d4cce6: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4cceb: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d4ccf0: mov    rdi,rax
    0x2d4ccf3: mov    rsi,rbx
    0x2d4ccf6: mov    rdx,rbp
    0x2d4ccf9: mov    ecx,r14d
    0x2d4ccfc: call   1e54e30 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, unsigned long const*, unsigned int)@plt>
    0x2d4cd01: pop    rbx
    0x2d4cd02: pop    r14
    0x2d4cd04: pop    rbp
    0x2d4cd05: ret
    0x2d4cd06: mov    rbp,rax
    0x2d4cd09: mov    rdi,rbx
    0x2d4cd0c: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4cd11: mov    rdi,rbp
    0x2d4cd14: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4ccd0";
}
// XP2 pending 0x2d4cd20
GameCore::Reporting::Value::Value(uint key, const float * pfValue, uint uiElementCount) {
    /* XP2 assembly
    0x2d4cd20: push   rbp
    0x2d4cd21: push   r14
    0x2d4cd23: push   rbx
    0x2d4cd24: mov    r14d,ecx
    0x2d4cd27: mov    rbp,rdx
    0x2d4cd2a: mov    rbx,rdi
    0x2d4cd2d: mov    DWORD PTR [rbx],esi
    0x2d4cd2f: add    rbx,0x8
    0x2d4cd33: mov    rdi,rbx
    0x2d4cd36: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4cd3b: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d4cd40: mov    rdi,rax
    0x2d4cd43: mov    rsi,rbx
    0x2d4cd46: mov    rdx,rbp
    0x2d4cd49: mov    ecx,r14d
    0x2d4cd4c: call   1f21280 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, float const*, unsigned int)@plt>
    0x2d4cd51: pop    rbx
    0x2d4cd52: pop    r14
    0x2d4cd54: pop    rbp
    0x2d4cd55: ret
    0x2d4cd56: mov    rbp,rax
    0x2d4cd59: mov    rdi,rbx
    0x2d4cd5c: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4cd61: mov    rdi,rbp
    0x2d4cd64: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4cd20";
}
// XP2 pending 0x2d4ce30
GameCore::Reporting::Value::Value(uint key, const Data::TypedVariant & kVariant) {
    /* XP2 assembly
    0x2d4ce30: push   r14
    0x2d4ce32: push   rbx
    0x2d4ce33: push   rax
    0x2d4ce34: mov    r14,rdx
    0x2d4ce37: mov    rbx,rdi
    0x2d4ce3a: mov    DWORD PTR [rbx],esi
    0x2d4ce3c: add    rbx,0x8
    0x2d4ce40: mov    rdi,rbx
    0x2d4ce43: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4ce48: call   1f5c880 <Data::TypedVariantManager::GetDefault()@plt>
    0x2d4ce4d: mov    rdi,rax
    0x2d4ce50: mov    rsi,rbx
    0x2d4ce53: mov    rdx,r14
    0x2d4ce56: call   1f0c0a0 <Data::TypedVariantManager::CreateVariant(Data::TypedVariant&, Data::TypedVariant const&)@plt>
    0x2d4ce5b: add    rsp,0x8
    0x2d4ce5f: pop    rbx
    0x2d4ce60: pop    r14
    0x2d4ce62: ret
    0x2d4ce63: mov    r14,rax
    0x2d4ce66: mov    rdi,rbx
    0x2d4ce69: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4ce6e: mov    rdi,r14
    0x2d4ce71: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4ce30";
}
// XP2 pending 0x2d4ce80
GameCore::Reporting::Value::Value(uint key, Data::TypedVariant * pkVariant) {
    /* XP2 assembly
    0x2d4ce80: push   r14
    0x2d4ce82: push   rbx
    0x2d4ce83: push   rax
    0x2d4ce84: mov    r14,rdx
    0x2d4ce87: mov    rbx,rdi
    0x2d4ce8a: mov    DWORD PTR [rbx],esi
    0x2d4ce8c: add    rbx,0x8
    0x2d4ce90: mov    rdi,rbx
    0x2d4ce93: call   1f2e890 <Data::TypedVariant::TypedVariant()@plt>
    0x2d4ce98: test   r14,r14
    0x2d4ce9b: je     2d4cea8
    0x2d4ce9d: mov    rdi,rbx
    0x2d4cea0: mov    rsi,r14
    0x2d4cea3: call   1ee18e0 <Data::TypedVariant::operator=(Data::TypedVariant&&)@plt>
    0x2d4cea8: add    rsp,0x8
    0x2d4ceac: pop    rbx
    0x2d4cead: pop    r14
    0x2d4ceaf: ret
    0x2d4ceb0: mov    r14,rax
    0x2d4ceb3: mov    rdi,rbx
    0x2d4ceb6: call   1fb90c8 <Data::TypedVariant::~TypedVariant()@plt>
    0x2d4cebb: mov    rdi,r14
    0x2d4cebe: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2d4ce80";
}
// XP2 pending 0x2d4b2a0
uint GameCore::Reporting::Value::GetKey() const {
    /* XP2 assembly
    0x2d4b2a0: mov    eax,DWORD PTR [rdi]
    0x2d4b2a2: ret
    */
    throw "TODO: reconstruct 0x2d4b2a0";
}
#endif // XP2 scaffold
