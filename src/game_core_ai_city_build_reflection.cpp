
#if 0 // XP2 scaffold
// GameCore::AiCityBuild::Reflection::Variants1
// XP2 pending 0x2705ea0
GameCore::AiCityBuild::Reflection::Variants1::Variants1() {
    /* XP2 assembly
    0x2705ea0: push   rbp
    0x2705ea1: push   r15
    0x2705ea3: push   r14
    0x2705ea5: push   r13
    0x2705ea7: push   r12
    0x2705ea9: push   rbx
    0x2705eaa: push   rax
    0x2705eab: mov    rbx,rdi
    0x2705eae: lea    rdi,[rbx+0x8]
    0x2705eb2: mov    QWORD PTR [rsp],rdi
    0x2705eb6: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2705ebb: lea    r15,[rbx+0x20]
    0x2705ebf: mov    rdi,r15
    0x2705ec2: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2705ec7: lea    r12,[rbx+0x38]
    0x2705ecb: mov    rdi,r12
    0x2705ece: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2705ed3: lea    rbp,[rbx+0x50]
    0x2705ed7: mov    rdi,rbp
    0x2705eda: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2705edf: lea    r13,[rbx+0x68]
    0x2705ee3: mov    rdi,r13
    0x2705ee6: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2705eeb: mov    r14,rbx
    0x2705eee: sub    r14,0xffffffffffffff80
    0x2705ef2: mov    rdi,r14
    0x2705ef5: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2705efa: add    rbx,0x98
    0x2705f01: mov    rdi,rbx
    0x2705f04: call   1eba1b0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2705f09: add    rsp,0x8
    0x2705f0d: pop    rbx
    0x2705f0e: pop    r12
    0x2705f10: pop    r13
    0x2705f12: pop    r14
    0x2705f14: pop    r15
    0x2705f16: pop    rbp
    0x2705f17: ret
    0x2705f18: mov    rbx,rax
    0x2705f1b: mov    rdi,r14
    0x2705f1e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f23: jmp    2705f28
    0x2705f25: mov    rbx,rax
    0x2705f28: mov    rdi,r13
    0x2705f2b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f30: jmp    2705f35
    0x2705f32: mov    rbx,rax
    0x2705f35: mov    rdi,rbp
    0x2705f38: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f3d: jmp    2705f42
    0x2705f3f: mov    rbx,rax
    0x2705f42: mov    rdi,r12
    0x2705f45: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f4a: jmp    2705f4f
    0x2705f4c: mov    rbx,rax
    0x2705f4f: mov    rdi,r15
    0x2705f52: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f57: mov    rdi,QWORD PTR [rsp]
    0x2705f5b: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f60: mov    rdi,rbx
    0x2705f63: call   1f76d40 <_Unwind_Resume@plt>
    0x2705f68: mov    rbx,rax
    0x2705f6b: jmp    2705f57
    */
    throw "TODO: reconstruct 0x2705ea0";
}
// XP2 pending 0x2705f70
GameCore::AiCityBuild::Reflection::Variants1::~Variants1() {
    /* XP2 assembly
    0x2705f70: push   rbx
    0x2705f71: mov    rbx,rdi
    0x2705f74: lea    rdi,[rbx+0x98]
    0x2705f7b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f80: mov    rdi,rbx
    0x2705f83: sub    rdi,0xffffffffffffff80
    0x2705f87: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f8c: lea    rdi,[rbx+0x68]
    0x2705f90: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f95: lea    rdi,[rbx+0x50]
    0x2705f99: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705f9e: lea    rdi,[rbx+0x38]
    0x2705fa2: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705fa7: lea    rdi,[rbx+0x20]
    0x2705fab: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2705fb0: add    rbx,0x8
    0x2705fb4: mov    rdi,rbx
    0x2705fb7: pop    rbx
    0x2705fb8: jmp    1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    */
    throw "TODO: reconstruct 0x2705f70";
}
// XP2 pending 0x2705fc0
GameCore::AiCityBuild::Reflection::Variants1 & GameCore::AiCityBuild::Reflection::Variants1::operator=(const GameCore::AiCityBuild::Reflection::Variants1 &) {
    /* XP2 assembly
    0x2705fc0: push   r14
    0x2705fc2: push   rbx
    0x2705fc3: push   rax
    0x2705fc4: mov    rbx,rsi
    0x2705fc7: mov    r14,rdi
    0x2705fca: mov    eax,DWORD PTR [rbx]
    0x2705fcc: mov    DWORD PTR [r14],eax
    0x2705fcf: lea    rdi,[r14+0x8]
    0x2705fd3: lea    rsi,[rbx+0x8]
    0x2705fd7: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2705fdc: lea    rdi,[r14+0x20]
    0x2705fe0: lea    rsi,[rbx+0x20]
    0x2705fe4: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2705fe9: lea    rdi,[r14+0x38]
    0x2705fed: lea    rsi,[rbx+0x38]
    0x2705ff1: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2705ff6: lea    rdi,[r14+0x50]
    0x2705ffa: lea    rsi,[rbx+0x50]
    0x2705ffe: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2706003: lea    rdi,[r14+0x68]
    0x2706007: lea    rsi,[rbx+0x68]
    0x270600b: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2706010: mov    rdi,r14
    0x2706013: sub    rdi,0xffffffffffffff80
    0x2706017: mov    rsi,rbx
    0x270601a: sub    rsi,0xffffffffffffff80
    0x270601e: call   1e8f5a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2706023: lea    rdi,[r14+0x98]
    0x270602a: add    rbx,0x98
    0x2706031: mov    rsi,rbx
    0x2706034: call   1f01850 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::operator=(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2706039: mov    rax,r14
    0x270603c: add    rsp,0x8
    0x2706040: pop    rbx
    0x2706041: pop    r14
    0x2706043: ret
    */
    throw "TODO: reconstruct 0x2705fc0";
}
// XP2 pending 0x27c7350
GameCore::AiCityBuild::Reflection::Variants1::Variants1(GameCore::AiCityBuild::Reflection::Variants1 &&) {
    /* XP2 assembly
    0x27c7350: push   rbp
    0x27c7351: push   r15
    0x27c7353: push   r14
    0x27c7355: push   r13
    0x27c7357: push   r12
    0x27c7359: push   rbx
    0x27c735a: sub    rsp,0x18
    0x27c735e: mov    rbx,rsi
    0x27c7361: mov    rbp,rdi
    0x27c7364: mov    eax,DWORD PTR [rbx]
    0x27c7366: mov    DWORD PTR [rbp+0x0],eax
    0x27c7369: lea    rdi,[rbp+0x8]
    0x27c736d: lea    rsi,[rbx+0x8]
    0x27c7371: mov    QWORD PTR [rsp+0x10],rdi
    0x27c7376: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c737b: lea    r14,[rbp+0x20]
    0x27c737f: lea    rsi,[rbx+0x20]
    0x27c7383: mov    rdi,r14
    0x27c7386: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c738b: lea    r12,[rbp+0x38]
    0x27c738f: lea    rsi,[rbx+0x38]
    0x27c7393: mov    rdi,r12
    0x27c7396: mov    QWORD PTR [rsp+0x8],r14
    0x27c739b: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c73a0: lea    r13,[rbp+0x50]
    0x27c73a4: lea    rsi,[rbx+0x50]
    0x27c73a8: mov    rdi,r13
    0x27c73ab: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c73b0: lea    r14,[rbp+0x68]
    0x27c73b4: lea    rsi,[rbx+0x68]
    0x27c73b8: mov    rdi,r14
    0x27c73bb: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c73c0: mov    r15,rbp
    0x27c73c3: sub    r15,0xffffffffffffff80
    0x27c73c7: mov    rsi,rbx
    0x27c73ca: sub    rsi,0xffffffffffffff80
    0x27c73ce: mov    rdi,r15
    0x27c73d1: call   1f13020 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c73d6: add    rbp,0x98
    0x27c73dd: add    rbx,0x98
    0x27c73e4: mov    rdi,rbp
    0x27c73e7: mov    rsi,rbx
    0x27c73ea: call   1e8b000 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >&&)@plt>
    0x27c73ef: add    rsp,0x18
    0x27c73f3: pop    rbx
    0x27c73f4: pop    r12
    0x27c73f6: pop    r13
    0x27c73f8: pop    r14
    0x27c73fa: pop    r15
    0x27c73fc: pop    rbp
    0x27c73fd: ret
    0x27c73fe: mov    rbx,rax
    0x27c7401: mov    rdi,r15
    0x27c7404: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c7409: jmp    27c740e
    0x27c740b: mov    rbx,rax
    0x27c740e: mov    rdi,r14
    0x27c7411: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c7416: jmp    27c741b
    0x27c7418: mov    rbx,rax
    0x27c741b: mov    rdi,r13
    0x27c741e: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c7423: jmp    27c7428
    0x27c7425: mov    rbx,rax
    0x27c7428: mov    rdi,r12
    0x27c742b: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c7430: jmp    27c7435
    0x27c7432: mov    rbx,rax
    0x27c7435: mov    rdi,QWORD PTR [rsp+0x8]
    0x27c743a: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c743f: mov    rdi,QWORD PTR [rsp+0x10]
    0x27c7444: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c7449: mov    rdi,rbx
    0x27c744c: call   1f76d40 <_Unwind_Resume@plt>
    0x27c7451: mov    rbx,rax
    0x27c7454: jmp    27c743f
    */
    throw "TODO: reconstruct 0x27c7350";
}
// XP2 pending 0x27c8410
GameCore::AiCityBuild::Reflection::Variants1::Variants1(const GameCore::AiCityBuild::Reflection::Variants1 &) {
    /* XP2 assembly
    0x27c8410: push   rbp
    0x27c8411: push   r15
    0x27c8413: push   r14
    0x27c8415: push   r13
    0x27c8417: push   r12
    0x27c8419: push   rbx
    0x27c841a: sub    rsp,0x18
    0x27c841e: mov    rbx,rsi
    0x27c8421: mov    rbp,rdi
    0x27c8424: mov    eax,DWORD PTR [rbx]
    0x27c8426: mov    DWORD PTR [rbp+0x0],eax
    0x27c8429: lea    rdi,[rbp+0x8]
    0x27c842d: lea    rsi,[rbx+0x8]
    0x27c8431: mov    QWORD PTR [rsp+0x10],rdi
    0x27c8436: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c843b: lea    r14,[rbp+0x20]
    0x27c843f: lea    rsi,[rbx+0x20]
    0x27c8443: mov    rdi,r14
    0x27c8446: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c844b: lea    r12,[rbp+0x38]
    0x27c844f: lea    rsi,[rbx+0x38]
    0x27c8453: mov    rdi,r12
    0x27c8456: mov    QWORD PTR [rsp+0x8],r14
    0x27c845b: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c8460: lea    r13,[rbp+0x50]
    0x27c8464: lea    rsi,[rbx+0x50]
    0x27c8468: mov    rdi,r13
    0x27c846b: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c8470: lea    r14,[rbp+0x68]
    0x27c8474: lea    rsi,[rbx+0x68]
    0x27c8478: mov    rdi,r14
    0x27c847b: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c8480: mov    r15,rbp
    0x27c8483: sub    r15,0xffffffffffffff80
    0x27c8487: mov    rsi,rbx
    0x27c848a: sub    rsi,0xffffffffffffff80
    0x27c848e: mov    rdi,r15
    0x27c8491: call   1e357a0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c8496: add    rbp,0x98
    0x27c849d: add    rbx,0x98
    0x27c84a4: mov    rdi,rbp
    0x27c84a7: mov    rsi,rbx
    0x27c84aa: call   1eaacc0 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::Vector(Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x27c84af: add    rsp,0x18
    0x27c84b3: pop    rbx
    0x27c84b4: pop    r12
    0x27c84b6: pop    r13
    0x27c84b8: pop    r14
    0x27c84ba: pop    r15
    0x27c84bc: pop    rbp
    0x27c84bd: ret
    0x27c84be: mov    rbx,rax
    0x27c84c1: mov    rdi,r15
    0x27c84c4: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c84c9: jmp    27c84ce
    0x27c84cb: mov    rbx,rax
    0x27c84ce: mov    rdi,r14
    0x27c84d1: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c84d6: jmp    27c84db
    0x27c84d8: mov    rbx,rax
    0x27c84db: mov    rdi,r13
    0x27c84de: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c84e3: jmp    27c84e8
    0x27c84e5: mov    rbx,rax
    0x27c84e8: mov    rdi,r12
    0x27c84eb: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c84f0: jmp    27c84f5
    0x27c84f2: mov    rbx,rax
    0x27c84f5: mov    rdi,QWORD PTR [rsp+0x8]
    0x27c84fa: call   1e34430 <Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c84ff: mov    rdi,QWORD PTR [rsp+0x10]
    0x27c8504: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x27c8509: mov    rdi,rbx
    0x27c850c: call   1f76d40 <_Unwind_Resume@plt>
    0x27c8511: mov    rbx,rax
    0x27c8514: jmp    27c84ff
    */
    throw "TODO: reconstruct 0x27c8410";
}
#endif // XP2 scaffold
