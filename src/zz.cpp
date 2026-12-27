struct O{unsigned t; unsigned p; void* v;}; struct A{O* top; O* base; O* e;};struct S{char a[0x48]; A k; };
#define F __forceinline
void rs(S*,const O*,const O*,const O*); void sm(S*,const O*,const O*);
F void pa(S*L,int n){ L->k.top-=n; }
F void pb(S*L,int n){ O*&t=L->k.top; t-=n; }
F void pc(S*L,int n){ A*t=&L->k; t->top-=n; }
F void pd(S*L,int n){ A&t=L->k; t.top=&t.top[-n]; }
F void pe(S*L,int n){ O**t=&L->k.top; *t=*t-n; }
F void pf(S*L,int n){ *reinterpret_cast<char**>(&L->k.top)-=n*16; }
F void pg(S*L,int n){ while(n--) --L->k.top; }
#define T(p) extern "C" int __declspec(noinline) f##p(S*L){ rs(L,L->k.top-3,L->k.top-2,L->k.top-1); p(L,2); O*o=L->k.top-2; if(o>=L->k.base){ sm(L,o,L->k.top-1); } return 0; }
T(pa) T(pb) T(pc) T(pd) T(pe) T(pf) T(pg)
