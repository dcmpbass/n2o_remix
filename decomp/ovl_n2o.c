/* See decomp/LICENSE for the terms for this file.
 */

#include "board_context.h"

#ifndef N2O_FUNCTION
#error Define N2O_FUNCTION to the original virtual address
#endif

#if N2O_FUNCTION == 0x8002176C
// 0x8002176C
s32 func_8002176C(s32 *arg0, s32 arg1) {
    s32 tmp1;
    s32 tmp2;
    s32 val1;
    s32 val2;
    s32 *tmp3;

    tmp1 = arg1 << 3;
    tmp3 = (s32 *)(((u32)D_8007E94C) + tmp1);
    val2 = *tmp3;
    tmp3 = (s32 *)(((u32)D_8007E950) + tmp1);
    val1 = *tmp3;
    if (val2 != 0) {
        do {
            tmp2 = *arg0;
            arg0 += 1;
            val2 -= 1;
            val1 -= tmp2;
        } while (val2 != 0);
    }
    return val1;
}
#endif

#if N2O_FUNCTION == 0x800217AC
// 0x800217AC
extern s32 func_800555C8(s32, s32, s32, s32);
extern s32 func_8002176C(s32, s32);
extern void func_800706D8();
extern s32 func_8002153C(void *);
extern void func_80071DBC(s32);
extern char D_8008E744[], D_8008E760[], D_8008E76C[];
s32 func_800217AC(s32 a, s32 b, u32 c, s32 d, s32 e, s32 *f)
{
 s32 cc=c, dc=d, bc=b;
 s32 flag=0, result, pressed;
again:
 result=func_800555C8(a,bc,cc,dc);
 if (flag) return result;
 if (func_8002176C(bc,e)) {
  func_800706D8(D_8008E744,bc,0x7f7f08,0,0);
  for (;;) {
   f[5]=f[4];
   f[4]=func_8002153C(f);
   pressed=f[4]&~f[5];
   if (pressed&0x4000) {
    func_800706D8(D_8008E760,bc,0x7f7f08,0,0);
    goto again;
   }
   if (pressed&0x2000) {
    func_800706D8(D_8008E76C,bc,0x7f7f08,0,0);
    flag=1;
    goto again;
   }
   func_80071DBC(0);
  }
 }
 return result;
}
#endif

#if N2O_FUNCTION == 0x80021908
// 0x80021908
void func_80021908(s16 *m) {
    s32 i;
    s32 *p;
    for (i = 8, p = (s32 *)m; i != 0; i--) {
        *p++ = 0;
    }
    m[0] = 0x1000;
    m[4] = 0x1000;
    m[8] = 0x1000;
}
#endif

#if N2O_FUNCTION == 0x80021934
// 0x80021934
void func_80021934(Unk106 *a, int b, s16 c, s8 d) {
    a->unkC = c;
    a->unk6 = 0x10;
    a->unk4 = d;
    a->unk14 = 0;
    a->unk8 = 0;
}
#endif

#if N2O_FUNCTION == 0x80021950
// 0x80021950
struct Unk_80021950 {
    char pad_00[0x198]; /* off 0x0 */
    u16 unk198;         /* off 0x198 */
};

s32 func_80021950(struct Unk_80021950 *arg0) {
    u16 result;

    result = (arg0->unk198 * 0x5E5) + 0x29;
    arg0->unk198 = result;
    return result;
}
#endif

#if N2O_FUNCTION == 0x80021980
// 0x80021980
extern void func_8003BB4C(u8 *);
extern void func_8006011C(u8 *);
void func_80021980(Unk067 *p, u32 n) {
    u16 *aux1;
    s32 span;
    int aux2;
    u32 i;
    int aux3;
    u32 k;
    u8 *aux4;
    u32 pos;
    u8 *aux5;
    u8 *aux6;
    int aux7;
    u16 *aux8;
    int aux9;
    u8 *q;
    u16 *aux10;
    unsigned long aux11;
    u32 r;
    u32 step;
    u8 *pp;
    span = p->unk188 - 1;
    if (p->unk3AD == 0) {
        k = 0x1345;

        for (i = 0; i < n; i++) {
            k &= 0xFFFF;
            k *= 1509;
            k += 41;
        }

        p->unk3C0 = k;
    }
    aux9 = 48;
    k = 40;
    p->unk328 = 6000;
    aux3 = aux9;
    p->unk2BC = 0;
    p->unk258 = 0;
    p->unk266 = 0;
    p->unk40C = 0;
    p->unk334 = 180;
    p->unk338 = 0;
    p->unk1A8 = 0;
    p->unk19C = 0;
    p->unk1A4 = 0;
    for (i = 2; i < 150; i++) {
        *((u16 *)((((u8 *)p) + (i * 32)) + 0x2532)) = 0;
        ((u8 *)p)[(i * 32) + 0x253A] = 0;
    }

    step = 240;
    if ((p->currentWeapon & 3) == 1) {
        step = 210;
    }
    if (p->queuedWeapon == 1) {
        goto scale;
    } else if (p->queuedWeapon == 2) {
        k = aux3;
    scale:
        step = (step * 2) / 3;
    }
    n = 0;
    aux1 = ((u8 *)p) + 0x39C;
    pos = step;
    *((s32 *)aux1) = 2;
    *((s32 *)aux1) = k - (*((s32 *)aux1));
    if (aux11 = p->unk368 == 0) {
        s32 c3;
        s32 c113;
        s32 c3a;
        s32 c20;
        i = k - 1;
        c3 = 3;
        c113 = 0x113;
        c3a = 0x3A;
        c20 = 0x20;
        q = ((u8 *)p) + 0x2944;
    loop:
        if (i != 0) {
            if (k) {
                n++;
                i--;
                r = p->unk3C0;
                pp = (u8 *)&p->unk3C0;
                r *= 1509;
                r += 41;
                r &= 0xFFFF;
                *((u16 *)pp) = r;
                aux9 = (r & 0xF) << 8;
                aux11 = 0xE;
                aux5 = q - aux11;
                aux2 = -0x14;
                *((u16 *)aux5) = pos;
                *((u16 *)(q - 0xC)) = c3;
                pos += step;
                pp = q + 2;
                *((u16 *)(q - 0x12)) = c113;
                q[aux2] = c3a;
                *((u16 *)pp) = c20;
                aux4 = q;
                aux7 = aux9;
                *((u16 *)aux4) = aux7;
                *((s32 *)(q - 4)) = (r * span) >> 7;
                aux6 = q;
                aux8 = (u16 *)(aux6 + -0x10);
                *aux8 = (r * span) >> 7;
                q += 32;
                goto loop;
            } else {
                n++;
                i--;
                r = p->unk3C0;
                pp = (u8 *)&p->unk3C0;
                r *= 1509;
                r += 41;
                r &= 0xFFFF;
                *((u16 *)pp) = r;
                *((u16 *)(q - 0xE)) = pos;
                pos += step;
                *((u16 *)(q - 0xC)) = c3;
                pp = q + 2;
                *((u16 *)(q - 0x12)) = c113;
                q[-0x14] = c3a;
                *((u16 *)pp) = c20;
                *((u16 *)q) = (r & 0xF) << 8;
                *((s32 *)(q - 4)) = (r * span) >> 7;
                *((u16 *)(q - 0x10)) = (r * span) >> 7;
                q += 32;
                goto loop;
            }
        }
    }
    p->unk1A8 = n;
    p->unk332 = n;
    p->unk330 = n;
    p->unk1A0 = k;
    p->unk7C = 70;
    p->unk78 = 35;
    aux3 = 0x3DC;
    *((s32 *)(((u8 *)p) + aux3)) = 35;
    p->approachTargetA = 70;
    p->approachValueB = 35;
    p->approachTargetB = 70;
    i = p->unk3C0;
    r = 3 * (i * 503);
    r += 41;
    r &= 0xFFFF;
    i &= 31;
    n = r & 31;
    p->unk3C0 = r;
    if (n == i) {
        do {
            aux10 = (u16 *)((u8 *)&p->unk3C0);
            aux1 = aux10;

            r = *aux1;
            r *= 1509;

            r += 41;
            r &= 0xFFFF;
            n = r & 31;
            p->unk3C0 = r;
        } while (n != i);
    }
    p->unk31C = i & 31;
    p->unk184 = 31;
    p->unk184 = n & (*((s32 *)&p->unk184));
    func_8003BB4C(p);
    func_8006011C(p);
}
#endif

#if N2O_FUNCTION == 0x80021BF0
// 0x80021BF0
struct Unk_80021BF0_2 {
    char pad_00[0x5C];   /* off 0x0 */
    s32 unk5C;           /* off 0x5C */
    char pad_60[0x10];   /* off 0x60 */
    s32 unk70;           /* off 0x70 */
    char pad_74[0x6E4];  /* off 0x74 */
    s32 unk758;          /* off 0x758 */
    char pad_75C[0x6E0]; /* off 0x75C */
};

struct Unk_80021BF0 {
    char pad_00[0x28C];             /* off 0x0 */
    s32 unk28C;                     /* off 0x28C */
    char pad_290[0x15D5C];          /* off 0x290 */
    struct Unk_80021BF0_2 unk15FEC; /* off 0x15FEC */
    struct Unk_80021BF0_2 unk16E28; /* off 0x16E28 */
};

void func_80021BF0(struct Unk_80021BF0 *arg0) {
    struct Unk_80021BF0_2 *obj = &arg0->unk15FEC;

    func_800733D4(&obj->unk70, 0x1BB);
    func_8007354C(obj);
    DrawOTag(&obj->unk758);

    obj = &arg0->unk16E28;
    func_800733D4(&obj->unk70, 0x1BB);
    func_80072EE8(0);
    func_80071DBC(0);
    func_80073718(&obj->unk5C);
    func_80072E50(1);
    func_8007354C(obj);
    DrawOTag(&obj->unk758);
    func_80072EE8(0);
    arg0->unk28C = 1;
}
#endif

#if N2O_FUNCTION == 0x80021C9C
// 0x80021C9C
typedef struct Unk044 {
u8 pad0[16];
u32 buttons;
u32 oldButtons;
u8 pad18[52];
s32 mode;
u8 pad50[36];
s32 f74;
u8 pad78[332];
u16 f1c4;
u8 pad1c6[118];
u16 flags;
u8 pad23e[74];
u8 state;
u8 nextState;
u8 fade;
u8 pad28b[5];
s32 f290;
u8 pad294[28];
s32 f2b0;
u8 pad2b4[4];
u32 f2b8;
u8 pad2bc[4];
s32 f2c0;
u8 pad2c4[4];
u32 f2c8;
u8 pad2cc[44];
s32 f2f8;
s32 f2fc;
u8 pad300[8];
s32 f308;
u8 pad30c[52];
u16 f340;
u8 pad342[10];
s32 f34c;
u8 pad350[16];
s32 f360;
u8 pad364[4];
u16 f368;
u8 pad36a[28];
u16 f386;
u8 pad388[8];
s32 f390;
u8 pad394[12];
s32 f3a0;
s32 f3a4;
u8 pad3a8[2];
s16 f3aa;
} Unk044;

u8 *D_8001D608;
extern s32 D_8008FA80;
extern u32 *func_800280EC(),*func_80029ED0(),*func_800292E4(),*func_80062E7C(),*func_80062D48();
extern u32 *func_80040D44(),*func_80042FC0(),*func_80044F14(),*func_80063188(),*func_80071B90();
extern u32 *func_8006761C(),*func_8005F5E4(),*func_800440DC(),*func_8002378C(),*func_8002CA04();
u32 *game_state_update_and_render(Unk044 *p,u8 *render,u32 *cursor,s32 step) {
 extern void func_8003BF58();
 u16 flags;
 s32 drawn;
 flags=p->flags; step&=1;
 if(p->f390)cursor=func_800280EC(p,render,cursor,step);
 if(!(flags&0x2db)){p->f2b0+=1+step;p->f2c0+=5<<step;}
 func_8004D384(p);
 cursor=func_8002AA54(cursor,(u8 *)p,render,step);
 drawn=0;
 if(p->f2c8&4){
  if(p->state!=3){cursor=func_80062E7C(p,render,cursor,0);drawn=1;}
 } else if((p->f2c8&0x20) && p->state!=3 && p->f308){
  cursor=func_80062E7C(p,render,cursor,1);drawn=1;
 }
 if(!drawn && D_8008FA80)cursor=func_80062D48(p,render,cursor,D_8008FA80);
 switch(p->state) {
 case 3: {
  u32 saveButtons,saveOld;
  cursor=func_80029ED0(cursor,p,render);
  ((void (*)())func_8003BF58)(p,step);
  saveButtons=p->buttons;saveOld=p->oldButtons;
  p->buttons=0;p->oldButtons=p->f2b8;
  func_80027B50(D_8001D608,step);
  func_8003F758(p,step);
  p->f2b8=p->oldButtons;p->buttons=saveButtons;p->oldButtons=saveOld;
  cursor=func_80040D44(p,render,cursor,step,0);
  if(p->f3aa)cursor=func_80071B90(p,render,cursor);
  break;
 }
 case 0:
  func_80067574(p,step);
gameplay:
  cursor=func_800292E4(cursor,p,render);
  cursor=func_80029ED0(cursor,p,render);
  ((void (*)())func_8003BF58)(p,step);
  if(p->f1c4) {
   u32 heldButtons,heldOld;
   heldButtons=p->buttons;heldOld=p->oldButtons;
   func_80027B50(D_8001D608,step);
   func_8003F758(p,step);
   p->f2b8=p->oldButtons;p->buttons=heldButtons;p->oldButtons=heldOld;
   if(p->f34c) {
    cursor=func_80063188(cursor,render+0x78);
    if(heldButtons&0x1000){
     p->mode=0;p->flags&=~8;
     func_80063D58(p);p->oldButtons=p->buttons;func_8004C4E0(0x29);
    }
   }
  } else func_8003F758(p,step);
  if(p->f290){
   func_800733D4(render+0x75c,0x1b8);
   cursor=func_80044F14(p,cursor,render);
   if(p->state==6){
    cursor=func_80042FC0(p,render,cursor,step,1);
    cursor=func_80042FC0(p,render,cursor,step,2);
   } else {
    cursor=func_80040D44(p,render,cursor,step,1);
    cursor=func_80040D44(p,render,cursor,step,2);
   }
  } else {
   if(p->state==6)cursor=func_80042FC0(p,render,cursor,step,0);
   else cursor=func_80040D44(p,render,cursor,step,0);
  }
  if(p->f3aa) {
   cursor=func_80071B90(p,render,cursor);
  }
  break;
 case 6: {
  u32 previous,level;
  u32 *ot;
  func_80067574(p,step);
  if(p->f386)func_8004C528(p,p->f386);
  previous=*(u32 *)(render+0x74);
  level=p->fade+(2<<step);
  cursor[2]=0;cursor[0]=previous|0x03000000;
  ot=(u32 *)(render+0x74);
  if(p->f290)cursor[3]=0x00f00200;else cursor[3]=0x00f00170;
  previous=(u32)cursor&0xffffff;
  if(level>=128) {
   *(u32 *)&p->state=p->nextState;func_80065090(p,0);
   cursor[1]=0x60ffffff;cursor+=4;*ot=previous;
   break;
  }
  p->fade=level;level<<=1;
  cursor[1]=level|(level<<8)|(level<<16)|0x62000000;
  cursor+=4;cursor[0]=previous|0x01000000;
  cursor[1]=D_8008F6AC|0x20;
  previous=(u32)cursor&0xffffff;
  cursor+=2;*ot=previous;
  goto gameplay;
 }
 case 5:
  cursor=func_8006761C(p,render,cursor,step);
  cursor=func_80029ED0(cursor,p,render);
  if(p->f386)func_8004C528(p,p->f386);
  break;
 case 1:
  if(p->f340<31)cursor=func_80029ED0(cursor,p,render);
  cursor=func_8006761C(p,render,cursor,step);
  if(p->f2fc && !p->f368) {
   s32 pass=0;
   if(p->f290){
    func_800733D4(render+0x75c,0x1b8);
    cursor=func_80044F14(p,cursor,render);
    cursor=func_8005F5E4(p,render,cursor,p->f74,1);
    pass=2;
   }
   cursor=func_8005F5E4(p,render,cursor,p->f74,pass);
  }
  if(p->f2f8){
   func_8003F758(p,step);
   if(p->f290) {
    cursor=func_800440DC(p,render,cursor,step,1);
    cursor=func_800440DC(p,render,cursor,step,2);
   } else cursor=func_800440DC(p,render,cursor,step,0);
  }
  if(p->f3a0!=p->f3a4){
   p->f3a4+= (p->f3a0-p->f3a4)>>2;
   func_80075CEC(p->f3a4);
  }
  break;
 }
 cursor=func_8002378C(p,render,cursor,step);
 if(p->mode>0 && !(p->flags&2) && !p->f360)
  cursor=func_8002CA04(cursor,render,p);
 return cursor;
}
#endif

#if N2O_FUNCTION == 0x800234E8
// 0x800234E8
s32 *D_8001D614;
extern void D_8008DAEC(s32, void *);
extern void func_80072EE8(s32);
extern void level_parse(u8 *, u8 *, s32, s32);

void level_load(Unk067 *obj, s32 n, void *arg2)
{
    s32 flip;
    s32 key;
    u8 *buf;
    s16 mode;
    s16 sub;

    flip = 0;
    while (n >= 15) {
        n -= 15;
        flip ^= 0x40;
    }
    if (obj->unk368 != 0) {
        n += 15;
        while (n >= 30) {
            n -= 15;
        }
    }
    key = n | flip;
    if (key == obj->lastKey) {
        return;
    }
    buf = ((u8 *)obj) + 0x17C64;
    obj->unk2540 = 0;
    obj->unk2560 = 0;
    obj->posZ = 0;
    obj->posOffset = 0;
    if (arg2 != ((u8 *)obj) + 0x15FEC) {
        buf = ((u8 *)obj) + 0x49C64;
    }
    func_80072EE8(0);
    D_8008DAEC(D_8001D614[n * 2] + (s32)D_8001D614, buf);
    level_parse(obj, buf, flip, n);
    obj->lastKey = key;
    mode = 0;
    sub = 0;
    switch (n) {
    case 11:
        mode = 5;
        break;
    case 9:
        mode = 4;
        break;
    case 6:
        mode = 2;
        break;
    case 10:
        mode = 1;
    case 12:
        sub = 1;
        break;
    default:
        if (obj->cheatWater == 0) {
            break;
        }
        if (flip != 0) {
            break;
        }
    case 3:
        mode = 3;
        break;
    }
    obj->mode = mode;
    obj->unk3AA = sub;
}
#endif

#if N2O_FUNCTION == 0x80023678
// 0x80023678
void func_80023678(Unk067 *state, s32 value) {
    state->unk320 = value | 0x8000;
}
#endif

#if N2O_FUNCTION == 0x80023684
// 0x80023684
void func_80023684(Unk067 *arg0, s32 arg1, s32 arg2) {
    u32 f = arg0->unk320;
    if (f & 0x4000) {
        arg0->unk320 = f - 0x4000;
        func_80072EE8(0);
        func_8006F644(arg0->unk2E4, arg0, arg2);
    }
    if (f & 0x8000) {
        f &= 0x3FFF;
        arg0->unk320 = 0;
        level_load(arg0, f, arg1, 1);
        func_80021980(arg0, f);
    }
}
#endif

#if N2O_FUNCTION == 0x80023728
// 0x80023728
extern s32 D_8008E6AC;

/* Rounds arg0 + 0x17C64 up to a multiple of 8 (0x17C6B = 0x17C64 + 7). */
void func_80023728(s32 arg0) {
    s32 value;
    s32 temp;

    value = 0x17C6B;
    temp = (value + arg0) & ~7;
    value = temp;
    temp = func_800555C8(&D_8008E6AC, temp, 0x96000, 0);
    if (temp) {
        func_8004BCE4(value);
    }
}
#endif

#if N2O_FUNCTION == 0x80026C30
// 0x80026C30
void func_80026C30(u32 *p, u32 *o, int c, s32 f) {
    u32 x;
    u32 h;
    u32 t;
    u32 a;
    u32 b;
    u32 v;
    char pad[16];
    u32 *q;

    q = p;
    x = q[0];
    h = x & 0xFFFF;
    h += ((s16 *)p)[2];
    h += ((s16 *)p)[4];
    h /= 3;
    t = q[1];
    x += t;
    t = q[2];
    x += t;
    x >>= 16;
    x /= 3;
    h = (u32)((s32)(h - (s16)c) * f) >> 4;
    v = (u32)((s32)(x - (c >> 16)) * f) >> 4;
    a = q[0];
    b = q[1];
    o[2] = (((a >> 16) + v) << 16) | (((a & 0xFFFF) + h) & 0xFFFF);
    o[4] = (((b >> 16) + v) << 16) | (((b & 0xFFFF) + h) & 0xFFFF);
    a = q[2];
    b = q[3];
    o[6] = (((a >> 16) + v) << 16) | (((a & 0xFFFF) + h) & 0xFFFF);
    o[8] = (((b >> 16) + v) << 16) | (((b & 0xFFFF) + h) & 0xFFFF);
}
#endif

#if N2O_FUNCTION == 0x80026D4C
// 0x80026D4C
/* FAKE: volatile locals force loads/stores */
struct Unk_80026D4C {
    char pad_00[4]; /* off 0x0 */
    s16 unkF004;   /* off 0x4 */
    char pad_06[2]; /* off 0x6 */
    s16 unkF006;   /* off 0x8 */
};
void func_80026D4C(u32 *p, u32 *o, int c, s32 f) {
    struct Unk_80026D4C *ptr = (struct Unk_80026D4C *)p;
    u32 x;
    u32 h;
    u32 t;
    u32 a;
    u32 b;
    u32 v;
    char pad[16];
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile u32 *q;

    q = p;
    x = q[0];
    h = x & 0xFFFF;
    h += ptr->unkF004;
    h += ptr->unkF006;
    h /= 3;
    t = q[1];
    x += t;
    t = q[2];
    x += t;
    x >>= 16;
    x /= 3;
    h = (u32)((s32)(h - (s16)c) * f) >> 4;
    x = (s32)(x - (c >> 16)) * f;
    b = q[1];
    a = q[0];
    o[2] = (((a >> 16) + (x >> 4)) << 16) | (((a & 0xFFFF) + h) & 0xFFFF);
    v = x >> 4;
    x = q[2];
    o[4] = (((b >> 16) + v) << 16) | (((b & 0xFFFF) + h) & 0xFFFF);
    o[6] = (((x >> 16) + v) << 16) | (((x & 0xFFFF) + h) & 0xFFFF);
}
#endif

#if N2O_FUNCTION == 0x80026E44
// 0x80026E44
void func_80026E44(u32 *p, u32 *o, int c, s32 f) {
    u32 x;
    u32 h;
    u32 t;
    u32 a;
    u32 b;
    u32 v;
    char pad[16];
    u32 *q;

    q = p;
    x = q[0];
    h = x & 0xFFFF;
    h += ((s16 *)p)[2];
    h += ((s16 *)p)[4];
    h /= 3;
    t = q[1];
    x += t;
    t = q[2];
    x += t;
    x >>= 16;
    x /= 3;
    h = (u32)((s32)(h - (s16)c) * f) >> 4;
    v = (u32)((s32)(x - (c >> 16)) * f) >> 4;
    a = q[0];
    b = q[1];
    o[2] = (((a >> 16) + v) << 16) | (((a & 0xFFFF) + h) & 0xFFFF);
    o[5] = (((b >> 16) + v) << 16) | (((b & 0xFFFF) + h) & 0xFFFF);
    a = q[2];
    b = q[3];
    o[8] = (((a >> 16) + v) << 16) | (((a & 0xFFFF) + h) & 0xFFFF);
    o[11] = (((b >> 16) + v) << 16) | (((b & 0xFFFF) + h) & 0xFFFF);
}
#endif

#if N2O_FUNCTION == 0x80026F60
// 0x80026F60
union Unk_80026F60_2 {
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile u32 unk0; /* off 0x0 */
    s16 unk0a[2];      /* off 0x0 */
};
struct Unk_80026F60 {
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile u32 unk0;         /* off 0x0 */
    union Unk_80026F60_2 unk4; /* off 0x4 */
    union Unk_80026F60_2 unk8; /* off 0x8 */
};
struct Unk_80026F60_3 {
    char pad_00[8]; /* off 0x0 */
    u32 unk8;       /* off 0x8 */
    char pad_0C[8]; /* off 0xC */
    u32 unk14;      /* off 0x14 */
    char pad_18[8]; /* off 0x18 */
    u32 unk20;      /* off 0x20 */
};
void func_80026F60(u32 *p, u32 *o, int c, s32 f) {
    struct Unk_80026F60 *obj = (struct Unk_80026F60 *)p;
    struct Unk_80026F60_3 *ptr = (struct Unk_80026F60_3 *)o;
    u32 x;
    u32 h;
    u32 t;
    u32 a;
    u32 b;
    u32 v;
    char pad[16];

    x = obj->unk0;
    h = x & 0xFFFF;
    h += obj->unk4.unk0a[0];
    h += obj->unk8.unk0a[0];
    h /= 3;
    t = obj->unk4.unk0;
    x += t;
    t = obj->unk8.unk0;
    x += t;
    x >>= 16;
    x /= 3;
    h = (u32)((s32)(h - (s16)c) * f) >> 4;
    x = (s32)(x - (c >> 16)) * f;
    b = obj->unk4.unk0;
    a = obj->unk0;
    ptr->unk8 = (((a >> 16) + (x >> 4)) << 16) | (((a & 0xFFFF) + h) & 0xFFFF);
    v = x >> 4;
    x = obj->unk8.unk0;
    ptr->unk14 = (((b >> 16) + v) << 16) | (((b & 0xFFFF) + h) & 0xFFFF);
    ptr->unk20 = (((x >> 16) + v) << 16) | (((x & 0xFFFF) + h) & 0xFFFF);
}
#endif

#if N2O_FUNCTION == 0x80027058
// 0x80027058
void func_80027058(u32 *p, u32 *o, int c, s32 f) {
    u32 x;
    u32 h;
    u32 t;
    u32 a;
    u32 b;
    u32 v;
    char pad[16];
    u32 *q;

    q = p;
    x = q[0];
    h = x & 0xFFFF;
    h += ((s16 *)p)[2];
    h += ((s16 *)p)[4];
    h /= 3;
    t = q[1];
    x += t;
    t = q[2];
    x += t;
    x >>= 16;
    x /= 3;
    h = (u32)((s32)(h - (s16)c) * f) >> 4;
    v = (u32)((s32)(x - (c >> 16)) * f) >> 4;
    a = q[0];
    b = q[1];
    o[2] = (((a >> 16) + v) << 16) | (((a & 0xFFFF) + h) & 0xFFFF);
    o[3] = (((b >> 16) + v) << 16) | (((b & 0xFFFF) + h) & 0xFFFF);
    a = q[2];
    b = q[3];
    o[4] = (((a >> 16) + v) << 16) | (((a & 0xFFFF) + h) & 0xFFFF);
    o[5] = (((b >> 16) + v) << 16) | (((b & 0xFFFF) + h) & 0xFFFF);
}
#endif

#if N2O_FUNCTION == 0x80027174
// 0x80027174
struct Unk_80027174 {
    char pad_00[4]; /* off 0x0 */
    s16 unk4;       /* off 0x4 */
    char pad_06[2]; /* off 0x6 */
    s16 unk8;       /* off 0x8 */
};

void func_80027174(u32 *arg0, u32 *arg1, int arg2, s32 arg3) {
    struct Unk_80027174 *ptr = (struct Unk_80027174 *)arg0;
    u32 value0;
    u32 value1;
    u32 value2;
    u32 value3;
    u32 value4;
    u32 value5;
    char pad[16];
    /* volatile reads: the compiler's load order depends on them */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile u32 *words;

    words = arg0;
    value0 = words[0];
    value1 = value0 & 0xFFFF;
    value1 += ptr->unk4;
    value1 += ptr->unk8;
    value1 /= 3;
    value2 = words[1];
    value0 += value2;
    value2 = words[2];
    value0 += value2;
    value0 >>= 16;
    value0 /= 3;
    value1 = (u32)((s32)(value1 - (s16)arg2) * arg3) >> 4;
    value0 = (s32)(value0 - (arg2 >> 16)) * arg3;
    value4 = words[1];
    value3 = words[0];
    arg1[2] = (((value3 >> 16) + (value0 >> 4)) << 16) | (((value3 & 0xFFFF) + value1) & 0xFFFF);
    value5 = value0 >> 4;
    value0 = words[2];
    arg1[3] = (((value4 >> 16) + value5) << 16) | (((value4 & 0xFFFF) + value1) & 0xFFFF);
    arg1[4] = (((value0 >> 16) + value5) << 16) | (((value0 & 0xFFFF) + value1) & 0xFFFF);
}
#endif

#if N2O_FUNCTION == 0x80027938
// 0x80027938
typedef struct {
    char pad_00[4];   /* off 0x0 */
    u8 type;          /* off 0x4 */
    char pad_05;      /* off 0x5 */
    u16 flags;        /* off 0x6 */
    char pad_08[0xC]; /* off 0x8 */
    s32 unk14;        /* off 0x14 */
    char pad_18[8];   /* off 0x18 */
} Unk055;

typedef struct {
    Unk055 *item;
    u32 val;
} Unk038;

typedef struct Unk_80027938_a0 {
    char pad_00[0xBC];      /* off 0x0 */
    s32 unkBC;              /* off 0xBC */
    char pad_C0[0x108];     /* off 0xC0 */
    s32 unk1C8;             /* off 0x1C8 */
    char pad_1CC[0x2620];   /* off 0x1CC */
    Unk055 unk27EC[150]; /* off 0x27EC */
} Unk_80027938_a0;

struct Unk_80027938_3 {
    char pad_00[0x14]; /* off 0x0 */
    s32 unkF00C;      /* off 0x14 */
    u16 unkF011;      /* off 0x18 */
};

s32 D_8001D904;
s32 stray_80027268_nop(void *, Unk038 *, s32, s32, s32);

s32 func_80027938(Unk_80027938_a0 *arg0, s32 arg1, struct Unk_80027938_3 *arg2) {
    Unk038 arr[40];
    s32 ret = 0;
    u32 n = 0;
    Unk055 *item = arg0->unk27EC;
    u16 k = 0x16;
    s32 s2 = arg0->unkBC;
    s32 base = arg2->unkF00C;
    s32 len = arg0->unk1C8;
    s32 half;
    s32 d;
    u16 j;
    u16 m;

    s2 <<= arg1;
    base -= 0x400;
    half = -(len >> 1);
    D_8001D904 += 1;
    D_8001D904 += arg1;
    for (;;) {
        u32 type;
        if (k >= 0x96) {
            break;
        }
        type = item->type;
        if ((item->flags & 0x10) && type < 0x36) {
            d = item->unk14 - base;
            if (d < half) {
                d += len;
            }
            if (type == 0x25) {
                d <<= 1;
            }
            if ((u32)d < 0x2800) {
                for (j = 0; j < n; j++) {
                    if ((u32)d < arr[j].val) {
                        for (m = n; j < m; m--) {
                            arr[m].item = arr[m - 1].item;
                            arr[m].val = arr[m - 1].val;
                        }
                        n++;
                        arr[j].item = item;
                        arr[j].val = d;
                        goto next;
                    }
                }
                arr[n].item = item;
                arr[n].val = d;
                n++;
            next:
                if (n >= 0x27) {
                    break;
                }
            }
        }
        item++;
        k++;
    }
    if (n != 0) {
        ret = stray_80027268_nop(arg0, arr, n, arg2->unkF011, ret);
        if (ret & 0xA0) {
            d = arg2->unkF011;
            if (ret & 0x80) {
                d += s2;
            }
            if (ret & 0x20) {
                d -= s2;
            }
            ret = stray_80027268_nop(arg0, arr, n, d, ret);
        }
    }
    return ret;
}
#endif

#if N2O_FUNCTION == 0x80027B50
// 0x80027B50
extern void func_8004C5F8(s32, s32);
extern s32 func_80027938(void *, s32, void *);
extern u32 D_8008E8B4[];
extern void func_80072EE8(s32);
extern void func_8006F644(s32, void *, s32);
extern void level_load(void *, s32, s32, s32);
extern void func_80021980(void *, s32);
void func_80027C04(u8 *arg0, u8 *arg1, s32 arg2);
void func_80027B50(u8 *arg0, s32 arg1) {
    Unk123 *ptr;
    u8 *ptr2;
    int val;
    u16 *ptr3;
    u8 *ptr4;
    int val2;
    int val3;
    u32 *ptr5;
    Unk123 *ptr6;
    u16 *ptr7;
    char val4;
    s32 v;
    u8 *ptr8;
    int val5;
    u8 *ptr9;
    int val6;
    u8 *ptr10;
    u8 *ptr11;
    u16 *ptr12;
    ptr2 = arg0;
    ptr2 = ptr2 + 0x228;
    ptr6 = arg0;
    v = !(ptr6->unk23C & 0x2DB);
    if (v) {
        u16 *ptr13;
        ptr3 = (u16 *)ptr2;
        ptr8 = 0x2552 + arg0;
        ptr4 = ptr8;
        ptr11 = ptr4;
        if ((*(ptr7 = ptr3)) != 1) {
            ptr13 = ((u8 *)ptr6);
            ptr12 = (u16 *)(ptr2 = arg0 + 0x2532);
            if ((*ptr12) & 0x10) {
                val2 = 16;
                val4 = 0x18;
                arg0[val4] = 0x7F;
                val = val2;
                ptr10 = 0x10 + arg0;
                *((u32 *)ptr10) = ((*((u32 *)((u8 *)ptr13 + 0x10))) & 0xFFFFB35F) |
                                  (func_80027938(arg0, arg1, ((u8 *)ptr6) + 0x252C));
            }
        } else {
            ptr9 = arg0 + 0x254C;
            val3 = (*(ptr13 = (u16 *)ptr11)) & 0x10;
            if (val3) {
                val6 = 0x1C;
                arg0[val6] = 0x7F;
                ptr = arg0;
                ptr4 = ((u8 *)ptr);
                ptr4 += 0x10;
                ptr5 = (u32 *)ptr4;
                v = func_80027938((0, ptr), arg1, ptr9);
                val5 = v;
                val5 = ((long)(ptr->unk10 & 0xB35FFFFF)) | (val5 << 16);
                *ptr5 = val5;
            }
        }
    }
}

void add_capped_counter_and_update_digits(u8 *arg0, s32 arg1, u32 arg2);
void func_80023684(u8 *arg0, s32 arg1, s32 arg2);
#endif

#if N2O_FUNCTION == 0x80027C04
// 0x80027C04
extern s32 func_8004C5F8(s32, s32);

struct Unk_80027C04 {
    char pad_00[0x290];  /* off 0x0 */
    s32 unk290;          /* off 0x290 */
    char pad_294[0x170]; /* off 0x294 */
    s16 unk404;          /* off 0x404 */
};

struct Unk_80027C04_2 {
    char pad_00[0x14]; /* off 0x0 */
    u8 unk14;          /* off 0x14 */
    u8 unk15;          /* off 0x15 */
};

void func_80027C04(u8 *arg0, u8 *arg1, s32 arg2) {
    struct Unk_80027C04 *ptr = (struct Unk_80027C04 *)arg0;
    struct Unk_80027C04_2 *value = (struct Unk_80027C04_2 *)arg1;

    value->unk14++;
    if ((value->unk15 & 1) != 0) {
        func_8004C5F8(7, 0x10);
        if (ptr->unk290 != 0) {
            *(s16 *)((arg2 & 1) * 2 + (s32)arg0 + 0x404) = 0x78;
            return;
        }
        ptr->unk404 = 0x78;
    }
}
#endif

#if N2O_FUNCTION == 0x80027DF4
// 0x80027DF4
extern u32 D_8008E8B4[];
void add_capped_counter_and_update_digits(u8 *p, s32 index, u32 increment)
{
 u32 value, divisor, digit;
 u32 *table;
 u8 *digits;
 s32 i;
 if (((Unk067 *)p)->unk28C==0) {
  p += (index & 255)*24+0x1E0;
  value=((Unk067 *)p)->cappedCounter;
  value+=increment;
  digits=p+0x10;
  if(value>=1000) value=999;
  ((Unk067 *)p)->cappedCounter=value;
  i=0;
  table=D_8008E8B4;
  do {
   divisor=*table;
   if(value>=divisor) {
    digit=value/divisor;
    value%=divisor;
   } else { digit=0; }
   *digits=digit;
   digits++;
   i++;
   table++;
  } while(i<2);
  *digits=value;
 }
}
#endif

#if N2O_FUNCTION == 0x80027E90
// 0x80027E90
s32 func_80027E90(s32 *a, u8 b) {
    u32 i;
    u16 v;
    i = D_8008AB10[b];
    v = D_8008AF78[i];
    a[4] = (v - 1) | 0xF0000;
    a[3] = D_8008AC10[i] | 0x48730000;
    return v;
}
#endif

#if N2O_FUNCTION == 0x800280A0
// 0x800280A0
 extern u8 D_8008AB10[];
extern u16 D_8008AF78[];

s32 func_800280A0(u8 *s) {
    s32 sum = 0;
    u16 *w = D_8008AF78;
    u8 c;
loop:
    c = *s++;
    if (c == 0) goto end;
    sum += w[D_8008AB10[c]];
    goto loop;
end:
    return sum;
}
#endif

#if N2O_FUNCTION == 0x80028750
// 0x80028750
extern u8 D_8008AB10[];
extern u16 D_8008AF78[];

s32 func_80028750(u8 *p) {
    s32 sum = 0;
    s32 r;
    u8 c;
    if (p != 0) {
        do {
            c = *p++;
            sum += *(u16 *)((u8 *)D_8008AF78 + D_8008AB10[c] * 2);
        } while (c);
        r = sum - 8;
    } else {
        r = 0;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x8002888C
// 0x8002888C
extern u8 D_8008AB10[];
extern u16 D_8008AE54[];

s32 func_8002888C(u8 *p) {
    s32 sum = 0;
    s32 r;
    u8 c;
    if (p != 0) {
        do {
            c = *p++;
            sum += *(u16 *)((u8 *)D_8008AE54 + D_8008AB10[c] * 2);
        } while (c);
        r = sum - 4;
    } else {
        r = 0;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x80028A78
// 0x80028A78
extern u16 D_8008EC2C[4];
extern u16 D_80091180[4];
u16 D_8001FF14;
u16 D_8001FF16;
u16 D_8001FF18;
u16 D_8001FF1A;
s32 D_8001D8FC;
u32 *func_80028A78(u16 arg0, u32 *pkt, s32 arg2) {
    u32 tag;
    u32 tmp;
    u32 last;
    u32 *end;
    int i;
    u16 *src;
    u16 *dst;
    u16 c;
    u16 x0;
    u16 x1;
    u32 y0;
    u32 *ptr;
    u32 y1;
    u32 cc;
    u32 xy0;
    u32 xy2;
    u32 ym;
    tag = ((u32)pkt) & 0xffffff;
    i = 0;
    dst = D_80091180;
    src = D_8008EC2C;
    tmp = D_8008F6AC;
    pkt[0] = 0x01000000 | arg2;
    pkt[1] = tmp | 0x3c;
    pkt += 2;
    do {
        u16 s = *(src++);
        *dst = (*dst) + (((s16)(s - (*dst))) >> 2);
        dst++;
        i++;
    } while (i < 4);
    c = arg0 << 3;
    x0 = D_8001FF14;
    x1 = D_8001FF16;
    cc = D_8001FF1A;
    y0 = D_8001FF18;
    y1 = cc;
    pkt[0] = tag | 0x08000000;
    tag = ((u32)pkt) & 0xffffff;
    pkt[1] = 0x3a000000;
    pkt[3] = 0;
    cc = c | (c << 8);
    pkt[5] = cc;
    pkt[7] = 0;
    x0 -= 16;
    x1 += 16;
    y0 -= 16;
    y1 += 33;
    ym = (y0 + y1) >> 1;
    y0 <<= 16;
    y1 <<= 16;
    ym <<= 16;
    xy0 = y0 | x0;
    y0 |= x1;
    ym |= (x0 + x1) >> 1;
    pkt[2] = xy0;
    pkt[4] = y0;
    pkt[6] = ym;
    xy2 = y1 | x1;
    pkt[8] = xy2;
    pkt += 9;
    pkt[0] = tag | 0x08000000;
    tag = ((u32)pkt) & 0xffffff;
    y1 |= x0;
    pkt[1] = 0x3a000000;
    pkt[2] = xy0;
    pkt[3] = cc;
    pkt[4] = ym;
    pkt[5] = 0;
    pkt[6] = y1;
    pkt[7] = 0;
    pkt[8] = xy2;
    pkt += 9;
    last = D_8008F6AC;
    pkt[0] = tag | 0x01000000;
    ptr = pkt;
    tag = ((u32)ptr) & 0xffffff;
    end = ptr + 2;
    D_8001D8FC = tag;
    last |= 0x5c;
    pkt[1] = last;
    return end;
}
#endif

#if N2O_FUNCTION == 0x80028BF0
// 0x80028BF0
typedef struct Unk_80028BF0 {
    char pad_00[0x10];  /* off 0x0 */
    u32 unk10;          /* off 0x10 */
    u32 unk14;          /* off 0x14 */
    char pad_18[0x34];  /* off 0x18 */
    s32 unk4C;          /* off 0x4C */
    s32 unk50;          /* off 0x50 */
    char pad_54[0x1E8]; /* off 0x54 */
    u16 flags;          /* off 0x23C */
    char pad_23E[0x4E]; /* off 0x23E */
    s32 unk28C;         /* off 0x28C */
    s32 unk290;         /* off 0x290 */
    char pad_294[0x86]; /* off 0x294 */
    u8 unk31A;          /* off 0x31A */
} Unk_80028BF0;
typedef struct Unk_8007EA58 {
    s32 unk00;      /* off 0x0 */
    char pad_04[8]; /* off 0x4 */
} Unk_8007EA58;
typedef struct Unk_8008FF80 {
    char pad_00[0x1EC]; /* off 0x0 */
    s32 unk1EC;         /* off 0x1EC */
    char pad_1F0[0x4];  /* off 0x1F0 */
    s32 unk1F4;         /* off 0x1F4 */
} Unk_8008FF80;
u16 D_8001D618;
s16 D_8001D61E;
s16 D_8001D620;
u16 D_8001D622;
s32 D_8001D950, D_8001D954;
u8 D_8001D968, D_8001D988;
s32 D_8001D9AC, D_8001D9B0, D_8001D9B4, D_8001D9B8, D_8001D9BC;
u16 D_8001D9C8;
s16 D_8001DA14;
s32 D_8001DA18, D_8001FF1C;
extern s16 D_8007EA56, D_8007EA96, D_8007EAA6, D_8007EAB6, D_8007EACE;
extern Unk_8007EA58 D_8007EA58;
extern s32 D_8007EAB8, D_8008F6B0, D_800903BC;
extern s16 D_8008E884[];
extern u8 D_8008EBD4[], D_8008EBF8[];
extern Unk_8008FF80 *D_8008FF80;
void options_menu_update(Unk_80028BF0 *p) {
    u8 color[4];
    u32 buttons, oldButtons, pressed;
    s32 selected, max, skip;
    s16 value;
    s32 brightness;
    u8 *bar;
    buttons = p->unk10;
    oldButtons = p->unk14;
    if (p->unk31A & 1) {
        buttons >>= 16;
        oldButtons >>= 16;
    }
    {
        s32 text;
        if (p->unk4C == -1) {
            text = D_8001D9BC;
            D_8001D618 = 1;
        } else {
            text = D_8001D9B8;
            D_8001D618 = 0;
        }
        if (D_8007EA58.unk00 != text) {
            D_8007EA58.unk00 = text;
            D_8007EA56 = 0;
        }
    }
    if (D_8001FF1C) {
        D_8001FF1C += 0x50;
        pressed = buttons & ~oldButtons;
        if (p->unk290)
            D_8001FF1C += 0x50;
        if ((pressed & 0x80) && (D_8001FF1C & 7) != 1) {
            func_8004C4E0(0x1b);
            D_8001FF1C = 1;
        }
        if ((pressed & 0x20) && (D_8001FF1C & 7) != 2) {
            func_8004C4E0(0x1b);
            D_8001FF1C = 2;
        }
        if (pressed & 0x4000) {
            p->unk14 = buttons;
            if ((D_8001FF1C & 7) == 2) {
                p->flags &= ~2;
                reset_player_gameplay_state(p);
                func_8004C4E0(0x29);
            } else
                func_8004C4E0(0x3c);
            D_8001FF1C = 0;
        }
        if (pressed & 1) {
            D_8001FF1C = 0;
            p->unk14 = p->unk10;
            p->flags &= ~2;
            if (D_8001D9C8 == 0x10)
                D_8001D9C8 = 0xf;
            func_8004C4E0(0x29);
        } else if (pressed & 0x1000) {
            func_8004C4E0(0x3c);
            D_8001FF1C = 0;
        }
    } else {
        selected = D_8001DA18;
        max = 6;
        if (selected > max)
            selected = 0;
        if (!(buttons & 0xa0)) {
            if (buttons & 0x10) {
                if (!(oldButtons & 0x10)) {
                    if (--selected < 0)
                        selected = 6;
                    func_8004C4E0(0x2c);
                }
            } else if ((buttons & 0x40) && !(oldButtons & 0x40)) {
                if (++selected > max)
                    selected = 0;
                func_8004C4E0(0x2c);
            }
        }
        {
            s32 text;
            if (selected == 6)
                text = D_8001D954;
            else
                text = D_8001D950;
            max = 31;
            skip = 2000;
            D_8007EAB8 = text;
            D_8007EAB6 = 0;
        }
        if (D_8001DA14)
            --D_8001DA14;
        else {
            value = D_8008E884[selected];
            switch (selected) {
            case 0:
                max = 1;
                goto cycle;
            case 4:
                max = 2;
                goto cycle;
            case 5:
                if (D_800903BC)
                    skip = 2;
                max = D_8008FF80->unk1EC;
                if (D_8008FF80->unk1F4 < 0)
                    --max;
                ++max;
            cycle:
                if ((buttons & 0x80) && !(oldButtons & 0x80)) {
                    D_8001DA14 = 2;
                    --value;
                    if (value == skip)
                        --value;
                    if (value < 0)
                        value = max;
                    func_8004C4E0(0x3c);
                }
                if ((buttons & 0x20) && !(oldButtons & 0x20)) {
                    D_8001DA14 = 2;
                    ++value;
                    if (value == skip)
                        ++value;
                    if (value > max)
                        value = 0;
                    func_8004C4E0(0x3c);
                }
                break;
            default:
                if ((buttons & 0x80) && value != 0) {
                    --value;
                    D_8001DA14 = 2;
                    func_8004C400(0x2c);
                }
                if ((buttons & 0x20) && value != max) {
                    ++value;
                    D_8001DA14 = 2;
                    func_8004C400(0x2c);
                }
            }
            D_8008E884[selected] = value;
        }
        if (selected == 6 && (buttons & 0x4000) && !(oldButtons & 0x4000)) {
            D_8001FF1C = 1;
            func_8004C4E0(0x1b);
        }
        if (((buttons & 8) && !(oldButtons & 0x5008)) || ((buttons & 1) && !(oldButtons & 0x5001))) {
            p->unk14 = p->unk10;
            p->flags &= ~2;
            if (D_8001D9C8 == 0x10)
                D_8001D9C8 = 0xf;
            func_8004C4E0(0x29);
        }
        if (D_8001DA14 == 2) {
            switch (selected) {
            case 0:
                p->unk50 = 0;
                p->flags &= ~8;
                if (D_8008E884[selected])
                    p->unk4C = -1;
                else if (p->unk28C)
                    p->unk4C = -2;
                else
                    p->unk4C = 0;
                break;
            case 1:
                func_8004C914();
                break;
            case 3:
            case 4: {
                s32 setting = D_8001D620;
                if (setting == 3)
                    setting = 0;
                D_8008F6B0 = setting;
                brightness = D_8001D61E * 2108 / 256;
                if ((u32)brightness >= 256)
                    brightness = 255;
                color[0] = brightness;
                color[1] = 0;
                color[2] = brightness;
                color[3] = 0;
                if (D_8001D620 == 2) {
                    brightness = (u32)brightness >> 1;
                    color[0] = brightness;
                    color[1] = brightness;
                    color[2] = brightness;
                    color[3] = brightness;
                }
                func_8004C9A0(color);
            } break;
            case 5:
                func_8004CEDC((s16)D_8001D622, 0);
                break;
            }
        }
        {
            s32 text;
            u8 option;
            option = (u8)D_8001D622;
            text = D_8001D9AC;
            switch (option) {
            case 0:
                text = D_8001D9B4;
                break;
            case 1:
                text = D_8001D9B0;
                break;
            }
            func_800567AC(D_8008EBF8, text, option - 1);
        }
        {
            u16 barValue;
            D_8007EAA6 = 0;
            barValue = *(u16 *)((u8 *)&D_8008E884 + selected * 2);
            bar = D_8008EBD4;
            D_8001DA18 = selected;
            if (selected > 0) {
                if (selected >= 4) {
                    if (selected == 4) {
                        D_8007EA96 = 0;
                        D_8001D968 = 0;
                    } else
                        bar[0] = 0;
                } else {
                    s32 t = (s16)barValue;
                    if (t)
                        func_80071BFC(bar, 0x3a, t);
                    if (t != 31)
                        func_80071BFC(bar + t, 0x3b, 31 - t);
                    D_8001D988 = 0;
                    D_8007EACE = 0;
                }
            } else
                bar[0] = 0;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80029694
// 0x80029694
u32 *func_80029694(u32 *p, u32 *ot, u32 x, u32 y1, u32 y2) {
    u32 t;
    t = ot[0x78 / 4];
    p[0] = t | 0x04000000;
    p[1] = 0x64808080;
    p[2] = (y1 << 16) | x;
    p[3] = 0x73F337B0;
    p[4] = 0xB0011;
    t = (u32)p & 0xFFFFFF;
    p += 5;
    p[0] = t | 0x04000000;
    p[1] = 0x64808080;
    p[2] = (y2 << 16) | x;
    p[3] = 0x73F342B0;
    p[4] = 0xB0011;
    t = (u32)p & 0xFFFFFF;
    p += 5;
    p[0] = t | 0x01000000;
    p[1] = D_8008F6AC | 0x1C;
    t = (u32)p & 0xFFFFFF;
    ot[0x78 / 4] = t;
    return p + 2;
}
#endif

#if N2O_FUNCTION == 0x80029744
// 0x80029744
u16 D_8001D79A;
s32 D_8001D79C;
s32 D_8001D7C0;
s32 D_8001D8FC;
extern u8 D_8008E994[];
extern u8 D_8008E9A4[];
extern u8 D_8008EA04[];
extern u8 D_8008EA14[];
extern u8 D_8008EA20[];
extern s32 D_8008EC88[];
extern s32 D_8008F6AC;
extern u32 *func_800282E8(void *, s32, s32, u32 *, s32, s32, s32);
extern u32 *func_80061C50(void *, s32, void *, u32 *, s32, s32, s32);
u32 *func_80029744(u32 *arg0, void *arg1, u8 *arg2, u32 arg3, s32 arg4) {
    u32 *t3 = arg0;
    u32 s3 = arg3;
    u32 *aux1;
    int aux2;
    s32 s4 = 0;
    u32 s7 = s3 >> 16;
    int aux3;
    int aux4;
    unsigned s5 = s3 >> 18;
    u32 t4;
    unsigned long aux5;
    s32 aux6;
    int aux7;
    int aux8;
    unsigned long s1;
    int aux9;
    unsigned long aux10;
    int aux11;
    u32 s2;
    int aux12;
    s32 stk1;
    int aux13;
    u32 *aux14;
    int aux15;
    unsigned long aux16;
    s32 fp;
    u32 *s6;
    u8 *a0_ptr;
    t4 = *((u32 *)(arg2 + 0x78));
    aux7 = 0x78;
    fp = D_8008F6AC;
    s6 = (u32 *)(arg2 + aux7);
    stk1 = (s5 + 0xCD) << 16;
    if (arg4 != 0) {
        s32 s0;
        u32 v1_pos;
        s32 cur;
        unsigned v0;
        cur = D_8001D79C;
        v0 = D_8008EC88[arg4];
        if (cur != v0) {
            D_8001D79C = v0;
            D_8001D79A = 0;
        }
        s1 = 0x14 - s5;
        aux9 = 0x170;
        s2 = (u8)D_8001D79A;
        D_8001D8FC = t4;
        s0 = aux9;
        t3 = func_800282E8(D_8008EA04, s1, 0x808080, t3, t4, 0, s0);
        s1 -= 3;
        s1 <<= 16;
        t4 = D_8001D8FC;
        t3[1] = 0x64808080;
        t3[3] = 0x4D730F70;
        t3[4] = 0x00110004;
        s4 = s2;
        s2 = s4 + 0x14;
        aux13 = ((u32)t3) & 0xFFFFFF;
        s0 -= s2;
        s0 = ((u32)s0) >> 1;
        s1 += s0;
        t3[0] = t4 | 0x04000000;
        t4 = aux13;
        t3[2] = s1 - 4;
        t3 += 5;
        t3[0] = 0x04000000;
        t3[0] = t3[0] | t4;
        t4 = ((u32)t3) & 0xFFFFFF;
        t3[1] = 0x64808080;
        t3[2] = s1 + s2;
        t3[3] = (unsigned)0x4DB30FAC;
        t3[4] = 0x00110004;
        aux5 = s1;
        t3 += 5;
        t3[0] = 0x09000000;
        t3[0] = t4 | t3[0];
        t4 = ((u32)t3) & 0xFFFFFF;
        t3[1] = 0x2C808080;
        t3[2] = s1;
        t3[3] = 0x4DB30FA3;
        t3[4] = s1 + s2;
        t3[5] = 0x001C0FA3;
        t3[6] = (aux15 = aux5 + 0x120000);
        t3[7] = 0x21A3;
        t3[8] = ((u32)(s1 + s2)) + 0x120000;
        t3[9] = 0x21A3;
        t3 += 10;
    }
    aux4 = 0;
    if (s3 & 1) {
        unsigned int v1_pos;
        a0_ptr = D_8008E994;
        if (s3 & 0x400) {
            a0_ptr += 0x40;
        }
        if (s3 & 0x800) {
            aux6 = (s32)0x60;
            a0_ptr += aux6;
        }
        s2 = a0_ptr[2];
        D_8001D8FC = t4;
        s1 = stk1 | 0x20;
        t3 = func_800282E8(a0_ptr, s5 + 0xD0, 0x808080, t3, t4, 0, s2 + 0x64);
        t3[1] = 0x64808080;
        t3[3] = 0x4DB30F90;
        t3[4] = 0x00110013;
        t3[2] = s1;
        aux11 = ((int)((u32)t3)) & 0xFFFFFF;
        s1 += 0x13;
        t4 = D_8001D8FC;
        t3[0] = t4 | 0x04000000;
        t4 = aux11;
        t3 += 5;
        t3[(long)0] = t4 | 0x04000000;
        t4 = ((u32)t3) & 0xFFFFFF;
        t3[1] = 0x64808080;
        t3[2] = s2;
        t3[2] = s1 + t3[2];
        t3[3] = 0x4DB30FAC;
        t3[4] = 0x00110004;
        t3 += 5;
        t3[0] = t4 | 0x09000000;
        t4 = ((u32)t3) & 0xFFFFFF;
        t3[1] = 0x2C808080;
        aux10 = s1;
        t3[2] = aux10;
        t3[3] = 0x4DB30FA3;
        t3[4] = s1 + s2;
        t3[5] = 0x001C0FA3;
        t3[6] = s1 + 0x120000;
        t3[7] = 0x21A3;
        t3[8] = (s1 + s2) + 0x120000;
        t3[9] = 0x21A3;
        t3 += 10;
    }
    if (s3 & 2) {
        u32 v1_pos;
        a0_ptr = D_8008E9A4;
        if (s3 & 0x100) {
            a0_ptr += 0x10;
        } else if (s3 & 0x200) {
            a0_ptr += 0x20;

        } else if (s3 & 0x400) {
            a0_ptr += 0x40;
        }
        s2 = a0_ptr[2];
        D_8001D8FC = t4;
        aux6 = 0x150;
        s1 = stk1 | aux6;
        s1 = s1 - 0x13;
        aux10 = 0x27E;
        t3 = func_800282E8(a0_ptr, s5 + 0xD0, 0x808080, t3, t4, aux4, aux10 - s2);
        t3[1] = 0x64808080;
        t3[3] = 0x4D730F7D;
        t3[4] = 0x00110013;
        t3[2] = s1;
        aux11 = ((int)((u32)t3)) & 0xFFFFFF;
        s1 -= s2;
        t4 = D_8001D8FC;
        t3[0] = t4 | 0x04000000;
        t4 = aux11;
        t3 += 5;
        t3[0] = t4 | 0x04000000;
        t4 = ((u32)t3) & 0xFFFFFF;
        t3[1] = 0x64808080;
        t3[2] = s1 - 4;
        t3[3] = 0x4D730F70;
        t3[4] = 0x00110004;
        t3 += 5;
        v1_pos = s1 + s2;
        t3[0] = t4 | 0x09000000;
        aux14 = t3;
        aux16 = s1;
        t4 = ((u32)aux14) & 0xFFFFFF;
        t3[1] = 0x2C808080;
        t3[2] = aux16;
        t3[3] = 0x4D730F75;
        t3[4] = v1_pos;
        aux3 = 0x120000;
        t3[5] = 0x001C0F75;
        t3[6] = aux16 + aux3;
        t3[7] = 0x2175;
        t3[8] = v1_pos + aux3;
        t3[9] = 0x2175;
        t3 += 10;
    }
    {
        s32 v1 = D_8001D7C0;
        if (s3 & 4) {

            aux8 = 8;
            aux2 = 0;
            if (aux2 < v1) {
                v1 -= aux8;
                if (v1 < 0) {

                    v1 = 0;
                }
            }

        } else if (v1 < 0x40) {
            v1 += 8;
            if (0x41 <= v1) {
                v1 = 0x40;
            }
        }
        D_8001D7C0 = v1;
        if (0x3F > v1) {
            u32 color, uv, size, uv2;
            u32 x, w;
            w = v1 * 2;
            x = s7 + 0xF0;
            s1 = (w + x) | 0x5C0000;
            color = 0x64808080;
            uv = 0x73F337B0;
            size = 0x000B0011;
            t3[0] = t4 | 0x04000000;
            t4 = ((u32)t3) & 0xFFFFFF;
            t3[1] = color;
            t3[2] = s1;
            t3[3] = uv;
            t3[4] = size;
            t3 += 5;
            s1 += 0x260000;
            color = 0x64808080;
            uv2 = 0x73F342B0;
            size = 0x000B0011;
            t3[0] = t4 | 0x04000000;
            t4 = ((u32)t3) & 0xFFFFFF;
            t3[1] = color;
            t3[2] = s1;
            t3[3] = uv2;
            t3[4] = size;
            t3 += 5;
            aux12 = t4 | 0x01000000;
            t3[0] = aux12;
            t4 = ((u32)t3) & 0xFFFFFF;
            t3[1] = fp | 0x1C;
            t3 += 2;
        }
    }
    if (s3 & 8) {
        u32 a1_idx;
        u32 color, uv, size, tag;
        s1 = (0x18 - s7) | 0x6B0000;
        a1_idx = 0;
        do {
            tag = 0x04000000;
            color = 0x64808080;
            uv = 0x73F337B0;
            size = 0x000B0011;
            t3[0] = t4 | tag;
            t4 = ((u32)t3) & 0xFFFFFF;
            t3[1] = color;
            t3[2] = s1;
            t3[3] = uv;
            t3[4] = size;
            t3 += 5;
            s1 += 0x120000;
            aux5 = ((u32)t3) & 0xFFFFFF;
            t3[0] = t4 | tag;
            t4 = aux5;
            t3[1] = color;
            t3[2] = s1;
            t3[3] = 0x73F342B0;
            t3[4] = size;
            t3 += 5;
            a1_idx++;
            s1 = (s7 + 0x147) | 0x6B0000;
        } while (a1_idx < 2);
        t3[(2 * 0) * 4] = t4 | 0x01000000;
        t4 = ((u32)t3) & 0xFFFFFF;
        t3[1] = fp | 0x1C;
        t3 += 2;
    }
    aux1 = s6;
    *aux1 = t4;
    s2 = s5;
    aux7 = s3;
    if (aux7 & 1) {

        t3 = func_80061C50(D_8008EA14, 1, s6, t3, 0, 0x28, s2 + 0xD4);
    }
    if (aux7 & 2) {
        t3 = func_80061C50(D_8008EA20, 1, s6, t3, 0, 0x148, s2 + 0xD4);
    }
    if (s4 != 0) {
        s32 s0 = 0x18 - s5;
        s3 |= 1;
        s4 += 0xA;
        t3 = func_80061C50(D_8008EA20, 1, s6, t3, 0, ((u32)(s4 + 0x174)) >> 1, s0);
        t3 = func_80061C50(D_8008EA14, 1, s6, t3, 0, ((u32)(0x16C - s4)) >> 1, s0);
    }
    if (s3 & 3) {
        t3[0] = (*s6) | 0x01000000;
        t3[1] = fp | 0x13C;
        *s6 = ((u32)t3) & 0xFFFFFF;
        t3 += 2;
    }
    return t3;
}
#endif

#if N2O_FUNCTION == 0x8002A7C4
// 0x8002A7C4
s32 func_8004C4E0(s32); s32 func_8004DE38(void *); s32 reset_player_gameplay_state(void *);
s32 func_800630A4(s32,s32,s32 *,s32,s32,s32);
s32 D_8001D8FC;
extern s32 D_80084150,D_80084154,D_80084158,D_8008415C,D_80084160,D_80090BD8;
#define H(o) (*(u16 *)((u8 *)p+(o)))
#define W(o) (*(u32 *)((u8 *)p+(o)))
s32 func_8002A7C4(void *p,s32 list,s32 pos,s32 mode,s32 shift) {
 s32 c1,c2,t; u32 n; u32 keys; u16 flags;
 if(mode==0x100) D_80090BD8=-56; else if(mode==0x300) D_80090BD8=196;
 if(H(0x424)&1) {c2=0xF0F0F0;c1=0xF000;} else {c1=0xF0F0F0;c2=0xF000;}
 n=H(0x426);
 if(n<129) {n+=5<<shift; H(0x426)=n;}
 if(!(H(0x424)&2)) {
 list=func_800630A4(n,list,&pos,100,c1,D_80084150);
 pos=D_8001D8FC;
 list=func_800630A4(n,list,&pos,116,c2,D_80084154);
 pos=D_8001D8FC;
 } else {
 list=func_800630A4(n,list,&pos,84,0xF000,D_80084160);
 pos=D_8001D8FC;
 list=func_800630A4(n,list,&pos,100,c1,D_8008415C);
 pos=D_8001D8FC;
 list=func_800630A4(n,list,&pos,116,c2,D_80084158);
 pos=D_8001D8FC;
 }
 keys=W(0x10)&~W(0x14);
 D_80090BD8=0;
 if(*((u8 *)p+0x31A)&1) keys>>=16;
 flags=H(0x424);
 if(keys&0x10) {t=flags&1; flags^=1; if(t) goto toggle;}
 else if(keys&0x40) {if(!(flags&1)) {flags^=1; toggle: H(0x424)=flags; func_8004C4E0(44);}}
 else if(keys&0x4000) {
 func_8004C4E0(27);
 if(!(flags&2)) {
 if(flags&1) {flags=2; H(0x424)=flags; H(0x426)=0;}
 else func_8004DE38(p);
 } else {func_8004DE38(p); if(flags&1) {func_8004DE38(p);reset_player_gameplay_state(p);}}
 }
 return list;
}
#endif

#if N2O_FUNCTION == 0x8002AA54
// 0x8002AA54
u32 *func_800282E8(void *, s32, s32, u32 *, s32, s32, s32);
void func_800289C8(u16);
u32 *func_80028A78(u16, u32 *, s32);
void options_menu_update(u8 *);
u32 *func_8002A7C4(u8 *, u32 *, s32, s32, s32);
u32 *func_8006302C(s32, u32 *, s32);
u32 *func_80063114(s32, u32 *, s32 *, u8 *);
void func_800647E8(u8 *);
s16 D_8001D6F0;
s32 D_8001D8FC;
u16 D_8001D9C8;
s32 D_8001DA10;
s32 D_8001FF1C;
u16 D_8001FF20;
extern u8 D_8007EA4C[];
extern u8 D_8008E938[];
extern s32 D_8008F6AC;
u32 *func_8002AA54(u32 *pkt, u8 *obj, u8 *arg2, s32 dbl) {
    s16 *aux1;
    u16 flags;
    s32 aux2;
    int aux3;
    int aux4;
    unsigned int aux5;
    u8 *aux6;
    int aux7;
    s32 *ot;
    s32 tail;
    char aux8;
    int aux9;
    s32 aux10;
    s32 aux11;
    u32 aux12;
    s32 mode;
    s32 y;
    u8 *aux13;
    s16 *aux14;
    int aux15;
    s32 scale;
    u32 w;
    int aux16;
    u8 *aux17;
    flags = ((Unk067 *)obj)->statusFlags;
    aux6 = arg2;
    ot = (s32 *)(aux6 + 0x78);
    aux15 = 0x20;
    arg2 = (aux13 = obj);
    arg2 = arg2 + 0x1BC;
    aux5 = 0x3C;
    if (flags & 4) {

        pkt = func_80063114(*((s32 *)(0x28C + obj)), pkt, ot, obj);
    }
    if (flags & aux15) {
        aux1 = &(*((s16 *)arg2));
        (*((s16 *)arg2))--;
        aux14 = aux1;
        if (dbl && ((*aux14) != 0)) {
            (*((s16 *)arg2))--;
        }
        if ((*aux14) == 0) {
            func_800647E8(obj);
        }
    }
    aux15 = 0x30;
    scale = (mode = *((s32 *)(obj + 0x3D0)));
    aux11 = *ot;
    aux7 = 0;
    tail = aux11;
    y = 0x170;
    if (mode == 0x200) {
        mode = 0x100;
        scale = 0x100;
        if (((Unk067 *)obj)->unk31A & 1) {
            mode = 0x400;
            y = 0x300;
        } else {
            y = 0x100;
        }
    } else {
        if (dbl || D_8001D9C8) {
            if (aux9) {
                scale = 0x170;
            } else {
                scale = 0x170;
            }
        } else {
            scale = 0x170;
        }
        if (((Unk067 *)obj)->unk31A & 1) {
            aux16 = 0x2E0;
            mode = aux16;
        }
    }
    if (flags & 1) {
        u16 c = D_8001FF20;
        D_8001FF20 = c;
        D_8001FF20 = D_8001FF20 + 1;
        if (dbl) {

            D_8001FF20 = c + 2;
        }
        if (D_8001FF20 & aux15) {
            aux17 = D_8008E938;
            aux9 = 0x101080;
            pkt = func_800282E8(aux17, 0x30, aux9, pkt, tail, (0, 0), y);
            tail = D_8001D8FC;
        }
        if (flags & 0x200) {
            pkt = func_8002A7C4(obj, pkt, tail, y, (unsigned long long)dbl);
            tail = D_8001D8FC;
            goto end;
        }
    }
    {
        s32 side = ((Unk067 *)obj)->updateCount;
        if (side) {
            if (((((Unk067 *)obj)->unk31A & 1) + 1) != side)
                side = 0;
        }
        if (side) {
            goto end;
        }
    }
    aux4 = flags;
    aux4 = aux4 & 2;
    if (aux4) {
        u16 t = D_8001D9C8;
        if (((long long)t) <= (((16 - 1) + 1) - 1)) {
            D_8001D9C8 = t + 1;
            if (dbl && (((u16)(1 + t)) < 16)) {
                D_8001D9C8 = 2;
                D_8001D9C8 = t + D_8001D9C8;
            }
            D_8001D6F0 = D_8001D9C8;
            D_8001D6F0 += 1;
        }
        if (((Unk067 *)obj)->unk31A & 1) {
            mode -= ((s32)(scale * D_8001D9C8)) / 16;

        } else {
            mode = ((u32)(mode * D_8001D9C8)) >> 4;
        }
        if (D_8008E938) {
            options_menu_update(obj);
            func_800289C8(D_8001D9C8);
        } else {
            options_menu_update(obj);
            func_800289C8(D_8001D9C8);
        }
        aux2 = D_8001FF1C;
        if (aux2) {
            pkt = func_8006302C(aux2, pkt, tail);
        } else {
            D_8001DA10 = 1;
            aux10 = (tail = tail);
            pkt = func_800282E8(D_8007EA4C, aux5, 0x801010, pkt, aux10, 0x2000000, mode);
            D_8001DA10 = 0;
            if (D_8001D9C8 == 16) {
                func_800289C8(4);
                pkt = func_800282E8(D_8007EA4C, 0x3A, y = 0x801010, pkt, D_8001D8FC, 0, mode - 4);
            }
            D_8001D6F0 = 0x11;
            pkt = func_80028A78(D_8001D9C8, pkt, D_8001D8FC);
        }
        tail = D_8001D8FC;
    } else {
        if (D_8001D9C8 != 0) {
            unsigned short d;
            if (((Unk067 *)obj)->unk31A & 1) {
                w = mode - (((s32)(scale * D_8001D9C8)) / 16);
            } else {
                w = ((u32)(mode * D_8001D9C8)) >> 4;
            }
            d = D_8001D9C8;
            D_8001D9C8 = 1;
            D_8001D9C8 = d - D_8001D9C8;
            if (dbl && (((u16)(d - 1)) != aux7)) {
                D_8001D9C8 = d - 2;
            }
            D_8001D6F0 = D_8001D9C8 + 1;
            pkt = func_800282E8(D_8007EA4C, aux5, mode = 0x801010, pkt, tail, 0x2000000, w);
            func_800289C8(D_8001D9C8);
            pkt = func_80028A78(D_8001D9C8, pkt, D_8001D8FC);
            tail = D_8001D8FC;
            D_8001D6F0 = 0x11;
        }
        aux8 = 0;
    }
end:
    tail |= 0x1000000;
    aux3 = tail;
    tail = (u32)pkt & 0xFFFFFF;
    aux9 = D_8008F6AC | 0x3C;
    pkt[0] = aux3;
    pkt[1] = aux9;
    *ot = tail;
    return pkt + 2;
}
#endif

#if N2O_FUNCTION == 0x8002AED0
// 0x8002AED0
u16 ot_warp_phase;
u16 ot_warp_prim_count;

#define WARP(off) \
    w = *(u32 *)((u8 *)pkt + (off)); \
    y = w >> 16; \
    *(u32 *)((u8 *)pkt + (off)) = ((buf[y & 0x7F] + w) & 0xFFFF) | ((buf[(w + 0x40) & 0x7F] + y) << 16);

void f_8002AED0(s32 unused, u32 *pkt, s32 delta) __asm__("ot_warp_prims");
void f_8002AED0(s32 unused, u32 *pkt, s32 delta)
{
    s8 buf[128];
    s32 i;
    s32 t;
    s32 phase;
    s32 count;
    u32 tag;
    u32 w;
    u32 y;
    u32 amask;
    u32 lmask;

    count = 0;
    t = ot_warp_phase + 1;
    t += delta;
    phase = t << 5;
    ot_warp_phase = t;
    for (i = 0; i < 128; i++) {
        buf[i] = (s16)((s32 *)D_80085D9C)[phase & 0xFFF] >> 9;
        phase += 32;
    }
    amask = 0xFFFFFF;
    lmask = 0xFF000000;
    for (;;) {
        tag = *pkt;
        if ((tag & amask) == amask) {
            ot_warp_prim_count = count;
            return;
        }
        if (tag & lmask) {
            count++;
            switch (((u8 *)pkt)[7] & 0xFC) {
            case 0x40:
                WARP(0x8);
                WARP(0xC);
                break;
            case 0x50:
                WARP(0x8);
                WARP(0x10);
                break;
            case 0x2C:
            case 0x38:
            case 0x5C:
                WARP(0x8);
                WARP(0x10);
                WARP(0x18);
                WARP(0x20);
                break;
            case 0x24:
            case 0x30:
            case 0x58:
                WARP(0x8);
                WARP(0x10);
                WARP(0x18);
                break;
            case 0x3C:
                WARP(0x8);
                WARP(0x14);
                WARP(0x20);
                WARP(0x2C);
                break;
            case 0x34:
                WARP(0x8);
                WARP(0x14);
                WARP(0x20);
                break;
            case 0x28:
            case 0x4C:
                WARP(0x8);
                WARP(0xC);
                WARP(0x10);
                WARP(0x14);
                break;
            case 0x20:
            case 0x48:
                WARP(0x8);
                WARP(0xC);
                WARP(0x10);
                break;
            }
        }
        pkt = (u32 *)(tag & amask);
    }
}
#endif

#if N2O_FUNCTION == 0x8002B7AC
// 0x8002B7AC
void func_8002B7AC(void *arg0) {
    s16 temp_v1;

    temp_v1 = *(s16 *)((s8 *)arg0 + 0x1BE);
    switch (temp_v1) {
    case 0:
        ot_warp_prims();
        return;
    case 2:
        ot_shimmer();
        return;
    }
}
#endif

#if N2O_FUNCTION == 0x8002B7FC
// 0x8002B7FC
extern s16 D_80085D9C[];
extern s32 D_8008ECC0[];

void func_8002B7FC(void) {
    s32 a3 = -4;
    s32 *a2 = D_8008ECC0;
    u32 a1 = 0;
    
    do {
        s32 v0;
        s32 a0;
        s32 v1;
        s32 tmp;
        
        v0 = a3 & 0xFFF;
        a3 += 0x80;
        v0 <<= 2;
        v0 += (s32)D_80085D9C;
        v0 = *(s32*)v0;
        a1++;
        
        a0 = v0 << 16;
        v1 = v0 >> 16;
        a0 >>= 16;
        
        tmp = a0 * 0x19;
        a0 = tmp >> 12;
        
        tmp = v1 * 0xB;
        v1 = tmp >> 11;
        
        v0 = (v1 << 16) | (a0 & 0xFFFF);
        *(s32*)a2 = v0;
        a2 += 1; // 0x4 bytes
    } while (a1 < 0x20);
}
#endif

#if N2O_FUNCTION == 0x8002D4F0
// 0x8002D4F0
typedef struct { u8 pad[6]; u16 flags; u8 pad2[0x18]; } Unk029;
Unk029 *func_8002D4F0(Unk029 *p, u32 n) {
    u32 i;
    for (i = 0; i < n; i++, p++) {
        if (!(p->flags & 0x10)) return p;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8002D534
// 0x8002D534
u16 object_random_next(void *arg0) { u16 *p=(u16 *)((char *)arg0+0x3C0); u32 old=*p; u32 r=(((old<<6)-old)<<3)-old; old=(r<<2)-r; old+=0x29; old&=0xFFFF; *p=old; return old; }
#endif

#if N2O_FUNCTION == 0x8002D568
// 0x8002D568
void *func_8002D4F0(void *,s32);
s32 play_positional_sound(void *,s32,void *,s32);
void func_8002D568(void *arg0,void *arg1,s32 length) {
#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define Unk007(p,o) (*(u8 *)((u8 *)(p)+(o)))
s32 pos,side,color; u32 a,b,i; u8 *p;
if(*(s16 *)((u8 *)arg1+8)==50) return;
pos=W(arg1,0x14); side=0;
if(H(arg0,0x2532)&16) {
 a=pos-W(arg0,0x2540); a+=256;
 if((s32)a<0) a+=length;
} else a=length;
if(H(arg0,0x2552)&16) {
 b=pos-W(arg0,0x2560); b+=256;
 if((s32)b<0) b+=length;
} else b=length;
if(b<a) {side=1;a=b;}
a>>=9;
if(a<24) {
 H(arg1,8)=a+2;
 if(a==0) {
 Unk007(arg1,4)=0x56;H(arg1,6)=0x1010;
 if(W(arg0,0x290)) color=((s32 *)arg0)[side+0x3d4/4];
 else color=W(arg0,0x7c);
 i=0;
while(1) {
if(i>=2) break;
 p=func_8002D4F0((u8 *)arg0+0x292c,0x62);
 if(p) {
 H(p,0x10)=color; Unk007(p,4)=8;H(p,0xc)=0x38;H(p,6)=0x881b;
 H(p,8)=0; W(p,0x14)=W(arg1,0x14);
 H(p,0x18)=H(arg1,0x18); Unk007(p,5)=i;
 }
 i++;
 }
 play_positional_sound(arg0,0x45,arg1,0);
 }
}
#undef H
#undef W
#undef Unk007
}
#endif

#if N2O_FUNCTION == 0x8002D714
// 0x8002D714
typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 b5;
    s16 h6;
    s16 h8;
    u16 hA;
    s16 hC;
    u16 padE;
    u16 h10;
    s32 w14;
    u16 h18;
} Unk045;
void func_8002D714(Unk045 *a0, s32 a1, u32 a2) {
    unsigned long t0;
    u32 v1;
    u16 t1;
    s32 a3;
    t0 = 0x28 << a1;
    v1 = a0->h8 + t0;
    t1 = a0->h18;
    a0->hA = a0->hA + t0;
    if (v1 >= 0x801) {
        a0->hA = 0;
        a0->h6 = 0x10;
        a0->b4 = 0x58;
        a0->b5 = 1;
        a0->hC = 0;
    }
    a3 = a0->w14;
    a0->h8 = v1;
    v1 = a0->h10 << a1;
    if (a0->b5 & 1)
        t0 = -t0;
    a3 += v1;
    if (a3 >= a2)
        a3 -= a2;
    a0->h18 = t1 + t0;
    a0->w14 = a3;
}
#endif

#if N2O_FUNCTION == 0x8002D7A0
// 0x8002D7A0
typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 hA;
    u8 padC[8];
    s32 w14;
    u16 h18;
} Unk199;

void func_8002D7A0(Unk199 *p, s32 wrap, s32 shift)
{
    s32 v = p->h8;
    if ((u32)v > 48) {
        s32 t;
        s32 h;
        t = p->w14 - (20 << shift);
        h = p->hA;
        if (t < 0) {
            t += wrap;
        }
        p->w14 = t;
        p->h18 += (u32)h >> (2 - shift);
    } else {
        p->h8 = v + (5 << shift);
    }
}
#endif

#if N2O_FUNCTION == 0x8002D804
// 0x8002D804
typedef struct Unk_8002D804 {
    char pad_00[5]; /* off 0x0 */
    u8 unk5;        /* off 0x5 */
    char pad_06[2]; /* off 0x6 */
    s16 unk8;       /* off 0x8 */
    s16 unkA;       /* off 0xA */
    char pad_0C[4]; /* off 0xC */
    u16 unk10;      /* off 0x10 */
    u8 unk12;       /* off 0x12 */
    char pad_13[1]; /* off 0x13 */
    u32 unk14;      /* off 0x14 */
    u16 unk18;      /* off 0x18 */
} Unk_8002D804;

typedef struct Unk_8002D804_2 {
    char pad_00[0x7C];    /* off 0x0 */
    u32 unk7C;            /* off 0x7C */
    char pad_80[0x114];   /* off 0x80 */
    u16 unk194;           /* off 0x194 */
    char pad_196[0x5E];   /* off 0x196 */
    u8 unk1F4;            /* off 0x1F4 */
    char pad_1F5[0x17];   /* off 0x1F5 */
    u8 unk20C;            /* off 0x20C */
    char pad_20D[0x83];   /* off 0x20D */
    u32 unk290;           /* off 0x290 */
    char pad_294[0x74];   /* off 0x294 */
    u32 unk308;           /* off 0x308 */
    char pad_30C[0x2238]; /* off 0x30C */
    u16 unk2544;          /* off 0x2544 */
    char pad_2546[0x1E];  /* off 0x2546 */
    u16 unk2564;          /* off 0x2564 */
    char pad_2566[0x3C6]; /* off 0x2566 */
    u8 unk292C[0x40];     /* off 0x292C */
} Unk_8002D804_2;

typedef struct Unk_8002D804_3 {
    char pad_00[4]; /* off 0x0 */
    u8 unk4;        /* off 0x4 */
    char pad_05;    /* off 0x5 */
    u16 unk6;       /* off 0x6 */
    u16 unk8;       /* off 0x8 */
    s16 unkA;       /* off 0xA */
    u16 unkC;       /* off 0xC */
    char pad_0E[2]; /* off 0xE */
    u16 unk10;      /* off 0x10 */
    char pad_12[2]; /* off 0x12 */
    u32 unk14;      /* off 0x14 */
    u16 unk18;      /* off 0x18 */
    char pad_1A[6]; /* off 0x1A */
} Unk_8002D804_3;

u8 *func_8002D4F0(u8 *, s32);
void func_8004D72C(u8 *, s32, u8 *);
void func_8002D804(Unk_8002D804 *arg0, Unk_8002D804_2 *arg1, u32 arg2) {
    int aux1;
    s32 phase = arg0->unk8;
    u8 age = arg0->unk12;
    u16 *aux3;
    Unk_8002D804_2 *aux4;
    u8 flags = arg0->unk5;
    s32 offset;
    s32 height;
    s32 delta;
    u32 a;
    u32 b;
    u32 pos;
    u32 next;
    u32 angle;
    u32 dir;
    u16 *aux5;
    Unk_8002D804_3 *p;
    phase += (s32)((u8 *)arg0);
    phase -= (s32)((u8 *)arg0);
    if (phase) {
        b = 417;
        phase += 10;
        if (((u32)phase) >= b) {
            phase = 0;
        }
    } else {
        aux5 = &arg1->unk194;
        *aux5 = (503 * (3 * (*aux5))) + 41;
        if (!((*aux5) & 0x2CA)) {
            {
                u8 *ptr = (u8 *)arg0;
                ptr -= 0x252C;
                offset = ptr - (u8 *)arg1;
            }

            height = -60;
            angle = 0;

            while (1) {
                if (((u32)angle) >= 5) {
                    break;
                }
                p = (Unk_8002D804_3 *)func_8002D4F0(arg1->unk292C, 0x62);
                if (p) {
                    u16 t;
                    p->unk4 = 0x21;
                    p->unkC = 0x91;
                    p->unk6 = 0x81B;
                    p->unkA = height;
                    aux3 = &p->unk8;
                    *aux3 = 0;
                    p->unk14 = arg0->unk14;
                    t = arg0->unk18;
                    height += 30;
                    p->unk10 = offset;
                    p->unk18 = t;
                }
                ++angle;
            }

            func_8004D72C(arg1, 0x24, arg0);
            phase = 1;
        } else {
            dir = arg0->unk18;
            if (arg1->unk308) {
                if (!arg1->unk1F4) {
                    goto second;
                }
                if (arg1->unk20C) {
                    a = arg1->unk2544;
                    b = arg1->unk2564;
                    a -= dir;
                    b -= dir;
                    a &= 4095;
                    b &= 4095;
                    if (a > 2048) {
                        a = 4096 - a;
                    }
                    if (b > 2048) {
                        b = 4096 - b;
                    }
                    if (a < b) {
                        goto first;
                    }
                    goto second;
                } else {
                    goto first;
                }
            } else {
                goto first;
            }
        second:
            delta = arg1->unk2564;

            delta -= dir;
            goto chosen;
        first:
            delta = arg1->unk2544;

            delta -= dir;
        chosen:
            delta += 2048;

            aux1 = 24;
            delta &= 4095;
            delta -= 2048;
            if (delta < (-30)) {
                delta = -30;
            }
            if (delta > 30) {
                delta = 30;
            }
            arg0->unk18 += delta;
        }
    }
    arg0->unk8 = phase;
    if (!(flags & 2)) {
        if (arg1->unk290) {
            delta = 2;
            if ((!(arg0->unk10 & 128)) && (age < 5)) {
                arg0->unk5 = delta;
                arg0->unk5 = arg0->unk5;
                arg0->unk5 = flags | arg0->unk5;
                arg0->unk12 = delta;
                arg0->unk10 |= 128;
            }
        } else if (5 > age) {
            arg0->unk5 = flags | 2;
            arg0->unk12 = 2;
        }
        arg0->unkA -= 5;
    } else {
        if (age >= 21) {
            u32 t = arg0->unk10;
            arg0->unk5 = flags & 253;
            arg0->unk12 = 10;

            if (!(t & 64)) {
                t ^= 1;
                t |= 64;
                arg0->unk10 = t;
            }
        }
        arg0->unkA = arg0->unkA + 10;
        aux4 = arg1;
        pos = arg0->unk14;
        next = pos + 15;
        pos = next + aux4->unk7C;
        if (pos >= arg2) {
            pos -= arg2;
        }
        arg0->unk14 = pos;
    }
}
#endif

#if N2O_FUNCTION == 0x8002DB00
// 0x8002DB00
typedef struct {
    u8 pad0[8];
    s16 x;
    s16 x2;
    u8 padC[8];
    s32 pos;
    u16 ang;
} Unk206;

void func_8002DB00(Unk206 *o, s32 sh, s32 len, Unk067 *tr)
{
    s32 ang = o->ang;
    u32 d0, d1;
    s32 turn, ref, pos, half, d, np, x, t, nx;

    if (tr->queuedWeapon != 0) {
        if (tr->lives == 0)
            goto Unk001;
        if (tr->unk20C != 0) {
            d0 = tr->turnAngle;
            d1 = tr->targetAngle;
            d0 -= ang;
            d1 -= ang;
            d0 &= 0xFFF;
            d1 &= 0xFFF;
            if (d0 > 0x800) d0 = 0x1000 - d0;
            if (d1 > 0x800) d1 = 0x1000 - d1;
            if (d0 >= d1) {
Unk001:
                turn = tr->targetAngle;
                ref = tr->unk2560;
                turn -= ang;
                goto C;
            }
        }
    }
    turn = tr->turnAngle;
    ref = tr->unk2540;
    turn -= ang;
C:
    turn += 0x800;
    turn &= 0xFFF;
    turn -= 0x800;
    if (turn < -0x3C) turn = -0x3C;
    if (turn > 0x3C) turn = 0x3C;
    pos = o->pos;
    half = (u32)len >> 1;
    d = pos - ref;
    if (d > half) d -= len;
    if (d < -half) d += len;
    if (d > 0x1000) {
        turn = -turn;
        turn = (u32)turn >> 1;
    }
    np = pos - (0x19 << sh);
    turn <<= sh;
    if (np < 0) np += len;
    x = o->x;
    o->pos = np;
    t = (x - turn) >> 3;
    if (t < 0) t++;
    nx = x - t;
    o->x = nx;
    o->x2 = nx;
    o->ang += nx >> 2;
}
#endif

#if N2O_FUNCTION == 0x8002DC50
// 0x8002DC50
typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 b5;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    u8 padE[6];
    s32 w14;
    u16 h18;
} Unk207;
extern Unk207 *func_8002D4F0(void *, s32);
extern void play_positional_sound(void *, s32, void *, s32);
void func_8002DC50(u8 *base, Unk207 *obj, s32 count) {
    Unk207 *aux1;
    s32 a;
    Unk207 *aux2;
    Unk207 *aux3;
    u8 *aux4;
    Unk207 *aux5;
    Unk207 *aux6;
    unsigned int aux7;
    s32 b;
    u16 aux8;
    int aux9;
    unsigned int aux10;
    int aux11;
    Unk207 *aux12;
    int aux13;
    Unk207 *p;
    s32 *aux14;
    int aux15;
    s32 pos;
    int aux16;
    unsigned long long pad;
    u8 *aux17;
    Unk207 *aux18;
    u16 h;
    do {
        h = 10;
        a = obj->h8;
        a = a - h;
        b = obj->hA;
        b = b + a;
        if (aux7 = 0 > b) {
            b = 0;
            a = -a;
            obj->b5 += 4;
            p = func_8002D4F0(base + 0x27EC, 0x72);
            aux6 = p;
            aux11 = 2;
            if (aux6 != 0) {
                p->b5 = aux11;
                aux2 = obj;
                {
                    p->w14 = aux2->w14;
                    aux17 = base;
                    h = obj->h18;
                    aux2 = p;

                    aux3 = aux2;
                    aux10 = 0x10;
                    aux13 = h;
                    aux3->h6 = aux10;
                    aux3->b4 = 0x5B;
                    aux3->h8 = 0;
                }
                aux3->hC = 0;
                aux9 = 0x43;
                aux1 = aux3;
                aux3->b5 = 1;
                aux1->h18 = aux13;
                play_positional_sound(aux17, aux9, obj, 0);
            }
        }
        aux9 = a;
        pos = obj->w14;
        h = obj->h18;
        aux18 = obj;
        obj->h8 = aux9;
        (*obj).hA = b;
        if (aux18->b5 & 4) {
            if (obj->hA) {
                h -= 20;

            } else {
                h -= 20;
            }
        } else if (obj) {
            h += 20;
        } else {
            h += 20;
        }
        aux4 = base + 0x7C;
        pos += 50 + (*((s32 *)aux4));
        if (pos >= (*((s32 *)(base + 0x1C8)))) {

            if (obj) {
                aux16 = 0x1C8;
                aux14 = (s32 *)(base + aux16);
                pos -= *aux14;
            } else {
                aux16 = 0x1C8;
                aux14 = (s32 *)(base + aux16);
                pos -= *aux14;
            }
        }
        obj->w14 = pos;
        aux5 = obj;
        aux5->h18 = (unsigned short)h;
    } while (aux15 = 0 != (--count));
}
#endif

#if N2O_FUNCTION == 0x8002DD7C
// 0x8002DD7C
void play_positional_sound(void *, s32, void *, s32);
typedef struct {
    u8 pad0[5];
    u8 flags;
    u8 pad6[2];
    u16 h8;
    s16 hA;
    u8 padC[8];
    s32 w14;
    u16 h18;
} Unk200;
typedef struct {
    u8 pad0[0x7C];
    u32 w7C;
    u8 pad80[0x194 - 0x80];
    u16 h194;
    u8 pad196[0x1C8 - 0x196];
    s32 w1C8;
} Unk023;
void func_8002DD7C(Unk023 *ctx, Unk200 *obj, s32 n)
{
    u8 f;
    u32 d;
    s32 p;
    s32 lim;
    u32 r;
    do {
        f = obj->flags;
        if (f & 4) {
            if (f & 8) {
                obj->hA -= 5;
                if (obj->hA == 0) {
                    obj->flags = f & 0xF3;
                }
            } else {
                obj->hA += 5;
                if (obj->hA > 0x1E0) {
                    obj->flags = f | 8;
                    play_positional_sound(ctx, 0x31, obj, 0);
                }
            }
            d = ctx->w7C;
            p = obj->w14;
            if (d > 0x14) {
                d -= 0x14;
            }
            lim = ctx->w1C8;
            p += d;
            if (p >= lim) {
                p -= lim;
            }
            obj->w14 = p;
        } else {
            if (obj->h8 & 0x2000) {
                obj->h18 -= 15;
            } else {
                obj->h18 += 15;
            }
            if (f & 1) {
                r = ctx->h194 * 1509 + 0x29;
                ctx->h194 = r;
                r &= 0xFFFF;
                if ((r & 0x621) == 0) {
                    obj->h8 = r;
                    obj->flags = f | 4;
                    obj->hA = 0;
                    play_positional_sound(ctx, 0x31, obj, 0);
                }
            }
        }
    } while (--n);
}
#endif

#if N2O_FUNCTION == 0x8002DF0C
// 0x8002DF0C
/* v1.00 attempt 3 for func_8002DF0C (glm-tier-1g5-1): base temp, goto-label negu clamps */
extern s16 D_8008ED64[];

void func_8002DF0C(Unk126 *arg0, u32 arg1, u32 arg2)
{
  u16 idx;
  Unk127 *p;
  u16 h;
  u16 tmp;
  s16 *tab;
  s32 a1;
  s32 a3;
  s32 t0;
  u16 v;

  idx = arg0->unk1A;
  if (idx == 0) {
    return;
  }
  arg1 = arg1 + 0x252C;
  p = (u8 *) (idx + arg1);
  tmp = p->unkA;
  t0 = arg0->unk14;
  arg0->unkA = tmp;
  a3 = p->unk18;
  h = arg0->unk8;
  a1 = p->unk14;
  tab = (s16 *) ((u8 *) D_8008ED64 + ((h & 0x700) >> 6));
  a3 = a3 - tab[0];
  a1 = a1 + tab[1];
  if (a1 * 2 < t0) {
    a1 = a1 + arg2;
  }
  a1 = a1 - t0;
  if (a1 < 0x1F) {
    goto neg1;
  }
  a1 = 0x1E;
neg1:
  a1 = -a1;
  if (a1 >= 0x1F) {
    a1 = 0x1E;
  }
  t0 = t0 - a1;
  if (t0 < 0) {
    t0 = t0 + arg2;
  }
  if ((u32) t0 >= arg2) {
    t0 = t0 - arg2;
  }
  v = arg0->unk18;
  a3 = a3 - v;
  a3 = a3 & 0xFFF;
  arg0->unk14 = t0;
  if (a3 >= 0x801) {
    a3 = a3 - 0x1000;
  }
  if (a3 < 0x10) {
    goto neg2;
  }
  a3 = 0xF;
neg2:
  a3 = -a3;
  if (a3 >= 0x10) {
    a3 = 0xF;
  }
  v = v - a3;
  arg0->unk18 = v;
}
#endif

#if N2O_FUNCTION == 0x8002E00C
// 0x8002E00C
void *func_8002D4F0(void *, s32);
s32 play_positional_sound(void *, s32, void *, s32);
#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define Unk007(p,o) (*(u8 *)((u8 *)(p)+(o)))
void func_8002E00C(void *obj, void *parent, u32 length) {
 void *p; u32 angle; u32 other, a; u32 d0,d1; s32 dist, delta, speed; u32 phase;
 p=func_8002D4F0((u8 *)parent+0x292c,0x68);
 if(p) {
 H(obj,10)=0; W(p,20)=W(obj,20);
 a=H(obj,24);
 Unk007(p,4)=0x34; H(p,12)=0; H(p,6)=0x81b; H(p,8)=0; Unk007(p,5)=0; H(p,24)=a;
 angle=H(parent,0x2544); dist=W(parent,0x2540);
 if(W(parent,0x308) && (H(parent,0x2552)&16)) {
 a=H(obj,24); other=H(parent,0x2564);
 d0=other-a; d1=angle-a; d0 &=0xfff; d1 &=0xfff;
 if(d0>0x800) d0=0x1000-d0;
 if(d1>0x800) d1=0x1000-d1;
 if(d0<d1) angle=other&0xffff;
 }
 dist=W(obj,20)-dist;
 phase=H(obj,24)-angle;
 if(dist<0) dist+=length;
 phase+=0x800;
 if(phase &=0xfff, (u32)dist>(length>>1)) dist=length-dist;
 speed=W(parent,0x7c); speed+=75;
 delta=phase-0x800;
 if(speed>=2) dist=(u32)dist/(u32)speed;
 if(dist) delta=delta/dist;
 if(delta< -45) delta=-45; else if(delta>45) delta=45;
 H(p,16)=-delta; H(p,10)=0;
 play_positional_sound(parent,70,obj,0);
 }
}
#endif

#if N2O_FUNCTION == 0x8002E1B0
// 0x8002E1B0
struct Unk_8002E1B0 {
    char pad_00[0x8]; /* off 0x0 */
    s16 unk08;        /* off 0x8 */
    s16 unk0A;        /* off 0xA */
    char pad_0C[0x8]; /* off 0xC */
    u32 unk14;        /* off 0x14 */
    u16 unk18;        /* off 0x18 */
};

struct Unk_8002E1B0_2 {
    char pad_00[0x194]; /* off 0x0 */
    u16 unk194;         /* off 0x194 */
};

void func_8002E00C(void *, void *, u32);

void func_8002E1B0(struct Unk_8002E1B0 *arg0, struct Unk_8002E1B0_2 *arg1, u32 arg2) {
    s32 value = arg0->unk0A;
    s32 value_b = arg0->unk08;
    u32 value_c = value & 3;
    u32 bound = 0x4B0;
    u32 value_d;

    if (value_c == 0) {
        value += 0x14;
        if ((u32)value >= 0x4B1U) {
            u16 value_e = (arg1->unk194 * 1509) + 41;
            u32 value_f = value_e & 3;
            arg1->unk194 = value_e;
            if (value_f == 0) {
                value_f = 1;
            }
            value = value_f;
        }
        arg0->unk0A = value;
        return;
    }

    value += 0x14;
    bound = 0x194;
    arg1->unk194 = value_d = (arg1->unk194 * 1509) + 41;
    bound = 0x4B0;
    value_d = (u16)value_d;

    switch (value_c) {
    case 1:
        value_c = arg0->unk14;
        value_c += 0x28;
        if (value_c >= arg2) {
            value_c -= arg2;
        }
        arg0->unk14 = value_c;
        bound = 0x960;
        break;
    case 2:
        value_c = arg0->unk18;
        value_c += 0x28;
        arg0->unk18 = value_c;
        break;
    case 3:
        value_c = arg0->unk18;
        value_c -= 0x28;
        arg0->unk18 = value_c;
        break;
    }

    if (bound < (u32)value) {
        u32 value_g = value_d & 3;
        if (value_g == 0) {
            value_g = 1;
        }
        value = value_g;
    }
    arg0->unk0A = value;
    if ((u32)value_b >= 0xBU && !(value_d & 0xF2)) {
        func_8002E00C(arg0, arg1, arg2);
    }
}
#endif

#if N2O_FUNCTION == 0x8002E560
// 0x8002E560
extern void func_8004C3DC(s32);
void func_8002E560(Unk128 *s)
{
  s32 w;
  s32 y;
  s32 t;
  w = s->unkA;
  if ((s->unk5 & 0x80) != 0)
  {
    w &= 0x3FF;
    y = s->unk18;
    if (((u32) w) < 0x200)
    {
      w += 0xF;
      y += 0x14;
      if (((u32) w) >= 0x201)
      {
        w = 0x200;
      }
    }
    else
    {
      w -= 0xF;
      y -= 0x14;
      if (((u32) w) < 0x200)
      {
        w = 0x200;
      }
    }
    if (w == 0x200)
    {
      s->unk4 = 0x2F;
      s->unk6 = 0x5B;
      s->unk8 = 0;
      s->unk1A = 0;
      func_8004C3DC(0x26);
    }
    s->unk18 = y;
    s->unkA = w;
  }
  else
  {
    w = s->unk8;
    w += 0x28;
    t = ((s32 *) D_80085D9C)[w & 0xFFF];
    s->unk8 = w;
    t = t >> 22;
    *((u16 *) ((u8 *)&s->unkA)) = t;
    t = t >> 2;
    if (t < 0)
    {
      t = t + 1;
    }
    s->unk18 = s->unk18 + t;
  }
}
#endif

#if N2O_FUNCTION == 0x8002E664
// 0x8002E664
void func_8002E664(Unk129 *arg0, Unk130 *arg1) {
    s32 tmp1;
    u16 tmp2;

    tmp1 = arg0->unk14;
    arg0->unk6 = 0;
    arg1->unk4 = 0x36;
    arg1->unkC = 6;
    arg1->unk14 = tmp1;
    tmp2 = arg0->unk18;
    arg1->unk6 = 0x212;
    arg1->unk8 = 0x10;
    arg1->unk18 = tmp2;
}
#endif

#if N2O_FUNCTION == 0x8002E69C
// 0x8002E69C
void func_8003CE00(void *, s32);
void func_8003CF7C(void *, void *, s32);

void func_8002E69C(Unk067 *base, u8 *p) {
    s32 i;
    u8 *obj;
    u16 flags;
    s32 type;
    s32 width;
    s32 half;
    s32 neg;
    s32 target;
    s32 distance;

    obj = ((u8 *)base) + 0x256C;
    i = 2;
    target = *(s32 *)(p + 0x14) - 0x1C2;
    width = base->unk1C8;
    half = width >> 1;
    neg = -half;

    do {
        flags = ((Unk131 *)obj)->unk6;
        if (flags & 0x10) {
            distance = ((Unk131 *)obj)->unk14 - target;
            if (half < distance) {
                distance -= width;
            }
            if (distance < neg) {
                distance += width;
            }
            if ((u32)distance < 0x384U) {
                type = obj[4];
                if (flags & 0x60) {
                    if (type == 0x32) {
                        obj[5] = 0xFF;
                    }
                    if (type == 0x1C) {
                        obj[4] = 0x1B;
                    }
                    if (type == 0x2C) {
                        func_8003CE00(base, ((Unk131 *)obj)->unkA);
                    }
                    if (type != 0x24) {
                        if (obj[0xE] != 0) {
                            p[5] |= 2;
                        }
                        func_8003CF7C(base, obj, (p[5] & 1) | 2);
                    }
                } else {
                    switch (type) {
                        case 5: ((Unk131 *)obj)->unk6 = 0; break;
                        case 6: break; case 7: break; case 8: break; case 9: break; case 10: break;
                        case 11: break; case 12: break; case 13: break; case 14: break; case 15: break;
                        case 16: break; case 17: break; case 18: break; case 19: break; case 20: break;
                        case 21: break; case 22: break; case 23: break; case 24: break; case 25: break;
                        case 26: break; case 27: break; case 28: break; case 29: break; case 30: break;
                        case 31: break; case 32: break; case 33: break; case 34: break; case 35: break;
                        case 36: break; case 37: break; case 38: break; case 39: break; case 40: break;
                        case 41: break; case 42: break; case 43: break; case 44: break; case 45: break;
                        case 46: break; case 47: break; case 48: break; case 49: break; case 50: break;
                        case 51: break; case 52: break; case 53: break; case 54: break;
                        case 55: ((Unk131 *)obj)->unk6 = 0; break;
                    }
                }
            }
        }
        obj += 0x20;
        i++;
    } while ((u16)i < 0x96U);
}
#endif

#if N2O_FUNCTION == 0x8002EB50
// 0x8002EB50
typedef struct {
    u8 pad0[5];
    u8 unk5;
    u8 pad6[2];
    s16 unk8;
    u8 padA[10];
    s32 unk14;
    u16 unk18;
} Unk211;

/* FAKE: permuter temps (aux1) steer register allocation; no-op expressions steer instruction selection/scheduling; register keyword steers allocation */
s32 func_8002EB50(void *arg0, void *a1, s32 a2) {
    int val2;
    int val3;
    s32 val;
    Unk211 *a0 = (Unk211 *)arg0;
    int val4;
    s32 t1 = a0->unk8;
    void *ptr;
    u32 val5;
    unsigned int t0 = a0->unk5;
    s32 val6;
    u32 t2 = (((u32)t1) >> 9) >> 3;
    int val7;
    int val8;
    t1 &= 0xFFF;
    do {
        switch (t2) {
        case 4:
            if ((--t0) == 0) {
                t2 = 1;
                t0 = 0x40;
            }
            break;

        case 1:
            val4 = 0;
            val4 = (--((u32)t0)) == val4;
            a0->unk18 += 0x14;
            if ((float)val4) {
                t2 = 2;
            }
            break;

        case 3:
            a0->unk18 -= 0x14;
            val8 = (--t0) == 0;
            if (val8) {
                t2 = 0;
            }
            break;

        case 2:
            t1 += 0x14;
            if (((u32)t1) < 0x800) {
                goto move_obj;
            }
            t1 = 0x800;
            t0 = 3;
            t2 = t0;
            t0 = (val4 = 0x64);
            break;

        case 0:
            t1 -= 0x14;
            if (t1 >= 0) {
                goto move_obj;
            }
            t1 = 0;
            t2 = 1;

            t0 = (val3 = 0x64);
            break;
        }

        continue;
        {
            s32 a3;
            s32 dy;
        move_obj:
            val = ((s32 *)D_80085D9C)[(t1 + 0xC00) & 0xFFF];

            val7 = 0;
            dy = ((s16)val) >> 8;
            val >>= 23;
            a3 = a0->unk14;
            a3 -= val;
            a0->unk18 -= dy;
            arg0 = (ptr = a1 + 0x1C8);
            if ((unsigned short)(val2 = a3 < val7)) {
                val = *((s32 *)arg0);
                a3 += val;
            }
            val6 = a3;
            a0->unk14 = val6;
        }
    } while ((--a2) != 0);
    val5 = t2 << 12;
    a0->unk5 = (unsigned)t0;
    a0->unk8 = t1;
    a0->unk8 = val5 | (a0->unk8 & 0xFFF);
}
#endif

#if N2O_FUNCTION == 0x8002EC84
// 0x8002EC84
typedef struct {
    u8 pad0[4];
    u8 u4;
    u8 u5;
    u16 u6;
    s16 y;
    u16 ang;
    u8 padC[8];
    s32 pos;
    u16 u18;
} Unk209;

typedef struct {
    u8 pad0[0x7C];
    s32 speed;
    u8 pad80[0x194 - 0x80];
    u16 seed;
    u8 pad196[0x1C8 - 0x196];
    s32 len;
} Unk210;

void func_8002EC84(Unk209 *p, Unk210 *q)
{
    u16 ang;
    s32 len;
    s32 pos;
    s16 a;
    s32 b;
    s16 y;
    s16 v;
    s32 t;

    ang = p->ang;
    len = q->len;
    t = ang & 0x3FF;
    a = t;
    if (t >= 0x200) {
        a = 0x400 - t;
    }
    pos = p->pos;
    if (a < 50) {
        pos -= 23;
        if (pos < 0) {
            pos += len;
        }
    } else {
        if (a >= 301) {
            t = pos + 23;
            pos = t + q->speed;
        } else {
            pos += (s16)((s16)(a - 50) * (q->speed + 23)) / 256;
        }
        if (pos >= len) {
            pos -= len;
        }
    }
    len = y = p->y;
    p->pos = pos;
    if (len < 0) {
        y += 11;
        if (y >= 0) {
            p->u4 = 0xF;
            p->u6 = 0x83B;
        }
    } else {
        v = a;
        a = p->u5;
        b = v;
        if (b >= 0x100) {
            v = 0x200 - v;
        }
        a &= 1;
        if (!a) {
            v = -v;
        }
        p->u18 += v >> 3;
        if (len < 150) {
            if (b < 0x1EA) {
                if (a) {
                    ang += 10;
                } else {
                    ang -= 10;
                }
                p->ang = ang;
            }
            y += 11;
        } else {
            if (len < 0xA1) {
                q->seed = q->seed * 1509 + 0x29;
                p->y += q->seed & 0x1FF;
                y = 0xA1;
            }
            y += 11;
            if (y >= 0xA30) {
                if (b >= 0x21) {
                    if (a) {
                        ang -= 10;
                    } else {
                        ang += 10;
                    }
                    p->ang = ang;
                } else {
                    y = -150;
                }
            } else if (b < 0x1EA) {
                if (a) {
                    ang += 10;
                } else {
                    ang -= 10;
                }
                p->ang = ang;
            }
        }
    }
    p->y = y;
}
#endif

#if N2O_FUNCTION == 0x8002EE94
// 0x8002EE94
struct Unk_8002EE94 {
    char pad_00[8]; /* off 0x0 */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile u16 unk8; /* off 0x8 */
    u16 unkA;          /* off 0xA */
    char pad_0C[6];    /* off 0xC */
    u8 unk12;          /* off 0x12 */
    char pad_13[5];    /* off 0x13 */
    u16 unk18;         /* off 0x18 */
};

struct Unk_8002EE94_3 {
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile u16 unk0; /* off 0x0 */
    char pad_02[16];   /* off 0x2 */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile u16 unk12; /* off 0x12 */
    char pad_14[12];    /* off 0x14 */
};

struct Unk_8002EE94_2 {
    char pad_00[0x308];               /* off 0x0 */
    s32 unk308;                       /* off 0x308 */
    char pad_30C[0x2226];             /* off 0x30C */
    struct Unk_8002EE94_3 unk2532[2]; /* off 0x2532 */
};

void func_8002EE94(u8 *arg0, u8 *arg1) {
    struct Unk_8002EE94 *self = (struct Unk_8002EE94 *)arg0;
    struct Unk_8002EE94_2 *ptr = (struct Unk_8002EE94_2 *)arg1;
    u32 value0;
    u32 value1;
    u32 value2;
    u32 value3;
    u16 flags;
    s16 value4;
    s32 value5;
    u16 value6;
    u8 value7;

    value0 = self->unk18;
    if (ptr->unk308) {
        value7 = self->unk12;
        value2 = value7 & 1;
        value2 += (s32)arg1;
        value2 -= (s32)arg1;
        flags = ptr->unk2532[value2].unk0;
        value1 = value0 - ptr->unk2532[value2].unk12;
        if (!(flags & 16)) {
            value1 = value0 - ptr->unk2532[value2 ^ 1].unk12;
        }
    } else {
        value1 = value0 - ptr->unk2532[0].unk12;
    }

    value3 = (value1 & 4095) >> 6;
    if (value3 == 0) {
        value6 = self->unk8;
        value5 = (s16)value6 >> 4;
        if (value5) {
            self->unk8 = self->unk8 - value5;
        }
        self->unkA = 0;
    } else {
        value4 = value3 - 32;
        if (value4 < -11) {
            value4 = -11;
        }
        if (value4 > 11) {
            value4 = 11;
        }
        self->unkA = value4 << 2;
        value2 = self->unk8 & 2047;
        self->unk18 = self->unk18 + value4;
        value5 = (value6 = value2 + 34);
        if (value5 > 256) {
            value6 = value2 - 478;
        }
        self->unk8 = value6;
    }
}
#endif

#if N2O_FUNCTION == 0x8002F0BC
// 0x8002F0BC
void *func_8002D4F0(void *, s32);

/* Object record (0x20 bytes); used for arg0 and for the record spawned from the pool. */
typedef struct Unk_8002F0BC {
    char pad_00[0x4]; /* off 0x0 */
    u8 unk04;         /* off 0x4 */
    u8 unk05;         /* off 0x5 */
    s16 unk06;        /* off 0x6 */
    s16 unk08;        /* off 0x8 */
    s16 unk0A;        /* off 0xA */
    s16 unk0C;        /* off 0xC */
    u8 unk0E;         /* off 0xE */
    char pad_0F[0x5]; /* off 0xF */
    u32 unk14;        /* off 0x14 */
    u16 unk18;        /* off 0x18 */
} Unk_8002F0BC;

/* Game block that arg1 points at (only the fields this function reads or uses). */
typedef struct Unk_8002F0BC_2 {
    char pad_000[0x194];  /* off 0x0 */
    u16 unk194;           /* off 0x194 */
    char pad_196[0x2A];   /* off 0x196 */
    s16 unk1C0;           /* off 0x1C0 */
    char pad_1C2[0x126];  /* off 0x1C2 */
    u32 unk2E8;           /* off 0x2E8 */
    char pad_2EC[0x2246]; /* off 0x2EC */
    u16 unk2532;          /* off 0x2532 */
    char pad_2534[0x10];  /* off 0x2534 */
    u16 unk2544;          /* off 0x2544 */
    char pad_2546[0xC];   /* off 0x2546 */
    u16 unk2552;          /* off 0x2552 */
    char pad_2554[0x10];  /* off 0x2554 */
    u16 unk2564;          /* off 0x2564 */
    char pad_2566[0x3C6]; /* off 0x2566 */
    u8 unk292C[1];        /* off 0x292C */
} Unk_8002F0BC_2;

void func_8002F0BC(u8 *arg0, u8 *arg1, s32 arg2, u32 arg3) {
    Unk_8002F0BC *obj = (Unk_8002F0BC *)arg0;
    Unk_8002F0BC_2 *game = (Unk_8002F0BC_2 *)arg1;
    Unk_8002F0BC *slot;
    u32 value;
    u32 flags;
    u32 angle;
    u32 local_r;
    u32 seed;
    s32 amount;

    value = obj->unk08;
    flags = obj->unk05;
    obj->unk08 = value + (5 << arg2);
    value >>= 2;
    value &= 63;
    if (value == 0) {
        local_r = obj->unk0A;
        local_r >>= 1;
        if (local_r == 0) {
            seed = game->unk194 * 1509 + 41;
            game->unk194 = seed;
            local_r = seed & 31;
        }
        flags &= 254;
        flags |= local_r & 1;
        obj->unk0A = local_r;
        obj->unk05 = flags;
    }
    if (value < 16) {
        value = obj->unk18;
        amount = 40 << arg2;
        if (flags & 1) {
            value += amount;
        } else {
            value -= amount;
        }
        obj->unk18 = value;
    } else if (!(flags & 6) && arg3 < 5 && game->unk2E8 < 5 && game->unk1C0 < 7 && (game->unk194 & 8)) {
        angle = obj->unk18;
        if (obj->unk0E || ((game->unk2532 & 16) && ((angle - game->unk2544 + 200) & 4095) < 400) ||
            ((game->unk2552 & 16) && ((angle - game->unk2564 + 200) & 4095) < 400)) {
            slot = (Unk_8002F0BC *)func_8002D4F0(game->unk292C, 98);
            if (slot) {
                slot->unk04 = 38;
                slot->unk0C = 68;
                slot->unk06 = 0x830;
                slot->unk08 = 0;
                slot->unk14 = obj->unk14;
                slot->unk18 = obj->unk18;
                flags |= 4;
                obj->unk05 = flags;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8002F2A4
// 0x8002F2A4
extern void *func_8002D4F0(void *, s32);
extern s32 func_8004D72C(void *, s32, void *);
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define U(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
void func_8002F2A4(u8 *obj, u8 *base, s32 shift) {
    s32 pos, angle, h, state;
    u32 d;
    u8 *n;
    void *pool;
    pos = W(obj, 20);
    h = H(obj, 8);
    angle = H(obj, 10);
    pos -= 40 << shift;
    h += 5 << shift;
    d = W(base, 0x1c8);
    if (pos < 0)
        pos += d;
    W(obj, 20) = pos;
    state = obj[5];
    H(obj, 8) = h;
    switch (state) {
    case 0:
        angle &= 255;
        pos = U(obj, 24);
        if ((u32)(angle - 6) < 15) {
            if (U(base, 0x2532) & 16) {
                pos -= U(base, 0x2544);
                pos += 256;
                pos &= 4095;
                if ((u32)pos < 512)
                    goto hit;
            }
            if (U(base, 0x2552) & 16) {
                pos -= U(base, 0x2564);
                pos += 1024;
                pos &= 4095;
                if ((u32)pos < 2048)
                    goto hit;
            }
        }
        break;
    hit:
        state = 1;
        H(obj, 12) = 77;
        H(obj, 6) = 0x830;
        break;
    case 18:
        state = 19;
        H(obj, 12) = 78;
        pool = base + 0x27ec;
        n = func_8002D4F0(pool, 10);
        if (n) {
            func_8004D72C(base, 0x214, obj);
            U(n, 24) = U(obj, 24);
            pos = W(obj, 20);
            H(n, 6) = 0x812;
            H(n, 8) = 80;
            n[4] = 7;
            H(n, 12) = 81;
            W(n, 20) = pos;
        }
        n = func_8002D4F0(pool, 10);
        if (n) {
            U(n, 24) = U(obj, 24);
            n[5] = 0;
            pos = W(obj, 20);
            H(n, 6) = 16;
            H(n, 8) = 0;
            n[4] = 93;
            H(n, 12) = 0;
            W(n, 20) = pos;
            U(obj, 10) = U(obj, 10) + 256;
        }
        break;
    case 30:
        state = 31;
        H(obj, 12) = 77;
        break;
    case 36:
        state = 37;
        H(obj, 12) = 76;
        H(obj, 6) = 80;
        break;
    case 54:
        state = 0;
        break;
    default:
        state++;
        break;
    }
    obj[5] = state;
}
#endif

#if N2O_FUNCTION == 0x8002F4F8
// 0x8002F4F8
void *func_8002D4F0(void *, s32);
void func_8004D72C(void *, s32, void *);
void func_8002F4F8(Unk212 *obj, Unk067 *game, s32 shift) {
    u32 tick, flags, subTimer;
    u32 pos;
    s32 step;
    Unk212 *entry;

    tick = obj->h8;
    flags = obj->b5;
    pos = obj->h18;
    tick += 5 << shift;
    if (((tick >> 3) & 31) == 0) {
        /* hA is u16 in the struct, but this load is signed */
        subTimer = *(s16 *)((u8 *)obj + 0xA);
        if (subTimer == 0) {
            game->rngSeed = game->rngSeed * 1509 + 41;
            subTimer = game->rngSeed;
        }
        flags &= ~1;
        flags |= subTimer & 1;
        *(s16 *)((u8 *)obj + 0xA) = subTimer >> 1;
        obj->b5 = flags;
    }
    step = 20 << shift;
    if (flags) {
        step = -step;
    }
    obj->h18 = pos + step;
    if (!(flags & 2) && flags < 32 && tick > 128) {
        game->rngSeed = game->rngSeed * 1509 + 41;
        if (!(game->rngSeed & 32)) {
            entry = func_8002D4F0((u8 *)game + 0x292C, 98);
            if (entry) {
                tick &= 127;
                entry->b4 = 39;
                entry->h6 = 0x810;
                entry->hC = 0;
                entry->h8 = 80;
                entry->w14 = obj->w14;
                entry->h18 = obj->h18;
                obj->b5 = flags + 4;
                func_8004D72C(game, 36, obj);
            }
        }
    }
    obj->h8 = tick;
}
#endif

#if N2O_FUNCTION == 0x8002F678
// 0x8002F678
void *func_8002D4F0(void *, s32);
void play_positional_sound(void *, s32, void *, s32);

struct Unk_8002F678 {
    char pad_00[0x5]; /* off 0x0 */
    u8 unk5;          /* off 0x5 */
    char pad_06[0x2]; /* off 0x6 */
    s16 unk8;         /* off 0x8 */
    s16 unkA;         /* off 0xA */
    char pad_0C[0x8]; /* off 0xC */
    s32 unk14;        /* off 0x14 */
    u16 unk18;        /* off 0x18 */
};

struct Unk_8002F678_2 {
    char pad_00[0x4]; /* off 0x0 */
    u8 unk4;          /* off 0x4 */
    u8 unk5;          /* off 0x5 */
    u16 unk6;         /* off 0x6 */
    u16 unk8;         /* off 0x8 */
    u16 unkA;         /* off 0xA */
    u16 unkC;         /* off 0xC */
    char pad_0E[0x6]; /* off 0xE */
    s32 unk14;        /* off 0x14 */
    u16 unk18;        /* off 0x18 */
};

struct Unk_8002F678_1 {
    char pad_00[0x78];    /* off 0x0 */
    s32 unk78;            /* off 0x78 */
    char pad_7C[0x14C];   /* off 0x7C */
    u32 unk1C8;           /* off 0x1C8 */
    char pad_1CC[0x2760]; /* off 0x1CC */
    u8 unk292C;           /* off 0x292C */
};

void func_8002F678(struct Unk_8002F678 *arg0, u8 *arg1, s32 arg2) {
    struct Unk_8002F678_1 *obj1 = (struct Unk_8002F678_1 *)arg1;
    u32 value_c;
    s32 value;
    u32 value_a;
    u32 value_b;
    s32 value_d;
    u8 *ptr;
    struct Unk_8002F678_2 *obj2;

    value_c = obj1->unk1C8;
    value = obj1->unk78;
    value_a = arg0->unk14;
    value -= 0x28;
    if (0xA > value) {
        value = 0xA;
    }
    value <<= arg2;
    value_a += value;
    value_b = arg0->unk8;
    if (value_a >= value_c) {
        value_a -= value_c;
    }
    value_d = arg0->unkA;
    arg0->unk14 = value_a;
    if ((u32)(value_b & 0xFF) < 0x15U) {
        arg0->unk8 = 0;
        arg0->unk5 = 0;
        return;
    }
    if (arg0->unk5 == 0) {
        value_d += 5 << arg2;
        ptr = &obj1->unk292C;
        if ((u32)value_d >= 0x21DU) {
            obj2 = func_8002D4F0(ptr, 0x68);
            if (obj2 != 0) {
                u16 saved_a;
                arg0->unk5 = 1;
                obj2->unk14 = value_a;
                saved_a = arg0->unk18;
                obj2->unkC = 0;
                obj2->unk4 = 0x32;
                obj2->unk6 = 0x830;
                obj2->unk8 = 0;
                obj2->unkA = 0;
                obj2->unk5 = 0;
                obj2->unk18 = saved_a;
                play_positional_sound(arg1, 0x1F, arg0, 0);
                obj2 = func_8002D4F0(ptr, 0x68);
                if (obj2 != 0) {
                    u16 saved_b;
                    value_a += 0x12C;
                    if (value_a >= value_c) {
                        value_a -= value_c;
                    }
                    arg0->unk8 = value_b + 0x100;
                    obj2->unk14 = value_a;
                    saved_b = arg0->unk18;
                    obj2->unk4 = 0x71;
                    obj2->unkC = 0;
                    obj2->unk6 = 0x10;
                    obj2->unk8 = 0;
                    obj2->unkA = 0;
                    obj2->unk5 = 0;
                    obj2->unk18 = saved_b;
                }
            }
            value_d = 0;
        }
        arg0->unkA = value_d;
    }
}
#endif

#if N2O_FUNCTION == 0x8002F800
// 0x8002F800
struct Unk_8002F800 {
    char pad_00[0x8]; /* off 0x0 */
    u16 unk8;         /* off 0x8 */
    char pad_0A[0xE]; /* off 0xA */
    u16 unk18;        /* off 0x18 */
};

void func_8002F800(void *arg0) {
    struct Unk_8002F800 *self = (struct Unk_8002F800 *)arg0;
    u16 tmp1;
    u16 tmp2;

    tmp1 = self->unk8;
    if (tmp1 & 1) {
        tmp1 = self->unk18 - 0xD;
        tmp2 = self->unk8 + 0x28;
    } else {
        tmp1 = self->unk18 + 0xD;
        tmp2 = self->unk8 - 0x28;
    }
    self->unk18 = tmp1;
    self->unk8 = tmp2;
}
#endif

#if N2O_FUNCTION == 0x8002F968
// 0x8002F968
void func_8002F968(Unk136 *p, s32 a0, s32 a2) {
    if (p->unk6 & 0x10) {
        Unk137 *q = func_8002D4F0(((u8 *)p) + 0x40, 0xA);
        if (q != NULL) {
            q->unk18 = p->unk18;
            q->unk14 = p->unk14;
            q->unk6 = 0x11;
            q->unk8 = 0x50;
            ((u8 *)q)[0x4] = 3;
            q->unkC = a2;
            func_8004C110(1);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8002F9F4
// 0x8002F9F4
void func_8002F9F4(Unk138 *arg0, s32 arg1, s32 arg2) {
    Unk139 *tmp1;

    if (arg0->unk26 & 0x10) {
        tmp1 = func_8002D4F0((s32)((void *)arg0) + 0x180, 0xA);
        if (tmp1 != NULL) {
            tmp1->unk18 = arg0->unk38;
            tmp1->unk14 = arg0->unk34;
            tmp1->unk6 = 0x11;
            tmp1->unk8 = 0x50;
            tmp1->unk4 = 4;
            tmp1->unkC = arg2;
            func_8004C110(1);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8002FFD8
// 0x8002FFD8
void func_8004C1B8(s32, s32, s32, s32);

typedef struct Unk_8002FFD8_q {
    char pad_00[4]; /* off 0x0 */
    u8 unk4;        /* off 0x4 */
    u8 unk5;        /* off 0x5 */
    u16 unk6;       /* off 0x6 */
    u16 unk8;       /* off 0x8 */
    u16 unkA;       /* off 0xA */
    u16 unkC;       /* off 0xC */
    char pad_0E[6]; /* off 0xE */
    s32 unk14;      /* off 0x14 */
    u16 unk18;      /* off 0x18 */
    char pad_1A[6]; /* off 0x1A */
} Unk_8002FFD8_q;

typedef struct Unk_8002FFD8_a0 {
    char pad_000[0x194];        /* off 0x0 */
    u16 unk194;                 /* off 0x194 */
    char pad_196[0x2C];         /* off 0x196 */
    u16 unk1C2;                 /* off 0x1C2 */
    char pad_1C4[0x196];        /* off 0x1C4 */
    u8 unk35A[2];               /* off 0x35A */
    u8 unk35C[2];               /* off 0x35C */
    char pad_35E[6];            /* off 0x35E */
    s32 unk364;                 /* off 0x364 */
    char pad_368[0x32C4];       /* off 0x368 */
    Unk_8002FFD8_q unk362C[12]; /* off 0x362C */
} Unk_8002FFD8_a0;

struct Unk_8002FFD8 {
    char pad_00[0x14]; /* off 0x0 */
    s32 unkF00C;      /* off 0x14 */
    u16 unkF011;      /* off 0x18 */
};

void func_8002FFD8(Unk_8002FFD8_a0 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u16 idx;
    Unk_8002FFD8_q *q;
    u16 v;
    s32 w;
    u16 value;
    struct Unk_8002FFD8 *ptr = (struct Unk_8002FFD8 *)arg1;

    if (arg0->unk364 == 0) {
        u8 *p = arg0->unk35A;
        if (arg3 != 0) {
            p = arg0->unk35C;
        }
        if (p[1] == 0) {
            p[1] = 1;
            p[0] = 8;
        }
    }
    idx = arg0->unk1C2;
    idx++;
    if (idx >= 0xC) {
        idx = 0;
    }
    q = &arg0->unk362C[idx];
    arg0->unk1C2 = idx;
    q->unkC = 5;
    v = ptr->unkF011;
    if (arg2 == 0) {
        v -= 0x28;
    } else {
        v += 0x28;
    }
    q->unk18 = v;
    q->unk4 = 0x41;
    q->unk6 = 0x14;
    w = ptr->unkF00C;
    q->unk8 = 0x64;
    q->unkA = 0;
    q->unk14 = w;
    value = arg0->unk194 * 1509 + 41;
    arg0->unk194 = value;
    q->unk5 = (value & 0xF) + 0x8B;
    if (arg2 != 0) {
        func_8004C1B8(0xE, 1, 0xFFF, 0x7FF);
    } else {
        func_8004C1B8(0xE, 1, 0x7FF, 0xFFF);
    }
}
#endif

#if N2O_FUNCTION == 0x80030D00
// 0x80030D00
void player_fire_weapon(int, int, int, int);
void func_80030D00(int a, int b, int c) {
    player_fire_weapon(a, b, c, 1);
}
#endif

#if N2O_FUNCTION == 0x80030D20
// 0x80030D20
extern s32 player_fire_weapon();

void func_80030D20(s32 a, s32 b, s32 c) {
    player_fire_weapon(a, b, c, 0);
}
#endif

#if N2O_FUNCTION == 0x80030D40
// 0x80030D40
struct Unk_80030D40 {
    char pad_00[8];   /* off 0x0 */
    u16 unkF006;     /* off 0x8 */
    char pad_0A[0xA]; /* off 0xA */
    s32 unkF00C;     /* off 0x14 */
};

void func_80030D40(void *arg0, s32 arg1) {
    struct Unk_80030D40 *ptr = (struct Unk_80030D40 *)arg0;
    s32 value;

    value = ptr->unkF00C - 0x35;
    ptr->unkF006 = ptr->unkF006 + 0x24E;
    if (value < 0) {
        value += arg1;
    }
    ptr->unkF00C = value;
}
#endif

#if N2O_FUNCTION == 0x80030D64
// 0x80030D64
void func_80030D64(Unk142 *p, Unk067 *q)
{
    u32 f;
    s32 a;
    s32 n;
    u32 c;
    u32 x;
    u32 flag;
    u32 lim;
    s32 w;
    s32 cap;

    f = ((u8 *)p)[5];
    a = 0x61;
    if (f & 0xFE) {
        a = ((f >> 1) << 6) + 0xA1;
    }
    p->unk8 += a;
    n = p->unkA;
    if (n != 0) {
        c = (u32)n >> 2;
        x = p->unk18;
        flag = q->unk368;
        if (c != 0) {
            if (f & 1) {
                c = -c;
            }
            x += c;
            if (flag != 0) {
                x &= 0xFFF;
                if (x < (lim = *(u32 *)((u8 *)&q->rangeMin)) || (lim = *(u32 *)((u8 *)&q->rangeMax)) < x) {
                    ((u8 *)p)[5] ^= 1;
                    x = lim;
                }
            }
            p->unk18 = x;
        }
        w = p->unk14;
        cap = q->unk1C8;
        w += n * 2;
        if (w >= cap) {
            w -= cap;
        }
        n--;
        p->unk14 = w;
        if (n < 0) {
            n = 0;
        }
        p->unkA = n;
    }
}
#endif

#if N2O_FUNCTION == 0x80030E38
// 0x80030E38
void func_80030E38(Unk143 *arg0, u8 *arg1, s32 arg2)
{
    s32 v0 = arg0->unk8;
    s32 v1 = arg0->unkA;

    if (v0 != 0)
    {
        arg0->unk8 = v0 - 1;
    }
    if (v1 != 0)
    {
        u32 a3 = arg0->unk14;
        u32 a1 = *(s32 *)(arg1 + 0x1C8);
        a3 += v1;
        v1--;
        if (arg2 != 0)
        {
            if (v1 != 0)
            {
                v1--;
            }
            a3 += v1;
        }
        arg0->unkA = v1;
        if (a3 >= a1)
        {
            a3 -= a1;
        }
        arg0->unk14 = a3;
    }
}
#endif

#if N2O_FUNCTION == 0x80030E94
// 0x80030E94
extern s32 D_8001DC6C;
void *func_80030E94(u8 *arg0, u8 *arg1, s16 arg2, u32 arg3, u16 arg4) {
    u32 aux1;
    s32 t2;
    u16 aux2;
    s16 diff;
    s32 t4;
    s16 t3;
    s32 t7;
    int aux3;
    s32 t6;
    u8 *t5;
    u16 aux4;
    short aux5;
    u32 aux6;
    u8 *t1;
    u32 v1;
    aux3 = 5;
    t2 = *((s32 *)(arg0 + 0x14));
    t2 = t2 - 0xC8;
    aux4 = *((u16 *)(arg0 + 0x18));
    diff = aux4 - arg3;
    t4 = D_8001DC6C;
    arg3 <<= 1;
    aux2 = arg4;
    if (t2 < (aux5 = 0)) {
        t2 += t4;
    }
    t3 = 0;
    t7 = arg2;
    t6 = diff;
    t5 = (u8 *)D_8008E87C;
    t1 = arg1 + aux3;
loop:
    if (t3 < t7) {
        v1 = t1[-1];
        aux6 = v1;
        if (((*((u16 *)(t1 + 1))) & aux2) && (aux6 != 0x3A)) {
            s32 d = (*((s32 *)(t1 + 0xF))) - t2;
            if (d < 0) {
                d += t4;
                aux3 = d < 0;
                if (aux3) {
                    d += t4;
                }
            }
            if (((u32)d) < 0x2BCU) {
                u32 a2 = (*((u16 *)(t1 + 0x13))) - t6;
                if (v1 == 0x32) {
                    u32 t0 = (a2 >> 7) >> 2;
                    u32 bit = 1 << ((8 - t0) & 7);
                    a2 &= 0x1FF;
                    if (t1[0] & bit) {

                        a2 = arg3;

                    } else {
                        /* FAKE: do { } while (0) wrapper kept: removing it changes the compiled code */
                        do {
                            aux1 = t0 << 16;
                            *((u32 *)(t5 + 0x2CC)) = bit | aux1;
                        } while (0);
                    }
                }

                a2 &= 0xFFF;

                if (a2 < arg3) {
                    return arg1;
                }
            }
        }
        t1 += 0x20;
        arg1 += 0x20;
        t3++;
        goto loop;
    }

    return 0;
}
#endif

#if N2O_FUNCTION == 0x80030FB0
// 0x80030FB0
s32 D_8001DC6C;
u8 *func_80030FB0(u8 *arg0, u8 *arg1, s16 arg2, u32 arg3, u16 arg4, s32 arg5) {
    u32 aux1;
    u32 ahead = arg3 >> 16;
    u32 width = arg3 & 0xffff;
    s32 t2;
    u16 aux2;
    s16 diff;
    s32 t4;
    s16 t3;
    s32 t7;
    int aux3;
    s32 t6;
    u8 *t5;
    u16 aux4;
    short aux5;
    u32 aux6;
    u8 *t1;
    u32 v1;
    s32 signed_type;
    aux3 = 5;
    ahead *= 2;
    t2 = *((s32 *)(arg0 + 0x14));
    t2 = t2 - ahead;
    aux4 = *((u16 *)(arg0 + 0x18));
    diff = aux4 - width;
    t4 = D_8001DC6C;
    width <<= 1;
    ahead += 300;
    aux2 = arg4;
    if (t2 < (aux5 = 0)) {
        t2 += t4;
    }
    t3 = 0;
    t7 = arg2;
    t6 = diff;
    t5 = (u8 *)D_8008E87C;
    t1 = arg1 + aux3;
loop:
    if (t3 < t7) {
        v1 = t1[-1];
        aux6 = v1;
        if (((*((u16 *)(t1 + 1))) & aux2) && (aux6 != 0x3A)) {
            s32 d = (*((s32 *)(t1 + 0xF))) - t2;
            if (d < 0) {
                d += t4;
                aux3 = d < 0;
                if (aux3) {
                    d += t4;
                }
            }
            if (((u32)d) < ahead) {
                u32 a2 = (*((u16 *)(t1 + 0x13))) - t6;
                if (v1 == 0x32) {
                    u32 t0 = (a2 >> 7) >> 2;
                    u32 bit = 1 << ((8 - t0) & 7);
                    a2 &= 0x1FF;
                    if (t1[0] & bit) {

                        goto next;

                    } else {
                        /* FAKE: do { } while (0) wrapper kept: removing it changes the compiled code */
                        do {
                            aux1 = t0 << 16;
                            *((u32 *)(t5 + 0x2CC)) = bit | aux1;
                        } while (0);
                    }
                }

                a2 &= 0xFFF;

                if (a2 < width) {
                    /* FAKE: do { } while (0) wrapper kept: removing it changes the compiled code */
                    do {
                        signed_type = v1;
                        if (!arg5 || ((v1 != 0x24) && (signed_type != 0x25) && (v1 != 0x1d)))
                            return arg1;
                    } while (0);
                }
            }
        }
    next:
        t1 += 0x20;
        arg1 += 0x20;
        t3++;
        goto loop;
    }

    return 0;
}
#endif

#if N2O_FUNCTION == 0x80031118
// 0x80031118
typedef struct { u8 pad0[4]; u8 x4; u8 x5; u16 h6; u16 h8; s16 hA; u16 hC; s32 w10; s32 w14; u16 h18; } Unk029;

extern s32 func_80030FB0(void *, void *, s32, s32, s32, s32);
extern s32 func_8003CF7C(void *, void *, s32);

void func_80031118(Unk029 *p, s32 base, s32 arg2)
{
    s32 t = *(s32 *)(base + ((p->x5 & 1) << 5) + 0x2540);
    s32 a = p->hA;
    s32 ret;
    u16 v;
    p->h18 = p->h18 - a;
    v = p->h8 - 0x91;
    p->h8 = v;
    p->w14 = t;
    if ((s16)v < -0x28C8)
        p->h6 = 0;
    if ((ret = func_80030FB0(p, base + 0x292C, 0x68, arg2, 0x20, 1)) != 0) {
        func_8003CF7C((void *)base, (void *)ret, (p->x5 & 1) | 4);
        p->x4 = 0x6C;
        p->hC = 0;
        p->hA = 0;
        p->h8 = 0;
    }
}
#endif

#if N2O_FUNCTION == 0x800311E4
// 0x800311E4
u16 D_8001DC70;
struct Unk_800311E4_2 {
    char pad_00[6]; /* off 0x0 */
    u16 unk6;       /* off 0x6 */
    u16 unk8;       /* off 0x8 */
    char pad_A[10]; /* off 0xA */
    s32 unk14;      /* off 0x14 */
};
struct Unk_800311E4_4 {
    char pad_00[0x14]; /* off 0x0 */
    s32 unk14;         /* off 0x14 */
};
struct Unk_800311E4 {
    char pad_00[0x78];     /* off 0x0 */
    s32 unk78;             /* off 0x78 */
    char pad_7C[0x14C];    /* off 0x7C */
    s32 unk1C8;            /* off 0x1C8 */
    char pad_1CC[0x2760];  /* off 0x1CC */
    u8 unk292C;            /* off 0x292C */
    char pad_292D[0xE7F];  /* off 0x292D */
    char unk37AC[1][0x20]; /* off 0x37AC */
};
extern void *func_80030E94(void *, void *, u32, u16, u32);
extern void func_8003CF7C(void *, void *, u16);
extern void func_8002E664(void *, void *);
void func_800311E4(struct Unk_800311E4_2 *arg0, struct Unk_800311E4 *arg1, u32 arg2, u32 arg3) {
    u32 count = 0;
    while (1) {
        u16 value = arg0->unk8 - 1;
        arg0->unk8 = value;
        if ((s16)value < 0) {
            arg0->unk6 &= 0xffef;
            return;
        }
        {
            s32 value2 = arg0->unk14 + 125;
            arg0->unk14 = value2 + arg1->unk78;
        }
        if (arg0->unk14 >= arg1->unk1C8) {
            arg0->unk14 -= arg1->unk1C8;
        }
        {
            void *ptr = func_80030E94(arg0, &arg1->unk292C, 104, D_8001DC70, 32);
            /* The empty loop preserves compiler scheduling. */
            /* FAKE: empty do{}while(0) kept: removing it changes the compiled code */
            do {
            } while (0);
            count++;
            if (ptr) {
                func_8003CF7C(arg1, ptr, arg3 & 0xffff);
                arg0->unk14 = ((struct Unk_800311E4_4 *)ptr)->unk14;
                func_8002E664(arg0, &arg1->unk37AC[arg3]);
                return;
            }
        }
        if (arg2 < count) {
            return;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8003130C
// 0x8003130C
typedef struct {
    u8 pad0[4];
    u8 x4;
    u8 x5;
    u16 h6;
    u16 h8;
    u16 hA;
    u16 hC;
    u8 bE;
    u8 bF;
    s32 w10;
    s32 w14;
    u16 h18;
} Unk034;

extern Unk034 *func_80030FB0(void *, void *, s32, s32, s32, s32);
extern void func_8003CF7C(void *, void *, s32);
extern void func_800355AC(void *, void *, u8);
extern void play_positional_sound(void *, s32, void *, s32);
extern u16 D_8001DC72;
extern s32 D_8001DC78;

void func_8003130C(Unk034 *p, u8 *arg1, s32 arg2)
{
    u16 h8;
    s32 w14;
    s32 d;
    Unk034 *ret;
    u8 bE;

    h8 = p->h8;
    w14 = p->w14;
    h8 += 1 << arg2;
    if (h8 >= 6) {
        s32 lim;
        w14 += 0x7D0;
        d = D_8001DC78;
        h8 = 0;
        if (!(d & 3)) {
            play_positional_sound(arg1, 13, p, 0);
        }
        lim = *(s32 *)(arg1 + 0x1C8);
        D_8001DC78 = d + 1;
        if (w14 >= lim) {
            w14 -= lim;
        }
        p->w14 = w14;
        p->hA = -p->hA;
    }
    p->h8 = h8;
    ret = func_80030FB0(p, arg1 + 0x292C, 0x68, D_8001DC72 | 0x3200000, 0x60, 0);
    if (ret != NULL) {
        s32 v;
        h8 = ret->x4;
        bE = ret->bE;
        func_8003CF7C(arg1, ret, (p->x5 & 1) | 4);
        v = h8;
        if (v == 0x24) {
            func_800355AC(arg1, ret, p->x5);
        } else {
            if (bE != 0) {
                p->h6 = 0;
            }
            if (v == 0x23) {
                p->h6 = 0;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8003145C
// 0x8003145C
u16 D_8001DC70;
extern s16 D_8008ED94[];
void *func_80030FB0(void *, void *, s32, s32, s32, s32);
void func_8003CF7C(void *, void *, s32);
void func_8003CE00(void *, s32);
void func_8004C6AC(void *, s32, s32);
void play_positional_sound(void *, s32, void *, s32);
void *func_8002D4F0(void *, s32);
typedef struct {
 u8 pad[4]; u8 type, flags; u16 life, phase, angle, unkC; u8 stop,padF[5]; s32 pos; u16 heading;
} Unk225;
void update_chaining_projectile(Unk225 *e, u8 *p, s32 n)
{
 Unk225 *q, *r;
 s32 x, z;
 u16 v;
 u32 h, f, i;
 u16 b;
 u16 phase;
 s32 one=1;
 b=e->angle;
 phase=e->phase;
 x=e->pos;
 phase += one << n;
 z=D_8008ED94[phase & 15];
 e->phase=phase;
 if(!z) play_positional_sound(p,15,e,0);
 e->angle=b+(0x20<<n);
 x+=z<<n;
 if(x>=*(s32 *)(p+0x1C8)) x-=*(s32 *)(p+0x1C8);
 e->pos=x;
 q=func_80030FB0(e,p+0x292C,0x68,D_8001DC70,0x60,one);
 if(q) {
  b=q->type;
  e->pos=q->pos;
  e->heading=q->heading;
  one=q->stop;
  func_8003CF7C(p,q,(e->flags&1)|4);
  v=b;
  switch(v) { case 0x32:
   b=q->heading; f=q->flags;
   for(i=0;;i++) {
    if(i<8) {
    if(!(f&1)) {
     Unk225 *r;
     r=func_8002D4F0(p+0x27EC,0x72);
     if(r) {
      s32 pos;
      r->heading=b;
      pos=q->pos;
      r->type=0x52;
      r->unkC=r->angle=r->phase=0;
      r->life=0x10;
      r->pos=pos;
     }
    }
    b+=0x200; f>>=1;
    } else break;
   }
   q->flags=0xFF;
   break;
  }
  do {
   if(!one) {
   q=func_80030FB0(e,p+0x292C,0x68,(D_8001DC70<<4)|0xC800000,0x60,1);
   if(q) {
   v=q->type;
   one=q->stop;
   if(v==0x32) q->flags=0xFF;
   if(v==0x24) q->life=0;
   if(v==0x1C) q->type=0x1B;
   if(v==0x2C && !one) func_8003CE00(p,(s16)q->angle);
   r=func_8002D4F0(p+0x27EC,0x72);
   if(r) {
    s32 pos;
    r->heading=q->heading;
    pos=q->pos;
    r->type=0x52;
    r->unkC=r->angle=r->phase=0;
    r->life=0x10;
    r->pos=pos;
   }
   func_8003CF7C(p,q,(e->flags&1)|4);
   }
   } else break;
  }while(q);
  func_8004C6AC(p,10,e->pos);
  e->type=0x52;
  e->unkC=e->angle=e->phase=0;
  e->life=0x10;
 }
}
#endif

#if N2O_FUNCTION == 0x80031744
// 0x80031744
u16 D_8001DC74;
void *func_80030E94(void *,void *,s32,u16,s32);
void play_positional_sound(void *,s32,void *,s32);
void func_800355AC(void *,void *,s32);
void func_8003CF7C(void *,void *,s32);
#define H(o) (*(s16 *)(p+(o)))
#define U(o) (*(u16 *)(p+(o)))
#define W(o) (*(s32 *)(p+(o)))
void func_80031744(u8 *p,u8 *q,s32 dt) {
s32 n,phase,x, travel, flag, initial; u8 *hit;
n=H(8); initial=n+1; n=initial+dt;
if(n>=6) {
 if(++U(12)>=66) {
 x=p[5]; phase=H(10); x+=2;
 if(x>=6) {H(6)=0; return;}
 p[5]=x;
 play_positional_sound(q,11,p,0);
 phase++;
 U(12)=60;
 if((phase&3)<2) U(24)+=120; else U(24)-=120;
 x=W(20); H(10)=phase;
 travel=x+2000; x=travel+(*(s32 *)(q+120)*30);
 if(x>=*(s32 *)(q+456)) x-=*(s32 *)(q+456);
 W(20)=x;
 }
 n=0;
}
hit=func_80030E94(p,q+0x292C,104,D_8001DC74,(H(8)=n,96));
if(hit) {
if(hit[4]!=36) func_800355AC(q,hit,p[5]&1);
flag=p[5]&1;
if(hit[14]) H(6)=0;
func_8003CF7C(q,hit,flag|4);
}
}
#endif

#if N2O_FUNCTION == 0x800318D0
// 0x800318D0
u16 D_8001DC70;
void *func_8002D4F0(void *,s32);
void *func_80030FB0(void *,void *,s32,s32,s32,s32);
s32 func_8003CF7C(void *,void *,s32);
#define H(p,o) (*(u16 *)((u8 *)(p)+(o)))
#define W(p,o) (*(s32 *)((u8 *)(p)+(o)))
#define Unk007(p,o) (*(u8 *)((u8 *)(p)+(o)))
void func_800318D0(void *obj,void *world,s32 twice){
register s32 count __asm__("$4");
register s32 next __asm__("$7");
register s32 advance __asm__("$2");
register s32 pos __asm__("$3");
register s32 limit __asm__("$5");
register void *hit __asm__("$5");
count=H(obj,8); advance=W(world,0x78); pos=W(obj,0x14); limit=W(world,0x1c8);
next=count+1; count=next; advance+=0x78; pos+=advance;
if(twice){pos+=advance;count=next+1;}
if(pos>=limit)pos-=limit;
H(obj,8)=count;
W(obj,0x14)=pos;
if(!(Unk007(obj,5)&2)){
hit=func_80030FB0(obj,(u8 *)world+0x292c,0x68,D_8001DC70|0x4b00000,0x20,1);
if(hit){
if(Unk007(hit,14)) Unk007(obj,5)|=2;
func_8003CF7C(world,hit,(Unk007(obj,5)&1)|4);
hit=func_8002D4F0((u8 *)world+0x27ec,0x72);
if(hit){
register u16 field __asm__("$3");
W(hit,0x14)=W(obj,0x14);
field=H(obj,0x18);
Unk007(hit,4)=0x68;
H(hit,8)=0;H(hit,10)=0;H(hit,12)=0;H(hit,6)=0x10;H(hit,0x18)=field;
}}}}
#endif

#if N2O_FUNCTION == 0x80031A04
// 0x80031A04
void *func_8002D4F0(void *, s32);
void *func_80030FB0(void *, void *, s32, s32, s32, s32);
void func_8003CF7C(void *, void *, s32);

u16 D_8001DC72;

/* One object-pool record (arg0 and the record returned by func_8002D4F0). */
struct Unk_80031A04 {
    char pad_00[4];   /* off 0x0 */
    u8 unk4;          /* off 0x4 */
    char pad_05[1];   /* off 0x5 */
    u16 unk6;         /* off 0x6 */
    s16 unk8;         /* off 0x8 */
    char pad_0A[0xA]; /* off 0xA */
    s32 unk14;        /* off 0x14 */
    u16 unk18;        /* off 0x18 */
};

struct Unk_80031A04_2 {
    char pad_00[4]; /* off 0x0 */
    u8 unk4;        /* off 0x4 */
    u8 unk5;        /* off 0x5 */
    u16 unk6;       /* off 0x6 */
    u16 unk8;       /* off 0x8 */
    u16 unkA;       /* off 0xA */
    u16 unkC;       /* off 0xC */
    char pad_0E[6]; /* off 0xE */
    s32 unk14;      /* off 0x14 */
    u16 unk18;      /* off 0x18 */
};

/* The game block passed as arg1. */
struct Unk_80031A04_3 {
    char pad_00[0x78];    /* off 0x0 */
    s32 unk78;            /* off 0x78 */
    char pad_7C[0x14C];   /* off 0x7C */
    s32 unk1C8;           /* off 0x1C8 */
    char pad_1CC[0x2620]; /* off 0x1CC */
    u8 unk27EC[0x140];    /* off 0x27EC */
};

void func_80031A04(struct Unk_80031A04 *arg0, struct Unk_80031A04_3 *arg1, s32 arg2) {
    s32 value_a;
    s32 value0;
    s32 value1;
    s32 limit;
    struct Unk_80031A04_2 *hit;

    value_a = arg0->unk8;
    value0 = arg1->unk78;
    value1 = arg0->unk14;
    limit = arg1->unk1C8;
    value_a += 0x163;
    value0 += 0x78;
    value1 += value0;
    if (arg2 != 0) {
        value1 += value0;
        value_a += 0x163;
    }
    if (value1 >= limit) {
        value1 -= limit;
    }
    arg0->unk8 = value_a;
    arg0->unk14 = value1;
    hit = func_80030FB0(arg0, &arg1->unk27EC[0x140], 0x68, D_8001DC72 | 0x03200000, 0x20, 1);
    if (hit != 0) {
        u32 flags = hit->unk5 & 1;
        if (hit->unk4 != 0x31 && hit->unk4 != 0x28) {
            flags |= 4;
        }
        func_8003CF7C(arg1, hit, flags);
        arg0->unk4 = 0x66;
        arg0->unk6 |= 0x800;
        hit = func_8002D4F0(arg1->unk27EC, 0x72);
        if (hit != 0) {
            u16 x18;
            hit->unk14 = arg0->unk14;
            x18 = arg0->unk18;
            hit->unk8 = 5;
            hit->unk4 = 0x69;
            hit->unkA = 0;
            hit->unkC = 0;
            hit->unk6 = 0x10;
            hit->unk18 = x18;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80031B38
// 0x80031B38
void func_80031B38(s16 *p, s32 n) {
    s32 v = p[4];
    v += 0x163 << n;
    p[4] = v;
}
#endif

#if N2O_FUNCTION == 0x80031B50
// 0x80031B50
void *func_80031B50(void *state, void *obj) {
    u8 *entry;
    void *result = 0;
    s32 best = 0x1000;
    s32 ref_y = ((Unk212 *)obj)->h18;
    s32 ref_x = ((Unk212 *)obj)->w14;
    s32 range = ((Unk067 *)state)->unk1C8;
    u16 flags;
    s32 i = 2;
    u16 *flags_ptr;
    s32 dist;
    s32 entry_x;
    s32 dx;

    entry = (u8 *)state + 0x256C;
    do {
        dist = ((Unk212 *)entry)->h18;
        flags_ptr = (u16 *)(entry + 6);
        flags = *flags_ptr;
        if (flags & 0x10) {
            entry_x = ((Unk212 *)entry)->w14;
            dist = dist & 0xFFF;
            if (dist >= 0x801) {
                dist = 0x1000 - ref_y;
            }
            if (dist < best && (flags & 0x20) && entry[4] != 0x24) {
                dx = entry_x - ref_x;
                if (dx < 0) {
                    dx += range;
                }
                if ((u32)dx < 0x2C00) {
                    best = dist;
                    result = entry;
                }
            }
        }
        i++;
        entry += 0x20;
    } while (i < 0x96);
    return result;
}
#endif

#if N2O_FUNCTION == 0x80031F48
// 0x80031F48
typedef struct {
    char p0[6];
    s16 f6;
    s16 f8;
    s16 fA;
    char pC[8];
    s32 f14;
} Unk001;
typedef struct {
    char p[0x1C8];
    s32 lim;
} Unk007;
void func_80031F48(Unk001 *a, Unk007 *b, s32 c) {
    s32 t = a->fA;
    s32 val;
    s32 lim = b->lim;
    int val2;
    int val3;
    s32 n;
    if (t != 0) {
        t--;
    }
    val2 = 1;
    val3 = c != 0;
    n = a->f8;
    if (val3) {
        if (t != 0) {
            t--;
        }
    }
    n = (n + val2) + c;
    a->fA = t;
    t = t + a->f14;
    if (t >= lim) {
        t = t - lim;
    }
    a->f14 = t;
    if (n >= 0x64) {
        a->f6 = 0;
    }
    val = n;
    a->f8 = val;
}
#endif

#if N2O_FUNCTION == 0x80031FA8
// 0x80031FA8
void *func_8002D4F0(void *, s32);
s32 func_800566D4(s32);

/* 0x20-byte object record: the arg0 object and the record func_8002D4F0 returns. */
struct Unk_80031FA8 {
    char pad_00[4]; /* off 0x0 */
    u8 unk04;       /* off 0x4 */
    u8 unk05;       /* off 0x5 */
    s16 unk06;      /* off 0x6 */
    s16 unk08;      /* off 0x8 */
    s16 unk0A;      /* off 0xA */
    s16 unk0C;      /* off 0xC */
    char pad_0E[6]; /* off 0xE */
    s32 unk14;      /* off 0x14 */
    s16 unk18;      /* off 0x18 */
};

/* The game block passed as arg1. */
struct Unk_80031FA8_2 {
    char pad_00[0x194];           /* off 0x0 */
    u16 unk194;                   /* off 0x194 */
    char pad_196[0x1C8 - 0x196];  /* off 0x196 */
    s32 unk1C8;                   /* off 0x1C8 */
    char pad_1CC[0x284 - 0x1CC];  /* off 0x1CC */
    u32 unk284;                   /* off 0x284 */
    char pad_288[0x290 - 0x288];  /* off 0x288 */
    s32 unk290;                   /* off 0x290 */
    char pad_294[0x32C - 0x294];  /* off 0x294 */
    u32 unk32C;                   /* off 0x32C */
    char pad_330[0x27EC - 0x330]; /* off 0x330 */
    u8 unk27EC[0x140];            /* off 0x27EC */
};

void func_80031FA8(struct Unk_80031FA8 *arg0, struct Unk_80031FA8_2 *arg1, s32 arg2) {
    struct Unk_80031FA8 *record;
    s32 value0;
    s32 value1;
    s32 tmp;
    s32 limit;
    s32 value;
    u32 *p;
    u16 r;
    u16 f182;
    u32 v;

    value0 = arg0->unk0A;
    value1 = arg0->unk08;
    if (value0) {
        value0--;
    }
    tmp = 1;
    limit = arg1->unk1C8;
    arg0->unk0A = value0;
    if (arg2) {
        value0 <<= 1;
        value1 = value1 + tmp;
    }
    value0 += arg0->unk14;
    ++value1;
    if (limit <= value0) {
        value0 -= limit;
    }
    arg0->unk14 = value0;
    p = &arg1->unk284;
    if ((arg1->unk290 != 0) && (arg0->unk05 & 1)) {
        p = &arg1->unk32C;
    }
    if (value1 >= 100) {
        arg0->unk06 = 0;
        *p = 0;
    } else {
        tmp = 8;
        value = func_800566D4(value1 << tmp) + 0x1000;
        value = value * (100 - value1);
        *p = ((u32)value) >> 13;
    }
    value = 0;
    arg0->unk08 = value1;
    if (((value1 & 7) == 3) && (value1 < 0x37)) {
        record = func_8002D4F0(arg1->unk27EC, 0x72);
        if (record) {
            record->unk0C = 0x58;
            record->unk04 = 0x46;
            record->unk08 = 2;
            record->unk05 = value;
            r = (arg1->unk194 * 0x5E5) + 0x29;
            arg1->unk194 = r;
            v = (r & 0x1FF) - 0x100;
            f182 = arg0->unk18;
            record->unk18 = v;
            record->unk18 = record->unk18 + f182;
            record->unk0A = ((v & 0x1F) + 100) - value1;
            record->unk14 = value0;
            record->unk06 = 0x210;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80032138
// 0x80032138
void update_object_pulse_fade(s16 *p, int shift)
{
 int t, value;
 t = p[5];
 value = t;
 t -= 1 << shift;
 if (value < 32) {
   if (value > 0) value <<= 2;
   else { p[3] = 0; value = 0; }
 } else {
   if (value & 16) value = ~value;
   value &= 15;
   value <<= 1;
   value += 64;
 }
 p[4] = value;
 p[5] = t;
}
#endif

#if N2O_FUNCTION == 0x80032194
// 0x80032194
struct Unk_80032194 {
    char pad_00[0x6]; /* off 0x0 */
    s16 unk06;        /* off 0x6 */
    s16 unk08;        /* off 0x8 */
    s16 unk0A;        /* off 0xA */
    char pad_0C[0x8]; /* off 0xC */
    s32 unk14;        /* off 0x14 */
};

struct Unk_80032194_2 {
    char pad_00[0x1C8]; /* off 0x0 */
    s32 unk1C8;         /* off 0x1C8 */
};

void func_80032194(void *a, void *b, s32 c) {
    struct Unk_80032194 *obj = (struct Unk_80032194 *)a;
    struct Unk_80032194_2 *base = (struct Unk_80032194_2 *)b;
    s32 v0 = obj->unk0A;
    s32 v = obj->unk14;
    s32 k = obj->unk08;
    s32 lim = base->unk1C8;

    v += v0;
    k -= 1;
    if (c != 0) {
        v += v0;
        if (k != 0) {
            k -= 1;
        }
    }
    if (v >= lim) {
        v -= lim;
    }
    if (v < 0) {
        v = 0;
    }
    if (k == 0) {
        obj->unk06 = 0;
    }
    obj->unk14 = v;
    obj->unk08 = k;
}
#endif

#if N2O_FUNCTION == 0x800329F4
// 0x800329F4
s32 func_800329F4(s16 *points) {
    s32 total = 0;
    u32 i = 0;
    u32 limit = 9;
    s16 *ptr = points;
    s32 prev_x;
    s32 prev_y;
    s32 cur_x;
    s32 cur_y;

    prev_x = points[0x1E];
    prev_y = points[0x1F];
    do {
        cur_x = ptr[0];
        cur_y = ptr[1];
        if (i != limit) {
            prev_x = prev_x - cur_x;
            prev_y = prev_y - cur_y;
            total += func_80075B9C(prev_x * prev_x + prev_y * prev_y) >> 1;
        }
        prev_x = cur_x;
        prev_y = cur_y;
        i += 1;
        ptr += 2;
    } while (i < 16);
    return total;
}
#endif

#if N2O_FUNCTION == 0x80032D54
// 0x80032D54
s32 func_8005670C(s32, s32);
s16 func_80075B9C(s32);

#define WRAP(d, v) { s16 t_ = (v); d = t_; if (t_ < -0x800) d = t_ + 0x1000; else if (t_ > 0x800) d = t_ - 0x1000; }

s32 func_80032D54(s16 *pts, s16 *out, s16 *src)
{
    register s16 *p __asm__("$21");
    register s16 *q __asm__("$22");
    u8 i;
    register s32 px __asm__("$20");
    register s32 py __asm__("$19");
    s16 x, y;
    register s16 *r __asm__("$3");
    s16 d;

    p = out;
    i = 0;
    q = p + 0x10;
    px = pts[30];
    py = pts[31];
    do {
        x = pts[i * 2];
        y = pts[i * 2 + 1];
        i++;
        *p = func_80075B9C(x * x + y * y);
        q[0x10] = func_8005670C(x, y) & 0xFFF;
        *q = (0x400 - func_8005670C(px - x, py - y)) & 0xFFF;
        px = x;
        py = y;
        q++;
        p++;
    } while (i < 16);

    i = 0;
    r = out + 0x30;
    do {
        register u16 a __asm__("$5") = src[i + 0x30];
        s32 b = src[i + 0x60];
        i++;
        r[0x30] = b;
        r[0] = a;
        r++;
    } while (i < 16);

    p = out;
    i = 0;
    do {
        WRAP(d, p[0x61 + i] - p[0x60 + i]);
        p[0x51 + i] = d;
        WRAP(d, p[0x21 + i] - p[0x20 + i]);
        p[0x41 + i] = -d;
        i++;
    } while (i < 15);

    WRAP(d, p[0x60] - p[0x6F]);
    p[0x50] = d;
    WRAP(d, p[0x20] - p[0x2F]);
    p[0x40] = -d;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80032FDC
// 0x80032FDC
s32 func_80032FDC(s32 arg0, u16 *arg1) {
    u16 *p = arg1 + 0x60;
    u32 a = arg0 & 0xFFF;
    s32 i = 0;
    u32 v;
    s16 d;

    while (1) {
        if (i >= 17) {
            goto ret0;
        }
        v = *p;
        i++;
        p++;
        if (v >= a) {
            break;
        }
    }

    i = i - 1;
    i = i & 0xF;
    p = arg1 + i;
    d = (s16)p[0x50];
    v = v - a;
    return -(s16)(p[0x20] + (((s16)p[0x40] * (s16)v) / d));
ret0:
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80033060
// 0x80033060
s32 D_8001DD4C;
extern s32 D_8008EF70;
struct Unk_80033060 {
    char pad_00[0x37EC]; /* off 0x0 */
    union {
        s32 unk00;                  /* off 0x0 */
        s16 unkF002[2];            /* off 0x0 */
    } unk37EC;                      /* off 0x37EC */
    char pad_37F0[0x3BAC - 0x37F0]; /* off 0x37F0 */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unk3BAC; /* off 0x3BAC */
};
void func_80033060(s8 *base) {
    char pad[8];
    s32 n, t, packed, lo, hi, a, b;
    s32 *src, *dst;
    u32 i, j;
    t = D_8001DD4C;
    n = 16;
    dst = (s32 *)(base + 0x37ec);
    src = &D_8008EF70;
    do {
        *dst++ = *src++;
    } while (--n);
    t += 25;
    D_8001DD4C = t;
    t = func_800566D4(t) + 4096;
    i = 0;
    do {
        struct Unk_80033060 *obj;
        j = i + (s32)base;
        j -= (s32)base;
        obj = (struct Unk_80033060 *)(base + (u8)j * 4);
        /* FAKE: volatile temp kept: removing it changes the compiled code */
        packed = obj->unk3BAC;
        lo = obj->unk37EC.unkF002[0] - (s16)packed;
        a = lo * t;
        hi = packed >> 16;
        b = (obj->unk37EC.unkF002[1] - hi) * t;
        obj->unk37EC.unk00 = ((packed + (a >> 13)) & 65535) | ((hi + (b >> 13)) << 16);
        i = j;
        i++;
    } while ((u8)i < 16);
    func_80032D54(base + 0x37ec, base + 0x534, base + 0x534);
}
#endif

#if N2O_FUNCTION == 0x80033144
// 0x80033144
s32 D_8001DD4C;

/* FAKE: the volatile read at 0x3BAC is kept: dropping it changes the compiled code. */
struct Unk_80033144 {
    char pad_00[0x3BAC]; /* off 0x0 */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unkF040; /* off 0x3BAC */
};

/* The same 4-byte cell viewed as one 32-bit word. */
struct Unk_80033144_3 {
    s32 unk00; /* off 0x0 */
};

/* One 32-bit word viewed as two signed 16-bit halves. */
struct Unk_80033144_2 {
    s16 unk00; /* off 0x0 */
    s16 unk02; /* off 0x2 */
};

extern s32 D_8008EF70;
extern s32 func_800566D4(s32);
extern void func_80032D54(void *, void *, void *);

void func_80033144(s8 *arg0, s32 arg1) {
    char pad_stack[8]; /* unused; keeps the stack frame layout of the matched code */
    s32 count, value, word, lo, hi, scaled_lo, scaled_hi;
    s32 *src, *dst;
    u32 index;
    s8 *entry;
    s8 *entry_base;

    entry = arg0 + ((arg1 << 6) + 0x37EC);
    value = D_8001DD4C;
    count = 16;
    dst = (s32 *)entry;
    src = &D_8008EF70;
    do {
        *dst++ = *src++;
    } while (--count);
    value += 0x55;
    D_8001DD4C = value;
    value = func_800566D4(value) + 0x1000;
    entry_base = entry;
    index = 0;
    do {
        s8 *ptr = arg0 + (u8)index * 4;
        word = ((struct Unk_80033144 *)ptr)->unkF040;
        lo = ((struct Unk_80033144_2 *)entry)->unk00 - (s16)word;
        scaled_lo = lo * value;
        hi = word >> 16;
        scaled_hi = (((struct Unk_80033144_2 *)entry)->unk02 - hi) * value;
        index++;
        ((struct Unk_80033144_3 *)entry)->unk00 =
            ((word + (scaled_lo >> 13)) & 0xFFFF) | ((hi + (scaled_hi >> 13)) << 16);
        entry += 4;
    } while ((u8)index < 16);
    func_80032D54(entry_base, arg0 + ((arg1 << 8) + 0x534), arg0 + 0x534);
}
#endif

#if N2O_FUNCTION == 0x80033258
// 0x80033258
struct Unk_80033258_2 {
    char pad_00[0x18C];            /* off 0x0 */
    s32 unk18C;                    /* off 0x18C */
    char pad_190[0x534 - 0x190];   /* off 0x190 */
    char unk534[0x37EC - 0x534];   /* off 0x534 */
    char unk37EC[0x3800 - 0x37EC]; /* off 0x37EC */
};

struct Unk_80033258_3 {
    s16 unk00; /* off 0x0 */
    s16 unk02; /* off 0x2 */
};

typedef struct Unk_80033258 {
    /* Volatile is required for the matching code generation. */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unk00; /* off 0x0 */
} Unk_80033258;

s32 D_8001DC68, D_8001DD4C, D_8001FF34;
extern s32 D_8008EF70;
s32 func_800329F4(s32 *);
s32 func_80032D54(s32 *, void *, void *, s32);
s32 func_8003BB4C(void *);
void func_80033258(struct Unk_80033258_2 *arg0, s32 index) {
    s32 *ptr1, *ptr2, *ptr3, *ptr4;
    Unk_80033258 *ptr;
    struct Unk_80033258_3 *ptr0;
    char pad[8]; /* Retained for the matching stack frame. */
    s32 value, count, value0, value1, value2, value3, value4;
    s32 i;
    ptr1 = (s32 *)(arg0->unk37EC + (index << 6));
    count = 16;
    ptr4 = ptr1;
    value = D_8001DD4C;
    ptr3 = &D_8008EF70;
    do {
        *ptr4++ = *ptr3++;
    } while (--count);
    value += 75;
    D_8001DD4C = value;
    if (value & 0x20000)
        value = ~value;
    value0 = value >> 13;
    value0 &= 15;
    value1 = value0;
    if (value0 != 15)
        value1 = value0 + 1;
    if (value0 == 0)
        value0 = 1;
    value &= 8191;
    D_8001DC68 = value0;
    ptr2 = ptr1;
    ptr0 = (struct Unk_80033258_3 *)(arg0->unk37EC + (value1 << 6));
    ptr = (Unk_80033258 *)(arg0->unk37EC + (value0 << 6));
    ptr = (Unk_80033258 *)((s32)ptr + value);
    ptr = (Unk_80033258 *)((s32)ptr - value);
    i = 0;
    do {
        value2 = ptr->unk00;
        count = (ptr0->unk00 - (s16)value2) * value;
        value3 = value2 >> 16;
        value4 = (ptr0->unk02 - value3) * value;
        ptr++;
        i++;
        ptr0 += 1;
        value2 += (count >> 13);
        value2 &= 65535;
        value3 += (value4 >> 13);
        value2 |= value3 << 16;
        *ptr1++ = value2;
    } while ((u32)(i & 255) < 16);
    func_80032D54(ptr2, arg0->unk534 + (index << 8), arg0->unk534, i);
    D_8001FF34++;
    if (!(value & 15)) {
        arg0->unk18C = func_800329F4(ptr2) << 1;
        func_8003BB4C(arg0);
    }
}
#endif

#if N2O_FUNCTION == 0x800333E4
// 0x800333E4
s32 func_800566D4(s32);
extern s32 D_8008EDB4[];
s32 D_8001DD50 = 0;

void func_800333E4(s32 arg0) {
    s16 x, y, z;
    s32 n;
    s32 v;
    Unk147 *p;
    char *base = (char *)arg0 + 0xC;
    x = func_800566D4(D_8001DD50) >> 7;
    y = func_800566D4(D_8001DD50 + 0x555) >> 7;
    z = func_800566D4(D_8001DD50 + 0xAAA) >> 7;
    D_8001DD50 += 0x155;
    for (n = 0; n < 3; n++) {
        v = D_8008EDB4[n] * 0x1C;
        p = *(char **)((char *)base + v);
        if (n == 0) {
            p = (char *)((s32)((char *)p) - 0x10);
        }
        p->unk23A = x - 2;
        p->boxMinX = x - 2;
        p->unk242 = x + 0x12;
        p->unk1E2 = x + 0x12;
        p->unk24A = x + 0x4C;
        p->unk252 = x + 0x4C;
        p->unk1EA = x + 0x4C;
        p->unk1F2 = x + 0x4C;
        p->unk21A = y - 2;
        p->unk27A = y - 2;
        p->unk222 = y + 0x12;
        p->unk282 = y + 0x12;
        p->unk22A = y + 0x4C;
        p->unk28A = y + 0x4C;
        p->unk232 = y + 0x4C;
        p->unk292 = y + 0x4C;
        p->boxMinZ = z - 2;
        p->unk25A = z - 2;
        p->unk202 = z + 0x12;
        p->unk262 = z + 0x12;
        p->unk20A = z + 0x4C;
        p->unk26A = z + 0x4C;
        p->unk212 = z + 0x4C;
        p->unk272 = z + 0x4C;
    }
}
#endif

#if N2O_FUNCTION == 0x80033518
// 0x80033518
extern void *func_8002D4F0(s32, s32);

void func_80033518(s32 arg0, void *arg1) {
    Unk148 *v1;

    v1 = (char *)func_8002D4F0(arg0 + 0x292C, 0x62);
    if (v1 != 0) {
        v1->unk4 = 0x6F;
        v1->unkC = 0;
        v1->unk6 = 0x10;
        v1->unkA = 0;
        v1->unk14 = *(s32 *)((char *)arg1 + 0x14);
        v1->unk18 = *(u16 *)((char *)arg1 + 0x18);
    }
}
#endif

#if N2O_FUNCTION == 0x80033580
// 0x80033580
s32 D_8001FF38;
void func_80033580(u8 *a0)
{
    u16 i;
    u32 v;
    s32 nv;
    D_8001FF38 += 0x40;
    v = ((u32 *)D_80085D9C)[D_8001FF38 & 0xFFF] >> 7;
    nv = -v;
    for (i = 0x73; i < 0x7B; i++) {
        (a0 + (i << 3))[0x4FED] = v;
        (a0 + ((i + 8) << 3))[0x4FED] = nv;
        (a0 + ((i + 16) << 3))[0x4FED] = nv;
        (a0 + ((i + 24) << 3))[0x4FED] = v;
    }
}
#endif

#if N2O_FUNCTION == 0x80033608
// 0x80033608
s32 func_80033144(void *, s32);
s32 func_80033258(void *, s32);
s32 func_80033580(void *);
extern s32 D_8001DD4C;
void func_80033608(void *arg0) {
    u16 tmp1;
    int val2;
    int val3;
    val2 = (int)(*((u16 *)(((s8 *)arg0) + 0x278)));
    D_8001DD4C = 0;
    switch (val2) {
    case 1:
        func_80033258(arg0, 0);
        return;

    case 5:
        func_80033580(arg0);

    case 2:
        val3 = 0xE;
        func_80033144(arg0, val3);
        return;
    }
}
#endif

#if N2O_FUNCTION == 0x80034D54
// 0x80034D54
extern u32 D_8007EC1C[];
void func_80034D54(s32 *arg0,u32 arg1){
s32 i; u32 *p; s32 *b;
if(arg0){
b=arg0+3;
if(arg1<(u32)arg0[2]){
b=(s32*)((u8*)b+arg1*28); arg0=*(s32**)b;
p=D_8007EC1C; i=0;
do {
Unk242 *q;
s32 y,x;
arg1=*(u8*)p;
q=(Unk242*)((u8*)arg0+arg1*8);
y=q->y; x=q->x;
arg1=arg1|((y&4095)<<8)|(x<<20);
*p++=arg1;
i++;
}while(i<64);
}}}
#endif

#if N2O_FUNCTION == 0x80034DD4
// 0x80034DD4
typedef struct { u8 pad0[2]; s16 x; s16 y; s8 u; s8 v; } Unk033;
extern s16 D_8008EE08[];
s16 D_8001DB9C;

void func_80034DD4(u8 *arg0, s32 arg1, u8 *arg2) {
    s32 t2 = -0x24;
    u32 t0 = 0;
    s32 i = 0;
    s32 k = -0x6D;
    s16 *a3 = D_8008EE08;
    u8 *base;
    s32 a1;
    arg0 += arg1 * 0x1C;
    base = *(u8 **)arg0;
    a1 = D_8001DB9C;
    do {
        Unk033 *e = (Unk033 *)(base + *arg2 * 8);
        s32 x = e->x;
        s32 y = e->y;
        e->u = x - t2;
        e->v = y - a1;
        if (i & 1) {
            t0++;
            a3 += 1;
            if (t0 >= 6) {
                a3 -= 6;
                t0 -= 6;
            }
            t2 ^= k;
            a1 = *a3;
        }
        i++;
        arg2++;
    } while (i < 0x18);
}
#endif

#if N2O_FUNCTION == 0x80034E70
// 0x80034E70
extern s16 D_8008EE7C[];
extern s16 D_8001DC10;
void func_80034E70(void *arg0, s32 arg1, u8 *arg2) {
    s32 t1 = -0x38;
    s32 t0 = 0;
    s16 *t5 = D_8008EE7C;
    s32 a3 = 0;
    s32 t4 = 3;
    s32 t3 = -0x68;
    u8 *base = (u8 *)arg0 + arg1 * 28;
    u8 *t2 = *(u8 **)(base);
    s32 a1 = D_8001DC10;
    s32 v0, v1, a0;
    u8 *v;
    do {
        v = t2 + *arg2 * 8;
        v1 = *(s16 *)(v + 2);
        a0 = *(s16 *)(v + 4);
        v1 -= t1;
        a0 -= a1;
        v[6] = v1;
        v[7] = a0;
        if ((a3 & 3) == t4) {
            t0++;
            t1 ^= t3;
            a1 = t5[t0 & 7];
        }
        a3++;
        arg2++;
    } while (a3 < 0x40);
}
#endif

#if N2O_FUNCTION == 0x80034F08
// 0x80034F08
typedef struct { u8 pad0[2]; s16 x,y; u8 u,v; } Unk033;
void func_80034F08(u8 *arg0,s32 arg1,u8 *arg2) {
s32 i,j,k,c; s16 *t0;
arg0+=arg1*28;arg0=*(u8 **)arg0;
i=0;
for(;;) { if(i>=2)return; t0=D_8008EE6C;
for(j=0;j<4;j++){ s32 t1; Unk033 *e; s32 x,y; c=-44;t1=*t0;
for(k=0;k<2;k++){e=(Unk033 *)(arg0+*arg2++*8); x=e->x;y=e->y;x-=c;y-=t1;e->u=x;e->v=y;}
t0++;e=(Unk033 *)(arg0+*arg2++*8);t1=*t0;x=e->x;c=80;x-=c;y=e->y;y-=t1;e->u=x;e->v=y;t0++;
}i++;}}
#endif

#if N2O_FUNCTION == 0x80034FC4
// 0x80034FC4
extern u8 D_8008EDC0[];
extern u8 D_8008EDD8[];
extern u8 D_8008EDF0[];
extern u8 D_8008EE14[];
extern u8 D_8008EE2C[];

extern void func_80034DD4();
extern void func_80034E70();
extern void func_80034F08();

void func_80034FC4(s32 *arg0) {
    u8 *s0 = (u8 *)(*arg0 + 0xC);

    func_80034DD4(s0, 0x46, D_8008EDC0);
    func_80034DD4(s0, 0x75, D_8008EDD8);
    func_80034DD4(s0, 0x55, D_8008EDF0);
    func_80034F08(s0, 0x4A, D_8008EE14);
    func_80034E70(s0, 0x4B, D_8008EE2C);
}
#endif

#if N2O_FUNCTION == 0x80035050
// 0x80035050
extern u8 D_8008EDC0[];
extern u8 D_8008EDD8[];
extern u8 D_8008EDF0[];
extern s32 D_8008EE8C[];
void func_80035050(s32 *arg0, u16 *arg1) {
u8 *tab, *e; s8 *p;
s32 val,d,y,t1,sv,off,c1,c2; s32 *q; s32 i,j,k;
val=arg1[6]; t1=arg0[0x2C0/4];
if(val==0x46) tab=D_8008EDC0;
else if(val==0x75) tab=D_8008EDD8;
else {val=0x55;tab=D_8008EDF0;}
off=val*7;
off=(s32)((u8 *)arg0[0]+(off<<2));
e=*(u8 **)((char *)off+0xC);
if(*(s16 *)&e[6]!=t1) {
*(s16 *)&e[6]=t1;t1<<=5;
for(i=0;i<2;i++){
q=D_8008EE8C;
for(j=0;j<3;j++){
val=((s32 *)D_80085D9C)[t1&0xFFF];
sv=(s16)val;d=sv/96;val=val>>22;
if(val>0) val=0;
val-=0x24;y=*q++;y-=d;
for(k=0;k<4;k++){
p=(s8 *)e+(*tab++<<3);
c1=p[6];c2=p[7];
*(s16 *)&p[2]=c1+val;*(s16 *)&p[4]=c2+y;
if(k==1){val+=0x73;y-=d;}
}
t1+=0x555;
}t1+=0x800;
}
}
}
#endif

#if N2O_FUNCTION == 0x800351B8
// 0x800351B8
/* v5: raw table value assigned directly into a1 (load lands in $a1), then
   x = (a1<<16)>>22 (sll first), then a1 >>= 22. */
extern u8 D_8008EE14[];
extern s32 D_8008EE98[];
void update_phase_sprite_triplets(void *arg)
{
    s32 *t7;
    s32 *t2;
    u8 *t3;
    signed char *base, *ent;
    s32 t0, t1, t4, a1, a2, a3, x, h, r1, r2;

    base = *(signed char **)((char *)(*(s32 **)arg) + 0x824);
    t0 = *(s32 *)((char *)arg + 0x2C0);
    h = *(s16 *)(base + 6);
    t3 = D_8008EE14;
    if (h == t0)
        return;
    *(s16 *)(base + 6) = (s16)t0;
    t0 = -t0;
    t0 <<= 5;
    t4 = 0;
    t7 = (s32 *)D_80085D9C;
    while (t4 < 2) {
        t2 = D_8008EE98;
        t1 = 0;
        while (t1 < 4) {
            a1 = t7[t0 & 0xFFF];
            x = (a1 << 16) >> 22;
            a1 = a1 >> 22;
            if (a1 > 0)
                a1 = 0;
            a1 += -0x2C;
            a2 = *t2++;
            a3 = 0;
            a2 -= x;
            while (a3 < 3) {
                ent = base + (*t3++ << 3);
                r1 = ent[6] + a1;
                r2 = ent[7] + a2;
                *(s16 *)(ent + 2) = r1;
                *(s16 *)(ent + 4) = r2;
                if (a3 == 1) {
                    a1 = a1 * 2;
                    a1 += 0xA8;
                    a2 = a2 * 2;
                }
                a3++;
            }
            t0 += 0x555;
            t1++;
        }
        t0 += 0x2AA;
        t4++;
    }
}
#endif

#if N2O_FUNCTION == 0x800352B0
// 0x800352B0
extern u8 D_8008EE2C[];
extern s32 D_8008EEA8[];
void func_800352B0(void *obj) {
    s32 *tab;
    s32 *vals;
    u8 *src;
    signed char *base, *ent;
    s32 idx, row, group, ofs_y, ofs_x, step, lo10, prev, new_x, new_y;

    base = ((signed char **)(*(s32 **)obj))[0x210];
    idx = ((s32 *)obj)[0xB0];
    prev = ((Unk212 *)base)->h6;
    src = D_8008EE2C;
    if (prev == idx) {
        return;
    }
    ((Unk212 *)base)->h6 = (s16)idx;
    idx <<= 4;
    group = 0;
    tab = (s32 *)D_80085D9C;
    while (group < 2) {
        vals = D_8008EEA8;
        row = 0;
        while (row < 4) {
            ofs_y = tab[idx & 0xFFF];
            lo10 = (ofs_y << 16) >> 22;
            ofs_y = ofs_y >> 22;
            if (ofs_y > 0) {
                ofs_y = 0;
            }
            ofs_y -= 0x38;
            ofs_x = *vals++;
            step = 0;
            ofs_x -= lo10;
            while (step < 8) {
                ent = base + (*src++ << 3);
                new_x = ent[6] + ofs_y;
                new_y = ent[7] + ofs_x;
                ((Unk242 *)ent)->x = new_x;
                ((Unk242 *)ent)->y = new_y;
                if (step == 3) {
                    ofs_y = ofs_y * 2;
                    ofs_y += 0xC0;
                    ofs_x = ofs_x * 2;
                }
                step++;
            }
            idx += 0x555;
            row++;
        }
        idx += 0x2AA;
        group++;
    }
}
#endif

#if N2O_FUNCTION == 0x800353A4
// 0x800353A4
s32 func_8004D9D0(void *, s32, void *, void *);

struct Unk_800353A4 {
    char pad_00[5]; /* off 0x0 */
    u8 unk5;        /* off 0x5 */
    char pad_06[8]; /* off 0x6 */
    u8 unkE;        /* off 0xE */
    char pad_0F[5]; /* off 0xF */
    s32 unk14;      /* off 0x14 */
    u16 unk18;      /* off 0x18 */
};

struct Unk_800353A4_3 {
    char pad_00[4]; /* off 0x0 */
    u8 unk4;        /* off 0x4 */
    char pad_05[1]; /* off 0x5 */
    u16 unk6;       /* off 0x6 */
    u16 unk8;       /* off 0x8 */
    char pad_0A[2]; /* off 0xA */
    s16 unkC;       /* off 0xC */
    char pad_0E[5]; /* off 0xE */
    u8 unk13;       /* off 0x13 */
    s32 unk14;      /* off 0x14 */
    u16 unk18;      /* off 0x18 */
    char pad_1A[6]; /* off 0x1A */
};

struct Unk_800353A4_2 {
    char pad_00[0x194];                /* off 0x0 */
    u16 unk194;                        /* off 0x194 */
    char pad_196[0x239C];              /* off 0x196 */
    u16 unk2532;                       /* off 0x2532 */
    char pad_2534[0x10];               /* off 0x2534 */
    u16 unk2544;                       /* off 0x2544 */
    char pad_2546[0xC];                /* off 0x2546 */
    u16 unk2552;                       /* off 0x2552 */
    char pad_2554[0x10];               /* off 0x2554 */
    u16 unk2564;                       /* off 0x2564 */
    char pad_2566[0x286];              /* off 0x2566 */
    struct Unk_800353A4_3 unk27EC[10]; /* off 0x27EC */
};

void func_800353A4(struct Unk_800353A4 *self, struct Unk_800353A4_2 *arg1, s32 arg2) {
    s16 *ptr2;
    s16 *ptr3;
    u32 count;
    u16 value;
    struct Unk_800353A4_3 *ptr1;
    struct Unk_800353A4_3 *ptr;

    value = self->unk18;
    if (self->unkE == 0) {
        /* The first test adjusts the value used by the second. */
        if (!(arg1->unk2532 & 0x10) ||
            ((value = ((value - arg1->unk2544) + 0x100) & 0xFFF), ptr = arg1->unk27EC, !(value < 0x200U))) {
            if ((arg1->unk2552 & 0x10) && (u32)((value - arg1->unk2564 + 0x400) & 0xFFF) < 0x800U) {
                goto default_slot;
            }
        } else {
            goto search_slot;
        }
    } else {
    default_slot:
        ptr = arg1->unk27EC;

    search_slot:
        count = 0;
        arg1->unk194 = (u16)((arg1->unk194 * 0x5E5) + 0x29);

    find_slot:
        if (ptr->unk6 & 0x10) {
            count += 1;
            ptr++;
            if (count >= 10) {
                ptr = NULL;
            } else {
                goto find_slot;
            }
        }

        if (ptr != NULL) {
            ptr->unk13 = 3;
            ptr->unk18 = self->unk18;
            ptr1 = ptr;
            ptr->unk14 = self->unk14;
            ptr2 = &ptr1->unkC;
            ptr->unk6 = 0x812;
            ptr1->unk8 = 0x50;
            if (arg2 == 0) {
                ptr1->unk4 = 5;
                ptr1->unkC = 0xA;
                self->unk5 = 0x14;
            } else {
                ptr3 = ptr2;
                ptr1->unk4 = 5;
                *ptr3 = 0xA;
            }
            func_8004D9D0(arg1, 5, self, ptr1);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x800354F8
// 0x800354F8
extern void func_80027C84(void *, u32, u32);
extern void func_8003C4D0(void *, u32, u32, u32);
extern void func_8004C3DC(u32);

void func_800354F8(u8 *arg0, Unk149 *arg1, s32 arg2) {
    u8 *tmp1;
    u8 tmp2;
    u32 tmp3;

    arg1->unk6 = 0x10;
    arg1->unk4 = 0x61;
    arg1->unkA = 0x20;
    tmp1 = arg0 + ((arg2 & 1) * 0x18);
    arg1->unkC = 0;
    tmp2 = tmp1[0x1F6];
    if (tmp2 < 0xD) {
        if (*(s32 *)(arg0 + 0x28C) == 0) {
            tmp1[0x1F6] = tmp2 + 1;
        }
        tmp3 = arg2 & 0xFF;
        func_80027C84(arg0, tmp3, 0x3E8);
        func_8003C4D0(arg0, 0x3E8, tmp3, 1);
    }
    func_8004C3DC(0x37);
}
#endif

#if N2O_FUNCTION == 0x800355AC
// 0x800355AC
void func_800355AC(u8 *arg0, u8 *arg1, s32 arg2) {
    Unk150 *tmp1;

    tmp1 = arg0 + (((u16)arg2 << 5) + 0x37AC);
    tmp1->unk14 = *(s32 *)(arg1 + 0x14);
    tmp1->unk18 = *(u16 *)(arg1 + 0x18);
    ((u8 *)tmp1)[4] = 0x36;
    tmp1->unkC = 6;
    tmp1->unk6 = 0x212;
    tmp1->unk8 = 0x10;
}
#endif

#if N2O_FUNCTION == 0x8003573C
// 0x8003573C
void func_8003573C(Unk151 *arg0) {
    u8 *a1, *a2, *p;
    u32 r, g;
    s32 t, t2; u32 i;

    t = arg0->unk1B4;
    t = t - 1;
    if (t < 0) {
        t = (arg0->unk330 << 3) + 0x18;
    }
    arg0->unk1B4 = t;
    if (t < 0x18) {
        t2 = (t << 7) + 0x15B4;
        p = ((u8 *)arg0) + t2;
        a2 = p + 2;
        if (arg0->unk74 >= 0xF) {
            a2 = p;
        }
        i = 0;
        a1 = a2 + 0x80;
        do {
            r = *a2;
            g = *a1;
            r += 0x64;
            g += 0x32;
            if (r >= 0x100) {
                r = 0xFF;
            }
            *a2 = r;
            if (g >= 0x100) {
                g = 0xFF;
            }
            *a1 = g;
            a1 += 8;
            i += 1;
            a2 += 8;
        } while (i < 0x10);
    }
}
#endif

#if N2O_FUNCTION == 0x800357E4
// 0x800357E4
struct Unk_800357E4 {
    u8 unk00;  /* off 0x0 */
    u8 unk01;  /* off 0x1 */
    s16 unk02; /* off 0x2 */
};
void func_800357E4(u8 *arg0, s32 arg1, s32 arg2) {
    struct Unk_800357E4 *p = (struct Unk_800357E4 *)(arg0 + 0x250A);
    s16 max;
    struct Unk_800357E4 *best;
    s32 i;

    best = 0;
    max = 0;
    for (i = 0; i < 8; i++) {
        if (p->unk00 == 0) {
            p->unk00 = arg2;
            p->unk01 = arg1;
            p->unk02 = 1;
            return;
        }
        if ((short)max < p->unk02) {
            max = p->unk02;
            best = p;
        }
        p++;
    }
    if (best != 0) {
        best->unk00 = arg2;
        best->unk01 = arg1;
        best->unk02 = 1;
    }
}
#endif

#if N2O_FUNCTION == 0x80035870
// 0x80035870
void add_fading_rgb_column(s32 base,s32 col,s32 row,u32 color) {
u32 b,g,r, db,dg,dr,px,v,out; u8 i;
row >>=9;
b=(color<<4)&0xff0; g=(color>>4)&0xff0; r=(color>>12)&0xff0;
dr=r>>4; dg=g>>4; db=b>>4; i=0;
base += row<<7; base += (col&15)<<3;
loop:
if(row>=0) {
if(row<25) {
px=*(u32*)base;
out=px&0xff000000;
v=((u16)r>>4)+(px&255);
if(v>=256) v=255;
v|=out; out=v;
v=((px>>8)&255)+((u16)g>>4);
if(v>=256) v=255;
out|=v<<8;
v=((px>>16)&255)+((u16)b>>4);
if(v>=256) v=255;
out|=v<<16;
*(u32*)base=out;
}
r-=dr; g-=dg; b-=db; base-=128; i++; row--;
if(i<15) goto loop;
}
}
#endif

#if N2O_FUNCTION == 0x80035978
// 0x80035978
extern void add_fading_rgb_column(u8 *, s32, s32, s32);

void func_80035978(u8 *a, s32 flags) {
    u8 *b = a + 0x1534;
    u8 *t = a + 0x250A;
    s32 m = flags & 0x30;
    u8 i;
    u16 *pos;
    flags &= 1;
    i = 0;
    pos = (u16 *)(a + 0x250C);

    for (;;) {
        u8 type;
        if (i >= 8) break;
        type = *t;
        if (type) {
            s32 fl = *((u8 *)pos - 1);
            s16 p = *pos;
            if (!(m & fl)) {
                s32 c;
                switch (type) {
                case 13: case 14: c = 0x9B5528; break;
                case 60: c = 0x9B9B9B; break;
                case 10: c = 0x9B1414; break;
                case 9: c = 0x787800; break;
                case 11: c = 0x149B14; break;
                case 12: c = 0x50A000; break;
                case 15: case 55: c = 0x640A00; break;
                case 26: c = 0xFFFFFF; break;
                case 16: c = 0x9B7300; break;
                case 17: c = 0x2B2B9B; break;
                case 22: c = 0x502814; break;
                case 20: c = 0x8A0000; break;
                case 25: c = 0xA8C0A; break;
                case 19: c = 0x690000; break;
                case 27: case 28: c = 0x7C380C; break;
                case 43: c = 0x644646; break;
                case 23: c = 0xB40000; break;
                case 44: case 45: c = 0x466446; break;
                default: goto skip;
                }
                add_fading_rgb_column(b, fl & 0xF, p, c);
            }
skip:
            if (!flags) {
                p += 0x200;
                if (p > 0x5000) *t = 0;
                *pos = p;
            }
        }
        pos += 2;
        t += 4;
        i++;
    }
}
#endif

#if N2O_FUNCTION == 0x80035B50
// 0x80035B50
void func_80035B50(u8 *arg0, s32 unused, s32 arg2, s32 arg3) {
    u8 *p0;
    u8 *p1;
    u8 *p2;
    u32 v1;
    u32 a1;
    u32 t0;
    u32 t1;
    u8 t3;

    arg3 &= 0xF;
    arg0 = arg0 + ((arg2 << 7) + 0x15B4);
    p0 = arg0 + (arg3 << 3);
    v1 = p0[1];
    v1 += 0x80;
    if (v1 >= 0x100) {
        v1 = 0xFF;
    }
    p0[1] = v1;
    t0 = 0x67;
    v1 = arg3 - 1;
    t3 = 0;
    do {
        arg3 += 1;
        arg3 &= 0xF;
        t1 = v1 & 0xF;
        p1 = arg0 + (t1 << 3);
        p2 = arg0 + (arg3 << 3);
        v1 = p1[1];
        a1 = p2[1];
        v1 += t0;
        a1 += t0;
        if (v1 >= 0x100) {
            v1 = 0xFF;
        }
        p1[1] = v1;
        v1 = t1 - 1;
        t0 -= 0xC;
        if (a1 >= 0x100) {
            a1 = 0xFF;
        }
        t3++;
        p2[1] = a1;
    } while (t3 < 6);
}
#endif

#if N2O_FUNCTION == 0x80035C00
// 0x80035C00
u8 *D_8001FF40;
extern u8 D_80091F40[];
void play_positional_sound(u8 *, s32, u8 *, s32);
void func_8003855C(u8 *, u8 *, s32, s32);

/* A 4-byte cell word, viewed as a whole word or as bytes. */
union Unk_80035C00_word {
    u32 unk00;      /* off 0x0 */
    u8 unkF002[4]; /* off 0x0 */
};

/* One 8-byte cell of a 0x80-byte row. */
struct Unk_80035C00_cell {
    union Unk_80035C00_word unk00; /* off 0x0 */
    char pad_04[4];                /* off 0x4 */
};

/* One 0x80-byte row (16 cells). */
struct Unk_80035C00_row {
    struct Unk_80035C00_cell unk00[16]; /* off 0x0 */
};

/* Base block: the wrap value at +0x1C8, the row array at +0x1534, the table at +0x23B4. */
struct Unk_80035C00_3 {
    char pad_0000[0x1C8];                /* off 0x0 */
    s32 unk1C8;                          /* off 0x1C8 */
    char pad_01CC[0x1534 - 0x1CC];       /* off 0x1CC */
    struct Unk_80035C00_row unk1534[29]; /* off 0x1534 */
    /* table indexed by row; its length is not known, only element 0 is declared */
    u32 unk23B4[1]; /* off 0x23B4 */
};

struct Unk_80035C00 {
    char pad_00[5]; /* off 0x0 */
    u8 unk5;        /* off 0x5 */
    char pad_06[4]; /* off 0x6 */
    s16 unkA;       /* off 0xA */
    char pad_0C[8]; /* off 0xC */
    s32 unk14;      /* off 0x14 */
    u16 unk18;      /* off 0x18 */
};

struct Unk_80035C00_2 {
    u32 next;       /* off 0x0 */
    u8 unk04;       /* off 0x4 */
    u8 pad_05;      /* off 0x5 */
    u16 unk6;       /* off 0x6 */
    u16 unk8;       /* off 0x8 */
    u16 unkA;       /* off 0xA */
    u16 unkC;       /* off 0xC */
    char pad_0E[6]; /* off 0xE */
    s32 unk14;      /* off 0x14 */
    u16 unk18;      /* off 0x18 */
    char pad_1A[6]; /* off 0x1A */
};

void func_80035C00(struct Unk_80035C00_3 *base, struct Unk_80035C00 *obj, s32 row, s32 col) {
    struct Unk_80035C00_2 *pkt;
    u32 len;
    s32 n;
    s32 r;
    struct Unk_80035C00_row *rowp;
    s32 pos;
    u32 wrap;
    u32 i;
    u32 w;
    u8 *end;

    pkt = (struct Unk_80035C00_2 *)D_8001FF40;
    n = obj->unkA;
    if (row < 0) {
        return;
    }
    if ((u32)(row - 6) >= 15) {
        obj->unk5 &= 0xFC;
    } else {
        obj->unk5 |= 1;
    }
    if ((u32)row >= 3) {
        obj->unk5 &= 0x3F;
    } else if (!(obj->unk5 & 0x40)) {
        obj->unk5 |= 0xC0;
        play_positional_sound((u8 *)base, 0x27, (u8 *)obj, 2);
    }
    len = n;
    end = D_80091F40;
    n = len >> 4;
    r = row - 2;
    w = 0x9C;
    rowp = &base->unk1534[r];
    pos = obj->unk14;
    pos -= len << 3;
    wrap = base->unk1C8;
    for (i = 0;; i++) {
        u32 *ot;
        struct Unk_80035C00_cell *cell_c;
        u32 v;
        u32 idx;

        if (i >= 0x18) {
            break;
        }
        if (n == 0) {
            break;
        }
        if ((u8 *)pkt >= end) {
            break;
        }
        n--;
        r--;
        rowp -= 1;
        if (r < 0) {
            break;
        }
        pos -= 0x200;
        if (pos < 0) {
            pos += wrap;
        } else if ((u32)pos >= wrap) {
            pos -= wrap;
        }
        ot = &base->unk23B4[r];
        pkt->next = *ot;
        *ot = (u32)pkt;
        pkt->unk14 = pos;
        pkt->unk18 = obj->unk18;
        pkt->unk04 = 0x1E;
        pkt->unkC = 0;
        pkt->unk8 = len;
        if (w < len) {
            pkt->unkA = w;
        } else {
            pkt->unkA = len;
        }
        pkt->unk6 = 0x10;
        if (len >= 0xD) {
            len -= 0xC;
        }
        v = len >> 3;
        v &= 3;
        if (v == 3) {
            v = 1;
        }
        idx = col + v - 2;
        idx &= 0xF;
        {
            struct Unk_80035C00_cell *cell_a = &rowp->unk00[idx];
            v = cell_a->unk00.unkF002[2];
            v += 0x32;
            if (v >= 0x100) {
                v = 0xFF;
            }
            cell_a->unk00.unkF002[2] = v;
        }
        idx++;
        idx &= 0xF;
        {
            struct Unk_80035C00_cell *cell_b = &rowp->unk00[idx];
            v = cell_b->unk00.unk00;
            v &= 0xFF000000;
            v += 0xFF8080;
            cell_b->unk00.unk00 = v;
        }
        idx++;
        idx &= 0xF;
        cell_c = &rowp->unk00[idx];
        v = cell_c->unk00.unkF002[2];
        v += 0x32;
        if (v >= 0x100) {
            v = 0xFF;
        }
        cell_c->unk00.unkF002[2] = v;
        w += 0x18;
        pkt += 1;
    }
    D_8001FF40 = (u8 *)pkt;
    func_8003855C((u8 *)base, (u8 *)obj, row, col);
}
#endif

#if N2O_FUNCTION == 0x80035EA0
// 0x80035EA0
u8 *D_8001FF40;
extern u8 D_80091F40[];
void func_80035EA0(s32 a0, Unk154 *p, s32 n) {
    u8 *ptr;
    u8 *ptr2;
    u8 *cur = D_8001FF40;
    long val;
    u8 *ptr3;
    u32 val2;
    u8 *link = ((u8 *)p);
    s32 w;
    int val3;
    int val4;
    u8 *ptr4;
    u32 val5;
    s32 i;
    s32 val6;
    u32 tex;
    u32 mask;
    u16 v;
    u32 val7;
    u32 *ptr5;
    if ((n - 2) < 0) {
        return;
        val4 = 0;
        do {
        } while (val4);
    }
    w = p->unkA;
    ptr = link;
    val5 = (u32)w;
    tex = p->unk14;
    val = (int)0x101;
    val2 = (val7 = (u32)D_80091F40);
    ptr5 = (u32 *)ptr;
    n = *ptr5;
    val6 = n;
    if (val5 <= (0x80 - 1)) {
        return;
    }
    if (!(val5 < val)) {
        w = 0;
    } else {
        val = 0x100;
        val3 = val;
        w = val3 - ((unsigned long long)w);
    }
    v = p->unk18;
    mask = ((u8 *)p)[5];
    for (i = 0; i < 8; i++) {
        if (!(mask & 1)) {
            val3 = val7 < ((u32)cur);
            if (val3) {
                if (val3) {
                    break;
                } else {
                    break;
                }
            }
            *((u32 *)link) = (u32)cur;
            link = cur;
            p = cur + 0xC;
            *((u32 *)(cur + 0x14)) = tex;
            ptr4 = cur + 6;
            *((u16 *)(cur + 0x18)) = v;
            *((s16 *)ptr4) = 0x10;
            *((s16 *)((u8 *)p)) = 0;
            *((s16 *)(cur + 8)) = i;
            ptr2 = cur + 0xA;
            cur[4] = 0x6A;
            ptr3 = ptr2;
            *((s16 *)ptr3) = w;
            cur += 0x20;
        }
        mask >>= 1;
        v += 0x200;
    }

    *((u32 *)link) = val6;
    D_8001FF40 = cur;
}
#endif

#if N2O_FUNCTION == 0x80035F64
// 0x80035F64
typedef struct Unk223 {
    struct Unk223 *next;
    u8 unk4;
    u8 pad5;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    u8 padE[6];
    s32 unk14;
    u16 unk18;
    u8 pad1A[6];
} Unk223;
typedef struct {
    u8 pad0[0x1B8];
    s32 unk1B8;
    u8 pad1BC[0xC];
    s32 unk1C8;
    u8 pad1CC[0xD4];
    s32 unk2A0;
    u8 pad2A4[0x15C];
    s32 unk400;
    u8 pad404[0x1130];
    u8 unk1534[1][0x80];
    u8 pad15B4[0xE00];
    Unk223 *unk23B4[1];
} Unk202;
typedef struct {
    u8 pad0[0x8];
    u16 unk8;
    u8 padA[0xA];
    s32 unk14;
    u16 unk18;
} Unk246;
extern Unk223 *D_8001FF40;
extern Unk223 D_80091F40[];
/* FAKE: permuter temps (new_var) steer register allocation; no-op expressions steer instruction selection/scheduling; volatile locals force loads/stores; register keyword steers allocation */
void emit_trail_packets_and_brighten_segments(Unk202 *arg0, Unk246 *arg1, s32 arg2, s32 arg3) {
    s32 val2;
    Unk246 *ptr;
    int val3;
    unsigned int t8 = 0xF0;
    u32 t7 = 0;
    int val4;
    Unk223 *t1 = D_8001FF40;
    Unk223 *s1 = D_80091F40;
    int val5;
    s32 t5 = ((s16)arg1->unk8) >> 2;
    Unk223 *ptr2;
    s32 t2 = arg1->unk14;
    s32 t0;
    s32 v1;
    arg2 -= 2;
    if (0xB <= t5) {
        if (arg0) {
            t5 = 0xA;
        } else {
            t5 = 0xA;
        }
    }
    val3 = 0x100;
    if (0 >= arg2) {
        return;
    }
    t0 = t2 - val3;

    if (0 > t0) {
        t0 += arg0->unk1C8;
    }
    if (arg0->unk400 == 2) {
        v1 = t0 - arg0->unk2A0;
    } else {
        v1 = t0;
        v1 = v1 - arg0->unk1B8;
    }
    if (v1 < 0) {
        v1 += arg0->unk1C8;
    }
    v1 += 0x200;
    val2 = 9;

    v1 >>= val2;
    arg3 <<= 3;
    t1->next = arg0->unk23B4[v1];
    arg0->unk23B4[v1] = t1;
    t1->unk14 = t0;
    {
        u16 tex = arg1->unk18;
        t1->unk6 = 0x10;
        t1->unkC = 0;
        t1->unk18 = tex;
    }
    t1->unk8 = arg1->unk8;
    t1->unk4 = 0x51;
    (ptr2 = t1)->unkA = t7;
    t1 += 1;
    while (1) {
        u8 *p = &arg0->unk1534[arg2][arg3];
        s32 val = p[1];
        t5--;
        val += t8;
        t2 -= 0x200;
        if (0x100 <= val) {
            val = 0xFF;
        }
        p[1] = val;
        if (s1 < t1) {
            break;
        }
        if (0 >= arg2) {
            break;
        }
        if (t5 <= 0) {
            break;
        }
        arg2 -= 1;
        if (0 > t2) {
            t2 += arg0->unk1C8;
        }
        t1->next = arg0->unk23B4[arg2];
        val5 = arg2;
        arg0->unk23B4[val5] = t1;
        t1->unk14 = t2;
        {
            u16 tex = arg1->unk18;
            t1->unk6 = 0x10;
            t1->unk18 = tex;
        }
        val4 = 0;
        t1->unkC = val4;
        ptr = arg1;
        t1->unk8 = ptr->unk8;
        t1->unk4 = 0x51;
        t1->unkA = t7;
        t1++;
        t8 -= 0x15;
        t7++;
    }

    D_8001FF40 = t1;
}
#endif

#if N2O_FUNCTION == 0x80036204
// 0x80036204
extern u8 *D_8008F2A4[];
register u32 volatile index_reg __asm__("$3");
register u8 * volatile colors __asm__("$11");
void func_80036204(s32 arg0, void *arg1, s32 arg2, int arg3) {
 register u8 *p __asm__("$12");
 register u32 n __asm__("$14");
 register u16 i __asm__("$13");
 register u32 v __asm__("$3");
 register s32 a __asm__("$5");
 register u32 t __asm__("$9");
 register u8 *base __asm__("$10");
 register u8 *e __asm__("$8");
 register u32 tmp __asm__("$2");
 register s32 sum __asm__("$8");
 tmp=*(u16 *)((u8 *)arg1+8); tmp<<=16; a=(s32)tmp>>21;
 index_reg=(u16)a;
 tmp=index_reg<8; if(tmp) {
 p=D_8008F2A4[index_reg]; i=0; p++; n=*p; p++;
 if(n) { colors=p+4; do {
 v=p[0]; { sum=arg2+v; a=sum; tmp=v<101; if(!tmp) a=sum-256; }
 v=(u16)a;
 if(v<24) {
 t=colors[-3]; a=colors[-2];
 tmp=t+arg3; t=tmp&15; tmp=v<<7; tmp+=0x1534; base=(u8 *)arg0+tmp;
 if(a) { tmp=t<<3; e=base+tmp; v=e[0]; v+=a; if(v>=256)v=255; e[0]=v; }
 a=colors[-1];
 if(a) { tmp=t<<3; e=base+tmp; v=e[1]; v+=a; if(v>=256)v=255; e[1]=v; }
 a=colors[0];
 if(a) { tmp=t<<3; e=base+tmp; v=e[2]; v+=a; if(v>=256)v=255; e[2]=v; }
 }
 colors+=5; i++; p+=5;
 }while(i<n); }
 }
}
#endif

#if N2O_FUNCTION == 0x80036348
// 0x80036348
struct Unk_80036348 {
    char pad_00[0x8]; /* off 0x0 */
    s16 unk08;        /* off 0x8 */
};
extern u8 *D_8008F2A4[];
void apply_ring_packet_byte1_deltas(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u16 idx;
    u8 *p;
    s16 aux1;
    u8 aux2;
    u16 n;
    u16 i;
    u8 v;
    s32 aux3;
    u16 row;
    u8 *aux4;
    int aux5;
    u32 t;
    u32 amt;
    u8 *ptr;
    u32 val;
    u8 *aux6;
    aux1 = ((struct Unk_80036348 *)arg1)->unk08;
    row = aux1 >> 5;
    idx = (u16)row;
    if (idx < 8) {
        p = D_8008F2A4[idx];
        i = 0;
        p++;
        n = *(p++);
        if (n != 0) {
            do {
                aux3 = arg2;
                aux4 = p + 2;
                t = (v = p[0]);
                aux3 = aux3 + v;
                row = aux3;
                if (t >= 0x65) {
                    row = 0x100;
                    row = aux3 - row;
                }
                if (row < 0x18) {
                    aux6 = arg0;
                    t = aux4[-1];
                    t = (t + arg3) & 0xF;
                    amt = aux4[0];
                    /* Preserve the compiler-visible empty loop. */
                    /* FAKE: empty do{}while(0) kept: removing it changes the compiled code */
                    do {
                    } while (0);
                    ptr = aux6 + ((row << 7) + 0x1534);
                    if ((amt != 0)) {
                        ptr += t << 3;
                        aux2 = ptr[1];
                        val = aux2;
                        val += amt;
                        if (0x100 <= val) {
                            val = 0xFF;
                        }

                        aux5 = 1;
                        ptr[aux5] = val;
                        aux5 = 1;
                    }
                }
                p = p + 5;
                i++;
            } while (i < n);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8003642C
// 0x8003642C
struct Unk_8003642C_2 {
    u32 unk00;        /* off 0x0 */
    char pad_04[0x4]; /* off 0x4 */
};

struct Unk_8003642C {
    char pad_00[0x8]; /* off 0x0 */
    s16 unk08;        /* off 0x8 */
    s16 unk0A;        /* off 0xA */
};

void func_8003642C(u32 *arg0, void *arg1, s32 arg2, s32 arg3) {
    unsigned long v;
    s32 t6;
    s32 a3;
    s32 s1;
    int val;
    short val2;
    s32 t4;
    s32 t7;
    s32 t1;
    s32 t2;
    s32 t8;
    s32 t5;
    s32 val3;
    s32 t3;
    s32 a1;
    s32 t0;
    s32 val4;
    u32 val5;
    s32 t9;
    u32 v1;
    s32 mask;
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile unsigned int pad;
    struct Unk_8003642C *ptr = (struct Unk_8003642C *)arg1;
    v = ptr->unk0A;
    if (((u32)v) < 0x4B) {
        ptr->unk08 = v;
        func_80036204((s32)arg0, arg1, arg2, arg3);
        return;
    }
    v -= 0x4B;
    if (((u32)v) < 0x80) {
        t8 = (v >> 5) + 1;
        t9 = v;
    } else {
        t8 = (v >> 5) + 1;
        t9 = 0x80 - v;
        if (t9 <= 0) {

            return;
        }
    }
    arg2 -= t8 >> 1;
    t4 = 0;
    if (t8 == 0) {
        return;
    }
    s1 = 1;
    s1 = t8 >> s1;
    mask = 0xFF000000;
    t7 = 0x1534 + (arg2 << 7);
    do {
        val3 = s1;
        t1 = t4 - val3;
        if (t1 < 0) {
            if (v = 1) {
                t1 = -t1;
            }
        }
        val4 = (t1 = t9 >> t1);
        if ((((u32)arg2) < 0x18) && (val4 > 0)) {
            t2 = ((s32)arg0) + t7;
            val = 0;
            t3 = val;
            t6 = t1 << 1;
            t5 = t1 >> 1;
            do {
                t0 = ((struct Unk_8003642C_2 *)t2)->unk00;
                v1 = t0;
                val2 = v1 >> 16;
                a1 = v1 & 0xFF;
                a3 = (v1 >> 8) & 0xFF;
                t0 = val2 & 0xFF;
                a1 += t6;
                a3 += t1;
                if (((u32)a1) >= ((u32)0x100)) {
                    a1 = 0xFF;
                }
                t0 += t5;
                if (((u32)a3) >= 0x100) {
                    if (v1) {
                        a3 = 0xFF;
                    } else {
                        a3 = 0xFF;
                    }
                }
                v1 &= mask;
                v1 |= a1;
                val5 = (u32)t0;
                if (val5 >= 0x100) {
                    t0 = 0xFF;
                }
                v1 |= ((u32)a3) << 8;
                v1 |= t0 << 16;
                ((struct Unk_8003642C_2 *)t2)->unk00 = v1;
                t3++;
                t2 += 8;
            } while (t3 < 0x10);
        }
        t7 += 0x80;
        t4++;
        arg2++;
    } while (t4 < t8);
}
#endif

#if N2O_FUNCTION == 0x80036A04
// 0x80036A04
void func_80036A04(u8 *arg0, s32 arg1, s32 arg2)
{
    s32 i;

    for (i = 0; i < 15; i++) {
        u32 *p = (u32 *)(arg0 + ((arg2 << 7) + 0x14B4) + i * 8);
        u32 v = *p;
        u32 r = v & 0xFF;
        u32 g = (v >> 8) & 0xFF;

        r += 0x64;
        g += 0x64;
        if (r >= 0x100) {
            r = 0xFF;
        }
        if (g >= 0x100) {
            g = 0xFF;
        }
        v &= 0xFFFF0000;
        v |= r;
        v |= g << 8;
        *p = v;
    }
}
#endif

#if N2O_FUNCTION == 0x80036A7C
// 0x80036A7C
void func_80036A7C(u8 *arg0,u8 *arg1,s32 arg2,s32 arg3){
s32 v=*(s16*)(arg1+10), amount, i;
u32 word,a,b; u32 *p;
arg0 += (arg2<<7)+0x14B4;
if(v>100) amount=100; else amount=v;
arg3--;
if(v&8) v=(u32)v>>2; else v=(u32)v>>3;
switch(v&3){case 0:arg3--;break;case 2:arg3++;break;}
for(i=0;i<3;i++,arg3++){
arg3 &=15; p=(u32*)(arg0+(arg3<<3));word=*p;
a=word&255;b=(word>>8)&255;a+=amount;b+=amount;
if(a>=256)a=255;if(b>=256)b=255;
word &=0xffff0000;word |= a;word |= b<<8;*p=word;
}}
#endif

#if N2O_FUNCTION == 0x80036B54
// 0x80036B54
void func_80036B54(s32 a0, s32 a1, s32 a2, s32 a3) {
    unsigned int v1;
    s32 t4;
    s32 t1;
    s32 t0;
    s32 t3;
    u8 v1b;
    s32 v0;
    s32 t2;
    s32 a2v;
    s32 a1v;
    s32 base;

    v1 = *(s16 *)(a1 + 0xA);
    a2 = (a2 << 7) + 0x1534;
    a0 = a0 + a2;
    t3 = 0x64;
    t1 = 0x3A;
    if (v1 & 8) {
        (unsigned)v1 >>= 2;
    } else {
        v1 >>= 3;
    }
    if (v1 & 2) {
        a3 -= 1;
    }
    t0 = 0;
    t4 = 0xFFFF0000;
    do {
        v1b = D_8008F2C8[t0];
        t0 += 1;
        if (v1b & 0x20) {
            t3 = 0x64;
            t1 = 0x3A;
            a0 += 0x80;
        }
        v1 = v1b + a3;
        v1 &= 0xF;
        v0 = v1 << 3;
        t2 = a0 + v0;
        v1 = *(s32 *)t2;
        t1 -= 8;
        a2v = v1 & 0xFF;
        a1v = (v1 >> 8) & 0xFF;
        a2v += t3;
        a1v += t1;
        if ((u32)a2v >= 0x100) {
            a2v = 0xFF;
        }
        if ((u32)a1v >= 0x100) {
            a1v = 0xFF;
        }
        v1 &= t4;
        v1 |= a2v;
        v1 |= a1v << 8;
        *(s32 *)t2 = v1;
        t3 -= 0x10;
    } while (t0 < 8);
}
#endif

#if N2O_FUNCTION == 0x80036C30
// 0x80036C30
void func_80036C30(u8 *arg0, u8 *arg1, s32 arg2)
{
    u32 *q;
    s32 off;
    s32 t1;
    s32 t2;
    s32 t3;
    s32 i;
    u32 v;
    u32 lo;
    u32 mid;
    u32 hi;

    off = (arg2 << 7) + 0x1534;
    q = (u32 *)(arg0 + off);
    switch (arg1[5]) {
    case 1:
        t3 = 0x19;
        t1 = 0x19;
        t2 = 0;
        break;
    case 2:
        t3 = 0;
        t2 = 0x19;
        t1 = 0x19;
        break;
    default:
        t2 = 0x19;
        t1 = 0x19;
        t3 = 0x19;
        break;
    }
    for (i = 0; i < 15; i++) {
        v = *q;
        lo = v & 0xFF;
        mid = (v >> 8) & 0xFF;
        hi = (v >> 16) & 0xFF;
        lo += t3;
        mid += t1;
        hi += t2;
        if (lo >= 0x100) {
            lo = 0xFF;
        }
        if (mid >= 0x100) {
            mid = 0xFF;
        }
        if (hi >= 0x100) {
            hi = 0xFF;
        }
        v = (v & 0xFF000000) | lo | (mid << 8) | (hi << 16);
        *q = v;
        q += 2;
    }
}
#endif

#if N2O_FUNCTION == 0x80036D0C
// 0x80036D0C
void func_80036D0C(u8 *base, s16 *obj, u32 row, s32 col) {
s32 color=obj[4]; u32 *p; register u32 *q __asm__("$2"); register u32 a __asm__("$4"); register u32 b __asm__("$3"); register u32 offset __asm__("$2");
if ((u32)color >= 0x51) color=0xA0; else color <<=1;
offset=row<<7;
p=(u32 *)(base+(offset+0x1534)+(col<<3));
q=(u32 *)(base+(offset+0x15B4)+(col<<3));
a=*p; b=*q;
a=(a&0xFF000000)|color; b=(b&0xFF000000)|0xE0;
*p=a; *q=b;
}
#endif

#if N2O_FUNCTION == 0x80036D74
// 0x80036D74
/* FAKE: permuter temps (new_var) steer register allocation; do-while(0) wrapper changes block layout */
void brighten_grid_neighborhood(u8 *base, s16 *obj, int row, s32 col) {
    u32 val;
    s32 val2;
    s16 val3;
    int val4;
    s32 step;
    s32 t5;
    int val5;
    s32 t6;
    s32 v1;
    s32 val6;
    int val7;
    s32 val8;
    if (val6) {
        val5 = 4;
        val3 = obj[val5];
        val4 = (s16)val3;
        t6 = 0;
        step = val4 >> 5;
        t5 = -step;
        v1 = row;
        v1 += t5;
    } else {
        val5 = 4;
        val4 = (s16)obj[val5];
        t6 = 0;
        step = val4 >> 5;
        t5 = -step;
        v1 = row;
        v1 += t5;
    }
    do {
        val6 = v1;
        t5 += step;
        if (val6 > 0) {
            /* FAKE: do { } while (0) wrapper kept: removing it changes the compiled code */
            do {
                val7 = val6;
                val2 = val7;
                if (val2 < 0x18) {
                    s32 t2 = col - step;
                    u8 *row_ptr = base - (val5 = -((val2 << 7) + 0x1534));
                    s32 t1 = 0;
                    /* FAKE: do { } while (0) wrapper kept: removing it changes the compiled code */
                    do {
                        do {
                            u8 *p = row_ptr + ((t2 & 0xF) << 3);
                            u32 a = p[0];
                            u32 b = p[1];
                            a += 0x78;
                            b += 0x28;
                            val4 = 0x100;
                            if (a >= val4) {
                                a = 0xFF;
                            }
                            if (b >= val4) {
                                b = 0xFF;
                            }
                            val = b;
                            t2 += step;
                            t1++;
                            p[0] = a;
                            p[1] = val;
                        } while (t1 < 3);
                    } while (0);
                }
            } while (0);
        }
        val8 = step;
        if (step) {
            t6++;
            v1 = row + t5;
        } else {
            t6++;
            v1 = row;
            v1 = v1 + t5;
        }
    } while (t6 < 3);
}
#endif

#if N2O_FUNCTION == 0x80036E18
// 0x80036E18
void func_80036E18(u32 arg0, s16 *arg1, u32 arg2, s32 arg3) {
    s32 n, off;
    u32 mask, color;
    s32 *p;
    if (arg1[4] == 0x32) {
        if (arg2 < 0x16U)
            return;
        arg1[4] = 0x16;
    }
    n = arg1[5];
    n++;
    *(s16 *)&arg1[5] = n;
    n >>= 1;
    n &= 3;
    n -= 3;
    n += arg2;
    if (n > 0) {
        arg3 *= 8;
        mask = 0xFF000000;
        color = 0xC4C4C4;
        off = (n << 7) + 0x1534;
        do {
            p = (s32 *)(arg0 + off + arg3);
            off -= 0x180;
            n -= 3;
            *p = (*p & mask) | color;
        } while (n > 0);
    }
}
#endif

#if N2O_FUNCTION == 0x80036EA4
// 0x80036EA4
extern u8 *D_8008F2A4[];

void func_80036EA4(u8 *arg0, s16 *arg1, s32 arg2, s32 arg3)
{
    u8 *p;
    u8 *base;
    u16 i;
    u16 n;
    s16 row;
    s32 sum;
    u32 v;
    u32 col;
    u32 c;

    row = arg1[4] >> 5;
    if ((u16)row < 8) {
        p = D_8008F2A4[(u16)row];
        n = *p++;
        arg1[6] = n;
        n = *p++;
        for (i = 0; i < n; i++) {
            v = *p;
            sum = arg2 + v;
            row = sum;
            if (v > 100) {
                row = sum - 0x100;
            }
            if ((u16)row < 24) {
                col = p[1];
                c = p[2];
                col = (col + arg3) & 15;
                base = arg0 + ((u16)row * 0x80 + 0x1534);
                if (c != 0) {
                    u8 *e = base + col * 8;
                    v = e[0];
                    v += c;
                    if (v > 255) {
                        v = 255;
                    }
                    e[0] = v;
                }
                c = p[3];
                if (c != 0) {
                    u8 *e = base + col * 8;
                    v = e[1];
                    v += c;
                    if (v > 255) {
                        v = 255;
                    }
                    e[1] = v;
                }
                c = p[4];
                if (c != 0) {
                    u8 *e = base + col * 8;
                    v = e[2];
                    v += c;
                    if (v > 255) {
                        v = 255;
                    }
                    e[2] = v;
                }
            }
            p += 5;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80036FF0
// 0x80036FF0
extern u8 *D_8008F320[];
void func_80036FF0(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    u8 *p;
    u8 *e;
    u16 i;
    u16 n;
    u16 row;
    s32 sum;
    u32 v;
    u32 amount;

    p = D_8008F320[(*(u16 *)(arg0 + 0x2C0) >> 4) & 7];
    amount = 50;
    n = *p++;
    for (i = 0; i < n; i++) {
        v = *p;
        sum = arg2 + v;
        row = sum;
        if (v > 100) {
            row = sum - 0x100;
        }
        if (row < 24) {
            e = arg0 + (row * 0x80 + 0x1534) + ((p[1] + arg3) & 15) * 8;
            v = e[0];
            v += amount;
            if (v > 255) v = 255;
            e[0] = v;
            v = e[1];
            v += amount;
            if (v > 255) v = 255;
            e[1] = v;
            v = e[2];
            v += amount;
            if (v > 255) v = 255;
            e[2] = v;
        }
        p += 2;
    }
}
#endif

#if N2O_FUNCTION == 0x800370EC
// 0x800370EC
struct Unk_800370EC {
    char pad_00[0x2C0];  /* off 0x0 */
    u16 unk2C0;          /* off 0x2C0 */
    char pad_2C2[0x13E]; /* off 0x2C2 */
    s32 unk400;          /* off 0x400 */
};
struct Unk_800370EC_2 {
    char pad_00[0x4]; /* off 0x0 */
    u8 unk04;         /* off 0x4 */
    u8 unk05;         /* off 0x5 */
    u16 unk06;        /* off 0x6 */
};
extern u8 *D_8008F370[];

void func_800370EC(u8 *arg0, u8 *arg1, u32 arg2, s32 arg3) {
    u8 *p;
    u8 *e;
    u16 i;
    u16 n;
    u16 row;
    s32 sum;
    u32 v;
    u32 amount;

    if (arg2 >= 25) {
        s32 mode = ((struct Unk_800370EC *)arg0)->unk400;
        if (mode != 1) {
            if (mode == 2 && !(((struct Unk_800370EC_2 *)arg1)->unk05 & 1)) {
                goto after;
            }
        } else if (((struct Unk_800370EC_2 *)arg1)->unk05 & 1) {
            goto after;
        }
        ((struct Unk_800370EC_2 *)arg1)->unk04 = 0x66;
        ((struct Unk_800370EC_2 *)arg1)->unk06 |= 0x800;
    }
after:
    p = D_8008F370[(((struct Unk_800370EC *)arg0)->unk2C0 >> 4) & 3];
    amount = 50;
    n = *p++;
    for (i = 0; i < n; i++) {
        v = *p;
        sum = arg2 + v;
        row = sum;
        if (v > 100) {
            row = sum - 0x100;
        }
        if (row < 24) {
            e = arg0 + (row * 0x80 + 0x1534) + ((p[1] + arg3) & 15) * 8;
            v = e[0];
            v += amount;
            if (v > 255)
                v = 255;
            e[0] = v;
            v = e[1];
            v += amount;
            if (v > 255)
                v = 255;
            e[1] = v;
        }
        p += 2;
    }
}
#endif

#if N2O_FUNCTION == 0x80037230
// 0x80037230
typedef struct { unsigned char a; char pad[7]; } Unk032;
typedef struct { Unk032 x[16]; } Unk227;
typedef struct { char pad[0x1534]; Unk227 r[4]; } Unk233;
void func_80037230(Unk233 *s, int a1, int a2, int a3) {
    Unk227 *r = &s->r[a2];
    r->x[a3].a = 0xFF;
}
#endif

#if N2O_FUNCTION == 0x80037250
// 0x80037250
void func_80037250(u8 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 off = (arg2 << 7) + 0x1534;
    u8 *p = arg0 + off;
    (p + (arg3 << 3))[2] = 0xFF;
}
#endif

#if N2O_FUNCTION == 0x80037270
// 0x80037270
void func_80037270(u8 *a0, s16 *a1, s32 a2, s32 a3) {
    int aux1;
    u8 *aux2;
    s32 t2;
    s32 t0;
    s32 aux3;
    s32 t1;
    s32 v1;
    u8 *aux4;
    u8 *aux5;
    int aux6;
    u8 *p;
    s32 aux7;
    if (!(a1[5] < 0)) {
        t2 = 1;
    } else {
        t2 = -1;
    }
    t0 = -a1[4];
    if (t0 >= 0x1465) {
        aux3 = t0;
        if (t1) {
            t1 = (long)(0x1A2 - (aux3 >> 5));
        } else {
            aux6 = aux3 >> (v1 = 5);
            t1 = 0x1A2 - aux6;
        }
        if (t1 < 0) {
            return;
        }
        v1 = t1;
        if (((u32)v1) >= 0x100) {
            t1 = 0xFF;
        }
    } else {
        t1 = 0xFF;
    }
    t0 = t0 >> 7;
    if (t0 >= 8) {

        t0 = 7;

    } else {
    }
    t0 = t0 + 1;
    a0 = a0 + ((a2 << 7) - (-0x1534));
    do {
        aux7 = a3 << 3;
        p = a0;
        p = p + aux7;
        v1 = *p;
        v1 = t1 + v1;
        if (0x100 <= ((u32)v1)) {

            aux6 = 0xFF;
            aux1 = aux6;

            v1 = aux1;
        };
        *(aux4 = (aux5 = p)) = v1;
        a3 = a3 + t2;
        a3 = a3 & 0xF;
        t1 -= 0x1F;
        if (t1 < (0 + 1)) {

            return;
        }
    } while ((--t0) != 0);
}
#endif

#if N2O_FUNCTION == 0x8003732C
// 0x8003732C
typedef struct { u8 pad, value, rest[6]; } Unk232;
void set_ring_packet_highlight(u8 *base, s32 unused, s32 row, s32 index)
{
 Unk232 *first, *prev, *next, *entries;
 s32 b; s32 a = index * 8;
 index--; index &= 15;
 b = index * 8;
 index += 2;
 row = (row << 7) + 0x1534;
 base += row;
 first = (Unk232 *)(base + a);
 prev = (Unk232 *)(base + b);
 index &= 15;
 next = (Unk232 *)(base + index * 8);
 first->value = 255;
 prev->value += 64;
 next->value += 64;
}
#endif

#if N2O_FUNCTION == 0x80037388
// 0x80037388
extern u8 *D_8008F418[];
void func_80037388(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u8 *aux1;
    unsigned int aux2;
    u32 aux3;
    u8 *p;
    u8 *q;
    short aux4;
    u8 *aux5;
    s32 aux6;
    u16 n;
    u8 aux7;
    int aux8;
    u16 i;
    unsigned int aux9;
    u16 *aux10;
    u8 aux11;
    u8 *aux12;
    u32 v;
    int aux13;
    u16 row;
    u32 t;
    int aux14;
    u32 amt;
    u8 aux15;
    s32 aux16;
    int aux17;
    *((u16 *)(arg1 + 8)) += 1;
    i = 0;
    aux10 = (u16 *)(arg1 + 8);
    p = D_8008F418[((*aux10) & 0x1C) >> 2];
    n = *(p++);
    if (n != 0) {
        do {
            aux16 = arg2;
            q = p + 2;
            aux4 = 1;
            aux8 = 0;
            aux15 = p[aux8];
            v = p[0];
            aux17 = aux16 + v;
            row = aux17;
            aux2 = (aux9 = (aux6 = aux16) + v);
            aux1 = q;
            if (aux15 >= 101) {

                row = aux2 - 256;
            }
            if (24 > row) {
                amt = aux4;
                aux7 = q[-1];
                if (amt) {

                    t = aux7;
                }
                aux14 = 7;
                aux12 = arg0 + ((row << aux14) + 0x1534);
                t = 15 & (t + arg3);
                aux11 = aux1[0];
                aux13 = (amt = aux11) != 0;
                if (aux13) {
                    aux5 = aux12;
                    aux3 = t << 3;
                    arg1 = aux5;
                    arg1 = arg1 + aux3;
                    v = arg1[2];
                    aux8 = 255;
                    v += amt;
                    aux4 = aux8;
                    if (v >= 256) {

                        v = aux4;
                    }
                    arg1[2] = v;
                }
            }
            q += 3;
            p += 3;
            i++;
        } while (n > i);
    }
}
#endif

#if N2O_FUNCTION == 0x800375A0
// 0x800375A0
typedef struct {
    u8 r;
    u8 g;
    u8 b;
    u8 pad[5];
} Unk037;

void func_800375A0(u8 *arg0, Unk037 *arg1, s32 arg2, u32 arg3) {
    u32 a3 = arg3 & 0xF;
    Unk037 *base = (Unk037 *)(arg0 + ((arg2 << 7) + 0x15B4));
    u32 t3;
    u32 t2;
    u32 t1;
    s32 prev;
    u8 i;

    {
        u32 a, b, c;
        arg1 = &base[a3];
        a = arg1->r;
        b = arg1->g;
        c = arg1->b;
        a += 0x78;
        b += 0x32;
        c += 0x3C;
        if (a >= 0x100) a = 0xFF;
        if (b >= 0x100) b = 0xFF;
        arg1->r = a;
        if (c >= 0x100) c = 0xFF;
        t3 = 0x60;
        t2 = 0x26;
        t1 = 0x30;
        prev = a3 - 1;
        i = 0;
        arg1->g = b;
        arg1->b = c;
    }

    do {
        u32 t4;
        a3++;
        a3 &= 0xF;
        t4 = prev & 0xF;
        {
            u32 a, b, c;
            arg1 = &base[t4];
            a = arg1->r;
            b = arg1->g;
            c = arg1->b;
            a += t3;
            b += t2;
            c += t1;
            if (a >= 0x100) a = 0xFF;
            if (b >= 0x100) b = 0xFF;
            arg1->r = a;
            if (c >= 0x100) c = 0xFF;
            arg1->g = b;
            arg1->b = c;
        }
        {
            u32 a, b, c;
            arg1 = &base[a3];
            a = arg1->r;
            b = arg1->g;
            c = arg1->b;
            a += t3;
            b += t2;
            c += t1;
            if (a >= 0x100) a = 0xFF;
            if (b >= 0x100) b = 0xFF;
            arg1->r = a;
            if (c >= 0x100) c = 0xFF;
            prev = t4 - 1;
            t3 -= 0xC;
            t2 -= 6;
            t1 -= 6;
            i++;
            arg1->g = b;
            arg1->b = c;
        }
    } while (i < 6);
}
#endif

#if N2O_FUNCTION == 0x800376E8
// 0x800376E8
void func_800376E8(u8 *base, u8 *obj, s32 idx) {
    u8 *p;
    u8 *r;
    u8 *val;
    u32 add;
    u32 b;
    u32 a;
    int val2;
    u32 off;
    s32 i;
    u8 *val3;
    int val4;
    s32 v;
    a = *(s16 *)&obj[10];
    p = base + (128 * idx + 0x1534);
    if (a < 40)
        add = a;
    else {
        add = 100 - a;
        add = add * 4;
    }
    for (i = 0; i < 16; i++) {
        a = p[i * 8];
        b = p[i * 8 + 1];
        a += add;
        b += add;
        if (a >= 256)
            a = 255;
        if (256 <= b)
            b = 255;
        val2 = i * 8;
        p[val2] = a;
        p[i * 8 + 1] = b;
    }
    p -= 128;
    add >>= 1;
    i = 0;
    off = 256;
    for (; i < 16; i++) {
        val3 = p;
        a = val3[i * 8];
        a = a + add;
        b = val3[i * 8 + 1];
        b = b + add;
        val4 = 0;
        if (a >= 256)
            a = 255;
        if (b >= 256)
            b = 255;
        p[i * 8] = a;
        add++;
        add--;
        p[i * 8 + 1] = b;
        r = val3 + off;
        a = r[val4];
        val = r;
        b = val[1];
        a += add;
        b += add;
        if (a >= 256)
            a = 255;
        if (b >= 256)
            b = 255;
        r[val4] = a;
        r[1] = b;
        off += 8;
    }
}
#endif

#if N2O_FUNCTION == 0x800379C4
// 0x800379C4
extern void func_8003855C();

void func_800379C4(void *a0, u8 *p, u32 lim) {
    s32 v = *(short *)(p + 0xA);
    if (!(v & 0x80) && lim < (u32)v) {
        *(short *)(p + 0xA) = v | 0x80;
        p[5] = 0;
    }
    func_8003855C();
}
#endif

#if N2O_FUNCTION == 0x80037A08
// 0x80037A08
void func_80037A08(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 shift;
    s32 g_shift;
    s32 i;
    u32 *ptr;

    shift = *(s16 *)(arg1 + 0xA);
    ptr = (u32 *)(arg0 + ((arg2 << 7) + 0x1534));
    if (shift < 0x40) {
        shift <<= 2;
    } else {
        shift = 0x13F - shift;
    }
    shift >>= 1;
    g_shift = (shift * 3) / 4;
    if (shift > 0) {
        for (i = 0; i < 0x10; i++) {
            u32 val = *ptr;
            u32 r = val & 0xFF;
            u32 g = (val >> 8) & 0xFF;
            u32 b = (val >> 16) & 0xFF;
            r += shift;
            g += g_shift;
            if (r >= 0x100) {
                r = 0xFF;
            }
            b += shift;
            if (g >= 0x100) {
                g = 0xFF;
            }
            val &= 0xFF000000;
            val |= r;
            if (b >= 0x100) {
                b = 0xFF;
            }
            val |= g << 8;
            val |= b << 16;
            *ptr = val;
            ptr += 2;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80037AD8
// 0x80037AD8
extern u8 D_8008F4A0[];
void func_80037AD8(u8 *base, u8 *obj, s32 row, s32 col) {
    s32 f;
    s32 i;
    s32 j;
    f = *((s16 *)(obj + 8));
    base += (row << 7) + 0x1534;
    if (f & 8) {
        f = ~f;
    }
    f &= 0xF;
    f >>= 1;
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 4; j++) {
            u32 add;
            u32 half;
            {
                u32 *p;
                u32 w;
                u32 r;
                u32 b;
                p = (u32 *)(base + ((((col + j) + f) & 0xF) << 3));
                w = *p;
                add = D_8008F4A0[j];
                r = w & 0xFF;
                b = (w >> 16) & 0xFF;
                r += add;
                if (r >= 0x100) {
                    if (j || r) {
                        r = 0xFF;
                    } else {
                        r = 0xFF;
                    }
                }
                half = add >> 1;
                b += half;
                w &= 0xFF00FF00;
                w |= r;
                if (b >= 0x100) {
                    b = 0xFF;
                }
                w |= b << 16;
                *p = w;
            }
            {
                u32 *p;
                u32 w;
                u32 r;
                u32 b;
                p = (u32 *)(base + ((((col - j) - f) & 0xF) << 3));
                w = *p;
                r = w & 0xFF;
                b = (w >> 16) & 0xFF;
                r += add;
                if (r >= 0x100) {
                    r = 0xFF;
                }
                b += half;
                w &= 0xFF00FF00;
                w |= r;
                if (b >= 0x100) {
                    b = 0xFF;
                }
                w |= b << 16;
                *p = w;
            }
        }

        base += 0x80;
    }
}
#endif

#if N2O_FUNCTION == 0x80037BF8
// 0x80037BF8
void func_80037BF8(u8 *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    s32 t8, t9, t5, i, j, n, t1;
    u32 t3, v;
    u8 *p;
    u8 *s;
    u32 *q;

    t8 = ((s16 *)arg1)[4];
    t9 = t8 >> 3;
    t5 = t8;
    t3 = arg2 - 2;
    if (t5 > 0x80) {
        t5 = 0x100 - t5;
    }
    for (i = 0; i < 5; t3++, i++) {
        if (t3 < 24) {
            p = arg0 + (t3 * 0x80 + 0x1534);
            if (i >= 4) {
                n = 6 - i;
            } else {
                n = i + 1;
            }
            arg1 = arg3 - n;
            n *= 2;
            for (j = 0; j <= n; j++) {
                arg1 &= 15;
                s = p + arg1 * 8;
                v = s[2];
                if (j == 0 || j == n) {
                    v += t5;
                } else {
                    v += t5 * 2;
                }
                if (v >= 0x100) {
                    v = 0xFF;
                }
                arg1++;
                s = p + arg1 * 8;
                s[2] = v;
            }
        }
    }
    arg2 -= 4;
    if (t8 < 2) {
        if (t8 == 0) {
            t5 = 0xFF;
        } else {
            t5 = 0x80;
        }
    } else {
        t5 = 0x40;
    }
    for (i = 0; i < 2; i++) {
        for (j = 0; j < 16; j++, arg3++) {
            arg3 &= 15;
            t1 = arg3 + 4;
            if (t1 & 8) {
                t1 = ~t1;
            }
            t1 &= 7;
            t1 += arg2;
            t3 = t1 - t9;
            if (t3 < 24) {
                p = arg0 + (t3 * 0x80 + 0x1534);
                p += arg3 * 8;
                v = *(u32 *)p;
                arg1 = v & 0xFF;
                n = (v >> 8) & 0xFF;
                arg1 += t5;
                if ((u32)arg1 >= 0x100) arg1 = 0xFF;
                n += t5;
                v &= 0xFFFF0000;
                v |= arg1;
                if ((u32)n >= 0x100) n = 0xFF;
                v |= n << 8;
                *(u32 *)p = v;
            }
            t3 = t1 + t9;
            if (t3 < 24) {
                p = arg0 + (t3 * 0x80 + 0x1534);
                q = (u32 *)(p + arg3 * 8);
                v = *q;
                arg1 = v & 0xFF;
                n = (v >> 8) & 0xFF;
                arg1 += t5;
                if ((u32)arg1 >= 0x100) arg1 = 0xFF;
                n += t5;
                v &= 0xFFFF0000;
                v |= arg1;
                if ((u32)n >= 0x100) n = 0xFF;
                v |= n << 8;
                *q = v;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80037E34
// 0x80037E34
extern s32 D_8008F4A4;
#define BRIGHTEN(ptr)                                                                                                  \
    w = *(ptr);                                                                                                        \
    h = r >> 1;                                                                                                        \
    a = w & 255;                                                                                                       \
    b = (w >> 8) & 255;                                                                                                \
    c = (w >> 16) & 255;                                                                                               \
    a += r;                                                                                                            \
    b += h;                                                                                                            \
    if (a > 255)                                                                                                       \
        a = 255;                                                                                                       \
    c += h;                                                                                                            \
    if (b > 255)                                                                                                       \
        b = 255;                                                                                                       \
    w &= 0xff000000;                                                                                                   \
    w |= a;                                                                                                            \
    if (c > 255)                                                                                                       \
        c = 255;                                                                                                       \
    w |= b << 8;                                                                                                       \
    w |= c << 16;                                                                                                      \
    *(ptr) = w
/* FAKE: volatile locals force loads/stores */
void brighten_radial_colors(u8 *buf, s32 arg, s32 idx, u32 pos) {
    s32 pass, step, j, off;
    u32 w, a, b, c, r, h;
    off = idx << 7;
    if (idx) {
        idx--;
        off = idx << 7;
    }
    buf += off + 0x1534;
    pos &= 15;
    step = 31;
    arg = *(s16 *)(arg + 8);
    arg = ((u8 *)&D_8008F4A4)[arg];
    r = arg << 5;
    pass = 0;
    do {
        {
            u32 *center = (u32 *)(buf + pos * 8);
            BRIGHTEN(center);
        }
        for (j = 1; j < arg; j++) {
            u32 *p;
            r -= step;
            p = (u32 *)(buf + ((pos + j) & 15) * 8);
            BRIGHTEN(p);
            {
                u32 *q = (u32 *)(buf + ((pos - j) & 15) * 8);
                BRIGHTEN(q);
            }
        }
        buf += 256;
        step = 63;
        pass++;
        r = arg << 6;
    } while (pass < 2);
}
#endif

#if N2O_FUNCTION == 0x80038010
// 0x80038010
void func_80038010(u8 *arg0, u8 *arg1, u32 arg2) {
    s32 state = *(s32 *)(arg0 + 0x400);
    s32 v1;
    u32 t3;
    u32 t5;
    u32 t4;
    u8 i;

    if (arg2 >= 0x18U) {
        if (state == 0) {
            *(s16 *)(arg1 + 6) = 0;
        } else if (state != 1) {
            if (arg1[5] & 1) {
                *(s16 *)(arg1 + 6) = 0;
            }
        } else {
            if (!(arg1[5] & 1)) {
                *(s16 *)(arg1 + 6) = 0;
            }
        }
    }

    arg0 += (arg2 << 7) + 0x1534;
    v1 = *(s16 *)(arg1 + 8) << 4;
    if ((u32)v1 >= 0xFBU) {
        v1 = 0xFA;
    }
    v1 -= arg2 << 3;
    if (v1 <= 0) {
        return;
    }

    t3 = (u32)v1 >> 1;
    t5 = t3;
    t4 = (u32)v1 >> 2;
    i = 0;
    do {
        u8 *p = arg0 + (i << 3);
        u32 c0 = p[0];
        u32 c1 = p[1];
        v1 += i;
        v1 -= i;
        c0 += v1;
        c1 += t5;
        if ((u16)c0 >= 0x100U) {
            c0 = 0xFF;
        }
        if ((u16)c1 >= 0x100U) {
            c1 = 0xFF;
        }
        p[0] = c0;
        p[1] = c1;
        i++;
    } while (i < 0x10);

    arg0 -= 0x80;
    i = 0;
    do {
        u8 *p = arg0 + (i << 3);
        u32 c0 = p[0];
        u32 c1 = p[1];
        c0 += v1;
        c1 += t5;
        if ((u16)c0 >= 0x100U) {
            c0 = 0xFF;
        }
        if ((u16)c1 >= 0x100U) {
            c1 = 0xFF;
        }
        p[0] = c0;
        p[1] = c1;

        p = arg0 + ((i + 0x20) << 3);
        c0 = p[0];
        c1 = p[1];
        c0 += t3;
        c1 += t4;
        if ((u16)c0 >= 0x100U) {
            c0 = 0xFF;
        }
        if ((u16)c1 >= 0x100U) {
            c1 = 0xFF;
        }
        p[0] = c0;
        p[1] = c1;
        i++;
    } while (i < 0x10);

    if (arg2 < 2U) {
        return;
    }

    arg0 -= 0x80;
    i = 0;
    do {
        u8 *p = arg0 + (i << 3);
        u32 c0 = p[0];
        u32 c1 = p[1];
        c0 += t3;
        c1 += t4;
        if ((u16)c0 >= 0x100U) {
            c0 = 0xFF;
        }
        if ((u16)c1 >= 0x100U) {
            c1 = 0xFF;
        }
        p += (s32)arg0;
        p -= (s32)arg0;
        p[0] = c0;
        p[1] = c1;
        i++;
    } while (i < 0x10);

    if (arg2 < 3U) {
        return;
    }

    arg0 -= 0x80;
    t3 >>= 1;
    t4 >>= 1;
    i = 0;
    do {
        u8 *p = arg0 + (i << 3);
        u32 c0 = p[0];
        u32 c1 = p[1];
        c0 += t3;
        c1 += t4;
        if ((u16)c0 >= 0x100U) {
            c0 = 0xFF;
        }
        if ((u16)c1 >= 0x100U) {
            c1 = 0xFF;
        }
        p += arg2;
        p -= arg2;
        p[0] = c0;
        p[1] = c1;
        i++;
    } while (i < 0x10);
}
#endif

#if N2O_FUNCTION == 0x80038288
// 0x80038288
extern s32 func_800353A4(void *, void *, s32);
extern s32 func_8003855C(void *, void *, s32, s32);

void func_80038288(void *arg0, void *arg1, s32 arg2, s32 arg3) {
    u8 tmp1;

    tmp1 = *(u8 *)((s8 *)arg1 + 5);
    if (tmp1 == 0) {
        if ((*(u8 *)((s8 *)arg1 + 0xE) != 0) || ((*(u16 *)((s8 *)arg0 + 0x194) & 6) == 6)) {
            func_800353A4(arg1, arg0, 0);
        }
    } else {
        *(u8 *)((s8 *)arg1 + 5) = (u8)(tmp1 - 1);
    }
    func_8003855C(arg0, arg1, arg2, arg3);
}
#endif

#if N2O_FUNCTION == 0x80038334
// 0x80038334
void func_80038334(u8 *a, u8 *b, u32 c, s32 d) {
    if (b[5] == 0) {
        if ((*(u16 *)(a + 0x194) & 6) == 6) {
            func_800353A4(b, a, 0);
        }
    } else {
        b[5] = b[5] - 1;
    }
    if (c >= 3) {
        b[5] = b[5] & 0x3F;
    } else if (!(b[5] & 0x40)) {
        b[5] = b[5] | 0xC0;
        play_positional_sound(a, 0x27, b, 2);
    }
    func_8003855C(a, b, c, d);
}
#endif

#if N2O_FUNCTION == 0x8003841C
// 0x8003841C
extern void func_800353A4(void *, void *, int);
extern void func_800386C0(void *, void *, u32, int);
extern void play_positional_sound(void *, int, void *, int);

void func_8003841C(u8 *game, u8 *obj, u32 phase, int extra) {
    s32 flags = ((Unk212 *)obj)->h8;
    if ((flags & 0xF000) == 0) {
        if ((((Unk067 *)game)->rngSeed & 6) == 6) {
            func_800353A4(obj, game, 0x76);
        }
    } else {
        ((Unk212 *)obj)->h8 = flags + 0x1000;
    }
    if ((flags & 0x700) == 0) {
        if (phase >= 3) {
            ((Unk212 *)obj)->b5 &= 0x3F;
        } else if (!(((Unk212 *)obj)->b5 & 0x40)) {
            ((Unk212 *)obj)->b5 |= 0xC0;
            play_positional_sound(game, 0x27, obj, 2);
        }
    }
    func_800386C0(game, obj, phase, extra);
}
#endif

#if N2O_FUNCTION == 0x8003851C
// 0x8003851C
void func_8003851C(s32 a, u8 *b, u32 c) {
    u32 v = b[5];
    if (c >= 7) {
        v &= 0xFD;
    } else {
        v &= ~0xFC;
        v |= 2;
    }
    b[5] = v;
    func_8003855C(a, b, c);
}
#endif

#if N2O_FUNCTION == 0x8003861C
// 0x8003861C
extern void play_positional_sound(s32, s32, u8 *, s32);
extern void func_8003855C(s32, u8 *, u32, s32);

void func_8003861C(s32 arg0, u8 *arg1, u32 arg2, s32 arg3) {
    u8 temp;

    if (arg2 >= 3) {
        arg1[5] &= 0x3F;
    } else {
        temp = arg1[5];
        if (!(temp & 0x40)) {
            arg1[5] = temp | 0xC0;
            play_positional_sound(arg0, 0x27, arg1, 2);
        }
    }
    func_8003855C(arg0, arg1, arg2, arg3);
}
#endif

#if N2O_FUNCTION == 0x800387A8
// 0x800387A8
void func_800387A8(s32 a0, u8 *a1, u32 a2, s32 a3) {
    if (a2 >= 3) {
        a1[5] &= 0x3F;
    } else if (!(a1[5] & 0x40)) {
        a1[5] |= 0xC0;
        play_positional_sound(a0, 0x27, a1, 2);
    }
    *(u16 *)(a1 + 8) = a2;
    func_800386C0(a0, a1, a2, a3);
}
#endif

#if N2O_FUNCTION == 0x80038850
// 0x80038850
struct Unk_80038850 {
    char pad_00[0x290];  /* off 0x0 */
    s32 unk290;          /* off 0x290 */
    char pad_294[0x16C]; /* off 0x294 */
    s32 unk400;          /* off 0x400 */
};

struct Unk_80038850_2 {
    char pad_00[0x5]; /* off 0x0 */
    u8 unk05;         /* off 0x5 */
    char pad_06[0xA]; /* off 0x6 */
    u16 unk10;        /* off 0x10 */
    u8 unk12;         /* off 0x12 */
};

void func_80038850(struct Unk_80038850 *arg0, struct Unk_80038850_2 *arg1, u32 arg2, s32 arg3) {
    u8 t;
    if (arg2 >= 3U) {
        arg1->unk05 &= 0x3F;
    } else {
        t = arg1->unk05;
        if (!(t & 0x40)) {
            arg1->unk05 = t | 0xC0;
            play_positional_sound(arg0, 0x27, arg1, 2);
        }
    }
    if (arg0->unk290 == 0 || !((arg0->unk400 - arg1->unk10) & 1)) {
        arg1->unk12 = arg2;
    }
    func_800386C0(arg0, arg1, arg2, arg3);
}
#endif

#if N2O_FUNCTION == 0x80038924
// 0x80038924
void brighten_ring_packet_cross(u8 *base, u8 *obj, u32 row, u32 col)
{
    u32 f;
    u8 *rowp;
    u32 v;

    f = obj[5];
    if (row < 8) {
        f = (f & 0x9F) | 0x80;
    } else if (row >= 0x15) {
        f = (f & ~0xA0) | 0x40;
    } else {
        f |= 0x20;
    }
    obj[5] = f;
    rowp = base + ((row << 7) + 0x1534);
    col &= 0xF;
    {
        u8 *p = rowp + (col << 3);
        v = p[1];
        v += 0x20;
        if (v >= 0x100) {
            v = 0xFF;
        }
        p[1] = v;
    }
    rowp += 0x80;
    {
        u8 *p = rowp + (col << 3);
        v = p[1];
        v += 0x80;
        if (v >= 0x100) {
            v = 0xFF;
        }
        p[1] = v;
    }
    col--;
    col &= 0xF;
    {
        u8 *p = rowp + (col << 3);
        v = p[1];
        v += 0x40;
        if (v >= 0x100) {
            v = 0xFF;
        }
        p[1] = v;
    }
    col += 2;
    col &= 0xF;
    {
        u8 *p = rowp + (col << 3);
        v = p[1];
        v += 0x40;
        if (v >= 0x100) {
            v = 0xFF;
        }
        p[1] = v;
    }
    rowp += 0x80;
    col--;
    col &= 0xF;
    {
        u8 *p = rowp + (col << 3);
        v = p[1];
        v += 0x20;
        if (v >= 0x100) {
            v = 0xFF;
        }
        p[1] = v;
    }
}
#endif

#if N2O_FUNCTION == 0x80038A54
// 0x80038A54
void func_80038A54(u8 *a0, u8 *a1, u32 a2) {
    u32 v;
    u32 i;
    int val;
    u32 j;
    u32 add;
    v = a1[5];
    if (a2 < 8) {
        v = (v & 0x9F) | 0x80;
    } else if (a2 >= 0x15) {
        v = (v & (~0xA0)) | 0x40;
    } else {
        v |= 0x20;
    }
    a1[5] = v;
    a0 += (a2 * 128) + 0x1534;
    i = 0;
    do {
        if (i >= 3) {
            return;
        }
        add = 0x20;
        if (i == 1) {
            add = 0x40;
        }
        for (j = 0; j < 16; j++) {
            u32 t = (v = a0[1]) + add;
            if (t >= 0x100) {
                t = 0xFF;
            }
            val = 8;
            a0[1] = t;
            a0 += val;
        }

        i++;
    } while ((++a2) < 0x18);
}
#endif

#if N2O_FUNCTION == 0x80038B0C
// 0x80038B0C
void func_80038B0C(Unk067 *state, void *arg1, u32 arg2) {
    s32 val1;

    if (arg2 < 7U) {
        val1 = arg2 - 2;
        if (val1 <= 0) {
            val1 = 1;
        }
        if (state->unk31B[0] == 0) {
            state->unk31B[0] = (u8)val1;
        }
        *(s16 *)((u8 *)arg1 + 6) = 0;
    }
}
#endif

#if N2O_FUNCTION == 0x80038B44
// 0x80038B44
extern s16 D_8007F9B6;
extern void func_8004C3DC(s32);
/* FAKE: permuter temps (new_var) steer register allocation */
void darken_trail_cross_and_set_effect_row(u8 *arg0, u8 *arg1, s32 row, s32 col) {
    u32 val;
    u8 *base = arg0 + ((row << 7) + 0x1534);
    u32 alpha;
    u32 mask1;
    u32 mask3;
    u32 *p0;
    u32 *p1;
    u32 *p2;
    s32 val2;
    u32 val3;
    u32 *p3;
    u32 *p4;
    u32 *ptr;
    u32 w;
    u32 a;
    u32 m;
    int val4;
    long old;
    col &= 0xF;
    mask1 = 0xFEFEFE;
    p0 = (u32 *)(base + (col << 3));
    base += 0x80;
    mask3 = 0xF8F8F8;
    p1 = (u32 *)(base + (col << 3));
    col--;
    col &= 0xF;
    p2 = (u32 *)(base + (col << 3));
    alpha = 0xFF000000;
    w = *p0;
    a = w & alpha;
    w &= mask1;
    w >>= 1;
    w |= a;
    *p0 = w;
    col += 2;
    col &= 0xF;
    p3 = (u32 *)(base + (col << 3));
    ptr = p2;
    base += 0x80;
    col--;
    col = col & 0xF;
    w = *p1;
    a = w & alpha;
    w &= mask3;
    w >>= 3;
    w |= a;
    *p1 = w;
    w = *ptr;
    a = w & alpha;
    w &= mask1;
    w >>= 1;
    w |= a;
    *p2 = w;
    val2 = col;
    p4 = (u32 *)(base + (val2 << 3));
    w = *p3;
    a = w & alpha;
    w &= mask1;
    w >>= 1;
    w |= a;
    *p3 = w;
    w = *p4;
    a = w & alpha;
    w &= mask1;
    w >>= 1;
    w |= a;
    *p4 = w;
    old = *((s16 *)(arg1 + 0xA));
    if ((row == 6) && (old != row)) {
        u16 seed = ((503 * (*((u16 *)(arg0 + 0x194)))) * 3) + 0x29;
        w = 0x400;
        *((u16 *)(arg0 + 0x194)) = seed;
        D_8007F9B6 = (seed >> 10) + w;
        func_8004C3DC(0x11);
        old = 0;
    }
    old &= 0xFF00;
    *((s16 *)(arg1 + 0xA)) = row | old;
}
#endif

#if N2O_FUNCTION == 0x80038CC8
// 0x80038CC8
void func_80038CC8(u8 *base, u8 *obj, u32 index) {
    u32 row;
    u32 value;
    s32 offset;
    s32 amount;
    s32 j;
    s32 pass;
    s32 direction;
    s32 decrease;
    s32 original;
    s32 i;
    u8 *ptr;
    u8 *p;
    u8 *q;
    offset = *((s16 *)(obj + 10));
    offset = ((u32)offset) >> 3;
    offset++;
    if (((u32)offset) < 8) {
        amount = offset << 4;
        offset = 0;
    } else if (((u32)offset) < 16) {
        amount = 128;
        offset = 0;
    } else {
        offset -= 15;
        offset *= 2;
        amount = 128;
    }
    direction = 1;
    p = base + 0x1534;
    decrease = amount >> 2;
    original = amount;
    if (!obj[5]) {
        p = base + 0x1535;
    }
    pass = 0;
    do {
        row = index + offset;
        j = 0;
        do {
            if (row < 24) {
                q = p;
                q = q + (row << 7);
                i = 0;
                do {
                    ptr = &(*q);
                    value = *ptr;
                    value += amount;
                    if (value >= 256) {
                        value = 255;
                    }
                    *q = value;
                    i++;
                    p += 8;
                } while (i < 16);
            }
            amount -= decrease;
            j++;
            row += direction;
        } while (j < 3);
        amount = original;
        offset = -offset;
        pass++;
        direction = -1;
    } while (pass < 2);
}
#endif

#if N2O_FUNCTION == 0x80038DAC
// 0x80038DAC
void brighten_ring_packet_trail(u8 *arg0, u8 *arg1, s32 arg2, s32 arg3) {
    u16 val1;
    u32 val2;
    u32 val3;
    val1 = *(u16 *)(arg1 + 8);
    val3 = 0x50;
    arg2 <<= 7;
    arg2 += 0x15B4;
    arg0 += arg2;
    if (val1 & 1) {
        val1 = 1;
    } else {
        val1 = 0xF;
    }
    for (val2 = 0; val2 < 7; val2++) {
        u8 *p;
        u32 temp;
        arg3 &= 0xF;
        p = arg0 + arg3 * 8;
        temp = p[1];
        temp += val3;
        if (temp >= 0x100)
            temp = 0xFF;
        p[1] = temp;
        val3 -= 0xA;
        arg3 += val1;
    }
}
#endif

#if N2O_FUNCTION == 0x80038E20
// 0x80038E20
void func_80038E20(u8 *arg0, u32 arg1, u32 arg2, u32 arg3) {
    u8 *p;
    u8 *q;
    u32 v;
    u32 i;
    u32 t;

    arg2 = arg2 + 1;
    p = arg0 + ((arg2 << 7) + 0x1534);
    t = 0x50;
    i = 0;
    arg3 = (arg3 & 0xF) * 8;
    do {
        q = p + arg3;
        v = q[1];
        v = v + t;
        if (v >= 0x100) {
            v = 0xFF;
        }
        arg2 = arg2 + 1;
        q[1] = v;
        if (arg2 < 0x19) {
            p = p + 0x80;
            i = i + 1;
            t = t - 0xA;
        }
    } while (arg2 < 0x19 && i < 7);
}
#endif

#if N2O_FUNCTION == 0x80038E8C
// 0x80038E8C
void func_80038E8C(u8 *base, s32 unused, s32 offset, s32 index) {
    u32 byte0, byte1;
    offset = (offset << 7) + 0x15B4;
    base += offset;
    index &= 0xF;
    base += index * 8;
    byte0 = base[0];
    byte1 = base[1];
    byte0 += 0x40;
    byte1 += 0x40;
    if (byte0 >= 0x100) {
        byte0 = 0xFF;
    }
    if (byte1 >= 0x100) {
        byte1 = 0xFF;
    }
    base[0] = byte0;
    byte0 = base[2];
    base[1] = byte1;
    byte0 += 0x40;
    if (byte0 >= 0x100) {
        byte0 = 0xFF;
    }
    base[2] = byte0;
}
#endif

#if N2O_FUNCTION == 0x80038EF8
// 0x80038EF8
extern void func_800357E4(void *, s32, u8);

struct Unk_80038EF8 {
    char pad_00[0x4]; /* off 0x0 */
    u8 unk04;         /* off 0x4 */
    char pad_05[0xF]; /* off 0x5 */
    s32 unk14;        /* off 0x14 */
    u16 unk18;        /* off 0x18 */
};

struct Unk_80038EF8_3 {
    char pad_00[0x6];  /* off 0x0 */
    u16 flags;         /* off 0x6 */
    char pad_08[0x10]; /* off 0x8 */
    u16 angle;         /* off 0x18 */
    char pad_1A[0x6];  /* off 0x1A */
};

struct Unk_80038EF8_2 {
    char pad_00[0x194];                 /* off 0x0 */
    u16 unk194;                         /* off 0x194 */
    char pad_196[0x1C8 - 0x196];        /* off 0x196 */
    s32 unk1C8;                         /* off 0x1C8 */
    char pad_1CC[0x5F4 - 0x1CC];        /* off 0x1CC */
    u16 unk5F4[17];                     /* off 0x5F4 */
    char pad_616[0x252C - 0x616];       /* off 0x616 */
    struct Unk_80038EF8_3 objects[150]; /* off 0x252C */
};

void func_80038EF8(struct Unk_80038EF8 *a, struct Unk_80038EF8_2 *b) {
    u16 i;
    s32 mask;
    s32 k;
    s32 j;
    s32 bit;
    u32 t;
    s32 v;
    s32 m;
    struct Unk_80038EF8_3 *rec;
    u16 *q;

    mask = 0;
    i = 0;
    m = 0x1F;
    rec = &b->objects[2];
    do {
        if (rec->flags & 0x10) {
            k = (rec->angle + 0x40) >> 7;
            mask |= m << ((k - 2) & 0x1F);
            mask |= m >> ((k - 30) & 0x1F);
        }
        i++;
        rec++;
    } while (i < 20);
    i = b->unk194 = b->unk194 * 0x5E5 + 0x29;
    if (mask != -1) {
        k = (i + 0x40) >> 7;
        bit = 1 << (k & 0x1F);
        if (mask & bit) {
            do {
                k++;
                bit = 1 << (k & 0x1F);
            } while (mask & bit);
            i = k << 7;
        }
    }
    t = i;
    q = b->unk5F4;
    t -= 0x7F;
    t &= 0xFFF;
    j = 0;
    do {
        j++;
        if (*q++ >= t) {
            t = j - 1;
            goto found;
        }
    } while (j < 17);
    t = 0;
found:
    func_800357E4(b, t & 0xF, a->unk04);
    v = a->unk14 + 0x4800;
    a->unk18 = i;
    a->unk14 = v;
    if (v >= b->unk1C8) {
        a->unk14 = v - b->unk1C8;
    }
}
#endif

#if N2O_FUNCTION == 0x8003908C
// 0x8003908C
s32 func_8003908C(Unk067 *p, s32 arg1) {
 s32 v1=p->posZ;
 s32 a2=p->posOffset;
 s32 a0,a3,t0;
 if(p->lives==0) return a2;
 if(p->unk20C==0) return v1;
 a0=p->unk1C8;
 a3=a0>>1;
 if(a2<v1) { if(a3<v1-a2) a2+=a0; }
 else { if(a3<a2-v1) v1+=a0; }
 a3=a2+0x3400; t0=v1+0x3400;
 if(a2<v1) { if(v1<a3) v1=a2; }
 else { if(v1<a2 && a2<t0) a2=v1; }
 if(arg1) v1=a2;
 loop:
 if(v1<a0) return v1;
 v1-=a0;
 goto loop;
 return v1;
}
#endif

#if N2O_FUNCTION == 0x80039150
// 0x80039150
typedef struct {
    u8 pad0[0x180];
    s32 w180;
    u8 pad184[0x44];
    s32 w1C8;
    u8 pad1CC[4];
    s32 w1D0;
    u8 pad1D4[0x20];
    u8 b1F4;
    u8 pad1F5[0x17];
    u8 b20C;
    u8 pad20D[0x8B];
    s32 w298;
} Unk048;

s32 func_80039150(Unk048 *g, u32 arg1)
{
    s32 a;
    s32 b;
    s32 lim;
    s32 half;
    s32 ta;
    s32 tb;

    a = g->w298;
    b = g->w1D0;
    switch (arg1) {
    case 0:
    case 1:
    case 3:
        if (g->b20C != 0) {
            arg1 = 1;
        } else {
            a = b;
            arg1 = 0;
        }
        break;
    case 2:
        if (g->b1F4 == 0) {
            b = a;
            arg1 = 1;
        } else {
            arg1 = 0;
        }
        break;
    }
    lim = g->w1C8;
    half = lim >> 1;
    if (a < b) {
        if (half < (b - a)) {
            a += lim;
        }
    } else {
        if (half < (a - b)) {
            b += lim;
        }
    }
    ta = a + 0x3400;
    tb = b + 0x3400;
    if (arg1 != 0) {
        if (a < b && b < ta) {
            ta = tb;
            arg1 |= 2;
        }
        b = ta;
    } else {
        if (b < a && a < tb) {
            tb = ta;
            arg1 |= 2;
        }
        b = tb;
    }
    g->w180 = arg1;
    for (;;) {
        s32 tmp;
        if (b < lim) {
            break;
        }
        b -= lim;
    }
    return b;
}
#endif

#if N2O_FUNCTION == 0x80039258
// 0x80039258
s32 func_80039150(u8 *, s32);
extern void func_800357E4(void *, s32, u8);
void func_80039258(u8 *obj, u8 *game) {
    u16 i, result;
    s32 mask, k, bit, level, bits, j;
    u32 threshold;
    u16 *p, *q;
    level = func_80039150(game, (((Unk155 *)obj)->unk13 >> 2) & 3);
    mask = 0;
    i = 0;
    bits = 0x1F;
    p = (u16 *)(game + 0x2584);
    do {
        if (p[-9] & 0x10) {
            k = (p[0] + 0x40) >> 7;
            mask |= bits << ((k - 2) & 31);
            mask |= bits >> ((k - 30) & 31);
        }
        i++;
        p += 16;
    } while (i < 20);
    i = ((Unk067 *)game)->rngSeed = ((Unk067 *)game)->rngSeed * 0x5E5 + 0x29;
    if (mask != -1) {
        k = (i + 0x40) >> 7;
        bit = 1 << (k & 31);
        if (mask & bit) {
            do {
                k++;
                bit = 1 << (k & 31);
            } while (mask & bit);
            i = k << 7;
        }
    }
    ((Unk155 *)obj)->unk18 = i;
    ((Unk155 *)obj)->unk14 = level;
    bits = *(s32 *)(game + 0x180);
    switch (bits) {
    case 0:
        bits = 0x20;
        break;
    case 1:
        bits = 0x10;
        break;
    default:
        bits = 0;
        break;
    }
    threshold = i;
    q = (u16 *)(game + 0x5F4);
    threshold -= 0x7F;
    threshold &= 0xFFF;
    j = 0;
    do {
        j++;
        if (*q++ >= threshold) {
            result = j - 1;
            goto found;
        }
    } while (j < 17);
    result = 0;
found:
    func_800357E4(game, (result & 15) | bits, obj[4]);
}
#endif

#if N2O_FUNCTION == 0x80039408
// 0x80039408
extern void func_800357E4(void *, u32, u32);
typedef struct {
    u32 unk00;
    u8 kind;
    u8 unk05;
    u16 flags;
    u32 unk08;
    u16 unk0C;
    u8 unk0E;
    u8 unk0F;
    u32 unk10;
    s32 unk14;
    u16 unk18;
    u16 unk1A;
    u32 unk1C;
} Unk229;
typedef struct {
    u8 pad0[0x1C8];
    s32 unk1C8;
    u8 pad1CC[0x324 - 0x1CC];
    u32 unk324;
    u8 pad328[0x414 - 0x328];
    s32 unk414;
    u8 pad418[0x5F4 - 0x418];
    u16 unk5F4[16];
    u8 pad614[0x292C - 0x614];
    Unk229 slots[0x68];
} Unk247;
void func_80039408(Unk229 *arg0, Unk247 *arg1, s32 arg2) {
    u16 *table = arg1->unk5F4;
    int val;
    u32 angle;
    Unk229 *ptr;
    int val2;
    unsigned int val3;
    s32 i = 0;
    s32 pos;
    angle = arg0->unk18;
    angle = angle - 0x7F;
    angle = angle & 0xFFF;
    do {
        i++;
        val3 = *(table++);
        if (val3 >= angle) {
            angle = i;
            angle = angle - 1;
            goto found_idx;
        }
    } while (i < 0x11);
    angle = 0;
found_idx:
    func_800357E4(arg1, angle & 0xF, arg0->kind);

    pos = arg0->unk14 + 0x4800;
    i = pos;
    arg0->unk14 = i;
    if (pos >= arg1->unk1C8) {
        arg0->unk14 = pos - arg1->unk1C8;
    }
    if ((arg2 != 0) && (0x11U > arg1->unk324)) {
        u32 k = 0;
        Unk229 *p = arg1->slots;
        Unk229 *slot;
        do {
            if (!(p->flags & 0x10)) {
                slot = p;
                goto found_slot;
            }
            k++;
            p++;
        } while (k < 0x68U);
        slot = (void *)0;
    found_slot:
        if (slot != ((void *)0)) {
            *slot = *arg0;
            slot->kind = 0x2C;
            slot->unk0C = (val = 0x1C);
            slot->unk0F = 2;
            arg2 = 10;
            if (((s32)slot) > ((s32)arg0)) {
                arg2 = 9;
            }
            func_8002EB50(ptr = arg0, arg1, arg2);
            if (arg0->unk0E != 0) {
                val2 = 2;
                arg1->unk414 += val2;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x800395A8
// 0x800395A8
typedef struct Unk_800395A8 {
    char pad_00[4]; /* off 0x0 */
    u8 unk04;       /* off 0x4 */
    char pad_05[1]; /* off 0x5 */
    u16 unk06;      /* off 0x6 */
    char pad_08[2]; /* off 0x8 */
    u16 unk0A;      /* off 0xA */
    u16 unk0C;      /* off 0xC */
    u8 unk0E;       /* off 0xE */
    u8 unk0F;       /* off 0xF */
    u16 unk10;      /* off 0x10 */
    char pad_12[1]; /* off 0x12 */
    u8 unk13;       /* off 0x13 */
    s32 unk14;      /* off 0x14 */
    u16 unk18;      /* off 0x18 */
    char pad_1A[6]; /* off 0x1A */
} Unk_800395A8;

s32 func_80039150(void *, s32);
s32 func_800357E4(void *, s32, u8);
typedef struct {
    s32 w[8];
} Unk022;

void func_800395A8(Unk156 *self, Unk157 *arg1, int arg2) {
    s32 value0, value1, value2, value, index;
    u32 i, index2, value4;
    u8 *ptr;
    Unk_800395A8 *ptr1, *ptr2;
    u16 *ptr3;

    value0 = func_80039150(arg1, (((Unk_800395A8 *)self)->unk13 >> 2) & 3) - self->unk14;
    value1 = arg1->unk1C8;
    if (value0 < 0)
        value0 += value1;
    value2 = self->unkA;
    i = 0;
    /* The byte cursor points at record offset 0x13. */
    ptr = ((u8 *)arg1) + 0x293F;
loop:
    if (i < 104) {
        if ((u32)(ptr[-15] - 43) < 2 && ((Unk_800395A8 *)(ptr - 0x13))->unk0A == value2) {
            index = 0;
            value4 = ((Unk_800395A8 *)(ptr - 0x13))->unk18;
            value4 -= 127;
            value4 &= 4095;
            ptr3 = (u16 *)(((u8 *)arg1) + 0x5F4);
            do {
                ++index;
                if (*ptr3++ >= value4)
                    goto hit;
            } while (index < 17);
            ptr3 = 0;
        apply:
            func_800357E4(arg1, (s32)ptr3 & 15, ptr[-15]);
            value = ((Unk_800395A8 *)(ptr - 0x13))->unk14;
            value += value0;
            if (value >= value1)
                value -= value1;
            ((Unk_800395A8 *)(ptr - 0x13))->unk14 = value;
            *ptr = 0;
        }
        ptr += 32;
        /* Cancelling arithmetic is required for the matching code generation. */
        i += (s32)ptr;
        i -= (s32)ptr;
        ++i;
        goto loop;
    hit:
        ptr3 = (u16 *)(index - 1);
        goto apply;
    }
    if (arg2 && (u32)arg1->unk324 < 17) {
        self->unk10 = 0;
        index2 = 0;
        arg1 = (u8 *)((s32)((u8 *)arg1) + (s32)((u8 *)self));
        arg1 = (u8 *)((s32)((u8 *)arg1) - (s32)((u8 *)self));
        ptr1 = (Unk_800395A8 *)(((u8 *)arg1) + 0x292C);
        do {
            u32 flags = ptr1->unk06;
            ptr2 = (Unk_800395A8 *)((s32)ptr1 + (s32)((u8 *)self));
            ptr2 = (Unk_800395A8 *)((s32)ptr2 - (s32)((u8 *)self));
            if (!(flags & 16))
                goto found;
            ptr1++;
            index2++;
        } while (index2 < 104);
        ptr2 = 0;
    found:
        if (ptr2) {
            ptr2->unk13 = 3;
            ptr2->unk10 = 0;
            *(Unk022 *)ptr2 = *(Unk022 *)((u8 *)self);
            ptr2->unk04 = 44;
            ptr2->unk0C = 28;
            ptr2->unk0F = 2;
            arg2 = 10;
            if ((s32)((u8 *)self) < (s32)ptr2)
                arg2 = 9;
            func_8002EB50(self, arg1, arg2);
            if (((Unk_800395A8 *)self)->unk0E) {
                arg1 = (u8 *)((s32)((u8 *)arg1) + value0);
                arg1 = (u8 *)((s32)((u8 *)arg1) - value0);
                arg1->unk414 += 2;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x800397EC
// 0x800397EC
s16 D_8001E262;
extern void func_8004C1B8(s32, s32, s32, s32);
void func_800397EC(u8 *p, u8 *e, s32 side) {
    u16 *ptr;
    int val;
    int val2;
    long val3;
    u8 *q;
    int val4;
    int val5;
    int val6;
    u8 *ptr2;
    Unk158 *a2;
    u8 *a3;
    u16 idx;
    s32 d;
    if ((*((s32 *)(p + (val4 = 0x364)))) == 0) {
        q = p + 0x35A;
        if (side != 0) {
            q = p + 0x35C;
        }
        if (q[1] == 0) {
            q[1] = 1;
            q[0] = 8;
        }
    }
    idx = *((u16 *)(p + 0x1C2));
    idx = (u16)(idx + 1);
    if (idx >= 12) {
        idx = 0;
    }
    *((u16 *)(p + 0x1C2)) = idx;
    a2 = p + ((idx * 32) + 0x362C);
    a2->unkC = 5;
    a3 = p + ((side * 32) + 0x252C);
    d = (*((u16 *)(e + 0x18))) & 0xFFF;
    d -= (val6 = 0xFFF & (*((u16 *)(a3 + 0x18))));
    if (d < (-0x800)) {

        d += 0x1000;
    }
    if (d >= 0x801) {
        d -= 0x1000;
    }
    d >>= 1;
    d += val6;
    ((u8 *)a2)[4] = 0x41;
    val2 = 0x64;
    ptr = (u16 *)(((u8 *)a2) + 0x18);
    *ptr = d;
    a2->unk6 = 0x14;
    a2->unk14 = *((s32 *)(a3 + 0x14));
    a2->unk8 = val2;
    val = 0xA;
    ptr2 = ((u8 *)a2) + val;
    val5 = 128;
    *((u16 *)ptr2) = 0;
    ((u8 *)a2)[5] = (p[0x194] & 0xF) + 0x8B;
    if (D_8001E262 >= 0) {
        func_8004C1B8(0xE, 1, 0xFFF, 0x7FF);
        *((s32 *)((&p[side * val5]) + 0xF0)) -= val2;
    } else {
        val3 = 1;
        func_8004C1B8(0xE, val3, 0x7FF, 0xFFF);
        *((s32 *)((&p[side * val5]) + 0xF0)) += val2;
    }
}
#endif

#if N2O_FUNCTION == 0x80039BC0
// 0x80039BC0
s16 D_8001E262;

typedef struct {
    u8 pad0[6];
    u16 flags;
    u8 pad8[0xC];
    s32 pos;
    u16 angle;
    u8 pad1A[6];
} Unk036;

s32 func_80039BC0(u8 *base, u8 *obj, s32 range)
{
    Unk036 *e;
    u32 type;
    u32 lo;
    u32 span;
    u16 i;
    u32 range2;
    s32 half;
    s32 full;

    type = obj[4];
    e = (Unk036 *)(base + 0x252C);
    if (type == 0x18) {
        lo = 0x80;
        span = (*(s16 *)(obj + 0xA) << 5) + 0x100;
    } else {
        lo = 0x80;
        span = 0x100;
        if (type == 8) {
            span = 0x400;
            lo = 0x200;
        }
    }
    i = 0;
    range2 = range << 1;
    half = *(s32 *)(base + 0x1C8) >> 1;
    full = half << 1;
    for (;; i++, e++) {
        int d;
        u32 a;
        u32 hi;

        if (i >= 2) {
            break;
        }
        if (e->flags & 0x2000) {
            continue;
        }
        if (!(e->flags & 0x10)) {
            continue;
        }
        d = e->pos;
        d += 0xC8;
        d -= *(s32 *)(obj + 0x14);
        if (d > half) {
            d -= full;
        }
        d = -d;
        if (d > half) {
            d -= full;
        }
        d += lo;
        if ((u32)d >= span) {
            continue;
        }
        a = *(u16 *)(obj + 0x18) - e->angle + (u32)range;
        hi = a >> 9;
        if (type == 0x32) {
            u32 bit = 1 << ((8 - hi) & 7);
            if (obj[5] & bit) {
                a = range << 1;
            } else {
                a &= 0x1FF;
                *(u32 *)(base + 0x2CC) = bit | (hi << 16);
            }
        }
        a &= 0xFFF;
        if (a >= range2) {
            continue;
        }
        a <<= 1;
        a -= range;
        if (a < range2) {
            if (*(s32 *)(base + (i << 7) + 0xAC) != 0) {
                switch (type) {
                case 5:
                case 6:
                case 7:
                case 9:
                case 10:
                case 11:
                case 19:
                case 22:
                case 24:
                case 27:
                case 33:
                case 39:
                case 43:
                case 44:
                case 45:
                    return i + 9;
                }
            }
            return i + 1;
        }
        D_8001E262 = a;
        return i + 9;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80039D94
// 0x80039D94

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_8004C3DC(s32); /* extern */

void func_80039D94(Unk159 *arg0, Unk160 *arg1) {
    u8 val1;

    arg0->unk6 = 0x10;
    arg0->unk8 = 1;
    arg0->unkA = 0;
    arg0->unkC = 0;
    arg0->unk4 = 0x69;
    if (arg1->unk34 == 5) {
        arg1->unk33 = (u8)(arg1->unk33 + 1);
    } else {
        if (arg1->unk36 == 5) {
            val1 = arg1->unk35 + 1;
            goto block_8;
        }
        if (arg1->unk33 == 0) {
            arg1->unk34 = 5U;
            arg1->unk33 = 1U;
        } else if (arg1->unk35 == 0) {
            arg1->unk36 = 5U;
            val1 = 1;
        block_8:
            arg1->unk35 = val1;
        }
    }
    func_8004C3DC(0x1B);
}
#endif

#if N2O_FUNCTION == 0x8003AD58
// 0x8003AD58
typedef struct { u8 a; u8 pad1; u8 b; u8 pad2[5]; } Unk018;
void update_effect_row_and_brighten_trail(u8 *arg0, u8 *arg1, s32 row, u32 col)
{
    Unk018 *base, *p, *q;
    u32 red, blue;
    s32 flags;
    s16 dir;
    arg1[0x12] = row;
    flags = arg0[0x23c] & 0xdb;
    red = arg1[5];
    if (red < 0xe9) {
        u16 v;
        red = *(s16 *)(arg1+8);
        v = *(u16 *)(arg1+0x18);
        if (red & 0x80) {
            v--;
            v -= red & 0x3f;
            dir = -1;
        } else {
            v++;
            v += red & 0x3f;
            dir = 1;
        }
        if (!flags) *(u16 *)(arg1+0x18) = v;
        base = (Unk018 *)(arg0 + ((row << 7) + 0x1634));
        col &= 15;
        p = &base[col];
        red = p->a;
        red += 30;
        if (red >= 256) red = 255;
        base -= 16;
        q = &base[col];
        p->a = red;
        red = q->a;
        blue = q->b;
        red += 30;
        blue += 40;
        if (red >= 256) red = 255;
        if (blue >= 256) blue = 255;
        row = dir;
        col -= row;
        col &= 15;
        q->a = red;
        q->b = blue;
        q = &base[col];
        red = q->a;
        blue = q->b;
        red += 15;
        blue += 20;
        if (red >= 256) red = 255;
        if (blue >= 256) blue = 255;
        col += row * 2;
        col &= 15;
        q->a = red;
        q->b = blue;
        q = &base[col];
        red = q->a;
        blue = q->b;
        red += 15;
        blue += 80;
        if (red >= 256) red = 255;
        if (blue >= 256) blue = 255;
        col -= row;
        col &= 15;
        base -= 16;
        base = &base[col];
        q->a = red;
        q->b = blue;
        red = base->a;
        red += 15;
        if (red >= 256) red = 255;
        base->a = red;
    }
}
#endif

#if N2O_FUNCTION == 0x8003AEE8
// 0x8003AEE8

void func_8003AEE8(u8 *arg0, u8 *arg1, s32 row, u32 col)
{
    Unk065 *base;
    Unk065 *p;
    Unk065 *q;
    u32 add;
    u32 a;
    u32 b;

    col &= 0xF;
    base = (Unk065 *)(arg0 + (row * 128 + 0x1534));
    p = &base[col];
    add = 0x78;
    add += col;
    add += (u32)base;
    add -= col;
    add -= (u32)base;
    add += col;
    add += (u32)base;
    add -= col;
    add -= (u32)base;
    add += col;
    add += (u32)base;
    add -= col;
    add -= (u32)base;
    a = p->a;
    add -= (*(u16 *)(arg1 + 8) & 7) << 4;
    b = p->b;
    a += add;
    b += 0x3C;
    if (a >= 0x100) a = 0xFF;
    if (b >= 0x100) b = 0xFF;
    col--;
    col &= 0xF;
    add >>= 1;
    p->a = a;
    p->b = b;

    p = &base[col];
    a = p->a;
    b = p->b;
    a += add;
    b += 0x1E;
    if (a >= 0x100) a = 0xFF;
    if (b >= 0x100) b = 0xFF;
    col += 2;
    col &= 0xF;
    p->a = a;
    p->b = b;

    q = &base[col];
    a = q->a;
    b = q->b;
    a += add;
    b += 0x1E;
    if (a >= 0x100) a = 0xFF;
    if (b >= 0x100) b = 0xFF;
    q->a = a;
    q->b = b;
}
#endif

#if N2O_FUNCTION == 0x8003AFD8
// 0x8003AFD8
typedef struct { u8 pad0; u8 a; u8 b; u8 pad[5]; } Unk019;

void func_8003AFD8(u8 *arg0, u8 *arg1, s32 row, u32 col)
{
    Unk019 *base;
    Unk019 *p;
    Unk019 *q;
    u32 add;
    u32 a;
    u32 b;

    col &= 0xF;
    base = (Unk019 *)(arg0 + (row * 128 + 0x1534));
    p = &base[col];
    add = 0x78;
    add += col;
    add += (u32)base;
    add -= col;
    add -= (u32)base;
    add += col;
    add += (u32)base;
    add -= col;
    add -= (u32)base;
    add += col;
    add += (u32)base;
    add -= col;
    add -= (u32)base;
    a = p->a;
    add -= (*(u16 *)(arg1 + 8) & 7) << 4;
    b = p->b;
    a += add;
    b += 0x5A;
    if (a >= 0x100) a = 0xFF;
    if (b >= 0x100) b = 0xFF;
    col--;
    col &= 0xF;
    add >>= 1;
    p->a = a;
    p->b = b;

    p = &base[col];
    a = p->a;
    b = p->b;
    a += add;
    b += 0x2D;
    if (a >= 0x100) a = 0xFF;
    if (b >= 0x100) b = 0xFF;
    col += 2;
    col &= 0xF;
    p->a = a;
    p->b = b;

    q = &base[col];
    a = q->a;
    b = q->b;
    a += add;
    b += 0x2D;
    if (a >= 0x100) a = 0xFF;
    if (b >= 0x100) b = 0xFF;
    q->a = a;
    q->b = b;
}
#endif

#if N2O_FUNCTION == 0x8003B0C8
// 0x8003B0C8

void func_8003B0C8(u8 *arg0, s32 arg1, s32 row, s32 col)
{
    Unk065 *base;
    Unk065 *p;
    Unk065 *q;
    register u32 add __asm__("$3");
    register u32 a __asm__("$5");
    register u32 b __asm__("$4");

    base = (Unk065 *)(arg0 + (row * 128 + 0x15B4));
    col &= 0xF;
    p = &base[col];
    add = 0x50;
    add -= (*(u16 *)(arg0 + 0x254) & 7) << 3;
    a = p->a + add;
    if (a >= 0x100) a = 0xFF;
    p->a = a;

    base -= 16;
    p = &base[col];
    a = p->a + add;
    b = p->b + 30;
    if (a >= 0x100) a = 0xFF;
    if (b >= 0x100) b = 0xFF;
    col--;
    col &= 0xF;
    add >>= 1;
    p->a = a;
    p->b = b;

    p = &base[col];
    a = p->a + add;
    b = p->b + 15;
    if (a >= 0x100) a = 0xFF;
    if (b >= 0x100) b = 0xFF;
    col += 2;
    col &= 0xF;
    p->a = a;
    p->b = b;

    p = &base[col];
    a = p->a + add;
    b = p->b + 15;
    if (a >= 0x100) a = 0xFF;
    if (b >= 0x100) b = 0xFF;
    col--;
    col &= 0xF;
    base -= 16;
    p->b = b;
    q = &base[col];
    p->a = a;

    a = q->a + add;
    if (a >= 0x100) a = 0xFF;
    q->a = a;
}
#endif

#if N2O_FUNCTION == 0x8003B784
// 0x8003B784
extern u8 D_8008F4AC[];
void weapon_pickup(u8 *s,u8 *pkt,s32 side) {
u8 *p,*e; u32 a,c,v,t;
if (!((Unk161 *)s)->unk364) {
 p=s+0x35A; if(side) p=s+0x35C;
 if(!p[1]) {p[1]=1;p[0]=1;}
}
t=((Unk162 *)pkt)->unk1C;
((Unk161 *)s)->unk2D0=2;
e=s+((side<<7)+0x80);
((Unk161 *)s)->unk2C4=t;
a=pkt[5]; c=e[0x34]; v=D_8008F4AC[a];
if(e[0x1E]==4) v+=v>>1;
if(c==a) {v+=e[0x33]; if(v>=100)v=99;}
else if(e[0x36]==a) {v+=e[0x35];e[0x35]=e[0x33];e[0x36]=c;if(v>=100)v=99;}
else {u32 old=e[0x33];e[0x36]=c;e[0x35]=old;}
e[0x33]=v;e[0x34]=a;
func_8004C3DC(22);
t=((Unk161 *)s)->unk194;
((Unk162 *)pkt)->unkA=25;pkt[4]=103;((Unk162 *)pkt)->unkC=0;((Unk162 *)pkt)->unk6=16;((Unk162 *)pkt)->unk8=t;
}
#endif

#if N2O_FUNCTION == 0x8003B8BC
// 0x8003B8BC
void func_80027C04(void *, void *);
void func_8004D72C(void *, s32, void *);
void func_8003B8BC(void *arg0, void *arg1, s32 arg2) {
    s8 *aux1;
    void *aux2;
    s8 *aux3;
    s32 tmp1;
    s8 *aux4;
    u8 *aux5;
    u16 tmp2;
    u16 tmp3;
    s8 *aux6;
    int aux7;
    void *tmp4;
    void *aux8;
    s8 *aux9;
    int aux10;
    s8 *aux11;
    int aux12;
    u8 aux13;
    char aux14;
    u8 tmp5;
    s8 *aux15;
    void *aux16;
    s32 aux17;
    void *tmp6;
    void *aux18;
    u8 *aux19;
    u16 aux20;
    void *aux21;
    u8 *aux22;
    s8 *aux23;
    s8 *aux24;
    void *tmp7;
    void *val1;
    u8 *aux25;
    void *aux26;
    s8 *aux27;
    int aux28;
    aux17 = arg2;
    if ((*((s32 *)(((s8 *)arg0) + 0x364))) == 0) {
        aux2 = arg0 + 0x35A;
        val1 = aux2;
        if (aux17 != 0) {
            val1 = arg0 + 0x35C;
        }
        if ((*((u8 *)(aux9 = ((s8 *)val1) + 1))) == 0) {
            aux6 = aux9;
            if (!arg1) {
                aux26 = (aux21 = val1);

                aux3 = aux6;

                aux24 = (s8 *)aux26;
                *((u8 *)aux3) = 1U;
                *((s8 *)(aux24 + 0)) = 6;
            } else {
                aux1 = (s8 *)val1;
                *(aux1 + 1) = 1U;
                *((s8 *)(aux1 + 0)) = 6;
            }
        }
    }
    if ((*((s32 *)(((s8 *)arg0) + 0x28C))) == 0) {
        tmp6 = arg0 + (2 * (aux17 * 12));
        aux15 = ((s8 *)tmp6) + 0x1F6;
        tmp5 = *((u8 *)aux15);
        aux13 = tmp5;
        aux5 = (u8 *)(((s8 *)tmp6) + 0x1F6);
        if (aux13 < 0xDU) {
            aux10 = tmp5 + 1;
            *aux5 = (u8)aux10;
        }
    }
    tmp3 = *((u16 *)(((s8 *)arg1) + 0xC));
    tmp5 = 3;
    aux18 = arg0;
    aux20 = *((u16 *)(((s8 *)arg1) + 0xC));
    if (tmp3 == 0x74) {
        tmp7 = arg0 + (aux17 << 7);
        aux4 = (s8 *)tmp7;
        aux25 = (u8 *)(aux4 + 0xB1);
        *aux25 = (u8)((*((u8 *)(((s8 *)tmp7) + 0xB1))) + 1);
    } else {
        /* FAKE: empty do{}while(0) kept: removing it changes the compiled code */
        if (aux20 == 0x7F) {
            aux8 = (tmp4 = arg0 + (((aux17 << 2) << 4) << 1));
            aux22 = (aux19 = (u8 *)(((s8 *)tmp4) + 0xB1));
            *aux22 = (u8)(tmp5 + (*((u8 *)(((s8 *)tmp4) + 0xB1))));
        } else if (aux20 == 0x92) {
            aux27 = (s8 *)(aux18 + (aux17 * 0x18));
            tmp1 = aux17 * 0x18;
            if ((*((u8 *)(aux27 + 0x1F4))) != 0) {
                func_80027C04(arg0, arg0 + (tmp1 + 0x1E0));
            }
        }
    }
    aux2 = arg1;
    tmp2 = *((u16 *)(((s8 *)aux2) + 0xC));
    *((s8 *)(((s8 *)aux2) + 4)) = 0x55;
    aux12 = 0;
    *((u16 *)(0xC + ((s8 *)aux2))) = aux12;
    aux16 = aux2;
    aux14 = 8;
    aux7 = 0x28;
    aux23 = (aux6 = (s8 *)aux16);
    *((s16 *)(aux6 + 6)) = 0x10;
    *((s16 *)((aux11 = aux23) + aux14)) = 0;
    *((u16 *)(aux23 + 0xA)) = tmp2;
    func_8004D72C(arg0, aux7, aux2);
}
#endif

#if N2O_FUNCTION == 0x8003BA04
// 0x8003BA04
typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 b5;
    u16 flags;
    u16 h8;
    u16 hA;
    u16 hC;
    u8 padE[5];
    u8 b13;
    s32 w14;
    u16 h18;
    u8 pad1A[6];
} Unk035;
void func_80027C84(u8 *, u8, s32);
void add_capped_counter_and_update_digits(u8 *, u8, s32);

void func_8003BA04(Unk067 *p, Unk035 *src, s32 mode)
{
    u8 *q;
    u32 i;
    Unk035 *e;
    u32 n;

    if (p->unk364 == 0) {
        q = ((u8 *)p) + 0x35A;
        if (mode != 0) q = ((u8 *)p) + 0x35C;
        if (q[1] == 0) {
            q[1] = 1;
            q[0] = 1;
        }
    }
    for (i = 0, e = (Unk035 *)(((u8 *)p) + 0x2F2C); i < 0x44; i++, e++) {
        if (!(e->flags & 0x10)) goto found;
    }
    e = 0;
found:
    if (e != 0) {
        e->b13 = 3;
        e->b4 = 0x4C;
        e->flags = 0x10;
        e->h8 = 4;
        e->hC = 0;
        e->hA = 100;
        e->w14 = src->w14;
        e->h18 = src->h18;
        e->b5 = src->b5;
    }
    n = src->b5 >> 1;
    src->b4 = 0x4C;
    src->flags = 0x10;
    src->hC = 0;
    src->h8 = 0x14;
    src->hA = 0x14;
    func_8004C504(9, (s32)src);
    n++;
    func_80027C84(p, mode, 100);
    add_capped_counter_and_update_digits(p, mode, n);
}
#endif

#if N2O_FUNCTION == 0x8003BB4C
// 0x8003BB4C
extern u32 D_8008F4D8[];

void func_8003BB4C(Unk067 *arg0)
{
    s32 i = 0;
    u32 *table = D_8008F4D8;
    u8 *p = ((u8 *)arg0) + 0xBC;

    do
    {
        *(u32 *)p = table[p[-0x1E]] / *(u32 *)((u8 *)&arg0->scaleFactor);
        i++;
        p += 0x80;
    } while (i < 2);

    arg0->unk1AC = 0xB4AA0 / arg0->scaleFactor;
    arg0->unk192 = 0xF1B30 / arg0->scaleFactor;
}
#endif

#if N2O_FUNCTION == 0x8003BBCC
// 0x8003BBCC
typedef struct { u8 pad[6]; u16 flags; u8 pad2[24]; } Unk029;

Unk029 *func_8003BBCC(Unk029 *p, u32 n) {
    u32 i;
    for (i = 0; i < n; i++, p++) {
        if (!(p->flags & 0x10)) return p;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8003BC10
// 0x8003BC10
void func_8003BC10(s32 arg0) {
    Unk067 *p = D_8008E87C;
    switch (arg0) {
    case 1:
        p->unk252 = 0x78;
        if (p->unk368 != 1 && p->unk20C != 0) {
            p->unk2552 |= 0x10;
        }
        p->unk130 = 1;
        p->unk2560 = p->unk2540;
        p->unk2532 &= 0x9FFF;
        p->unk128 = p->unkA8;
        break;
    case 0:
        p->unk252 = 0x82;
        p->unk2552 &= 0xFFEF;
        p->unk2532 &= 0x9FFF;
        p->unk20C = 0;
        break;
    case 2:
        p->unk252 = 0x82;
        p->unk2532 &= 0x9FFF;
        if (p->unk368 != 1 && p->unk20C != 0) {
            p->unk2552 |= 0x10;
        }
        p->unk130 = 1;
        p->unk2560 = p->unk2540;
        p->unk128 = p->unkA8;
        break;
    }
}
#endif

#if N2O_FUNCTION == 0x8003BD24
// 0x8003BD24
void func_80027C84(u8 *, s32, s32);
void add_capped_counter_and_update_digits(u8 *, s32, s32);
void func_8006D4B0(u8 *);

#define W(p, o) (*(s32 *)((u8 *)(p) + (o)))
#define H(p, o) (*(s16 *)((u8 *)(p) + (o)))
#define UH(p, o) (*(u16 *)((u8 *)(p) + (o)))
#define Unk007(p, o) (*(u8 *)((u8 *)(p) + (o)))

void func_8003BD24(u8 *p, s32 arg1)
{
    s32 i;
    s32 saved;
    s16 v;
    u8 *q;

    saved = W(p, 0x28C);
    q = p;
    W(p, 0x3B8) = 0;
    W(p, 0x3BC) = 0;
    W(p, 0x28C) = 0;
    v = W(p, 0x2B0) - 0x1A4;
    for (i = 0; i < 2; i++) {
        W(q, 0x84) = 0;
        W(q, 0x8C) = 0;
        W(q, 0x88) = 0;
        W(q, 0x90) = 0;
        Unk007(q, 0xB2) = 0;
        Unk007(q, 0xB1) = 0;
        Unk007(q, 0xB3) = 0;
        Unk007(q, 0xB4) = 0;
        Unk007(q, 0xB5) = 0;
        Unk007(q, 0xB6) = 0;
        H(q, 0x9C) = 0;
        H(q, 0xF8) = v;
        H(q, 0xFA) = v;
        W(p, i * 0x18 + 0x1E0) = 0;
        W(p, i * 0x18 + 0x1E4) = 0;
        Unk007(p, i * 0x18 + 0x1F4) = 3;
        Unk007(p, i * 0x18 + 0x1F6) = 0;
        H(p, i * 2 + 0x230) = 0;
        H(p, i * 2 + 0x238) = 0;
        H(p, i * 2 + 0x234) = 0;
        Unk007(p, i * 0xE + 0x258) = 0;
        Unk007(p, i * 0xE + 0x259) = 0;
        Unk007(q, 0xFF) = 0;
        Unk007(q, 0xEE) = 0;
        Unk007(q, 0xFE) = 0;
        Unk007(q, 0xF4) = 0;
        Unk007(q, 0xED) = 0;
        Unk007(q, 0xEF) = 0;
        func_80027C84(p, i & 0xFF, 0);
        add_capped_counter_and_update_digits(p, i & 0xFF, 0);
        q += 0x80;
    }
    H(p, 0x2532) = 0x10;
    Unk007(p, 0x130) = 1;
    W(p, 0x3F0) = 0x500;
    W(p, 0x3F4) = 0x500;
    W(p, 0x28C) = saved;
    H(p, 0x2534) = 0;
    H(p, 0x2554) = 0;
    H(p, 0x1A6) = 0;
    Unk007(p, 0xB0) = 0;
    H(p, 0x23C) = 0;
    H(p, 0x1C4) = 0;
    if (UH(p, 0x228) == 1) {
        H(p, 0x24A) = 0x82;
        H(p, 0x252) = 0x82;
    } else {
        H(p, 0x24A) = 0x82;
        H(p, 0x2A6) = 0x82;
    }
    UH(p, 0x2552) &= 0xFFEF;
    UH(p, 0x2532) &= 0xDFFF;
    if (arg1 == 0) {
        W(p, 0x2540) = 0;
        W(p, 0x2560) = 0;
        H(p, 0x2564) = UH(p, 0x2544) + 0x800;
    }
    W(p, 0x1D0) = W(p, 0x2540);
    func_8006D4B0(p);
}
#endif

#if N2O_FUNCTION == 0x8003BF18
// 0x8003BF18
extern s32 func_8004C4E0(s32);

void func_8003BF18(Unk163 *arg0) {
    u16 v;

    func_8004C4E0(0x1B);
    v = arg0->unk23C;
    arg0->unk424 = 0;
    arg0->unk426 = 0;
    arg0->unk23C = v | 0x200;
}
#endif

#if N2O_FUNCTION == 0x8003BF58
// 0x8003BF58
s32 func_8003BF18(void *);
s32 func_8004C4E0(s32);
s32 func_8004DE38(void *);
extern s16 D_8008E890;
typedef struct Unk_8003BF58 {
    char pad_00[0x10];  /* off 0x0 */
    s32 unk10;          /* off 0x10 */
    s32 unk14;          /* off 0x14 */
    char pad_18[0x34];  /* off 0x18 */
    s32 unk4C;          /* off 0x4C */
    char pad_50[0x16C]; /* off 0x50 */
    s16 unk1BC;         /* off 0x1BC */
    u16 unk1BE;         /* off 0x1BE */
    char pad_1C0[0x7C]; /* off 0x1C0 */
    u16 unk23C[1];      /* off 0x23C */
    char pad_23E[0x4A]; /* off 0x23E */
    u8 unk288;          /* off 0x288 */
    char pad_289[0x3];  /* off 0x289 */
    s32 unk28C;         /* off 0x28C */
    char pad_290[0x78]; /* off 0x290 */
    s32 unk308;         /* off 0x308 */
    char pad_30C[0xE];  /* off 0x30C */
    u8 unk31A;          /* off 0x31A */
    char pad_31B[0x31]; /* off 0x31B */
    s32 unk34C;         /* off 0x34C */
    char pad_350[0x8];  /* off 0x350 */
    u8 unk358;          /* off 0x358 */
    u8 unk359;          /* off 0x359 */
} Unk_8003BF58;

void func_8003BF58(u8 *arg0) {
    Unk_8003BF58 *p = (Unk_8003BF58 *)arg0;
    u16 flags;
    s32 value1, value2, value3;
    u16 t;
    s32 value4;
    value2 = p->unk14;
    value3 = p->unk10;
    flags = (*p->unk23C);
    value1 = value3 & ~value2;
    if (flags & 0x42)
        return;
    value3 = p->unk28C;
    if (value3 && (value1 & 0x4000) && value3 == 1) {
        p->unk28C = 2;
        func_8004C4E0(0x29);
    }
    if (p->unk308) {
        if ((value1 & 0x40000000) && (flags & 1) && (p->unk31A & 1)) {
            func_8004C4E0(0x1b);
            t = p->unk1BE + 1;
            p->unk1BE = t;
            if ((s16)t >= 3)
                p->unk1BE = 0;
        }
        if (value1 & 0x10000) {
            value1 = 0;
            if (flags & 1) {
                if (p->unk31A & 1) {
                    if (p->unk359 == 2) {
                        func_8004C4E0(0x29);
                        func_8004DE38(p);
                    } else if (!p->unk34C && p->unk4C <= 0) {
                        func_8003BF18(p);
                        p->unk31A = 9;
                    }
                }
            } else if (!p->unk28C) {
                if (flags & 0x42) {
                    if (p->unk31A & 1)
                        (*p->unk23C) &= 0xffbd;
                } else if (!p->unk34C) {
                    value4 = (*p->unk23C) | 2;
                    (*p->unk23C) = value4;
                    value4 = 1;
                    D_8008E890 = 0;
                setmode:
                    p->unk31A = value4;
                }
            }
        }
        if (value1 & 0x80000) {
            value1 = 0;
            if (flags & 0x20) {
                if (p->unk1BC)
                    p->unk1BC = 1;
            } else if (flags & 1) {
                if (p->unk31A & 1) {
                    func_8004C4E0(0x29);
                    func_8004DE38(p);
                }
            } else if (!p->unk288) {
                p->unk31A = 1;
                func_8004DE38(p);
            }
        }
    }
    if (value1 & 8) {
        value1 = 0;
        if (flags & 0x20) {
            if (p->unk1BC)
                p->unk1BC = 1;
        } else if (flags & 1) {
            if (!(p->unk31A & 1)) {
                func_8004C4E0(0x29);
                func_8004DE38(p);
            }
        } else if (!p->unk288) {
            p->unk31A = 0;
            func_8004DE38(p);
        }
    }
    if ((value1 & 0x4000) && (flags & 1) && !(flags & 0x200) && !(p->unk31A & 1)) {
        func_8004C4E0(0x1b);
        t = p->unk1BE + 1;
        p->unk1BE = t;
        if ((s16)t >= 3)
            p->unk1BE = 0;
    }
    if (value1 & 1) {
        if (flags & 1) {
            if (!(p->unk31A & 1) && !p->unk28C) {
                if (p->unk358 == 2) {
                    func_8004C4E0(0x29);
                    func_8004DE38(p);
                } else if (!p->unk34C && p->unk4C <= 0) {
                    func_8003BF18(p);
                    p->unk31A = 8;
                }
            }
        } else if (!p->unk28C) {
            if (flags & 0x42) {
                if (!(p->unk31A & 1))
                    (*p->unk23C) &= 0xffbd;
            } else if (!p->unk34C) {
                (*p->unk23C) |= 2;
                D_8008E890 = 0;
                p->unk31A = 0;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8003C390
// 0x8003C390
typedef struct { u8 pad[4]; u8 type,kind; s16 size,index; s16 padA; s16 zeroC; u8 padE[5];u8 state; s32 pos; s16 zero18; } Unk241;
extern s32 func_80051034();
extern Unk241 *func_8003BBCC();
void func_8003C390(Unk067 *a, s32 b, s32 pos, u8 kind) {
u8 bytes[8]; u8 n; u8 i; u8 value; u32 limit; Unk241 *p;
n=func_80051034(b,bytes);
if(a->unk290 && kind==2) {
pos+=a->posOffset;
pos+=a->unk3EC;
} else {
pos+=a->posZ;
pos+=a->unk3E8;
}
limit=*(u32 *)((u8 *)&a->unk1C8);
if((u32)pos>=limit) pos-=limit;
if(pos<0) pos+=limit;
i=0;
if(n) do {
if((u32)pos>=limit) pos-=limit;
p=func_8003BBCC(((u8 *)a)+0x27ec,0x72);
if(p) {
p->pos=pos;
pos+=0x800;
p->state=3;
p->zero18=0;
value=bytes[i];
p->type=0x49;
p->zeroC=0;
p->size=0x10;
p->kind=kind;
p->index=value;
}
i++;
} while(i<n);
}
#endif

#if N2O_FUNCTION == 0x8003C4D0
// 0x8003C4D0
extern s32 D_8008F574[];
extern s32 func_800567AC();
extern s32 func_8003C390();

void func_8003C4D0(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 p = arg0 + 0x434;
    func_800567AC(p, D_8008F574[arg3], arg1);
    func_8003C390(arg0, p, 0x1E00, (arg2 + 1) & 0xFF);
}
#endif

#if N2O_FUNCTION == 0x8003C544
// 0x8003C544
s32 D_8001E32C = 0;
extern s32 D_80084148;
extern s32 func_800567AC();
extern void func_8003C390();

void func_8003C544(Unk067 *a) {
    s32 v = D_8001E32C;
    u8 *s0;

    if (a->unk368 != 0) {
        v = D_80084148;
    }
    if (v != 0) {
        s0 = ((u8 *)a) + 0x434;
        func_800567AC(s0, v, a->unk74 + 1);
        func_8003C390(a, s0, 0x1E00, 0);
    }
}
#endif

#if N2O_FUNCTION == 0x8003C5B8
// 0x8003C5B8
void func_8003C5B8(Unk067 *state) {
    state->unk1BC = 0xC8;
    state->statusFlags |= 0x20;
}
#endif

#if N2O_FUNCTION == 0x8003C5D0
// 0x8003C5D0
s32 func_8003C4D0(void *, s32, s32, s32);
s32 func_8004C5F8(s32, s32);
s32 play_positional_sound(void *, s32, void *, s32);
/* FAKE: permuter temps (aux1) steer register allocation; do-while(0) wrapper changes block layout; register keyword steers allocation */
s32 link_object_group_or_award_bonus(void *arg0, void *arg1, s32 arg2) {
    void *stk1[4];
    void *val1;
    long val2;
    unsigned long val4;
    u32 tmp1;
    u8 *val5;
    u8 *val6;
    void **val7;
    void **val8;
    u8 tmp2;
    unsigned int val3;
    void *tmp3;
    s32 tmp4;
    u32 key;
    s32 offset;
    s32 reward;
    tmp1 = (*((u16 *)(((s8 *)arg1) + 0xC))) == 0x75;
    play_positional_sound(arg0, 0x2B, arg1, 0);
    val4 = 0;
    val1 = ((u8 *)arg0) + 0x292C;
    val8 = stk1;
    val6 = ((u8 *)arg0) + 0x2934;
    val2 = 0;
    key = *((u8 *)(((s8 *)arg1) + 8));
    for (; ((u32)val2) < 0x68; val2++, val1 = ((u8 *)val1) + 0x20) {
        if (((val1 != arg1) && (val6[val2 * 0x20 - 4] == 0x17)) && (val6[val2 * 0x20] == key)) {
            *val8++ = val1;
            if ((++val4) >= 4) {
                break;
            }
        }
    }
    if (val4 == 0) {
        if (tmp1) {
            val5 = (u8 *)arg0;
            val5 = val5 + 0xEF;
            if (arg2) {
                val5 = ((u8 *)arg0) + 0x16F;
            }
            tmp3 = ((u8 *)arg0) + (arg2 * 0x18);
            tmp2 = *((u8 *)(((s8 *)tmp3) + 0x1F6));
            tmp4 = *val5;
            reward = 0x2710;
            if (0xDU > tmp2) {
                tmp4 += 1;
                *val5 = tmp4;
                reward = tmp4 * reward;
                if ((*((s32 *)(((s8 *)arg0) + 0x28C))) == 0) {
                    *((u8 *)(((s8 *)((u32)tmp3)) + 0x1F6)) = tmp2 + 1;
                }

                func_8003C4D0(arg0, reward, arg2 & 0xFF, 4);

                func_8004C5F8(0x2D, 0x14);
            }
            return reward | 1;
        }
        return 1;
    } else {
        val1 = stk1[0];
        offset = ((s32)val1) - 0x252C;
        val7 = (void **)(offset - ((s32)arg0));
        if (tmp1) {
            tmp1 = 0;
        } else {
            tmp1 = 0x64;
        }
        val2 = 0;
        for (; val2 < val4;) {
            short flags;
            val1 = stk1[val2];
            flags = *((u16 *)(((s8 *)val1) + 8));
            val3 = ~0xF00;
            *((s16 *)(((s8 *)val1) + 0x1A)) = (s32)val7;
            *((u16 *)(((s8 *)val1) + 8)) = (flags & val3) + (val2 << 8);
            if (val2 == tmp1) {
                *((s16 *)(((s8 *)val1) + 0xC)) = (unsigned short)0x75;
            } else {
                *((s16 *)(((s8 *)val1) + 0xC)) = 0x46;
            }
            ++val2;
        }
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8003C7A0
// 0x8003C7A0
s32 D_8001E330 = 0;

void func_8003C7A0(s32 arg0, s32 arg1) {
    s32 tmp1;
    s32 tmp2;

    tmp1 = arg0 + 0x434;
    tmp2 = arg1 + 1;
    func_800567AC(tmp1, D_8001E330, tmp2);
    func_8003C390(arg0, tmp1, 0x3000, tmp2 & 0xFF);
}
#endif

#if N2O_FUNCTION == 0x8003C800
// 0x8003C800
void func_8003C800(Unk067 *arg0, s32 arg1) {
    u32 val1;
    u32 val2;
    u32 val3;
    s32 tmp1;

    if (arg1 != 0) {
        val1 = -4;
        if (arg0->lives != 0) {
            val1 = 4;
        }
    } else {
        val1 = 4;
        if (arg0->unk20C != 0) {
            val1 = -4;
        }
    }
    if (arg0->unk414 != 0) {
        val1 = 0;
    }
    tmp1 = arg0->unk7C;
    arg0->unk3E4 = val1;
    val2 = tmp1 + 0xB;
    val3 = val2;
    if ((s32)val1 > 0) {
        val2 = tmp1 - val1 * 0xB;
        if ((s32)val2 < 0x46) {
            val2 = 0x46;
        }
    } else if ((s32)val1 < 0) {
        val3 = tmp1 + val1 * 0xB;
        if ((s32)val3 < 0x46) {
            val3 = 0x46;
        }
    }
    *(u32 *)((s8 *)(void *)&arg0->approachTargetA) = val3;
    *(u32 *)((s8 *)(void *)&arg0->approachTargetB) = val2;
}
#endif

#if N2O_FUNCTION == 0x8003C8B8
// 0x8003C8B8
typedef struct {
    u8 pad0[4];
    u8 b4;
    u8 b5;
    s16 h6;
    s16 h8;
    s16 hA;
    s16 hC;
    u8 padE[5];
    u8 b13;
    s32 w14;
    u16 h18;
    u8 pad1A[6];
} Unk201;

typedef struct {
    u8 pad0[0x14];
    u8 b14;
    u8 pad15[3];
} Unk226;

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0xC];
} Unk14;

typedef struct {
    u8 pad0[0x4C];
    s32 w4C;            /* 0x4C */
    u8 pad50[0x30];
    s32 w80;            /* 0x80 */
    u8 pad84[0x18];
    u16 h9C;            /* 0x9C */
    u8 pad9E[0xA];
    s32 wA8;            /* 0xA8 */
    u8 padAC[0x41];
    u8 bED;             /* 0xED */
    u8 bEE;             /* 0xEE */
    u8 bEF;             /* 0xEF */
    u8 padF0[4];
    u8 bF4;             /* 0xF4 */
    u8 padF5[9];
    u8 bFE;             /* 0xFE */
    u8 padFF[0xC9];
    s32 w1C8;           /* 0x1C8 */
    u8 pad1CC[0x14];
    Unk226 q[2];           /* 0x1E0..0x20F */
    u8 pad210[0x18];
    u16 h228;           /* 0x228 */
    u8 pad22A[6];
    s16 h230[2];        /* 0x230 */
    s16 h234[2];        /* 0x234 */
    s16 h238[2];        /* 0x238 */
    u8 pad23C[0x1C];
    Unk14 u258[2];      /* 0x258..0x273 */
    u8 pad274[0xC];
    s16 h280;           /* 0x280 */
    u8 pad282[6];
    u8 b288;            /* 0x288 */
    u8 b289;            /* 0x289 */
    u8 pad28A[6];
    s32 w290;           /* 0x290 */
    u8 pad294[0x7D];
    u8 b311;            /* 0x311 */
    u8 pad312[4];
    u8 b316;            /* 0x316 */
    u8 pad317[0x35];
    s32 w34C;           /* 0x34C */
    s32 w350;           /* 0x350 */
    u8 pad354[6];
    u8 b35A;            /* 0x35A */
    u8 b35B;            /* 0x35B */
    u8 b35C;            /* 0x35C */
    u8 b35D;            /* 0x35D */
    u8 pad35E[6];
    s32 w364;           /* 0x364 */
    u16 h368;           /* 0x368 */
    u8 pad36A[0x1A];
    s16 h384;           /* 0x384 */
    s16 h386;           /* 0x386 */
    u8 pad388[0x60];
    s32 w3E8[2];        /* 0x3E8..0x3EF */
    u8 pad3F0[0x213C];
    Unk201 obj[2];       /* 0x252C..0x256B */
    u8 pad256C[0x280];
    u8 b27EC[4];        /* 0x27EC */
} Unk049;

extern s32 D_8001E328;

Unk201 *func_8003BBCC(void *, s32);
void func_8004C110(s32);
void func_8003C800(void);
void func_8003C390(void *, s32, s32, s32);
void func_80063D58(void *);
void func_8003C5B8(void *);

void func_8003C8B8(Unk049 *g, s32 idx, s32 arg2)
{
    Unk049 *p;
    Unk201 *obj;
    Unk201 *e;
    Unk226 *q;
    s32 lim;
    s32 pos;
    u16 ang;
    u8 *pkt;
    u32 val;

    if (g->w290 != 0) {
        func_8003C800();
    }
    if (g->b311 == 0) {
        g->h230[idx] = 0;
        g->h238[idx] = 0;
        g->h234[idx] = 0;
    }
    g->u258[idx].b1 = 0;
    p = (Unk049 *)((u8 *)g + (idx << 7));
    p->bEE = 0;
    p->bFE = 0;
    p->bEF = 0;
    p->bF4 = 0;
    p->bED = 0;
    if (p->h9C == 0) {
        if (g->h368 != 0) {
            g->b288 = 6;
            g->b289 = 5;
            g->h384 = 1;
            g->h386 = 0x800;
            return;
        }
        if (g->w364 == 0) {
            u8 *r = (u8 *)g + 0x35A;
            if (idx != 0) {
                r = (u8 *)g + 0x35C;
            }
            r[1] = 2;
            r[0] = 0x3F;
        }
        g->h280 = 0x64;
        obj = &g->obj[idx];
        e = func_8003BBCC(g->b27EC, 0x72);
        lim = g->w1C8;
        func_8004C110(0x10);
        if (e != 0) {
            e->b13 = 3;
            e->b4 = 0x4B;
            e->hC = 0;
            e->h8 = 0;
            e->hA = ((Unk049 *)((u8 *)g + (idx << 7)))->w80;
            e->b5 = idx;
            pos = obj->w14;
            ang = obj->h18;
            pos += 0x300;
            if (pos >= lim) {
                pos -= lim;
            }
            e->w14 = pos;
            e->h18 = ang;
            e->h6 = 0x10;
        }
        pkt = g->b27EC;
        e = func_8003BBCC(pkt, 0x72);
        pos = obj->w14;
        ang = obj->h18;
        if (e != 0) {
            e->b13 = 3;
            e->hC = 0x21;
            e->b4 = 0x45;
            e->h8 = 0;
            e->hA = ((Unk049 *)((u8 *)g + (idx << 7)))->w80;
            e->b5 = idx;
            e->w14 = pos;
            e->h18 = ang;
            e->h6 = 0x10;
        }
        e = func_8003BBCC(pkt, 0x72);
        if (e != 0) {
            e->b13 = 3;
            e->hC = 0x21;
            e->b4 = 0x47;
            e->h8 = 0x32;
            e->hA = ((Unk049 *)((u8 *)g + (idx << 7)))->w80 + 0xC8;
            e->b5 = 0;
            e->w14 = pos;
            e->h18 = ang;
            e->h6 = 0x10;
        }
        obj->h8 = 0x19;
        obj->h6 |= 0x2400;
        ((Unk049 *)((u8 *)g + (idx << 7)))->h9C = 0x2EE;
        if (g->w290 != 0) {
            obj->w14 -= 0xA00;
            if (obj->w14 < 0) {
                obj->w14 += g->w1C8;
            }
            g->w3E8[idx] -= 0xA00;
            ((Unk049 *)((u8 *)g + (idx << 7)))->wA8 = obj->w14;
        } else if (g->h228 != 1) {
            obj->w14 -= 0xA00;
            if (obj->w14 < 0) {
                obj->w14 += g->w1C8;
            }
            g->w3E8[0] -= 0xA00;
            g->wA8 = obj->w14;
        }
        q = &g->q[idx];
        val = q->b14;
        if (g->b288 != 0) {
            val = 2;
        }
        if (g->b316 == 0 && g->w34C == 0) {
            val--;
        }
        if (val == 0) {
            func_8003C390(g, D_8001E328, 0x1C00, (idx + 1) & 0xFF);
            q->b14 = 0;
            obj->h6 = 0;
            if (g->q[0].b14 + g->q[1].b14 == 0) {
                if (g->w34C != 0) {
                    g->w4C = g->w350;
                    func_80063D58(g);
                }
                func_8003C5B8(g);
            }
        } else {
            q->b14 = val;
        }
    } else {
        if ((u32)(arg2 - 0x20) < 2U && p->h9C >= 0x1F5) {
            p->h9C = 0x1F4;
        }
        if (g->w364 == 0) {
            if (idx == 0) {
                g->b35B = 1;
                g->b35A = 8;
            } else {
                g->b35D = 1;
                g->b35C = 8;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8003CCFC
// 0x8003CCFC
typedef struct {
    u8 count;
    u8 pad;
    u16 pos;
    u16 arr[5];
} Unk039;

extern void func_80027C84(void *, s32, s32);
extern void func_8004D72C(void *, s32, void *);

void func_8003CCFC(Unk067 *obj, Unk166 *out, u16 idx)
{
    Unk039 *e = (Unk039 *)((u8 *)&obj->unk258) + idx;
    u16 seed;

    if (idx < 2) {
        u16 n = e->pos;
        e->arr[n] = obj->unk254;
        n++;
        if (n >= 4) {
            n = 0;
        }
        e->pos = n;
        e->count++;
    }

    obj->unk1A4 -= 1;
    out->unkC = 0x24;
    out->unk8 = 0x20;
    out->unk6 = 0x214;
    ((u8 *)out)[5] = 0;
    seed = obj->rngSeed * 1509 + 41;
    obj->rngSeed = seed;
    out->unkA = seed;
    ((u8 *)out)[4] = 0x40;
    func_80027C84(obj, idx & 1, 0x14);
    func_8004D72C(obj, 0, out);
}
#endif

#if N2O_FUNCTION == 0x8003CE00
// 0x8003CE00
typedef struct { u8 type; u8 pad1[3]; u16 flags; u16 id; u8 pad8[0x18]; } Unk014;
void func_8003CE00(Unk067 *obj, s32 id)
{
    u32 i;
    u16 cnt8 = obj->unk1A8;
    u16 cnt0 = obj->unk1A0;
    s32 base = (s32)((u8 *)obj) + 0x2930;
    for (i = 0; i < 0x68; i++) {
        Unk014 *e = (Unk014 *)(base + i * 0x20);
        u8 t = e->type;
        if (t == 0x2C && e->id == id) {
            s32 f = id | 0x8000;
            cnt8++;
            cnt0++;
            e->flags = f;
            e->type = 0x2D;
        }
        if (t == 0x2B && e->id == id) {
            e->type = 0x2D;
        }
    }
    obj->unk1A0 = cnt0;
    obj->unk1A8 = cnt8;
}
#endif

#if N2O_FUNCTION == 0x8003CE88
// 0x8003CE88
/* Object record (0x20 bytes): the halfword at +8 is the id compared against the table. */
typedef struct Unk_8003CE88_2 {
    u8 pad_00[0x8]; /* off 0x0 */
    u16 unk8;       /* off 0x8 */
} Unk_8003CE88_2;

/* Table record (0x20 bytes): id halfword at +0; the tag byte of the record is at +0x1C. */
typedef struct Unk_8003CE88_3 {
    u16 unk0;        /* off 0x0 */
    u8 pad_02[0x1A]; /* off 0x2 */
    u8 unk1C;        /* off 0x1C */
    u8 pad_1D[0x3];  /* off 0x1D */
} Unk_8003CE88_3;

/* Slot entry at state + slot * 0x18: the state byte at +0x1F6. */
typedef struct Unk_8003CE88_4 {
    u8 pad_00[0x1F6]; /* off 0x0 */
    u8 unk1F6;        /* off 0x1F6 */
} Unk_8003CE88_4;

/* Game block fields used by this function. */
typedef struct Unk_8003CE88 {
    u8 pad_00[0xF4];              /* off 0x0 */
    u8 unkF4;                     /* off 0xF4 */
    u8 pad_F5[0x7F];              /* off 0xF5 */
    u8 unk174;                    /* off 0x174 */
    u8 pad_175[0x117];            /* off 0x175 */
    s32 unk28C;                   /* off 0x28C */
    u8 pad_290[0x2684];           /* off 0x290 */
    Unk_8003CE88_3 unk2914[0x69]; /* off 0x2914 */
} Unk_8003CE88;

s32 func_8003CE88(Unk_8003CE88 *state, u8 *entry, s32 slot) {
    u32 id = ((Unk_8003CE88_2 *)entry)->unk8;
    s32 matches = 0;
    Unk_8003CE88_3 *scan;
    u32 i;
    u8 *counter;
    Unk_8003CE88_4 *slotEntry;
    u32 slotState;
    u32 level;
    s32 result;

    if (id != 0) {
        u32 tag;
        i = 0;
        tag = 0x2D;
        scan = &state->unk2914[1];
        do {
            if (scan[-1].unk1C == tag && scan->unk0 == id) {
                matches++;
            }
            i++;
            scan++;
        } while (i < 0x68);
        if (matches != 1) {
            return 0;
        }
    } else {
        return 0;
    }
    counter = &state->unkF4;
    if (slot != 0) {
        counter = &state->unk174;
    }
    slotEntry = (Unk_8003CE88_4 *)((u8 *)state + slot * 0x18);
    slotState = slotEntry->unk1F6;
    level = *counter;
    result = 0x1770;
    if (slotState < 0xD) {
        level++;
        result = level * result;
        *counter = level;
        if (state->unk28C == 0) {
            slotEntry->unk1F6 = slotState + 1;
        }
        func_8003C4D0((u8 *)state, result, slot & 0xFF, 5);
        func_8004C5F8(0x30, 0x14);
    }
    return result;
}
#endif

#if N2O_FUNCTION == 0x8003F3A0
// 0x8003F3A0
void func_8003F3A0(s32 a0, u16 *out, s32 a2, s32 a3, u16 t) {
    u16 Unk001[4];
    u16 Unk007[4];
    s32 d;
    u16 v;
    u16 a;

    func_8003F1BC(a0, Unk001, a2);
    func_8003F1BC(a0, Unk007, a3);

    a = Unk001[0]; v = Unk007[0];
    d = (s16)(a - v);
    if (d != 0) v += (t * (s16)((a - v) << 4)) >> 13;
    out[0] = v;

    a = Unk001[2]; v = Unk007[2];
    d = (s16)(a - v);
    if (d != 0) v += (t * (s16)((a - v) << 4)) >> 13;
    out[2] = v;

    a = Unk001[1]; v = Unk007[1];
    d = (s16)(a - v);
    if (d != 0) v += (t * d) >> 9;
    out[1] = v;
}
#endif

#if N2O_FUNCTION == 0x8003F498
// 0x8003F498
u16 D_8001E398;
s32 D_8001FF44;
void func_80033690();
typedef struct {
  s32 next;
  u8 kind;
  u8 pad5;
  u16 attr;
  u16 pad8;
  u16 flagsA;
  u16 tex;
  u8 padE[6];
  u32 time;
  u16 x;
} Unk221;
Unk221 *func_8003BBCC(void *, s32);

void func_8003F498(Unk067 *obj, s32 arg1)
{
  Unk221 *p;
  s32 x, y;
  u32 z, lim;
  u32 n;
  u32 a;
  u16 seed;
  s32 t;

  if (obj->statusFlags & 0x2DB)
    return;
  D_8001E398++;
  D_8001E398 += arg1;
  func_80033690();
  x = obj->unk78;
  if (x != obj->unk7C)
  {
    if (x < obj->unk7C)
      y = x + 1;
    else
      y = x - 1;
    obj->unk78 = y;
  }
  obj->unk1C0 = 1;
  t = obj->countdownTimer;
  if (t == 0)
  {
    p = func_8003BBCC(((u8 *)obj) + 0x292C, 0x68);
    if (p == 0)
      return;
    z = *(u32 *)((u8 *)&obj->posZ);
    z += 0x3400;
    lim = *(u32 *)((u8 *)&obj->unk1C8);
    if (z >= lim)
      z -= lim;
    p->time = z;
    p->flagsA = 0;
    n = obj->unk378;
    if (D_8001FF44 & 1)
    {
      a = obj->rangeMax - obj->rangeMin;
      a -= 200;
      seed = obj->rngSeed * 1509 + 41;
      obj->rngSeed = seed;
      p->attr = 0x8830;
      p->tex = 0x80;
      p->kind = 0x2A;
      a *= seed;
      a >>= 16;
      a += 100;
    }
    else
    {
      a = obj->rangeMax - obj->rangeMin;
      a -= 100;
      seed = obj->rngSeed * 1509 + 41;
      obj->rngSeed = seed;
      p->attr = 0x883B;
      p->tex = 0x84;
      p->kind = 0x28;
      a *= seed;
      a >>= 16;
      a += 50;
    }
    n--;
    p->x = a + obj->rangeMin;
    D_8001FF44++;
    obj->countdownTimer = (n >> 2) - (n >> 5);
    if (n >= 0x31)
      obj->unk378 = n;
  }
  else
  {
    y = t - 1;
    obj->countdownTimer = y;
    if (arg1 && y)
      obj->countdownTimer = t - 2;
  }
}
#endif

#if N2O_FUNCTION == 0x8003F69C
// 0x8003F69C
s32 func_8003F69C(s32 a, s32 b, s32 c) {
    s32 r;
    if (a != b) {
        if (a >= b) {
            a--;
            r = c;
            if (a != b) a--;
        } else {
            a++;
            r = c;
            if (a != b) {
                a++;
                goto L;
            }
        }
    } else {
L:
        r = c;
    }
    if (r < a) return r;
    return a;
}
#endif

#if N2O_FUNCTION == 0x8003F6EC
// 0x8003F6EC
extern s32 func_8003F69C(s32, s32, s32);

void func_8003F6EC(char *arg0, s32 arg1, s32 arg2) {
    Unk067 *p = arg0;

    p->unk78 = func_8003F69C(arg1, arg2, arg1 + 2);
    p->approachValueA = func_8003F69C(p->approachValueA, p->approachTargetA, arg1);
    p->approachValueB = func_8003F69C(p->approachValueB, p->approachTargetB, arg1);
}
#endif

#if N2O_FUNCTION == 0x8003F758
// 0x8003F758
typedef struct {
    u8 pad0[0x74];
    s32 f74;
    s32 f78;
    s32 f7c;
    u8 pad80[0x1C0 - 0x80];
    s16 f1c0;
    u8 pad1c2[0x23C - 0x1C2];
    u16 f23c;
    u8 pad23e[0x288 - 0x23E];
    u8 f288;
    u8 f289;
    u8 pad28a[0x28C - 0x28A];
    s32 f28c;
    s32 f290;
    u8 pad294[0x2F4 - 0x294];
    s32 f2f4;
    u8 pad2f8[0x368 - 0x2F8];
    u16 f368;
    u8 pad36a[0x3D4 - 0x36A];
    s32 f3d4;
    s32 f3d8;
} Unk196;
extern void func_8003F498();
extern void func_80033690(Unk196 *, s32);
extern void func_8003F6EC(Unk196 *, s32, s32);
extern void func_80021980(Unk196 *, s32);
u16 D_8001E398;
void func_8003F758(Unk196 *o, s32 a) {
    Unk196 *ptr;
    int s2;
    Unk196 *ptr2;
    s32 s0;
    int val;
    int val2;
    s32 t;
    int val3;
    s32 val4;
    s32 val5;
    int val6;
    int val7;
    s32 f2f42;
    int val8;
    Unk196 *ptr3;
    if (o->f368 != 0) {
        func_8003F498();
        return;
    }
    val8 = (o->f23c & 0x2DB) != 0;
    if (val8) {
        return;
    }
    func_80033690(o, a);
    D_8001E398 = D_8001E398 + 1;
    val2 = 0xFFu;
    D_8001E398 = D_8001E398 + a;
    s0 = o->f7c;
    val5 = s0;
    s2 = val5;
    s0 = o->f78;
    if ((o->f290 != 0) & val2) {
        func_8003F6EC(o, s0, s2);
    } else {
        val4 = s0;
        if (s0 != s2) {
            val = s2;
            if (s0 < val) {
                val7 = s0 + 1;
                o->f78 = val7;
            } else {
                o->f78 = 1;
                o->f78 = val4 - o->f78;
            }
        }
    }
    ptr = o;
    if (o->f1c0 != 0) {
        return;
    }
    ptr2 = ptr;
    if (s2 != 0) {

        o->f3d4 = (o->f7c = 0);

        val3 = 0;
        o->f3d8 = val3;
    }
    if (s0 == 0) {
        val = 0;
        if (o->f28c == val) {
            o->f288 = 6;
            val6 = 5;
            ptr2->f289 = val6;
        } else {
            s2 = 0;
            f2f42 = ptr->f2f4;
            t = f2f42;
            (*ptr).f2f4 = ptr2->f2f4;
            ptr3 = ptr;
            ptr3->f2f4 = s2;
            func_80021980(ptr3, o->f74);
            o->f2f4 = t;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80040CA0
// 0x80040CA0
u32 *func_80040CA0(Unk164 *a0, u32 *p, u8 *ot, u32 idx) {
    u32 m, w, d;
    if (idx >= 0x13) {
        a0->unk31B = 0;
        return p;
    }
    m = *(u32 *)(ot + 0x74);
    p[0] = m | 0x3000000;
    p[1] = D_8008F4EC[idx];
    p[2] = 0;
    p[3] = a0->unk3D0 | 0xF00000;
    m = (u32)p & 0xFFFFFF;
    p += 4;
    w = m | 0x1000000;
    d = D_8008F6AC;
    m = (u32)p & 0xFFFFFF;
    p[0] = w;
    p[1] = d | 0x120;
    *(u32 *)(ot + 0x74) = m;
    p += 2;
    if (!(a0->unk23C & 0x2DB)) {
        a0->unk31B = idx + 1;
    }
    return p;
}
#endif

#if N2O_FUNCTION == 0x80041FD8
// 0x80041FD8
 void func_80041FD8(u32 *o,u32 a1,s32 a2,u32 a3,u32 a4,u32 a5,u32 a6){
s32 lo,hi,l,h; lo=(s16)a3;
lo += (s16)a4; lo += (s16)a5; lo /=3;
hi=a3+a4; hi+=a5; hi>>=16; hi/=3;
l=lo-(s16)a1; lo=(l*a2)>>8; l=lo;
h=((hi-((s32)a1>>16))*a2)>>8;
o[2]=(((a3>>16)+h)<<16)|(((a3&65535)+l)&65535);
o[5]=(((a4>>16)+h)<<16)|(((a4&65535)+l)&65535);
o[8]=(((a5>>16)+h)<<16)|(((a5&65535)+l)&65535);
o[11]=(((a6>>16)+h)<<16)|(((a6&65535)+l)&65535);
}
#endif

#if N2O_FUNCTION == 0x800420EC
// 0x800420EC
/* func_800420EC draft v1.00 — adapted from matched func_80041FD8 (same shape, 3 points) */
void func_800420EC(u32 *o, u32 a1, s32 a2, u32 a3, u32 a4, u32 a5)
{
    s32 lo, hi, l, h;
    lo = (s16)a3;
    lo += (s16)a4;
    lo += (s16)a5;
    lo /= 3;
    hi = a3 + a4;
    hi += a5;
    hi >>= 16;
    hi /= 3;
    l = lo - (s16)a1;
    lo = (l * a2) >> 8;
    l = lo;
    h = ((hi - ((s32)a1 >> 16)) * a2) >> 8;
    o[2] = (((a3 >> 16) + h) << 16) | (((a3 & 65535) + l) & 65535);
    o[5] = (((a4 >> 16) + h) << 16) | (((a4 & 65535) + l) & 65535);
    o[8] = (((a5 >> 16) + h) << 16) | (((a5 & 65535) + l) & 65535);
}
#endif

#if N2O_FUNCTION == 0x80045154
// 0x80045154
s32 D_8001E440;

void func_80045154(void) {
    char stack_var[8];
    s32 temp = 0xE1000200;
    
    stack_var[3] = 1;
    *(s32*)(stack_var + 4) = temp;
    D_8001E440 = temp;
}
#endif

#if N2O_FUNCTION == 0x8004517C
// 0x8004517C
typedef struct {
    u32 tag;
    u32 rgb;
    u32 xy0;
    u32 xy1;
    u32 xy2;
} Unk222;

Unk222 *func_8004517C(u8 *arg0, s32 arg1, Unk222 *arg2, u32 arg3) {
    s32 tmp = arg1 >> 1;
    u32 *ot = (u32 *)(arg0 + 0x74);
    u32 i;

    tmp &= 0x1FF;

    if (arg3 > 10) {
        arg3 = 10;
    }
    for (i = 0; i < arg3; i++) {
        u32 y = (tmp << 16) + i * 16;
        arg2->tag = *ot | 0x04000000;
        arg2->rgb = 0x20FFFFFF;
        arg2->xy0 = y;
        arg2->xy1 = y + 0x10;
        arg2->xy2 = y + 0x80000;
        *ot = (u32)arg2 & 0xFFFFFF;
        arg2++;
    }
    return arg2;
}
#endif

#if N2O_FUNCTION == 0x8004BAFC
// 0x8004BAFC
void func_8004BAFC(void* arg0, void* arg1) {
    s32 a = *(s32*)arg0;
    s32 b = *(((s32*)arg0)+1);
    *(s32*)arg1 = a;
    *(((s32*)arg1)+1) = b;
}
#endif

#if N2O_FUNCTION == 0x8004BB10
// 0x8004BB10
typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    u8 pad[0x1EC - 0xC];
    s32 count;
    s32 unk1F0;
    s32 arr[1];
} Unk208;
extern Unk208 *D_8008FF80;
s32 func_800761FC(void *);
s32 func_80076C6C(void *);
void func_8004BB10(void)
{
    Unk208 *p = D_8008FF80;
    s32 n;
    u32 i;
    if (p->unk8 != 0x430) {
        p->unk0 = 0;
    }
    if (p->unk0 != 0) {
        n = func_800761FC(&p->unk1F0);
        if (n < 0) {
            n = 0;
        }
        p->count = n;
        for (i = 0; i < n; i++) {
            p->arr[i] = func_80076C6C((u8 *)p + 0x1F4 + i * 4) + 10;
        }
        ((s32 *)((u8 *)p + (n << 2)))[0x1F4/4] = func_80076C6C(&p->unk1F0) + 10;
    }
}
#endif

#if N2O_FUNCTION == 0x8004BBE4
// 0x8004BBE4
extern char D_8008F6B4[];
extern char D_8008F6F4[];
extern char D_8008F8BC[];
extern char D_8008F914[];
s32 D_8001E6A8;
s16 D_8001E6AC;
s16 D_8001E6AE;
void func_8004BBE4(void) {
    func_8007A52C();
    func_80079944();
    func_8007A5CC(0xA, D_8008F8BC);
    func_8007BF2C(0);
    D_8001E6AC = 0x3FFF;
    D_8001E6AE = 0x3FFF;
    D_8001E6A8 |= 3;
    spu_set_common_attributes(D_8008F914);
    func_8007C40C(D_8008F6B4);
    if (func_8007ADDC(D_8008F6F4) != -1) {
        func_8007B78C(1);
        func_8007BACC(7);
    }
}
#endif

#if N2O_FUNCTION == 0x8004BC88
// 0x8004BC88
/* [agent=claude-11 model=claude-opus tier=claude] BEST=0 (23 insns) gp-rel lever: dropped extern on <=8B scalar so cc1 emits .comm and maspsx -G8 uses $gp (maspsx ignores .extern sizes) */
s32 D_8001E49C;
void func_8004BC88(void) {
    func_8007B78C(0);
    func_8007BACC(7);
    if (D_8001E49C != -1) {
        func_80071D2C(D_8001E49C);
        D_8001E49C = -1;
        func_80071CFC(-1);
    }
    func_8007A54C();
}
#endif

#if N2O_FUNCTION == 0x8004BFD4
// 0x8004BFD4
extern Unk065 D_8007F92C[];
extern u8 D_8008F948[];
u8 D_8001E734;
s32 func_8004BFD4(u16 *out, u16 *mask, s32 id) {
    s32 result;
    u8 byte_a;
    u8 byte_b;
    u8 byte_c;
    u16 *out_ptr;
    u8 byte_d;
    u8 byte_e;
    u8 byte_f;
    byte_a = (char)D_8007F92C[id].a;
    byte_e = (D_8007F92C + id)->b;
    byte_b = (byte_c = byte_e);
    if (0xFF == byte_a) {
        *mask = 0;
    } else {
        if (D_8008F948[byte_a] != (id & 0xFF)) {
            byte_a = 0xFF;
            *mask = 0;
        } else {
            *mask = 1 << byte_a;
        }
    }
    byte_f = byte_b;
    D_8007F92C[id].b = byte_a;
    byte_c = byte_b;
    if ((byte_f != 0xFF) && (D_8008F948[byte_c] == (id & 0xFF))) {
        D_8007F92C[id].a = byte_f;
        *out = 1 << byte_c;
        return 1;
    }
    byte_b = D_8001E734;
    byte_a = byte_b + 1;
    byte_f = 0x10;
    if (byte_a >= byte_f) {
        byte_a = 0;
    }
    D_8001E734 = byte_a;
    if ((1 << byte_b) == (*mask)) {
        byte_b = byte_a;
        byte_a = byte_b + 1;
        if (byte_a >= byte_f) {
            byte_a = 0;
        }
        if (byte_b) {
            if (id) {
                D_8001E734 = byte_a;
                result = 0;
            } else {
                D_8001E734 = byte_a;
                result = 0;
            }
        } else {
            D_8001E734 = byte_a;
        }
        result = 0;
        result = 0;
    }
    out_ptr = out;
    byte_d = byte_b;
    byte_f = result;
    D_8007F92C[id].a = byte_d;
    byte_c = id;
    D_8008F948[byte_d] = byte_c;
    *out_ptr = 1 << byte_d;
    byte_b = byte_f;
    return byte_b;
}
#endif

#if N2O_FUNCTION == 0x8004C110
// 0x8004C110
/* v5: v1 (struct-index .a batches early with E520/stk1) + raw-pointer .c read
   (the 4C424 form) to pin that load after the four stores. */
s32 D_8001E4A0;
s16 D_8001E4A8;
s16 D_8001E4AA;
u16 D_8001E4B4;
s32 D_8001E4BC;
struct Unk029 {
    s32 a;
    u16 b;
    u16 c;
};
extern struct Unk029 D_8007F928[];
extern u8 D_8007F92E[];
extern u8 D_8008F70C[];
void func_8004C110(s32 arg0) {
    u16 stk1;
    s32 a4;
    u16 stk2;
    u16 val;
    func_8004BFD4(&stk1, &stk2, arg0);
    func_8007BC7C(0, stk2 | stk1);
    func_8007B7DC(0, stk1);
    D_8001E4A8 = D_8001E520;
    D_8001E4AA = D_8001E520;
    a4 = D_8007F928[arg0].a;
    D_8001E4A0 = stk1;
    D_8001E4BC = a4;
    val = *(u16 *)(D_8007F92E + arg0 * 8);
    D_8001E4B4 = val;
    func_8007C40C(D_8008F70C);
    func_8007BC7C(1U, stk1);
}
#endif

#if N2O_FUNCTION == 0x8004C1B8
// 0x8004C1B8
typedef struct {
    s32 f0;
    s16 f4;
    u16 f6;
} Unk7F928;

extern s16 D_8008E886;
extern s32 D_8001E444;
extern volatile u32 D_8001E4A0;
extern volatile s16 D_8001E4A8;
extern s16 D_8001E4AA;
extern volatile u16 D_8001E4B4;
extern volatile s32 D_8001E4BC;
extern volatile Unk7F928 D_8007F928[];
extern u8 D_8008F70C[];

void func_8004C1B8(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    u16 stk1;
    u16 stk2;
    s32 scale;
    s32 mode;
    s32 tmp;

    scale = D_8008E886;
    func_8004BFD4(&stk1, &stk2, arg0);
    arg2 = (arg2 * scale) >> 5;
    arg3 = (arg3 * scale) >> 5;
    mode = D_8001E444;
    if (mode == 2) {
        arg3 = (arg2 + arg3) >> 1;
        arg2 = arg3;
    }
    func_8007BC7C(0, stk2 | stk1);
    if (arg1 & 1) {
        func_8007B7DC(1, stk1);
    } else {
        func_8007B7DC(0, stk1);
    }
    tmp = D_8007F928[arg0].f0;
    D_8001E4A8 = arg2;
    D_8001E4A0 = stk1;
    D_8001E4BC = tmp;
    D_8001E4B4 = D_8007F928[arg0].f6;
    if ((arg1 & 2) && (mode == 0)) {
        D_8001E4AA = -arg3;
    } else {
        D_8001E4AA = arg3;
    }
    func_8007C40C(D_8008F70C);
    func_8007BC7C(1, stk1);
}
#endif

#if N2O_FUNCTION == 0x8004C308
// 0x8004C308
s32 D_8001E444;
s32 D_8001E4A0;
s16 D_8001E4A8;
s16 D_8001E4AA;
u16 D_8001E4B4;
s32 D_8001E4BC;
struct Unk029 {
    s32 a;
    u16 b;
    u16 c;
};
extern struct Unk029 D_8007F928[];
extern u8 D_8008F70C[];
s32 func_8004C308(s32 arg0, s32 arg1) {
    u16 stk1;
    s32 a4;
    s32 val;
    u16 stk2;
    u16 c2;
    func_8004BFD4(&stk1, &stk2, arg0);
    func_8007BC7C(0, stk2 | stk1);
    func_8007B7DC(0, stk1);
    D_8001E4A8 = arg1;
    a4 = D_8007F928[arg0].a;
    D_8001E4A0 = stk1;
    D_8001E4BC = a4;
    if (D_8001E444 != 0) {
        func_8007B7DC(1U, stk1);
        D_8001E4AA = arg1;
    } else {
        D_8001E4AA = -(val = arg1);
    }
    c2 = D_8007F928[arg0].c;
    D_8001E4B4 = c2;
    func_8007C40C(D_8008F70C);
    return func_8007BC7C(1U, stk1);
}
#endif

#if N2O_FUNCTION == 0x8004C3DC
// 0x8004C3DC
extern u8 D_8007F928[];
extern u8 D_8007F92E[];
extern u8 D_8008F70C[];
extern u16 D_8007FB16;
extern u16 D_8007FA56;
extern u16 D_8008F790[];
s32 D_8001E4A0;
s16 D_8001E4A8;
s16 D_8001E4AA;
u16 D_8001E4B4;
s32 D_8001E4BC;
u32 D_8001E55C;

void func_8004C3DC(s32 arg0) {
    func_8004C308(arg0, D_8001E520);
}
#endif

#if N2O_FUNCTION == 0x8004C400
// 0x8004C400
extern s32 D_8001E520;
void func_8004C400(s32 arg0) {
    func_8004C308(arg0, (u32)D_8001E520 >> 1);
}
#endif

#if N2O_FUNCTION == 0x8004C424
// 0x8004C424
s32 func_8004BFD4(u16 *, u16 *, s32);
s32 func_8007B7DC(s32, s32);
s32 func_8007BC7C(s32, s32);
s32 func_8007C40C(void *);
extern u8 D_8007F928[];
extern u8 D_8007F92E[];
extern char D_8008F70C[];
s16 D_8001E4A8;
s16 D_8001E4AA;
s32 D_8001E4A0;
s32 D_8001E4BC;
s16 D_8001E4B4;
void func_8004C424(s32 arg0, s32 arg1) {
    s32 val;
    u16 stk1;
    s32 val2;
    unsigned int val3;
    u16 stk2;
    s32 tmp1;
    u16 val5;
    func_8004BFD4(&stk2, &stk1, arg0);
    func_8007BC7C(0, ((s32)stk1) | ((s32)stk2));

    val = 0;

    func_8007B7DC(val, (s32)stk2);
    tmp1 = *((s32 *)(((u8 *)D_8007F928) + (arg0 * 8)));
    val = arg1;
    D_8001E4A8 = val;
    D_8001E4AA = arg1;
    D_8001E4A0 = (s32)((val, stk2));
    val2 = (tmp1 = tmp1);
    val3 = 8;
    D_8001E4BC = val2;
    D_8001E4B4 = *((u16 *)(((u8 *)D_8007F92E) + (arg0 * val3)));
    func_8007C40C(D_8008F70C);
    func_8007B7DC(1, (s32)stk2);
    val5 = stk2;
    func_8007BC7C(val3 = 1, (s32)val5);
}
#endif

#if N2O_FUNCTION == 0x8004C4E0
// 0x8004C4E0
extern s32 D_8001E520;
s32 func_8004C424(s32, s32);

void func_8004C4E0(s32 arg0) {
    u32 value = (u32)D_8001E520 >> 1;

    func_8004C424(arg0, value);
}
#endif

#if N2O_FUNCTION == 0x8004C504
// 0x8004C504
s32 func_8004C424(s32, s32);
s32 func_8004C504(s32 a, s32 b) {
    func_8004C424(a, D_8001E520);
}
#endif

#if N2O_FUNCTION == 0x8004C528
// 0x8004C528
extern u16 D_8007FB16;

void func_8004C528(Unk165 *p, u32 a) {
    if (a != 0) {
        s32 v = p->unk384 - 1;
        a -= 0x80;
        if (v == 0) {
            if (a >= 0x270) {
                p->unk386 = a;
                D_8007FB16 = a;
                func_8004C504(0x3D, a);
            } else {
                p->unk386 = 0;
            }
            v = 0xC;
        }
        p->unk384 = v;
    }
}
#endif

#if N2O_FUNCTION == 0x8004C594
// 0x8004C594
/* [agent=claude-11 model=claude-opus tier=claude] BEST=0 (25 insns) gp-rel lever: dropped extern on <=8B scalar so cc1 emits .comm and maspsx -G8 uses $gp (maspsx ignores .extern sizes) */
u32 D_8001E55C;
extern u16 D_8007FA56;
extern u16 D_8008F790[];

void func_8004C594(s32 arg0, u32 arg1) {
    u32 tmp1;

    tmp1 = D_8001E55C;
    if (arg1 < 3) {
        if (tmp1 >= 3) {
            goto block_10;
        }
        return;
    }
block_10:
    D_8001E55C = arg1;
    if (arg1 >= 0x1C) {
        arg1 = 0x1B;
    }
    D_8007FA56 = D_8008F790[arg1];
    func_8004C504(0x25, arg1);
}
#endif

#if N2O_FUNCTION == 0x8004C5F8
// 0x8004C5F8
s32 D_8001E444;
s32 D_8001E4E0;
s16 D_8001E4E8;
s16 D_8001E4EA;
u16 D_8001E4F4;
s32 D_8001E4FC;
extern s32 D_8001E520;
struct Unk_8004C5F8 {
    s32 unk0;       /* off 0x0 */
    char pad_04[2]; /* off 0x4 */
    u16 unk6;       /* off 0x6 */
};
extern struct Unk_8004C5F8 D_8007F928[];
extern u8 D_8008F74C[];
void func_8004C5F8(s32 arg0, s32 arg1) {
    s32 bit = 1 << arg1;
    struct Unk_8004C5F8 *entry = &D_8007F928[arg0];
    struct Unk_8004C5F8 *ptr;
    s32 value_a4;
    s32 value;
    s32 value2;
    s32 value3;
    u16 value4;
    u16 *field_ptr;

    func_8007BC7C(0, bit);
    func_8007B7DC(1, bit);
    value_a4 = entry->unk0;
    value2 = D_8001E520;
    value = (D_8001E4E8 = value2);
    ptr = entry;
    value3 = D_8001E444;
    D_8001E4E0 = bit;
    field_ptr = &ptr->unk6;
    D_8001E4FC = value_a4;
    value4 = *field_ptr;
    D_8001E4F4 = value4;
    if (0 != value3) {
        D_8001E4EA = value2;
    } else {
        D_8001E4EA = (value_a4 = -value2);
        value3 = D_8001E444;
    }
    func_8007C40C(D_8008F74C);
    func_8007BC7C(1, bit);
}
#endif

#if N2O_FUNCTION == 0x8004C6AC
// 0x8004C6AC
/* v1.00 */
typedef struct {
    char pad_00[0x1C8]; /* off 0x0 */
    s32 unkF019;      /* off 0x1C8 */
    s32 unkF01A;      /* off 0x1CC */
    s32 unkF01B;      /* off 0x1D0 */
    char pad_1D4[0xBC]; /* off 0x1D4 */
    s32 unkF02B;      /* off 0x290 */
    char pad_294[4];    /* off 0x294 */
    s32 unkF02C;      /* off 0x298 */
} Unk_8004C6AC;

typedef struct {
    s32 unkF002;   /* off 0x0 */
    char pad_04[2]; /* off 0x4 */
    u16 unkF005;   /* off 0x6 */
} Unk_8004C6AC_2;

s32 D_8001E6F4;
s32 D_8001E6F8;
s16 D_8001E6FC;
s16 D_8001E6FE;
u16 D_8001E708;
s32 D_8001E710;
extern s16 D_8008E886[];
extern s32 D_8008F960[];
extern u8 D_8007F928[];

void func_8004C6AC(u8 *arg0, s32 arg1, s32 arg2) {
    Unk_8004C6AC *self = (Unk_8004C6AC *)arg0;
    u16 value_1;
    u16 value_2;
    unsigned int value_4;
    unsigned int value_5;
    s32 value_3;
    s32 *ptr;
    s16 value_7;
    ptr = &self->unkF01B;
    if (self->unkF02B != 0) {
        s32 value_8 = arg2;
        s32 value_9 = self->unkF01A;
        s32 value_10 = self->unkF019;
        arg2 -= self->unkF01B;
        if (arg2 < value_9) {
            arg2 += value_10;
        }
        value_8 -= self->unkF02C;
        if (value_8 < value_9) {
            value_8 += value_10;
        }
        if (value_8 < arg2) {
            arg2 = value_8;
        }
    } else {
        arg2 -= *ptr;
        if (arg2 < self->unkF01A) {
            arg2 += self->unkF019;
        }
    }
    value_3 = 0x3830 - arg2;
    if (value_3 >= 0x4000) {
        value_3 = 0x3FFF;
    }
    if (value_3 < 0) {
        return;
    }
    if (arg1 & 0x200) {
        arg1 -= 0x200;
        value_3 >>= 1;
    }
    if ((s16)func_8004BFD4(&value_1, &value_2, arg1) != 0) {
        func_8007BC7C(0, value_2 | value_1);
        if ((u32)(value_3 - 0x1B58) >= 0xBB9U) {
            func_8007B7DC(1, value_1);
        } else {
            func_8007B7DC(0, value_1);
        }
        value_3 = (value_3 * D_8008E886[0]) >> 5;
        arg0 = D_8008F960;
        D_8001E6F8 = 3;
        D_8001E6F4 = value_1;
        D_8001E6FC = value_3;
        D_8001E6FE = value_3;
        func_8007C40C(arg0);
        func_8007BC7C(1, value_1);
    } else {
        s32 value_11;
        Unk_8004C6AC_2 *entry;
        u16 value_12;
        s32 *ptr_2;
        u16 *ptr_3;
        u16 value_13;
        func_8007BC7C(0, value_2 | value_1);
        if ((u32)(value_3 - 0x1B58) >= 0xBB9U) {
            func_8007B7DC(1, value_1);
        } else {
            func_8007B7DC(0, value_1);
        }

        value_4 = D_8008E886[0];
        value_13 = value_1;
        D_8001E6F8 = 0x93;
        value_7 = value_4;
        value_5 = 3;
        entry = (Unk_8004C6AC_2 *)(D_8007F928 + (arg1 << value_5));
        ptr_2 = &entry->unkF002;
        ptr_3 = &entry->unkF005;
        value_11 = *ptr_2;
        value_12 = *ptr_3;
        value_3 = (value_3 * value_7) >> 5;
        D_8001E6F4 = value_13;
        D_8001E710 = value_11;
        D_8001E708 = value_12;
        D_8001E6FC = value_3;
        D_8001E6FE = value_3;
        func_8007C40C(D_8008F960);
        value_11 = value_1;
        func_8007BC7C(1, value_11);
    }
}
#endif

#if N2O_FUNCTION == 0x8004C8B4
// 0x8004C8B4
s32 D_8001E6A8;
s16 D_8001E6B8;
s16 D_8001E6BA;
s32 D_8001E6C0;
extern s16 D_8008E88C;
extern s32 D_8008F914;
extern s32 spu_set_common_attributes();

void func_8004C8B4(void) {
    D_8001E6B8 = 0x7FFF;
    D_8001E6BA = 0x7FFF;
    D_8001E6C0 = 1;
    D_8001E6A8 |= 0x2C0;
    if (D_8008E88C == 3) {
        D_8001E6BA = -0x7FFF;
    }
    spu_set_common_attributes(&D_8008F914);
}
#endif

#if N2O_FUNCTION == 0x8004C914
// 0x8004C914

s32 D_8001E6D8;
extern Unk065 D_8007F92C[];
extern u8 D_8008F948[];
extern s16 D_8008E886;

extern void func_80071BFC(void *, s32, s32);
extern void func_8004C8B4(void);

void func_8004C914(void)
{
    s32 n = D_8001E6D8;
    s32 i;

    for (i = 0; i < n; i++) {
        D_8007F92C[i].a = 0xFF;
        D_8007F92C[i].b = 0xFF;
    }
    func_80071BFC(D_8008F948, 0xFE, 0x10);
    D_8001E520 = (D_8008E886 * 0x3FFF) >> 5;
    func_8004C8B4();
}
#endif

#if N2O_FUNCTION == 0x8004C9A0
// 0x8004C9A0
void func_8004C9A0(s32 arg0) {
    func_8004C8B4();
    func_80076AC4(arg0);
}
#endif

#if N2O_FUNCTION == 0x8004C9D0
// 0x8004C9D0
extern s32 D_8001E7F8;
u32 func_8004C9D0(s32 arg0) {
    u32 val;
    int val2;
    int val3;
    u32 val4;
    int val5;
    u32 val6;
    int val7;
    u32 val8;
    int val9;
    s32 tmp1;
    u32 val11;
    u32 val12;
    int val13;
    int val14;
    int val15;
    int val16;
    int val17;
    val2 = D_8001E7F8;
    val2 = val2 * 0x5E5;
    val = (val12 = val13 * val13);
    val2 = val2 + 0x29;
    val16 = val2;
    val2 = val16 & 0xFFFF;
    val17 = val2;
    val14 = val17;
    val6 = val;
    val13 = val3;
    val11 = val6;

    val2 = val14;
    val12 = val11;
    val11 = val2;
    val4 = val12;
    val13 = val4;
    tmp1 = val11;
    val16 = arg0;
    val15 = val16;
    val3 = val15;
    val3 = tmp1;
    val9 = val13;
    val16 = val9;

    D_8001E7F8 = tmp1;
    val5 = 0x10;

    val9 = arg0;
    val8 = val5;
    val11 = val8;
    val7 = val9;

    val2 = tmp1 * val7;
    return ((u32)val2) >> val11;
}
#endif

#if N2O_FUNCTION == 0x8004CA0C
// 0x8004CA0C
extern s32 func_8004C9D0(s32);
s32 D_8001E790;
u8 D_8001E794;
extern u8 D_8008FA00[];
extern u8 *D_8008FF80;
extern s32 D_800903BC;

s32 func_8004CA0C(void)
{
    s32 n;
    s32 c;
    s32 i;
    u8 *tab;

    n = ((Unk185 *)D_8008FF80)->unk1EC;
    c = 2;
    if (D_800903BC != 0) {
        c = 3;
        n--;
    }
    if (n <= 0) {
        n = 1;
        c = 0;
    }
    D_8001E794 = 0;
    tab = D_8008FA00;
    for (i = 0; i < n; i++) {
        tab[i] = c++;
    }
    if (n >= 2) {
        for (i = 0; i < n; i++) {
            s32 a = func_8004C9D0(n);
            s32 b = func_8004C9D0(n);
            if (a != b) {
                u8 tmp = tab[a];
                tab[a] = tab[b];
                tab[b] = tmp;
            }
        }
    }
    D_8001E790 = n;
    return n;
}
#endif

#if N2O_FUNCTION == 0x8004CB04
// 0x8004CB04
s32 D_8001E6D8;
s32 D_8001E790;
s32 D_8001E49C;
s32 D_8001E780;
s32 D_8001E788;
s32 D_8001E7FC;
extern u8 D_8007F92C[];
extern u8 D_8007F92D[];
extern s16 D_8008E886;
extern u8 D_8008F948[];
extern u8 D_8008FA00[];
extern void func_8004C8B4(void);
extern void func_80071BFC(void *, s32, s32);
extern s32 func_8004CA0C(void);
extern void func_8004CB54(void);
extern s32 func_80071CEC(u32, s32, s32, void *);
extern void func_80071CFC(s32);
extern void func_80071D1C(s32);
extern void func_80071D2C(s32);
extern s32 func_80076708(s32, void *, s32);
extern void func_80076B68(s32, void *);

u8 func_8004CB04(void) {
    s32 v = D_8001E790;
    if (v != 0 || (v = func_8004CA0C()) != 0) {
        v--;
        D_8001E790 = v;
        return D_8008FA00[v];
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8004CB54
// 0x8004CB54
/* [agent=claude-11 model=claude-opus tier=claude] BEST=0 (8 insns) gp-rel lever: dropped extern on <=8B scalar so cc1 emits .comm and maspsx -G8 uses $gp (maspsx ignores .extern sizes) */
s32 D_8001E7FC;

s32 func_8004CB54(s32 arg0) {
    if ((arg0 & 0xFF) != 3) {
        return 0;
    }
    D_8001E7FC = 1;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8004CB74
// 0x8004CB74

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80071CEC(s32, s32, s32, s32 *); /* extern */
s32 func_80071CFC(s32);                  /* extern */
s32 func_80071D1C(s32);                  /* extern */
s32 func_80071D2C(s32);                  /* extern */
s32 func_80076708(s32, s32 *, s32);      /* extern */
s32 func_80076B68(s32, s32 *);           /* extern */
extern s32 D_8001E49C;
extern s32 D_8001E780;
extern s32 D_8001E788;
extern s32 D_8001E7FC;
extern s32 func_8004CB54;

s32 func_8004CB74(s32 arg0, s32 arg1) {
    s32 stk1;
    s32 tmp1;

    if (D_8001E49C != -1) {
        func_80071D2C(D_8001E49C);
        func_80071CFC(D_8001E49C);
    }
    D_8001E7FC = 0;
    func_80076B68(arg1, &stk1);
    if (func_80076708(arg0 & 0xFF, &stk1, 0) == 1) {
        D_8001E788 = D_8001E780;
    }
    tmp1 = func_80071CEC(0xF0000003, 0x40, 0x1000, &func_8004CB54);
    D_8001E49C = tmp1;
    if (tmp1 != -1) {
        func_80071D1C(tmp1);
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8004CC34
// 0x8004CC34
struct Unk_8004CC34_2 {
    char pad_00[0x1EC]; /* off 0x0 */
    s32 unk1EC[1];      /* off 0x1EC */
};
struct Unk_8004CC34 {
    char pad_00[0x23C]; /* off 0x0 */
    u16 unk23C;         /* off 0x23C */
    char pad_23E[0x4A]; /* off 0x23E */
    u8 unk288;          /* off 0x288 */
    char pad_289[0x91]; /* off 0x289 */
    u8 unk31A;          /* off 0x31A */
};
s32 D_8001E788;
s32 func_8004CB04();
void func_8004CB74(s32, s32);
void func_8004CEDC(s16, s32);
void func_8004DE38(void *);
s32 func_8007844C(void *, void *);
s32 func_800795EC(s32);
void func_8004BB10();
s32 D_8001E780;
s32 D_8001E78C;
s32 D_8001E7FC;
s32 D_8001E800;
s32 D_8001E804;
s32 D_8001E808;
s32 D_8001E80C;
s32 D_8001E810;
u32 D_8001E814;
s32 D_8001FF60;
extern s16 D_8008E88E;
extern char D_8008F89C[];
extern char D_8008F8AC[];
extern char *D_8008FF80;
extern s32 D_800903BC;
void func_8004CC34(struct Unk_8004CC34 *arg0) {
    s32 stk1[5];
    int aux1;
    u16 aux2;
    u8 *aux3;
    s32 aux4;
    s32 *aux5;
    s32 *aux6;
    int aux7;
    s32 aux8;
    char *aux9;
    s32 aux10;
    u16 *aux11;
    unsigned int aux12;
    int aux13;
    int aux14;
    int aux15;

    D_8001FF60 += 1;
    if (!(D_8001FF60 & 0x1F)) {
        aux1 = 0;
        aux15 = func_800795EC(1);
        if (aux15 == 0x10) {

            D_8001E788 = 0;
            aux14 = 1;
            D_800903BC = 0;

            D_8001E814 = aux14;
        }
        if (D_8001E814 != aux1) {
            aux12 = aux15;
            if (aux12 == 2) {
                if ((0 == arg0->unk288) && (!((arg0->unk23C) & 0x2DB))) {
                    D_8001E788 = 0;
                    func_8004DE38(arg0);
                    arg0->unk31A = 8;
                }
                D_8001FF60 = 0x1F;
                D_8001E814 += 1;
                if (D_8001E814 >= 5) {
                    if (func_8007844C(stk1, D_8008F89C) == 0) {
                        D_800903BC = 0;
                    } else {
                        D_800903BC = 1;

                        aux7 = func_8007844C(stk1, D_8008F8AC);
                        aux7 = aux7 == 0;

                        if (aux7) {

                            D_800903BC = 2;
                        }
                    }
                    func_8004BB10();
                    if (0 != (((struct Unk_8004CC34_2 *)D_8008FF80)->unk1EC[0])) {
                        if (D_8001E804 || D_8001E788) {
                            aux2 = (aux13 = arg0->unk23C);
                        } else {
                            aux2 = (aux13 = arg0->unk23C);
                        }
                        if (!((aux8 = (aux4 = aux2)) & 1)) {
                            func_8004CEDC(D_8008E88E, 0);
                        } else {
                            func_8004CEDC(D_8008E88E, 1);
                        }
                    }
                    D_8001E814 = 0;
                }
            } else {
                D_8001FF60 = 0x1F;
            }
        }
    }
    aux15 = 4;

    aux7 = 0;
    if (((D_8001E788 != aux7) && (!(arg0->unk23C & 1))) && (D_8001E7FC != aux7)) {
        if (D_8001E800 != 0) {
            aux8 = D_8001E808;
            aux8 = aux8 + 1;
            if (D_8001E80C < aux8) {

                aux8 = D_8001E804;
            }
            aux9 = D_8008FF80;
            {
                s32 *s = ((struct Unk_8004CC34_2 *)aux9)->unk1EC;
                aux13 = s[aux8];
            }
            D_8001E808 = aux8;
            D_8001E810 = aux8;
            D_8001E780 = aux13;
        } else {
            if (D_8001E78C != aux7) {
                aux9 = D_8008FF80;
                aux4 = func_8004CB04();
                {
                    s32 *s = ((struct Unk_8004CC34_2 *)aux9)->unk1EC;
                    aux8 = s[aux4];
                }
                D_8001E810 = aux4;
                D_8001E780 = aux8;
            }
        }
        func_8004CB74(3, D_8001E780);
    }
}
#endif

#if N2O_FUNCTION == 0x8004CE84
// 0x8004CE84
void func_8004CE84(s32 arg0) {
    s8 sp10;

    sp10 = 3;
    func_80076978(0xE, &sp10, 0);
    func_80071DBC(0);
    func_80071DBC(3);
    func_8004CB74(3, arg0);
}
#endif

#if N2O_FUNCTION == 0x8004CEDC
// 0x8004CEDC
s32 D_8001E780, D_8001E788, D_8001E78C, D_8001E800, D_8001E804, D_8001E808, D_8001E80C, D_8001E810;
extern s32 *D_8008FF80;
extern s32 D_800903BC;
void func_8004CA0C(void);
s32 func_8004CB04(void);
void func_8004CE84(s32);
void func_8004CEDC(s32 a, s32 b) {
    s32 *p = D_8008FF80;
    s32 s0;
    s32 s1 = (s32)p;
    s32 s2;
    D_8001E788 = 0;
    if (a < 0)
        return;
    s0 = 1;
    if (a == 1) {
        D_8001E78C = a;
        func_8004CA0C();
        a = func_8004CB04();
        if (a == 0)
            return;
        goto block_2;
    } else
        D_8001E78C = 0;
block_2: {
    s32 t0 = p[0x1EC / 4] + 1;
    if (t0 < a) {
        a = t0;
        if (s0 && a == 1)
            return;
    }
}
    if (a == 0) {
        D_8001E800 = 1;
        s0++;
        if (D_800903BC)
            s0++;
        D_8001E804 = (s0 = s0);
        D_8001E808 = s0;
        D_8001E810 = s0;
        s1 = p[0x1EC / 4] + 1;
        D_8001E80C = s1;
        D_8001E780 = ((s32 *)((u8 *)p + (s0 << 2)))[0x1EC / 4];
    } else {
        D_8001E780 = ((s32 *)((u8 *)p + (a << 2)))[0x1EC / 4];
        D_8001E800 = 0;
        D_8001E810 = a;
    }
    if (b) {
        D_8001E788 = D_8001E780;
        return;
    }
    func_8004CE84(D_8001E780);
}
#endif

#if N2O_FUNCTION == 0x8004D010
// 0x8004D010
s32 D_8001E788;
extern s32 func_8004CE84();

void func_8004D010(void) {
    if (D_8001E788 != 0) {
        func_8004CE84(D_8001E788);
    }
}
#endif

#if N2O_FUNCTION == 0x8004D038
// 0x8004D038
s32 D_8001E788;
s32 D_8001E7FC;
s32 D_8001E810;
s32 D_8001E444;
u8 D_8001E818;
extern s16 D_8008E88A;
extern s16 D_8008E88E;
extern u8 *D_8008FF80;
extern s32 D_8008F9A4[];
s32 func_800766A0(s32, s32 *);
s32 func_8004CE84(s32);
s32 func_8004C9A0(u8 *);
s32 func_8004C8B4(void);
s32 func_8004CEDC(s32, s32);
s32 func_80076978(s32, u8 *, u8 *);
s32 func_80076C6C(u8 *);
s32 func_80076708(s32, s32, s32);

void func_8004D038(void) {
    u8 a[8];
    u8 b[8];
    u8 c[8];
    if (D_8001E788 != 0) {
        if (func_80076978(0x11, 0, a) != 0) {
            b[2] = 0;
            b[0] = a[5];
            b[1] = a[6];
            D_8001E788 = func_80076C6C(b);
        }
        c[0] = 0;
        func_80076708(9, 0, 0);
        func_80076978(0xE, c, 0);
    }
}
#endif

#if N2O_FUNCTION == 0x8004D0B0
// 0x8004D0B0

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8004D038();                            /* extern */

void func_8004D0B0(void) {
    func_8004D038();
}
#endif

#if N2O_FUNCTION == 0x8004D0D0
// 0x8004D0D0
s32 D_8001E788;
s32 D_8001E7FC;
s32 D_8001E810;
s32 D_8001E444;
u8 D_8001E818;
extern s16 D_8008E88A;
extern s16 D_8008E88E;
extern u8 *D_8008FF80;
extern s32 D_8008F9A4[];
s32 func_800766A0(s32, s32 *);
s32 func_8004CE84(s32);
s32 func_8004C9A0(u8 *);
s32 func_8004C8B4(void);
s32 func_8004CEDC(s32, s32);
s32 func_80076978(s32, u8 *, u8 *);
s32 func_80076C6C(u8 *);
s32 func_80076708(s32, s32, s32);

struct Unk_8008FF80 {
    char pad_00[0x1EC]; /* off 0x0 */
    s32 unk1EC;         /* off 0x1EC */
};

void func_8004D0D0(void) {
    s32 value;
    if (D_8001E788 != 0) {
        func_800766A0(0, &value);
        func_8004CE84(D_8001E788);
        if (((struct Unk_8008FF80 *)D_8008FF80)->unk1EC < D_8001E810) {
            D_8001E7FC = 1;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8004D12C
// 0x8004D12C
s32 D_8001E788;
s32 D_8001E7FC;
s32 D_8001E810;
s32 D_8001E444;
u8 D_8001E818;
extern s16 D_8008E88A;
extern s16 D_8008E88E;
extern u8 *D_8008FF80;
extern s32 D_8008F9A4[];
s32 func_800766A0(s32, s32 *);
s32 func_8004CE84(s32);
s32 func_8004C9A0(u8 *);
s32 func_8004C8B4(void);
s32 func_8004CEDC(s32, s32);
s32 func_80076978(s32, u8 *, u8 *);
s32 func_80076C6C(u8 *);
s32 func_80076708(s32, s32, s32);

void func_8004D12C(void) {
    u8 sp[4];
    u32 v = (D_8008E88A * 0x83C) / 256;
    if (v >= 0x100) {
        v = 0xFF;
    }
    sp[0] = v;
    sp[1] = 0;
    sp[2] = v;
    sp[3] = 0;
    if (D_8001E444 == 2) {
        sp[1] = v;
        sp[3] = v;
    }
    func_8004C9A0(sp);
    func_8004C8B4();
    func_8004CEDC(D_8008E88E, 0);
}
#endif

#if N2O_FUNCTION == 0x8004D1C0
// 0x8004D1C0
s32 D_8001E560;
s32 D_8001E564;
s32 D_8001E57C;
s32 D_8001E580;
s16 D_8001E778;
s32 D_8001FF64;
extern s32 D_8007FAC0[];
extern u8 D_8008F7CC[];

void func_8004D1C0(s32 arg0) {
    if (arg0 == 0) {
        D_8001FF64 = 0;
        D_8001E778 = 0x14;
        func_8007BC7C(0, 0xC0000);
    } else {
        s32 v = 0x40000;
        s32 x = D_8007FAC0[0];
        D_8001FF64 = 1;
        func_8007BC7C(0, 0xC0000);
        D_8001E560 = v;
        D_8001E564 = 0x10093;
        D_8001E57C = x;
        D_8001E580 = x;
        func_8007C40C(D_8008F7CC);
        v = 0x80000;
        x = D_8007FAC0[0];
        D_8001E564 = 0x10093;
        D_8001E560 = v;
        D_8001E57C = x;
        D_8001E580 = x;
        func_8007C40C(D_8008F7CC);
        func_8007BC7C(1, 0xC0000);
        func_8007B7DC(1, 0x80000);
    }
}
#endif

#if N2O_FUNCTION == 0x8004D2A8
// 0x8004D2A8
void func_8004D2A8(void) {
    func_8004C914();
    func_80071BFC(&D_8008F9A4, 0, 0x40);
    func_8004D1C0(0);
    func_8004D1C0(1);
}
#endif

#if N2O_FUNCTION == 0x8004D2EC
// 0x8004D2EC
void func_8004D2EC(s32 arg0) {
    s32 *p = &D_8008F9A4;
    s32 i = 0;
    while (1) {
        if (arg0 == *p) {
            *p = 0;
            return;
        }
        i++;
        p += 2;
        if (i >= 8) {
            return;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8004D328
// 0x8004D328
u8 D_8001E818;
s32 *func_8004D328(void) {
    s32 *p = D_8008F9A4;
    s32 i = 0;
    while (1) {
        s32 v = *p;
        i++;
        if (v == 0) return p;
        if (i >= 8) break;
        p += 2;
    }
    {
        u32 o = D_8001E818;
        p = (s32 *)((u32)D_8008F9A4 + o * 8);
        i = o + 1;
    }
    if (i >= 8) i = 0;
    D_8001E818 = i;
    return p;
}
#endif

#if N2O_FUNCTION == 0x8004D384
// 0x8004D384
typedef struct {
    u8 *obj;
    u8 id;
    u8 kind;
    u16 vol;
} Unk240;

extern u8 D_8007F92C[];
extern u8 D_8008F9AA[];
extern s16 D_8008E888;
extern u8 D_8008F820[];
extern u8 D_8008F860[];
s32 D_8001E444;
s32 D_8001FF64;
u16 D_8001E5B4;
u16 D_8001E5F4;
void func_8004CC34(void);
void func_8007C38C_set_table_entry_and_warmup(s32, s32, s32);

void func_8004D384(Unk067 *obj)
{
    u32 i;
    Unk240 *e;
    s32 d;
    s32 v;
    s32 l;
    s32 s;
    s32 g;
    s32 a, b, t, z;
    u8 *p;
    u8 *q;
    u8 *fields = D_8008F9AA;
    s32 id, kind;

    func_8004CC34();
    e = (Unk240 *)D_8008F9A4;
    i = 0;
    g = D_8001E444;
    for (; i < 8; i++, e++) {
        if (e->obj != 0) {
            if (*(u16 *)(e->obj + 6) & 0x10) {
                kind = fields[i * 8 - 1];
                id = fields[i * 8 - 2];
                if (id != D_8007F92C[kind * 8]) {
                    e->obj = 0;
                    continue;
                }
                v = *(u16 *)(fields + i * 8);
                d = (obj->worldPos >> 1) - *(s16 *)(e->obj + 0x1C);
                if (d > 0) {
                    if (d > 0xC0) d = 0xC0;
                    d = 0xFF - d;
                    d = (d * v) >> 8;
                    if (d > 0x3FFE) d = 0x3FFF;
                    if (g == 2) {
                        v = (v + d) >> 1;
                        d = v;
                    }
                    func_8007C38C_set_table_entry_and_warmup(id, (s16)v, (s16)d);
                } else {
                    d = -d;
                    if (d > 0xC0) d = 0xC0;
                    d = 0xFF - d;
                    d = (d * v) >> 8;
                    if (d > 0x3FFE) d = 0x3FFF;
                    if (g == 2) {
                        v = (v + d) >> 1;
                        d = v;
                    }
                    func_8007C38C_set_table_entry_and_warmup(id, (s16)d, (s16)v);
                }
            } else {
                e->obj = 0;
            }
        }
    }
    if (D_8001FF64 != 0) {
        s = D_8008E888;
        t = (obj->unk80 << 9) / 70;
        t += 0x100;
        if (t < 0) t = 0;
        p = D_8008F820;
        if (t != D_8001E5B4) {
            D_8001E5B4 = t;
            func_8007C40C(p - 0x14);
        }
        l = obj->unk84 * 2 + 0x2000;
        if (l > 0x3FFF) l = 0x3FFF;
        z = obj->unk2548;
        d = (obj->worldPos >> 1) - z;
        if (d > 0) {
            if (d > 0xC0) d = 0xC0;
            d = 0xFF - d;
            d = (d * l) >> 8;
            if (d >= l) d = l;
            v = (l * s) >> 4;
            d = (d * s) >> 5;
            if (g == 2) {
                v = (v + d) >> 1;
                d = v;
            }
            func_8007C38C_set_table_entry_and_warmup(0x12, (s16)v, (s16)d);
        } else {
            d = -d;
            if (d > 0xC0) d = 0xC0;
            d = 0xFF - d;
            d = (d * l) >> 8;
            if (d >= l) d = l;
            v = (l * s) >> 4;
            d = (d * s) >> 5;
            if (g == 2) {
                v = (v + d) >> 1;
                d = v;
            }
            func_8007C38C_set_table_entry_and_warmup(0x12, (s16)d, (s16)v);
        }
        d = obj->unk1D6;
        t = obj->unk1D4;
        if (d < 0) d = -d;
        if (t < 0) t = 0;
        d += t;
        t = d;
        a = (t * s) << 17;
        a >>= 16;
        func_8007C38C_set_table_entry_and_warmup(0x13, a, a);
        a = D_8001E5F4;
        z = t << 4;
        b = a - 900;
        t = z - b;
        t >>= 3;
        p = D_8008F860;
        if (t != 0) {
            D_8001E5F4 = a + t;
            func_8007C40C(p - 0x14);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8004D72C
// 0x8004D72C
s32 D_8001E444;
s32 D_8001E520;
s32 D_8001E6F4;
s32 D_8001E6F8;
s16 D_8001E6FC;
s16 D_8001E6FE;
u16 D_8001E708;
s32 D_8001E710;

extern s16 D_8008E886[];
extern s32 D_8008F960[];
extern u8 D_8007F92C[];
extern u8 D_8007F928[];

s32 *func_8004D328(void);
void func_8007BE3C(s32 *);

typedef struct Unk_8004D72C {
    u8 *unk00; /* off 0x0 */
    u8 unk04;  /* off 0x4 */
    u8 unk05;  /* off 0x5 */
    s16 unk06; /* off 0x6 */
} Unk_8004D72C;
typedef struct Unk_8004D72C_2 {
    char pad_00[0x1C8];  /* off 0x0 */
    s32 unk1C8;          /* off 0x1C8 */
    s32 unk1CC;          /* off 0x1CC */
    s32 unk1D0;          /* off 0x1D0 */
    char pad_1D4[0xBC];  /* off 0x1D4 */
    s32 unk290;          /* off 0x290 */
    char pad_294[4];     /* off 0x294 */
    s32 unk298;          /* off 0x298 */
    char pad_29C[0x134]; /* off 0x29C */
    s32 unk3D0;          /* off 0x3D0 */
} Unk_8004D72C_2;

typedef struct Unk_8004D72C_3 {
    char pad_00[0x14]; /* off 0x0 */
    s32 unk14;         /* off 0x14 */
    char pad_18[4];    /* off 0x18 */
    s16 unk1C;         /* off 0x1C */
} Unk_8004D72C_3;

typedef struct Unk_8004D72C_4 {
    u8 unk0[4];     /* off 0x0 */
    char pad_04[2]; /* off 0x4 */
    u16 unk6;       /* off 0x6 */
} Unk_8004D72C_4;

void func_8004D72C(Unk_8004D72C_2 *arg0, s32 arg1, Unk_8004D72C_3 *arg2) {
    u16 stk1;
    u16 stk2;
    s32 a0;
    s32 s1;
    s32 s2;
    Unk_8004D72C *ptr;
    s32 v1;
    s32 value0;
    s32 value3;
    s32 result;
    s32 value5;
    s32 *ptr2;

    if (arg0->unk290 != 0) {
        s32 value4 = arg2->unk14;
        s32 a2 = arg0->unk1CC;
        s32 a1 = arg0->unk1C8;
        a0 = value4 - arg0->unk1D0;
        if (a0 < a2) {
            a0 += a1;
        }
        value4 -= arg0->unk298;
        if (value4 < a2) {
            value4 += a1;
        }
        if (value4 < a0) {
            a0 = value4;
        }
    } else {
        a0 = arg2->unk14 - arg0->unk1D0;
        if (a0 < arg0->unk1CC) {
            a0 += arg0->unk1C8;
        }
    }

    s1 = 0x3830 - a0;
    if (s1 >= 0x4000) {
        s1 = 0x3FFF;
    }
    if (s1 <= 0) {
        return;
    }

    if (arg1 & 0x200) {
        arg1 -= 0x200;
        s1 >>= 1;
    }

    s1 = (s1 * D_8008E886[0]) >> 5;
    s2 = D_8001E520;
    ptr = (Unk_8004D72C *)func_8004D328();

    v1 = ((u32)arg0->unk3D0 >> 1) - arg2->unk1C;
    if (v1 > 0) {
        if (v1 >= 0xC1) {
            v1 = 0xC0;
        }
        v1 = 0xFF - v1;
        value0 = (v1 * s1) >> 8;
        if (value0 >= s2) {
            value0 = s2;
        }
        value3 = s1;
    } else {
        v1 = -v1;
        if (v1 >= 0xC1) {
            v1 = 0xC0;
        }
        v1 = 0xFF - v1;
        value3 = (v1 * s1) >> 8;
        if (value3 >= s2) {
            value3 = s2;
        }
        value0 = s1;
    }

    result = (s16)func_8004BFD4(&stk1, &stk2, arg1);
    if (ptr != NULL) {
        ptr->unk00 = (u8 *)arg2;
        ptr->unk06 = s1;
        ptr->unk05 = arg1;
        ptr->unk04 = D_8007F92C[arg1 << 3];
    }

    func_8007BC7C(0, stk2 | stk1);
    value5 = D_8001E444;
    if ((u32)(s1 - 0x1B58) >= 0xBB9U) {
        func_8007B7DC(1, stk1);
    } else {
        func_8007B7DC(0, stk1);
    }

    if (value5 == 2) {
        value0 = (value3 + value0) >> 1;
        value3 = value0;
    }

    ptr2 = D_8008F960;
    D_8001E6FC = value3;
    D_8001E6FE = value0;
    D_8001E6F4 = stk1;
    if (result != 0) {
        D_8001E6F8 = 3;
        func_8007BE3C(ptr2);
    } else {
        Unk_8004D72C_4 *entry;
        s32 w;
        u16 h;

        D_8001E6F8 = 0x93;
        entry = (Unk_8004D72C_4 *)(D_8007F928 + (arg1 << 3));
        w = *(s32 *)entry->unk0;
        h = entry->unk6;
        D_8001E710 = w;
        D_8001E708 = h;
        func_8007BE3C(ptr2);
    }
}
#endif

#if N2O_FUNCTION == 0x8004D9D0
// 0x8004D9D0
extern s16 D_8008E886;
extern u8 D_8007F928[];
extern u8 D_8008F960[];
extern void func_8007BE3C(void *);
s32 D_8001E444;
s32 D_8001E6F4;
s32 D_8001E6F8;
s16 D_8001E6FC;
s16 D_8001E6FE;
u16 D_8001E708;
s32 D_8001E710;

void func_8004D9D0(void *arg0, s32 arg1, void *arg2) {
    s32 v = ((*(u32 *)((char *)arg0 + 0x3D0)) >> 1) - *(s16 *)((char *)arg2 + 0x1C);
    s32 scale = D_8008E886 * 528;
    s32 lim = D_8001E520;
    s32 a;
    s32 b;
    u16 stk1;
    u16 stk2;
    s32 s3;
    s32 t444;
    u8 *e;
    s32 ta;
    u16 t;
    u16 tc;

    if (v > 0) {
        if (v > 0xC0)
            v = 0xC0;
        v = 0xFF - v;
        a = (v * scale) >> 8;
        b = scale;
        if (a >= lim)
            a = lim;
    } else {
        v = -v;
        if (v > 0xC0)
            v = 0xC0;
        v = 0xFF - v;
        b = (v * scale) >> 8;
        if (b >= lim)
            b = lim;
        a = scale;
    }
    s3 = (s16)func_8004BFD4(&stk2, &stk1, arg1);
    t444 = D_8001E444;
    func_8007BC7C(0, stk1 | stk2);
    func_8007B7DC(1, stk2);
    if (t444 == 2) {
        a = (b + a) >> 1;
        b = a;
    }
    t = stk2;
    arg0 = D_8008F960;
    D_8001E6FC = b;
    D_8001E6FE = a;
    D_8001E6F4 = t;
    if (s3 != 0) {
        D_8001E6F8 = 3;
    } else {
        D_8001E6F8 = 0x93;
        e = D_8007F928 + arg1 * 8;
        ta = *(s32 *)e;
        tc = *(u16 *)(e + 6);
        D_8001E710 = ta;
        D_8001E708 = tc;
    }
    func_8007BE3C(arg0);
}
#endif

#if N2O_FUNCTION == 0x8004DB58
// 0x8004DB58
extern s16 D_8008E886;
extern u8 D_8008F968[];
extern u8 D_8007F928[];
s32 D_8001E444;
s32 D_8001E6F4;
s16 D_8001E6FC;
s16 D_8001E6FE;
s32 D_8001E6F8;
s32 D_8001E710;
s16 D_8001E708;
void func_8007BE3C(void *);
/* FAKE: permuter temps (new_var) steer register allocation; no-op expressions steer instruction selection/scheduling; volatile locals force loads/stores; do-while(0) wrapper changes block layout; register keyword steers allocation */
void play_positional_sound(u8 *game, int flags, u8 *src, s32 mode) {
    s32 *limit_ptr;
    u8 *table;
    s32 *limit_addr;
    s32 dist_x;
    s32 dist_y;
    u16 entry_word;
    s32 *entry;
    u8 *src_b;
    unsigned int pos_offset;
    u8 *src_ref;
    s32 *step_ptr;
    long max_level;
    s32 max_dist;
    s32 *limit_slot;
    s32 scale;
    u8 *sound_table;
    int zero_arg;
    unsigned int reverse_flag;
    u8 *pos_ptr;
    s32 half;
    s32 found;
    s32 max_copy;
    s32 scaled;
    unsigned short ret16;
    s32 ret;
    int shift;
    s32 active;
    s32 entry_off;
    int scaled_copy;
    u16 x;
    u16 y;
    s32 pos_z;
    u32 *world_pos;
    int zero_val;
    s32 step;
    int posz_off;
    s32 vol_r;
    s32 pan_diff;
    s32 vol_l;
    int atten_copy;
    int sfx_index;
    s32 atten_copy2;
    s32 atten;
    unsigned dir;
    s32 sfx_state;

    src_ref = src;
    limit_slot = &((Unk067 *)game)->unk1CC;
    half = 0;
    posz_off = 0x1D0;

    if (((Unk067 *)game)->unk290 != half) {
        pos_z = *((s32 *)(src_ref + 0x14));
        dist_x = pos_z - ((Unk067 *)game)->posZ;
        pos_ptr = game + 0x298;
        step = ((Unk067 *)game)->unk1C8;
        if ((*limit_slot) > dist_x) {
            dist_x += step;
        }
        pos_offset = ((Unk067 *)game)->posOffset;
        dist_y = pos_z - pos_offset;
        src_b = src_ref;
        if (((*((s32 *)(src_b + 0x14))) - (*((s32 *)pos_ptr))) < ((Unk067 *)game)->unk1CC) {
            dist_y += step;
        }
        if (dist_y < dist_x) {
            dist_x = dist_y;
        }
    } else {
        dist_x = (*((s32 *)(src + 0x14))) - ((Unk067 *)game)->posZ;
        limit_addr = &((Unk067 *)game)->unk1CC;
        limit_ptr = limit_addr;
        if (dist_x < (*limit_addr)) {
            step_ptr = &((Unk067 *)game)->unk1C8;
            dist_x = dist_x + (*step_ptr);
        }
    }
    if (mode & 1) {
        scale = 0x363C;
        if (dist_x >= 0x363DU) {
            max_dist = scale;
            shift = (max_copy = max_dist);
            dist_x = shift;
        }
    }
    dist_x = 0x3830 - dist_x;

    if ((0x4000 - 1) < dist_x) {
        dist_x = 0x3FFF;
    }
    if (0 < dist_x) {
        if (flags & 0x200) {
            flags -= 0x200;
            if (sfx_state) {
                dist_x >>= 1;
            } else {
                dist_x >>= 1;
            }
        }
        atten = dist_x;
        world_pos = &((Unk067 *)game)->worldPos;
        pan_diff = ((s32)((*world_pos) >> 1)) - (*((s16 *)(src + 0x1C)));
        scaled = atten * D_8008E886;
        scaled_copy = scaled;
        scale = ((scaled_copy >> 3) >> 1) >> 1;
        half = pan_diff;
        max_level = D_8001E520;
        if (half > 0) {
            if (half >= 0xC1) {
                half = 0xC0;
            }
            half = 0xFF - half;
            vol_r = (half * scale) >> 8;
            vol_l = scale;
            if (vol_r >= max_level) {
                vol_r = max_level;
            }
        } else {
            half = -half;
            if (half >= 0xC1) {
                half = 0xC0;
            }
            half = 0xFF - half;
            vol_l = (half * scale) >> 8;
            vol_r = scale;
            if (vol_l >= max_level) {
                vol_l = max_level;
            }
        }
        ret = func_8004BFD4(&x, &y, flags);
        ret16 = ret;
        active = D_8001E444;
        found = (s16)ret16;
        sfx_state = active;
        atten_copy = atten;
        func_8007BC7C(0, y | x);
        if (sfx_state) {
            if (((u32)(atten - 0x1B58)) < 0xBB9U) {
                scaled = 1 * 0;
                func_8007B7DC(scaled, x);
            } else {
                func_8007B7DC(1, x);
            }
        } else {
            atten_copy2 = atten;
            zero_val = 0;
            if (0x2711 <= ((s32)atten_copy)) {
                func_8007B7DC(0, x);
            } else if ((0x1B58 > atten_copy2) != 0) {
                vol_r = -vol_r;
                zero_arg = 0;

                func_8007B7DC((unsigned long long)zero_arg, x);

            } else {
                func_8007B7DC(1, x);
            }
        }
        if (half) {
            shift = 1;
        } else {
            shift = 1;
        }
        if (sfx_state == 2) {
            if (shift) {
                vol_l = (vol_r = (vol_l + vol_r) >> shift);
            }
        }
        D_8001E6F4 = x;
        if ((reverse_flag = mode & 2) && (sfx_state == zero_val)) {
            vol_r = -vol_r;
        }
        D_8001E6FC = vol_l;
        D_8001E6FE = vol_r;
        sound_table = D_8008F968;
        if (found) {
            D_8001E6F8 = 3;
            func_8007BE3C(sound_table - 8);
        } else {
            sfx_index = 2;
            sfx_index = (flags * sfx_index) * 2;
            entry_off = sfx_index * 2;
            table = sound_table;
            D_8001E6F8 = 0x93;
            dir = *(entry = (s32 *)(D_8007F928 + entry_off));
            entry_word = *((u16 *)((u8 *)entry + 6));
            D_8001E710 = dir;
            D_8001E708 = entry_word;
            func_8007BE3C(table - 8);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8004DE38
// 0x8004DE38
typedef struct { char b[16]; } Unk012;
extern Unk012 D_8008E884;
extern s16 D_8008E888;
extern Unk012 D_8008FA88;
extern void func_8004C914(void);
extern void func_8004D0B0(void);
extern void func_8004D0D0(void);
extern void func_8004D384(void *);

void func_8004DE38(Unk067 *p)
{
    s32 v = p->statusFlags;
    v ^= 1;
    if (v & 1) {
        if (p->stateCode == 0) {
            D_8008FA88 = D_8008E884;
            D_8008E888 = 0;
            func_8004C914();
            func_8004D384(p);
            func_8004D0B0();
            p->statusFlags = v;
        }
    } else {
        v = v & ~0x200;
        D_8008E884 = D_8008FA88;
        func_8004C914();
        func_8004D384(p);
        func_8004D0D0();
        p->statusFlags = v;
    }
}
#endif

#if N2O_FUNCTION == 0x8004EE10
// 0x8004EE10
extern u8 D_8007ED1C[];
u32 *render_object_trail(u32 *ot, u32 *p, u8 *obj, u32 dist) {
    u32 k;
    u32 val;
    s32 n;
    unsigned int val2;
    s32 xy;
    u8 flags;
    u8 *tbl;
    s32 uv;
    u32 ang;
    u8 val3;
    s32 scale;
    s32 c;
    s32 s;
    int val4;
    u32 col;
    u32 col0;
    s32 i;
    int val5;
    int val6;
    u8 *e;
    u32 *ptr;
    u32 d;
    int val7;
    s32 x;
    u32 val8;
    u8 *ptr2;
    u32 *o;
    u32 prev;
    xy = *((s16 *)(obj + 8));
    ptr2 = obj + 0xA;
    k = *((s16 *)ptr2);
    d = dist;
    flags = obj[5];
    n = xy;
    xy = *((s32 *)(obj + 0x1C));

    k = k >> 8;
    o = (tbl = D_8007ED1C + ((flags & 6) * 256));
    uv = 0x3DAF - ((((u32)n) >> 1) & 0xF);
    ang = n << 6;
    if (d < 200) {
        d = 200;
    }
    scale = 0x138800 / d;
    c = ((s32 *)D_80085D9C)[ang & 0xFFF];
    s = c >> 16;
    c <<= 16;
    c >>= 16;
    c = c * scale;
    s = s * scale;
    col = 0x2E404040;
    c >>= 18;
    s >>= 18;
    if (flags & 8) {
        u32 v = flags & 0xF0;
        if (flags || scale || k) {
            v >>= 2;
            v = (v | (v << 8)) | (v << 16);
            col -= v;
        } else {
            v >>= 2;
            v = (v | (v << 8)) | (v << 16);
            col -= v;
        }
        if (col & 0x800000) {
            return p;
        }
        col0 = col;
    } else {
        col0 = 0x2E407080;
    }
    i = 0;
    while (1) {
        if (i >= 16) {
            break;
        }
        n -= 6;
        k &= 0xF;
        val8 = k;
        e = tbl - (-(val8 * 32));
        dist = *((s16 *)(e + 0xA));
        k--;
        if (n < (0 + 1)) {
            break;
        }
        if (dist == 0) {
            break;
        }
        if (dist < 0x3700) {
            d = dist;
            if (d < 800) {
                d = 800;
            }
            scale = 0x138800 / d;
            x = xy & 0xFFFF;
            d = xy >> 16;
            p[2] = (d - s) << 16;
            p[2] = p[2] | ((x - c) & 0xFFFF);
            p[4] = ((d + s) << 16) | ((x + c) & 0xFFFF);
            c = ((s32 *)D_80085D9C)[ang & 0xFFF];
            s = 16;
            s = c >> s;
            c <<= 16;
            c >>= 16;
            c = c * scale;
            dist >>= 5;
            p[7] = uv + 0xF;
            val7 = 0;
            val6 = 3;
            s = s * scale;
            p[val6] = uv + 0x4FE30000;
            p[5] = uv + 0x380600;
            p[9] = 0x60F + uv;
            xy = *((s32 *)(e + 0x1C));
            x = xy & 0xFFFF;
            d = xy >> 16;
            c >>= 18;
            val4 = 18;
            val = d;
            s >>= val4;
            p[6] = ((val - s) << 16) | ((x - c) & 0xFFFF);
            p[8] = ((val + s) << 16) | (((xy & 0xFFFF) + c) & 0xFFFF);
            o = ot + dist;
            ptr = o;
            prev = *ptr;
            ang += 800;
            if (val5 = i == val7) {
                p[1] = col0;
            } else {
                p[1] = col;
            }
            p[0] = 0x9000000;
            p[0] = prev | p[0];
            val2 = 0;
            *ptr = ((u32)p) & 0xFFFFFF;
            p += 10;
            col += 0xFFF9F9FA;
            if (col & 0x800000) {
                break;
                do {
                } while (val2);
            }
        }
        i++;
    }

    return p;
}
#endif

#if N2O_FUNCTION == 0x800504CC
// 0x800504CC
s32 func_80050180(s32, s32, s32, s32, s32, void *);
extern s32 D_8008FBF8[];
extern char D_8008FC18[];
s32 func_800504CC(s32 a0, s32 a1, void *a2) {
    s16 v = *(s16 *)((char *)a2 + 0xA);
    s32 i = v / 32;
    if (i < 8) {
        return func_80050180(a0, a1, v, D_8008FBF8[i], 1, D_8008FC18);
    }
    return a1;
}
#endif

#if N2O_FUNCTION == 0x80050F18
// 0x80050F18
u32 *func_80050F18(u32 *ot, u32 *p, Unk168 *c, s32 n) {
    s32 size = n;
    n >>= 2;
    if (n > 0) {
        if (n < 0xDC0) {
            s32 v;
            s32 x;
            s32 y;
            s32 half;
            u32 x0, y0, x1, y1;
            u32 *ot_ptr;

            n >>= 3;
            size = 0xF530 / size;
            v = c->unkA;
            x = c->unk1C;
            y = c->unk1E;
            p[3] = 0x57B3E020;
            p[7] = 0xFF20;
            p[5] = 0x3CE03F;
            p[9] = 0xE020;
            size -= v;
            if (size <= 0) {
                size = 1;
            }
            v = 0xBE - (v << 4);
            if (v < 0) {
                v = 0;
            } else {
                s32 c2 = v >> 2;
                v = c2 | (v << 8) | (c2 << 16);
            }
            half = size >> 1;
            x -= half;
            y -= half;
            p[1] = v | 0x2E000000;
            y0 = y << 16;
            x0 = x & 0xFFFF;
            p[2] = y0 | x0;
            x1 = (x + size) & 0xFFFF;
            p[4] = y0 | x1;
            y1 = (y + size) << 16;
            p[6] = y1 | x0;
            p[8] = y1 | x1;
            ot_ptr = &ot[n];
            p[0] = *ot_ptr | 0x09000000;
            *ot_ptr = (u32)p & 0xFFFFFF;
            p += 10;
        }
    }
    return p;
}
#endif

#if N2O_FUNCTION == 0x80051034
// 0x80051034
s32 D_8001ECC0;
extern u8 D_8007FB60[];
extern u8 D_8008454C[];
typedef struct {
    s32 len;
    u8 d[0x1C0];
} Unk238;
extern Unk238 D_8007FC60[];
u8 func_80051034(u8 *src, u8 *out) {
    u16 aux1;
    u16 aux2;
    int aux3;
    u8 cnt = 0;
    unsigned long long aux4;
    unsigned int len = 0;
    u8 aux5;
    int aux6;
    int aux7;
    u8(*aux8)[0x1C0];
    Unk238 *aux9;
    u8 cur = (1 + D_8001ECC0) & 0x1F;
    u16 aux10;
    s32 aux11;
    u8 *dst = (*(D_8007FC60 + cur)).d;
    int aux12;
    u8 c;
    u8 *d;
    int aux13;
    u8 n;
    int aux14;
    u8 *s;
    u8 *aux15;
    u8 k;
    u16 fl;
    n = 0;
    *(out++) = cur;
    do {
        aux5 = 0x20;
        c = *(src++);
        if (c == 0x20) {

            aux2 = len;

            aux1 = aux2;
            if (aux2 != 0) {
                {

                    D_8007FC60[cur].len = aux1;
                }
                aux14 = 0x1F;
                cur = (cur + 1) & aux14;
                *(out++) = cur;
                aux8 = (aux8 = &(*(D_8007FC60 + cur)).d);
                dst = (aux15 = *aux8);
                cnt++;
                len = 0;
            }
        } else {
            k = D_8007FB60[c];
            d = dst;
            aux2 = D_8007FB60[c] != 0;

            aux4 = D_8007FB60[c];
            aux10 = aux4 != n;
            if (aux2) {
                k--;
                aux5 = k & aux5;
                n = aux5;
                aux7 = k;
                s = (s = (s = D_8008454C));
                s = s + aux7;
                if (n) {

                    s += 0x1C0;
                }
                n = 0;
                do {

                    if (D_8001ECC0) {
                        *d = *s;
                        aux12 = (unsigned short)0x20;
                        s += aux12;
                        n++;
                        d += aux12;
                    } else {
                        aux7 = 0x20;
                        *d = *s;
                        aux12 = (unsigned short)aux7;
                        s += aux12;
                        n++;
                        d += aux12;
                    }

                } while (n <= (14 - 1));
                dst++;
                len += 8;
            }
        }
    } while ((aux5 = c) != 0);
    aux6 = 0;
    aux3 = aux6;
    fl = len;
    aux3 = fl != aux3;
    if (aux3) {
        aux9 = &D_8007FC60[cur];
        aux11 = (aux9->len = fl);

        n = aux11;

        cnt++;
    }
    D_8001ECC0 = cur;
    return cnt;
}
#endif

#if N2O_FUNCTION == 0x80051D3C
// 0x80051D3C
s32 func_80051D3C(s32 arg0, s32 arg1) {
    u16 *p = (u16*)(arg1 + 0xC0);
    u32 t = (arg0 + 0x7F) & 0xFFF;
    s32 i;
    for (i = 0; i < 0x11; ) {
        i++;
        if (*p++ >= t) {
            return i - 1;
        }
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80055190
// 0x80055190
/* FAKE: permuter: do-while(0) wrapper changes block layout */
u32 *func_80055190(u32 *ot, u32 *p, u8 *q, s32 z) {
    u32 v;
    u32 c;
    u32 size;
    u32 half;
    u32 xy;
    u32 right;
    u32 old;
    u32 val;
    if (z >= 0x3700) {
        if (p) {
            return p;
        } else {
            return p;
        }
    }
    v = *((s16 *)(q + 10));
    ot += z >> 5;
    c = 300 - v;
    v += 40;
    val = v;
    if (val > 256) {
        v = 256;
    }
    v <<= 10;
    size = v / z;
    if (c >= 256) {
        c = 255;
    }
    c = 0x2e000000 | ((c | (c << 8)) | (c << 16));
    xy = *((u32 *)(q + 28));
    old = *ot;
    half = size >> 1;
    p[1] = c;
    p[3] = 0x54e355e0;
    p[5] = 0x003855ff;
    p[7] = 0x74e0;
    p[9] = 0x54e355e0;
    xy -= half;
    xy -= half << 16;
    p[2] = xy;
    right = xy + size;
    xy += size << 16;
    p[0] = old | 0x09000000;
    old = ((u32)p) & 0xffffff;
    p[6] = xy;
    p[4] = right;
    xy += size;
    p[8] = xy;
    *ot = old;
    return p + 10;
}
#endif

#if N2O_FUNCTION == 0x80055294
// 0x80055294
void *D_8001ED14;
void *func_8007844C(void *, u8 *);
s32 func_80071C6C(u8 *, void *);
void *lookup_cached_file_by_basename_overlay(void *out, u8 *name) {
 u8 *base=D_8001ED14, *entry, *shortname=name, *scan; u32 count; register u32 i __asm__("$16"); s32 result; u8 c; char pad[8];
 if (*(s32 *)base) {
 entry=base+12;
 if(name) { scan=name; do { c=*scan++ & 255; if(c==92) shortname=scan; entry=base+12; } while(c); }
 count=*(u32 *)(base+4);
 i=0; if(count) {
 do {
 result=func_80071C6C(shortname,entry+8);
 if(!result) break;
 i++;
 entry+=24;
 } while(i<count);
 if(result) goto fallback;
 *(Unk195 *)out=*(Unk195 *)entry;
 *(s32 *)((u8 *)out+4)=*(s32 *)(entry+4);
 return entry;
 } }
fallback: return func_8007844C(out,name);
}
#endif

#if N2O_FUNCTION == 0x80055390
// 0x80055390
s32 lookup_cached_file_by_basename_overlay(void *, s32);
typedef struct { s32 a; s32 b; s32 c; s32 p; s32 d; s32 f; } Unk233;
s32 func_80055390(Unk233 *s) {
    s32 v0;
    if (s->c != 0) {
        v0 = s->c;
    } else if (s->a == 0) {
        v0 = 0;
    } else if (lookup_cached_file_by_basename_overlay(&s->d, s->a) == 0) {
        v0 = 0;
    } else {
        v0 = s->f;
        s->c = v0;
    }
    return v0;
}
#endif

#if N2O_FUNCTION == 0x800553F0
// 0x800553F0
s32 func_800553F0(s32 arg0) {
    D_8001ED84 = arg0;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x800553FC
// 0x800553FC
s32 *func_800553FC(s32 *arg0)
{
  s32 *p;
  s32 t;

  p = (s32 *) D_8001ED84;
  if (p == 0) {
    return 0;
  }
  if (p[0] != 0x10) {
    return 0;
  }
  t = p[1] & 3;
  arg0[0] = t;
  p = p + 2;
  switch (t) {
  case 0:
  case 1:
    arg0[1] = (s32) (p + 1);
    arg0[2] = (s32) (p + 3);
    p = (s32 *) ((u8 *) p + ((((u32) p[0]) >> 2) << 2));
    arg0[3] = (s32) (p + 1);
    arg0[4] = (s32) (p + 3);
    p = (s32 *) ((u8 *) p + ((((u32) p[0]) >> 2) << 2));
    break;
  case 2:
    arg0[3] = (s32) (p + 1);
    arg0[1] = 0;
    arg0[2] = 0;
    arg0[4] = (s32) (p + 3);
    p = (s32 *) ((u8 *) p + ((((u32) p[0]) >> 2) << 2));
    break;
  default:
    return 0;
  }
  D_8001ED84 = p;
  return arg0;
}
#endif

#if N2O_FUNCTION == 0x800554C4
// 0x800554C4
s32 func_800554C4(s32 a0, s32 n) {
    s32 buf[6];
    s32 *p;
    s32 count = 0;

    if (func_800553F0() != 0) {
        return 0;
    }
    do {
        p = func_800553FC(buf);
        if (p == 0) {
            return count;
        }
        if (p[2] != 0) {
            func_80072EE8(0);
            func_80073194(p[1], p[2]);
        }
        if (p[4] != 0) {
            func_80072EE8(0);
            func_80073194(p[3], p[4]);
            count++;
        }
    } while (--n != 0);
    func_80072EE8(0);
    return count;
}
#endif

#if N2O_FUNCTION == 0x80055584
// 0x80055584
void func_80055584(void) {
    func_80076708(0, 0, 0);
    func_800793EC(0, 0, 0);
    func_800794EC(1, 0);
}
#endif

#if N2O_FUNCTION == 0x800555C8
// 0x800555C8
struct Unk_800555C8 {
    char pad_00[0xC]; /* off 0x0 */
    s32 unkF008;     /* off 0xC */
    u8 unkF00A[4];   /* off 0x10 */
};

s32 func_80055390(void *);
s32 func_800706D8(s32, u8 *, s32, s32, s32);
s32 func_80071DBC(s32);
void func_8007644C(void);
s32 func_80076708(s32, void *, s32);
s32 func_800793EC(s32, u8 *, s32);
s32 func_800794EC(s32, s32);
s32 func_800795EC(s32);
extern s32 D_8001ED70;
extern s32 D_8001ED74;
extern s32 D_8001ED78;
extern s32 D_8001ED7C;
extern s32 D_8001ED80;
extern s32 D_800903BC;

s32 func_800555C8(struct Unk_800555C8 *arg0, u8 *arg1, s32 arg2) {
    s32 size;
    s32 aligned_size;
    s32 retry_count;
    int local_7F08;
    u32 retry_count_2;
    s32 open_flag;
    s32 read_flag;
    u32 wait_count;
    s32 init_flag;
    s32 result;
    s32 code;
    s32 sync_code;
    u32 index;
    u8 *ptr;

    size = func_80055390(arg0);
    if (size == 0) {
        return 0;
    }
    aligned_size = 2048 * ((size / 2048) + 1);
    if (arg2 < aligned_size) {
        return 0;
    }
    local_7F08 = 0x7F08;
    retry_count = 5;
    retry_count_2 = 5;
    open_flag = 0;
    read_flag = 0;
    wait_count = 0;
    ptr = arg1 + aligned_size;
    ptr = ptr + 8;
    init_flag = 0;

    while (1) {
        code = func_800795EC(1);
        if (code == 0x10) {
            if (open_flag == 0) {
                func_800706D8(D_8001ED70, ptr, local_7F08, 0, 0);
            }
            open_flag = 1;
        } else if (code == 2) {
            if (open_flag != 0) {
                D_800903BC = 1;
                func_800706D8(D_8001ED74, ptr, 0x7F7F08, 0, 0);
                read_flag = 0;
                open_flag = 0;
                func_8004BB10();
                func_800706D8(D_8001ED78, ptr, 0x7F0008, 0, 0);
            }
            if (read_flag == 0) {
                init_flag = 1;
                wait_count = 0;
                index = 0;
                do {
                    result = func_80076708(2, &arg0->unkF00A, 0);
                    if (result == 0) {
                        index++;
                        if (index >= 5) {
                            break;
                        }
                    }
                    if (func_800795EC(1) == 0x10) {
                        goto next_iter;
                    }
                } while (result == 0);
                if (result == 0) {
                    continue;
                }
                index = 0;
                do {
                    result = func_800793EC(aligned_size / 2048, arg1, 0x80);
                    if (result == 0) {
                        index++;
                        if (index >= 5) {
                            break;
                        }
                    }
                    if (func_800795EC(1) == 0x10) {
                        goto next_iter;
                    }
                } while (result == 0);
                if (result != 0) {
                    read_flag = 1;
                }
            } else {
                index = 0;
                sync_code = func_800794EC(1, 0);
                if (sync_code == 0) {
                    break;
                }
                if (sync_code >= 0) {
                    continue;
                }
                read_flag = index;
                retry_count--;
                if (retry_count == 0) {
                    retry_count = 5;
                    retry_count_2--;
                    if (retry_count_2 == 0) {
                        func_8007644C();
                        func_800706D8(D_8001ED7C, ptr, 0x7F08, 0, 0);
                        retry_count_2 = 5;
                        continue;
                    } else {
                        func_800706D8(D_8001ED80, ptr, 0x7F7F08, 0, 0);
                    }
                }
            }
        } else {
            if (open_flag != 0) {
                func_800706D8(D_8001ED74, ptr, 0x7F7F08, 0, 0);
            }
            wait_count++;
            func_80071DBC(0);
            if (wait_count >= 0x2D1) {
                if (init_flag == 0) {
                    index = (wait_count = 0);
                    do {
                        result = func_80076708(2, &arg0->unkF00A, 0);
                        if (result == 0) {
                            index++;
                            if (index >= 5) {
                                break;
                            }
                        }
                        if (func_800795EC(1) == 0x10) {
                            goto next_iter;
                        }
                    } while (result == 0);
                    if (result != 0) {
                        index = 0;
                        do {
                            result = func_800793EC(aligned_size / 2048, arg1, 0x80);
                            if (result == 0) {
                                index++;
                                if (index >= 5) {
                                    break;
                                }
                            }
                            if (func_800795EC(1) == 0x10) {
                                goto next_iter;
                            }
                        } while (result == 0);
                        if (result != 0) {
                            read_flag = 1;
                        }
                    }
                    init_flag = 1;
                    func_800706D8(D_8001ED80, ptr, 0x7F7F08, 0, 0);
                }
                if (wait_count >= 0x709) {
                    func_8007644C();
                    read_flag = 0;
                    wait_count = 0;
                    func_800706D8(D_8001ED7C, ptr, 0x7F08, 0, 0);
                }
            }
        }
    next_iter:;
    }

    ptr = arg1 + size;
    ptr[0] = 0;
    ptr[1] = 0xFF;
    if (arg0->unkF008 == 2) {
        return (s32)arg1;
    }
    return 1;
}
#endif

#if N2O_FUNCTION == 0x80055A10
// 0x80055A10
s32 func_80055A10(void *arg0) {
    return *(s32 *)((s8 *)arg0 + 8);
}
#endif

#if N2O_FUNCTION == 0x80055A1C
// 0x80055A1C
typedef struct { s16 *p; s32 n; s32 pad[4]; s32 v; } Unk029;
void func_80055A1C(Unk070 *h, s32 s, s32 i)
{
    Unk029 *e = (Unk029 *)(h + 1);
    s16 *q;
    s32 n, k;
    register s32 t __asm__("$2");
    if (i < h->cnt) {
        e += i;
        q = e->p;
        n = e->n;
        t = e->v * s;
        t >>= 8;
        e->v = t;
        for (k = 0; k < n; k++) {
            t = q[0];
            t *= s;
            t >>= 8;
            q[0] = t;
            t = q[1];
            t *= s;
            t >>= 8;
            q[1] = t;
            t = q[2];
            t *= s;
            t >>= 8;
            q[2] = t;
            q += 4;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80055AD8
// 0x80055AD8
typedef struct {
    s16 x, y, z, w;
} Unk255;
typedef struct {
    Unk255 *v;
    s32 n;
    s32 pad[5];
} Unk030;
void func_80055AD8(Unk070 *h, s32 idx)
{
    Unk030 *e;
    Unk255 *v, *p;
    s32 n, i, t;
    s32 maxx, maxy, maxz, minx, miny, minz;
    e = (Unk030 *)(h + 1);
    if (idx < h->cnt) {
        e += idx;
        v = e->v;
        e = (Unk030 *)e->n;
        if ((s32)e != 0) {
            p = v;
            maxx = v->x;
            maxy = v->y;
            maxz = v->z;
            v++;
            minx = maxx;
            miny = maxy;
            minz = maxz;
            for (i = 1; i < (s32)e; i++, v++) {
                t = v->x;
                if (maxx < t) maxx = t;
                if (t < minx) minx = t;
                t = v->y;
                if (maxy < t) maxy = t;
                if (t < miny) miny = t;
                t = v->z;
                if (maxz < t) maxz = t;
                if (t < minz) minz = t;
            }
            maxx += minx; maxx >>= 1;
            maxy += miny; maxy >>= 1;
            maxz += minz; maxz >>= 1;
            v = p;
            for (i = 0; i < (s32)e; i++, v++) {
                v->x -= maxx;
                v->y -= maxy;
                v->z -= maxz;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8005663C
// 0x8005663C
Unk088 *func_8005663C(Unk088 *p, s16 x, s16 y, s16 z, s32 w) {
    p->a = x;
    p->b = y;
    p->c = z;
    p->e = x;
    p->f = y;
    p->g = 0;
    p->h = 0;
    p->i = 0;
    p->j = 0;
    p->k = 0;
    p->l = 1;
    p->m = 1;
    p->n = 1;
    p->o = 0;
    p->p = 0;
    p->q = 0;
    p->d = w;
    return p;
}
#endif

#if N2O_FUNCTION == 0x80056690
// 0x80056690
Unk085 *func_80056690(Unk085 *p, s16 a, s16 b, s16 c, s32 d) {
    p->a = a;
    p->b = b;
    p->c = c;
    p->e = 0;
    p->f = 0;
    p->g = 0x100;
    p->h = 0xF0;
    p->i = 0;
    p->j = 0;
    p->k = 0;
    p->l = 0;
    p->d = d;
    return p;
}
#endif

#if N2O_FUNCTION == 0x800566D4
// 0x800566D4
s16 func_800566D4(s32 arg0) {
    return D_80085D9C[(arg0 & 0xFFF) * 2];
}
#endif

#if N2O_FUNCTION == 0x800566F0
// 0x800566F0
extern s16 D_80085D9E[];

s16 func_800566F0(s32 arg0) {
    return D_80085D9E[(arg0 & 0xFFF) * 2];
}
#endif

#if N2O_FUNCTION == 0x8005670C
// 0x8005670C
extern u16 D_800834E0[];

s32 func_8005670C(s32 arg0, s32 arg1)
{
    s32 ax;
    s32 ay;
    s32 r;

    if (arg0 < 0)
    {
        ax = -arg0;
    }
    else
    {
        ax = arg0;
    }

    if (arg1 < 0)
    {
        ay = -arg1;
    }
    else
    {
        ay = arg1;
    }

    if (ax != ay)
    {
        if ((u32)ay < (u32)ax)
        {
            r = 0x400 - D_800834E0[(u32)(ay << 10) / (u32)ax];
        }
        else
        {
            r = D_800834E0[(u32)(ax << 10) / (u32)ay];
        }
    }
    else
    {
        r = 0x200;
    }

    if (arg1 < 0)
    {
        r = 0x800 - r;
    }
    if (arg0 < 0)
    {
        r = 0x1000 - r;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x800567AC
// 0x800567AC
void func_800567AC(s32 arg0, s32 arg1, ...)
{
    (*(void (*)(s32, s32, s32 *))func_800567DC)(arg0, arg1, &arg1);
}
#endif

#if N2O_FUNCTION == 0x80056C8C
// 0x80056C8C
s32 func_80056C8C(s32 a, ...) {
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80056CA4
// 0x80056CA4

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void func_80056CA4(void) {

}
#endif

#if N2O_FUNCTION == 0x80059148
// 0x80059148
s32 func_80059148(s32 arg0, s32 arg1) {
    u16 *p = (u16*)(arg1 + 0xC0);
    u32 t = (arg0 - 0x7F) & 0xFFF;
    s32 i;
    
    for (i = 0; i < 0x11; ) {
        i++;
        if (*p++ >= t) {
            return i - 1;
        }
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80059C48
// 0x80059C48
extern s32 D_80090070[];
extern s32 func_80057E90();
extern s32 draw_model();

void func_80059C48(s32 a, s32 b, s32 c, s32 d, u8 *p) {
    u32 t = p[0xE];
    if (t - 2 < 0xFFFFFFFEu) {
    }
    if (t >= 2) {
        p[0xE] = t - 1;
        func_80057E90(a, b, c, d, D_80090070[t]);
    } else {
        draw_model();
    }
}
#endif

#if N2O_FUNCTION == 0x80059CA4
// 0x80059CA4
void func_80059CA4(u16 *arg0) {
    u16 *val1;
    u32 val2;

    val1 = arg0;
    val2 = 0;
    do {
        val2 += 1;
        *val1 *= 2;
        val1 += 1;
    } while (val2 < 9U);
}
#endif

#if N2O_FUNCTION == 0x80059CCC
// 0x80059CCC
/* FAKE: register keyword steers allocation */
void scale_matrix_columns(s16 *m, s32 sx, s32 sy, s32 sz) {
    s32 t;
    s32 one;
    one = 0x1000;
    t = m[0];
    if (sx != one) {
        s32 b, c;
        t = t * sx;
        b = m[3] * sx;
        c = m[6] * sx;
        t >>= 12;
        b >>= 12;
        c >>= 12;
        m[0] = t;
        m[3] = b;
        m[6] = c;
    }
    t = m[1];
    if (sy != one) {
        s32 b, c;
        t = t * sy;
        b = m[4] * sy;
        c = m[7] * sy;
        t >>= 12;
        b >>= 12;
        c >>= 12;
        m[1] = t;
        m[4] = b;
        m[7] = c;
    }
    t = m[2];
    if (sz != one) {
        s32 b, c;
        t = t * sz;
        b = m[5] * sz;
        c = m[8] * sz;
        t >>= 12;
        b >>= 12;
        c >>= 12;
        m[2] = t;
        m[5] = b;
        m[8] = c;
    }
}
#endif

#if N2O_FUNCTION == 0x8005A274
// 0x8005A274
void func_8005A274(u16 *arg0, u16 *arg1, s32 arg2, s32 arg3, u16 arg4) {
    u16 a[4];
    u16 b[4];
    u16 v, w;
    s16 d;
    func_8005A090(arg0, a, arg2);
    func_8005A090(arg0, b, arg3);
    w = a[0];
    v = b[0];
    d = w - v;
    if (d != 0) {
        v += (arg4 * (s16)(d << 4)) >> 13;
    }
    arg1[0] = v;
    w = a[2];
    v = b[2];
    d = w - v;
    if (d != 0) {
        v += (arg4 * (s16)(d << 4)) >> 13;
    }
    arg1[2] = v;
    w = a[1];
    v = b[1];
    d = w - v;
    if (d != 0) {
        v += (arg4 * d) >> 9;
    }
    arg1[1] = v;
}
#endif

#if N2O_FUNCTION == 0x8005A36C
// 0x8005A36C
u16 func_8005A36C(u32 a0, u16 *a1) {
    u16 *p;
    s32 i;
    u32 val;
    u32 base;
    u16 prev;
    s32 dt;
    s32 dv;
    if (prev) {
        p = a1 + 0x60;
        a0 &= 0xFFF;
        i = 0;
    } else {
        p = a1 + 0x60;
        a0 &= 0xFFF;
        i = 0;
    }
    for (;;) {
        s32 unused;
        if (i >= 17) {
            if (p) {
                goto ret_zero;
            } else {
                goto ret_zero;
            }
        }
        i++;
        val = *(p++);
        if (val >= a0) {
            break;
        }
    }

    dv++;
    dv--;
    i--;
    i &= 0xF;
    p = a1 + i;
    base = p[0];
    prev = (i == 0) ? (p[15]) : (p[-1]);
    dt = val - a0;
    dv = prev - base;
    return base + ((dv * dt) / ((s32)p[0x50]));
ret_zero:
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8005A540
// 0x8005A540
extern s16 D_80085D9E[];
typedef struct {
    s16 pad0[4];
    s16 ang;
    s16 pad1;
    u16 idx;
} Unk003;
s32 func_800566D4(s32);
s32 func_8005A540(Unk003 *a, s32 b) {
    u16 idx = a->idx;
    s32 ang;
    s32 raw;
    s16 *val;
    s32 pad[2];
    s16 *p;
    s32 i;
    int val2;
    s16 *val3;
    s32 x;
    int val4;
    s32 y;
    char val5;
    long val6;
    s32 z;
    short val7;
    s32 t;
    i = a->ang;
    ang = i << 6;
    i = func_800566D4(ang);
    i >>= 3;
    i += 0x908;
    val3 = D_80085D9E;
    x = ((D_80085D9C[i * 2] * 15) >> 8) - 0x49;
    z = x;
    goto dummy;
dummy:;
    val7 = 0x190;
    {
        val2 = idx;
        val2 = b + val2 * 28;
        p = *(s16 **)(val2 + 12);
        y = (val4 = ((val3[(val6 = i) * 2] * 15) >> 8) + 0x22);
        val = D_80085D9E;
        p[0x1f4] = -y;
    }
    p[0x1dc] = y;
    p[0x1f5] = z;
    p[0x1dd] = z;
    i = func_800566D4(val2 = ang - val7);
    i >>= 3;
    i += 0x908;
    t = ((D_80085D9C[i * 2] * 85) >> 11) - 0x49;
    x = t;
    t >>= 3;
    t = -t;
    val5 = (val7 = val[i * 2]);
    z = ((17 * val7) * 5) >> 11;
    y = z + 0x22;
    p[0x1d8] = -y;
    p[0x1d0] = y;
    p[0x1d9] = x;
    p[0x1d1] = x;
    return t;
}
#endif

#if N2O_FUNCTION == 0x8005A788
// 0x8005A788
extern s16 D_80085D9C[];
extern s16 D_80085D9E[];
s32 func_800566D4(s32);
typedef struct Unk_8005A788 {
    char pad_00[0x8]; /* off 0x0 */
    s16 unk08;        /* off 0x8 */
} Unk_8005A788;
typedef struct Unk_8005A788_2 {
    char pad_00[0x78];  /* off 0x0 */
    s16 unk78;          /* off 0x78 */
    s16 unk7A;          /* off 0x7A */
    char pad_7C[0x4];   /* off 0x7C */
    s16 unk80;          /* off 0x80 */
    s16 unk82;          /* off 0x82 */
    char pad_84[0x154]; /* off 0x84 */
    s16 unk1D8;         /* off 0x1D8 */
    s16 unk1DA;         /* off 0x1DA */
    char pad_1DC[0xC];  /* off 0x1DC */
    s16 unk1E8;         /* off 0x1E8 */
    s16 unk1EA;         /* off 0x1EA */
} Unk_8005A788_2;
typedef struct Unk_8005A788_3 {
    char pad_00[0xD64];     /* off 0x0 */
    Unk_8005A788_2 *unkD64; /* off 0xD64 */
} Unk_8005A788_3;
s32 func_8005A788(Unk_8005A788 *arg0, Unk_8005A788_3 *arg1) {
    u32 value[2];
    s32 shifted;
    s32 tab_index;
    s32 tab_a;
    int value_k;
    short tab_b;
    short value_x;
    int value_y;
    int masked_b;
    s32 result;
    unsigned int tab_index2;
    int mask16;
    Unk_8005A788_2 *out;
    int mask_copy;
    int value_m;

    value_y = 0xFFFF;
    tab_index = arg0->unk08;
    result = tab_index;
    shifted = result << 4;
    result = func_800566D4(shifted);
    tab_index = (result >> 3) + 0x908;
    tab_a = D_80085D9C[2 * tab_index];
    mask16 = value_y;
    value_x = (((s32)((tab_a - (tab_a & mask16)) | (tab_a & mask16))) >> 4) - 0x2B;
    out = arg1->unkD64;
    tab_index2 = 2 * tab_index;
    tab_b = D_80085D9E[tab_index2];
    masked_b = tab_b & mask16;
    tab_a = masked_b;
    tab_index = -((((s32)(tab_a | (D_80085D9E[tab_index2] - tab_a))) >> 4) + 0x1E);
    out->unk80 = tab_index;
    out->unk1E8 = ((s32)(tab_a | (tab_b - tab_a))) >> 4;
    out->unk1E8 += 0x1E;
    out->unk82 = value_x;
    out->unk1EA = value_x;

    result = func_800566D4(shifted - 0x190);
    tab_index = (result >> 3) + 0x908;
    tab_a = D_80085D9C[2 * tab_index];
    mask_copy = mask16;
    tab_b = (tab_a & mask_copy) | (tab_a - (tab_a & mask_copy));
    value_x = (((s32)tab_b) >> 4) - 0x17;
    result = -(value_x >> 3);
    tab_b = D_80085D9E[2 * tab_index];
    value_k = 0x1E;
    value_m = tab_b - (mask16 & tab_b);
    masked_b = 4;
    value_y = (((s32)((tab_b & mask16) | value_m)) >> masked_b) + value_k;
    out->unk78 = -value_y;
    out->unk1D8 = value_y;
    out->unk7A = value_x;
    out->unk1DA = value_x;
    return result;
}
#endif

#if N2O_FUNCTION == 0x8005A86C
// 0x8005A86C
void func_8005A86C(void *a0, void *a1) {
    s32 tmp1 = *(s16 *)((s32)a0 + 8);
    u32 tmp2 = (u32)(tmp1 << 6);
    if (tmp2 >= 0x321) {
        tmp2 = 0x320;
    }
    if (tmp1 & 8) {
        tmp2 >>= 1;
    }
    *(s16 *)(*(s32 *)((s32)a1 + 0x3C4) + 0x4C) = (s16)-tmp2;
}
#endif

#if N2O_FUNCTION == 0x8005A8A4
// 0x8005A8A4
typedef struct {
    u8 pad0[0x10];
    s16 x10;
    s16 x12;
    u8 pad14[4];
    s16 x18;
    s16 x1A;
    u8 pad1C[4];
    s16 x20;
    s16 x22;
    u8 pad24[4];
    s16 x28;
    s16 x2A;
} Unk254;
typedef struct {
    s32 p0;
    s32 p1;
    u32 n;
} Unk261;
extern s16 D_80085D9E[];
void update_folded_angle_quad_vertices(u16 *arg0, s32 arg1, Unk261 *arg2) {
    Unk254 *aux1;
    int aux2;
    char pad[8];
    s16 aux3;
    u16 idx;
    u8 *elems;
    int aux4;
    Unk254 *v;
    s32 c;
    s32 s;
    s32 cs;
    elems = ((u8 *)arg2) + 0xC;
    idx = arg0[6];
    if (idx < arg2->n) {
        elems += idx * 0x1C;
        arg1 &= 0xFFF;
        v = *((Unk254 **)elems);
        if (arg1 >= 0x801) {

            arg1 = 0xFFF - arg1;
        }
        if (arg1 >= 0x401) {
            arg1 = 0x800 - arg1;
        }
        arg1 -= 0x80;

        arg1 &= 0xFFF;
        arg1 <<= 2;
        aux1 = v;
        cs = *((s16 *)(((u8 *)D_80085D9E) + arg1));
        arg1 = *((s16 *)(((u8 *)D_80085D9C) + arg1));
        c = (cs * 0xB9) >> 11;
        cs = (s16)(-((arg1 * 0xB9) >> 11));
        v->x10 = ((s16)c) >> 1;
        aux3 = cs;
        v->x12 = aux3;
        aux1->x12 >>= 1;
        aux1->x18 = c;
        aux1->x1A = -((5 * (37 * arg1)) >> 11);
        aux4 = 5 * (37 * arg1);
        aux2 = 1;
        v->x20 = (-((s16)c)) >> aux2;
        v->x22 = cs;

        aux1->x22 >>= 1;
        aux1->x28 = -c;
        v->x2A = -(aux4 >> 11);
    }
}
#endif

#if N2O_FUNCTION == 0x8005A9A8
// 0x8005A9A8
extern u16 D_800900D8[];
extern u32 D_800900E4[];
void update_mirrored_vertex_pairs(s16 *arg0, u8 *arg1)
{
    s32 scale = arg0[4];
    s16 (*vertices)[4] = *(s16 (**)[4])(arg1 + 0x93C);
    s32 i;
    if (scale > 16) scale = 0;
    else if (scale < 5) scale = 11;
    else scale = 16 - scale;
    scale += 4;
    scale <<= 5;
    for (i=0; i<5; i++) {
        u32 h, w, saved, next, index;
        s32 x, y;
        s16 *dst;
        scale -= 128;
        scale = scale * (8-i) / 8;
        scale += 128;
        h = D_800900D8[i];
        w = D_800900E4[i];
        index = h & 255;
        saved = index;
        dst = (s16 *)((saved * 8) + (u32)vertices);
        next = (h >> 5) >> 2;
        next >>= 1;
        x = w & 255;
        y = (w >> 8) & 255;
        x *= scale;
        y *= scale;
        x >>= 7;
        dst[0] = -x;
        y >>= 7;
        y = 17-y;
        dst[1] = y;
        index = (u16)next;
        if (index) {
            vertices[index][0] = x;
            vertices[index][1] = y;
        }
        {
        s32 y;
        x = (w >> 16) & 255;
        y = w >> 24;
        x *= scale;
        y *= scale;
        index = saved + 1;
        x >>= 7;
        vertices[index][0] = -x;
        y >>= 7;
        y = 17-y;
        vertices[index][1] = y;
        index = (u16)next;
        if (index) {
            index++;
            if (index == 64) index = 62;
            vertices[index][0] = x;
            vertices[index][1] = y;
        }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8005AB20
// 0x8005AB20
s16 func_8005A36C(s32, s32);

typedef struct {
    u8 pad[5];
    u8 age;
    u8 p[6];
    u16 index;
    u8 q[10];
    u16 phase;
} Unk218;

typedef struct {
    u8 pad[0x3A];
    s16 x;
    u8 p[6];
    s16 y;
    u8 q[6];
    s16 z;
} Unk215;

typedef struct {
    Unk215 *p;
    s32 rest[6];
} Unk214;

typedef struct {
    s32 pad[2];
    u32 count;
    Unk214 entries[1];
} Unk216;

void update_phase_packet_levels(Unk218 *pkt, u16 base, u16 target, u16 blend, s32 lookup_key, Unk216 *table) {
    s32 mid, lo, hi;
    Unk215 *level;
    u32 cur;
    Unk214 *entry;
    u32 count = table->count;

    entry = table->entries;
    cur = pkt->index;
    if (cur < count) {
        entry += cur;
        level = entry->p;
        mid = pkt->phase;
        lo = func_8005A36C(mid - 32, lookup_key);
        hi = func_8005A36C(mid + 32, lookup_key);
        mid = func_8005A36C(mid, lookup_key);
        if (base) {
            blend &= 511;
            if (!target) {
                target = 128;
            }
            target = base + ((blend * (target - base)) >> 9);
            mid = (mid * target) >> 7;
            lo = (lo * target) >> 7;
            hi = (hi * target) >> 7;
        }
        mid += 32;
        lo += 32;
        hi += 32;
        cur = pkt->age;
        if (cur > 208) {
            if (cur < 240) {
                cur = 240 - cur;
                mid = (u32)(mid * cur) >> 5;
                lo = (u32)(lo * cur) >> 5;
                hi = (u32)(hi * cur) >> 5;
            } else {
                cur -= 239;
                mid = (u32)(mid * cur) >> 4;
                lo = (u32)(lo * cur) >> 4;
                hi = (u32)(hi * cur) >> 4;
            }
            mid -= 10;
            level->x = hi;
            level->y = lo;
            level->z = mid;
        } else {
            level->z = mid;
            level->x = hi;
            level->y = lo;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8005AD2C
// 0x8005AD2C
void func_8005AD2C(void *arg0, s32 arg1, s32 arg2, s32 arg3)
{
    u32 v = *(u32 *)((u8 *)arg0 + 8);
    u32 l = 0x36;
    if (l < v) {
        s16 *p = *(s16 **)((u8 *)arg0 + 0x5F4);
        p[1] = ((arg2 - arg1) >> 1) - 0x20;
        p[5] = ((arg3 - arg1) >> 1) - 0x20;
    }
}
#endif

#if N2O_FUNCTION == 0x8005F770
// 0x8005F770
s32 D_8001F96C;
extern s32 D_8008F6AC;
extern u32 D_800902B8[];
extern s32 D_80091274[];
u32 *func_8005F770(u8 *s, u32 *p, u32 *tag, s32 adv, s32 *xy, s32 sel) {
    u32 t9 = *tag;
    u32 a0 = 0x02808080, a3 = 0x58770080;
    s32 s0 = (*xy << 16) + D_8001F96C;
    u32 t7, t8;
    s32 t4, t5, t0, v;
    u32 c, g, f, color, bit, yoff;
    u8 *t6;
    if (sel != 0)
        a3 = 0x59F70080;
    t7 = 0;
    t8 = 0;
    do {
        t6 = s;
        c = *t6++;
        t4 = s0 + D_80091274[sel];
        if (c != 0) {
            do {
                if (c - 0x61 < 0x1A)
                    c = c - 0x61;
                else if (c - 0x41 < 0x1B)
                    c = c - 0x41;
                else {
                    t4 += 8;
                    goto next;
                }
                c = D_800902B8[c];
                {
                    u32 v0 = t9 | 0x04000000;
                    t9 = (u32)p & 0xFFFFFF;
                    *p = v0;
                }
                p[1] = a0 | 0x64000000;
                t5 = c & 127;
                t0 = (c >> 14) & 31;
                yoff = (c >> 24) & 3;
                f = c >> 26;
                bit = f & 1;
                g = c << 1;
                p[2] = t4 + bit + (yoff << 16);
                p[3] = a3 + t5 + (g & 0x7F00);
                p[4] = (((c >> 19) & 31) << 16) | t0;
                p += 5;
                t0 -= 2;
                if (bit)
                    t0 += 1;
                if (f & 2)
                    t0 -= 1;
                if (f & 4)
                    t0 -= 3;
                if (f & 8)
                    t0 += 1;
                t0 += adv;
                t4 += t0;
                t7 += t0;
            next:
                c = *t6++;
            } while (c != 0);
        }
        t7 += adv;
        t5 = 0x20;
        if (t8 != 0)
            t5 = 0x40;
        {
            u32 v1 = t9 | 0x01000000;
            t9 = (u32)p & 0xFFFFFF;
            s0 += 0x30004;
            a0 = 0x02404040;
            a3 = 0x58370080;
            p[0] = v1;
            {
                u32 q = D_8008F6AC;
                q |= 0x1E;
                p[1] = q | t5;
            }
            t8++;
            p += 2;
        }
    } while (t8 < 2);
    t8 = D_80091274[sel];
    t4 = 0xB8 - (t7 >> 2);
    v = t4 - t8;
    if (v != 0) {
        v >>= 3;
        if (v == 0)
            v = 1;
    }
    D_80091274[sel] = t8 + v;
    *tag = t9;
    return p;
}
#endif

#if N2O_FUNCTION == 0x800600E4
// 0x800600E4

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void func_800600E4(Unk170 *arg0) {
    s32 temp_v0;

    temp_v0 = arg0->unk4C;
    arg0->unk22 = 0;
    arg0->unk24 = 0;
    arg0->unk25 = 0;
    arg0->unk30 = 0;
    arg0->unk2F = 0;
    arg0->unk36 = 0;
    arg0->unk35 = 0;
    arg0->unk2C = 0;
    arg0->unk26 = 0;
    arg0->unk21 = 0;
    arg0->unk4C = 0;
    arg0->unk350 = temp_v0;
}
#endif

#if N2O_FUNCTION == 0x8006011C
// 0x8006011C
void func_8006011C(Unk067 *p) {
    s32 a1;
    s32 v1;
    u16 v;

    v1 = p->currentWeapon & 3;
    p->unk33C = 0;
    switch (v1) {
    case 1:
        a1 = 0xE10;
        if (p->queuedWeapon == 1) {
            a1 = 0xA8C;
        }
        break;
    case 2:
        a1 = 0x12C0;
        if (p->queuedWeapon == 1) {
            a1 = 0xE10;
        }
        a1 += 0xF0;
        break;
    default:
        a1 = 0x12C0;
        if (p->queuedWeapon == 1) {
            a1 = 0xE10;
        }
        break;
    }
    v = p->unk368;
    p->unk328 = a1 + 0x708;
    p->unk334 = 0xB4;
    p->unk338 = 0;
    if (v != 0) {
        p->countdownTimer = 0x3C;
        *(s32 *)((u8 *)&p->unk378) = 0xF0;
        p->unk3C8 = 1;
    } else {
        if (p->unk74 < 6) {
            p->unk3C8 = 0;
        } else {
            p->unk3C8 = 1;
        }
    }
    if (p->unk74 < 3) {
        p->unk3CC = 0;
    } else {
        p->unk3CC = 1;
    }
}
#endif

#if N2O_FUNCTION == 0x80060208
// 0x80060208
extern s32 func_8003BC10(s32);
extern s32 func_8003C544(void *);
extern s32 func_8006011C();
extern s32 D_8008EC88;
#define W(o) (*(s32 *)(a+(o)))
#define H(o) (*(u16 *)(a+(o)))
void func_80060208(u8 *a) {
s32 mode, value;
W(0x414)=0;W(0x41C)=0;W(0x418)=0;
func_8006011C();
W(0x40C)=0;W(0x2F8)=0;
if(W(0x4C)==-2)W(0x4C)=0x1400;
mode=W(0x308);((Unk067 *)a)->stateCode=0;W(0x28C)=0;
switch(mode){
case 0:
if(W(0x34C)==2)H(0x1C4)=2;
func_8003BC10(0);
if(W(0x3F0)==0x100){H(0x252)=0xB4;H(0x228)=2;H(0x2532)|=0x4000;}
H(0x34A)=0x3A;D_8008EC88=1;H(0x346)=0;W(0x290)=0;W(0x3D0)=0x170;break;
case 1:
H(0x228)=1;H(0x346)=0;H(0x34A)=0;func_8003BC10(1);
if(!(H(0x2532)&0x10))H(0x346)=0x3A;
if(!(H(0x2552)&0x10))H(0x34A)=0x3A;
D_8008EC88=5;W(0x290)=0;W(0x3D0)=0x170;break;
default:
H(0x228)=1;H(0x346)=0;H(0x34A)=0;func_8003BC10(2);
if(!(H(0x2532)&0x10))H(0x346)=0x3A;
if(!(H(0x2552)&0x10))H(0x34A)=0x3A;
mode=H(0x368);D_8008EC88=5;
if(mode==0){W(0x290)=1;W(0x3D0)=0x200;}
break;
}
func_8003C544(a);
}
#endif

#if N2O_FUNCTION == 0x80060484
// 0x80060484
/* FAKE: do-while(0) wrapper changes block layout; register keyword steers allocation */
/* cc-variant: slots */
extern s32 setup_603B8(void *, s32) __asm__("func_800603B8");

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80021980(void *, s32);      /* extern */
s32 func_80027C84(void *, s32, s32); /* extern */
s32 func_8003BC10(s32);              /* extern */
s32 func_8004D1C0(s32);              /* extern */
s32 func_8006665C(void *);           /* extern */
s32 func_80071BFC(s32 *, s32, s32);  /* extern */
extern s32 D_8001F158;
extern s32 D_8001F2BC;
extern s32 D_8008EC88;
extern s32 D_8008F5A0;

void init_60484(void *) __asm__("func_80060484");
void init_60484(void *arg0) {

    s16 val1;
    s32 *val2;
    unsigned val3;
    s32 one;
    unsigned val4;
    long tmp1;
    long val5;
    s32 tmp2;
    void *val6;

    func_80021980(arg0, M2C_FIELD(arg0, s32 *, 0x74));
    M2C_FIELD(arg0, s32 *, 0x210) = D_8001F2BC;
    func_80027C84(arg0, 2, 0);
    tmp2 = M2C_FIELD(arg0, u8 *, 0x35F);
    M2C_FIELD(arg0, s32 *, 0x404) = 0;
    M2C_FIELD(arg0, s32 *, 0x3E4) = 0;
    switch (tmp2) {
    default:
        M2C_FIELD(arg0, s32 *, 0x3A0) = 0x140;
        break;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x3A0) = 0x180;
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x3A0) = 0x100;
        break;
    }
    M2C_FIELD(arg0, s32 *, 0x3A4) = 0x140;
    D_8001F158 = 0;
    func_8006665C(arg0);
    if (M2C_FIELD(arg0, u16 *, 0x368) == 0) {
        func_80071BFC(&D_8008F5A0, 0, 0x54);
    }
    val2 = arg0 + 0x80;
    val5 = 0;
    val6 = arg0 + 0xA0;
    do {
        *val2 = 0;
        M2C_FIELD(val6, s32 *, -8) = 0;
        M2C_FIELD(val6, s16 *, 0) = 0;
        val6 += 0x80;
        val5 += 1;
        val2 += 0x20;
    } while (val5 < 2);
    M2C_FIELD(arg0, s16 *, 0x254A) = 0xAA;
    M2C_FIELD(arg0, s16 *, 0x24E) = 0xAA;
    M2C_FIELD(arg0, s16 *, 0x190) = 0;
    M2C_FIELD(arg0, s16 *, 0x294) = 0x800;
    func_8004D1C0(1);
    one = 1;
    M2C_FIELD(arg0, s32 *, 0x33C) = 0;
    M2C_FIELD(arg0, s16 *, 0x342) = 0;
    M2C_FIELD(arg0, s32 *, 0x3F0) = 0x500;
    switch ((u32)(M2C_FIELD(arg0, s32 *, 0x308))) { /* irregular */
    case 0:
        M2C_FIELD(arg0, s32 *, 0x408) = one;
        D_8008EC88 = one;
        M2C_FIELD(arg0, s16 *, 0x346) = 0;
        M2C_FIELD(arg0, s16 *, 0x34A) = 0x3A;
        M2C_FIELD(arg0, s16 *, 0x228) = 0;
        func_8003BC10(0);
        M2C_FIELD(arg0, s32 *, 0x290) = 0;
        M2C_FIELD(arg0, s32 *, 0x3D0) = 0x170;
        setup_603B8(arg0, 0);
        M2C_FIELD(arg0, s32 *, 0x3FC) = 4;
        if (((M2C_FIELD(arg0, s32 *, 0x2F4) & 3) == 2) && (M2C_FIELD(arg0, s32 *, 0x74) < 4)) {
            M2C_FIELD(arg0, s32 *, 0x3FC) = 3;
        }
        break;
    case 1:
        M2C_FIELD(arg0, s32 *, 0x408) = 3;
        D_8008EC88 = 5;
        M2C_FIELD(arg0, s16 *, 0x346) = 0;
        M2C_FIELD(arg0, s16 *, 0x228) = 1;
        func_8003BC10(1);
        M2C_FIELD(arg0, s32 *, 0x290) = 0;
        M2C_FIELD(arg0, s32 *, 0x3D0) = 0x170;
        if (!(M2C_FIELD(arg0, u16 *, 0x2532) & 0x10)) {
            M2C_FIELD(arg0, s16 *, 0x346) = 0x3A;
        }
        if (!(M2C_FIELD(arg0, u16 *, 0x2552) & 0x10)) {
            M2C_FIELD(arg0, s16 *, 0x34A) = 0x3A;
        }
        setup_603B8(arg0, 0);
        M2C_FIELD(arg0, s32 *, 0x3FC) = 4;
        break;
    case 2:
        M2C_FIELD(arg0, s32 *, 0x408) = 3;
        D_8008EC88 = 5;
        M2C_FIELD(arg0, s16 *, 0x346) = 0;
        M2C_FIELD(arg0, s16 *, 0x228) = 1;
        func_8003BC10(2);
        M2C_FIELD(arg0, s32 *, 0x3F4) = 0x500;
        if (!(M2C_FIELD(arg0, u16 *, 0x2532) & 0x10)) {
            M2C_FIELD(arg0, s16 *, 0x346) = 0x3A;
        }
        if (!(M2C_FIELD(arg0, u16 *, 0x2552) & 0x10)) {
            M2C_FIELD(arg0, s16 *, 0x34A) = 0x3A;
        }
        if (M2C_FIELD(arg0, u16 *, 0x368) == 0) {
            M2C_FIELD(arg0, s32 *, 0x290) = one;
            M2C_FIELD(arg0, s32 *, 0x3D0) = 0x200;
            setup_603B8(arg0, 1);
        } else {
            setup_603B8(arg0, 0);
        }
        M2C_FIELD(arg0, s32 *, 0x3FC) = 6;
        break;
    }
    if ((M2C_FIELD(arg0, s32 *, 0x2F4) & 3) == 1) {
        M2C_FIELD(arg0, s32 *, 0x3FC) = 6;
    }
    tmp1 = M2C_FIELD(arg0, s32 *, 0x308);
    if (tmp1) {
        if (tmp1 == 2) {
            if ((M2C_FIELD(arg0, u16 *, 0x368) == 0) || (M2C_FIELD(arg0, u16 *, 0x176) != 0x100)) {
                M2C_FIELD(arg0, s8 *, 0x175) = 1;
            }
            goto block_38;
        }
    } else {
    block_38:
        if ((M2C_FIELD(arg0, u16 *, 0x368) == 0) || (M2C_FIELD(arg0, u16 *, 0xF6) != 0x100)) {
            M2C_FIELD(arg0, s8 *, 0xF5) = 1;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x800607C4
// 0x800607C4
typedef struct {
    u8 pad0[0x1E];
    u8 b1E;
    u8 pad1F[0x30 - 0x1F];
    u8 b30;
    u8 pad31[0x38 - 0x31];
    s32 w38;
    u8 pad3C[4];
    s32 arr40[11];
} Unk203;

extern s32 D_80090C1C[];
extern s32 D_80090448[];
extern u8 D_800903C8[][12];
extern u16 D_80090428[];

void func_800607C4(u8 *a0, s32 a1)
{
    Unk203 *p;
    s32 *t;
    s32 idx;
    u8 *src;
    s32 *arr;
    s32 i;
    u16 *mask;

    t = D_80090C1C;
    p = (Unk203 *)(a0 + 0x80);
    if (a1 & 1) {
        p = (Unk203 *)(a0 + 0x100);
        t += 4;
    }
    if (a1 & 0x80) {
        t += 8;
    }
    p->w38 = D_80090448[p->b1E];
    idx = *t;
    if (idx == 5) {
        if (p->b30 != 0) {
            idx = 6;
        }
    }
    src = D_800903C8[idx];
    arr = p->arr40;
    for (i = 10; i >= 0; i--) {
        arr[i] = 0;
    }
    i = 0;
    mask = D_80090428;
    for (;;) {
        u8 v;
        if (!(i < 12)) break;
        v = *src & 0xF;
        src++;
        if (v != 0) {
            u8 k = v - 1;
            if (k < 11) {
                arr[k] |= *mask;
            }
        }
        mask++;
        i++;
    }
}
#endif

#if N2O_FUNCTION == 0x800608D4
// 0x800608D4
void func_800608D4(Unk171 *a) {
    s32 v = a->unk30C;
    a->unk2544 = v;
    a->unkFC = v;
    v += 0x800;
    a->unk17C = v;
    a->unk2564 = v;
}
#endif

#if N2O_FUNCTION == 0x800608F4
// 0x800608F4
extern long func_80023678();

void func_800608F4(Unk067 *arg0) {
    func_80023678(arg0);
    arg0->unk2540 = 0;
    arg0->unk2560 = 0;
    arg0->unkA8 = 0;
    arg0->unk128 = 0;
    arg0->unk304 = 0;
}
#endif

#if N2O_FUNCTION == 0x800618BC
// 0x800618BC
s32 func_800567AC(s32, void *, u32, u32 *, s32);
extern u32 D_80090528[];
extern Unk064 D_80090568[];
extern s32 D_800905D8;
extern s32 D_80090CCC[];
s32 D_8001FA80;
s32 D_8001FA84;

void func_800618BC(s32 arg0) {
    u32 *p = D_80090528;
    s32 *q = D_80090CCC;
    s32 s0 = arg0 + 0x49864;
    s32 i = 0;
    do {
        u32 v = p[0];
        s32 best = 0;
        s32 j;
        s32 b, r;
        for (j = 0; j < 14; j++) {
            if (!(v < D_80090568[j].a)) best = j;
        }
        b = D_80090568[best].b;
        *q++ = s0;
        r = func_800567AC(s0, &D_800905D8, v, p + 1, b) + 1;
        s0 += r;
        p += 2;
        i++;
    } while (i < 8);
    D_8001FA80 = *(s32 *)(arg0 + 0x2B0);
    D_8001FA84 = 0;
}
#endif

#if N2O_FUNCTION == 0x80061C50
// 0x80061C50
typedef struct {
    u32 w;
    u32 color;
    u16 a1;
    u16 a2;
} Unk020;
typedef struct {
    s16 cos;
    s16 sin;
} Unk237;
typedef struct {
    u32 tag;
    u32 color;
    u32 xy;
    u32 uv;
    u32 wh;
} Unk220;
Unk220 *func_80061C50(Unk020 *cmd, s32 count, u32 *ot, Unk220 *pkt, s32 base_angle, s32 cx, s32 cy) {
    u32 w3;
    u32 uv = 0x2C2C;
    u32 *ptr;
    u32 wh = 0x40004;
    s32 i = 0;
    u32 val;
    u32 ot_head = *ot;
    int val2;
    s32 d = *((s32 *)(((u8 *)D_8008E87C) + 0x2B0));
    cx -= 2;
    cy -= 2;
    for (;;) {
        u32 r;
        u32 a1;
        u32 a2;
        u32 color;
        u32 col;
        u32 step;
        if (i >= count) {
            break;
        }
        r = (w3 = cmd->w);
        a1 = cmd->a1;
        a2 = cmd->a2;
        color = cmd->color;
        if (r != 0x64) {

            if (count < 4) {
                r = ((r + d) & 0x1F) + 6;
                color = 0x28 - r;
                color = (color | (color << 8)) | (color << 16);
            } else {
                s32 d2 = d - 0x20;
                r = ((r + d2) & 0x3F) + 0x20;
            }
        }
        cmd++;
        step = 0x400U / r;
        col = color | 0x66000000;
        if (((s32)a1) < 0) {
            a1 += 0x1000;
        }
        if (((s32)a2) < 0) {
            a2 += 0x1000;
        }
        val = a1;
        if (a2 < val) {
            u32 tmp = a1;
            if (pkt) {
                a1 = a2;
                a2 = tmp;
            } else {
                a1 = a2;

                a2 = tmp;
            }
        }
        do {
            u32 idx = (a1 - base_angle) & 0xFFF;
            s32 dx = (((Unk237 *)D_80085D9C)[idx].cos * r) >> 12;
            s32 dy = (((Unk237 *)D_80085D9C)[idx].sin * r) >> 12;
            val2 = 16;
            a1 += step;
            pkt->tag = ot_head | 0x04000000;
            ot_head = ((u32)pkt) & 0xFFFFFF;
            pkt->color = col;
            pkt->xy = ((cx + dx) & 0xFFFF) | ((cy - dy) << val2);

            pkt->uv = uv;
            pkt->wh = wh;

            pkt++;
        } while (a1 < a2);
        i++;
    }

    ptr = ot;
    *ptr = ot_head;
    return pkt;
}
#endif

#if N2O_FUNCTION == 0x80061E34
// 0x80061E34
extern s16 D_80085D9E[];

typedef struct {
    u32 tag;
    u32 code;
    u32 xy;
    u32 rgb;
    u32 wh;
} Unk224;

Unk224 *func_80061E34(u32 *ot, Unk224 *p, s32 angle) {
    u32 rgb = 0x808080;
    u32 wh = 0x7800B8;
    u32 mask = 0xFFFFFF;
    s32 off = (angle & 0xFFF) << 2;
    u32 tag = *ot;
    s32 dx = *(s16 *)((u8 *)D_80085D9C + off);
    s32 dy = *(s16 *)((u8 *)D_80085D9E + off);

    p->code = 0x52000000;
    p->rgb = rgb;
    p->wh = wh;

    dx += (s32)p;
    dy += (s32)p;
    dx -= (s32)p;
    dy -= (s32)p;

    dx >>= 5;
    dy >>= 5;
    p->tag = tag | 0x04000000;
    tag = (u32)p & mask;
    p->xy = ((dx + 0xB8) & 0xFFFF) | ((0x78 - dy) << 16);
    *ot = tag;
    return p + 1;
}
#endif

#if N2O_FUNCTION == 0x80062A28
// 0x80062A28
extern u16 D_8001F58E;
extern s32 D_8001F590;
extern s32 D_8001F96C;
extern u32 D_8008EB68;
extern s32 D_8008EC7C;
extern u8 D_800907F8[];
extern u8 D_800907FC[];

u32 *func_80062A28(s32 arg0, u32 *pkt, u32 *ot, s32 flags, s32 *pos) {
    u32 mode = D_8008F6AC;
    u8 *ptr;
    s32 step;
    u32 tag;
    s32 x;
    s32 y;
    s32 i;
    s32 sx;
    u32 color;
    u32 width;
    u32 xy;
    u32 xy2;
    u32 w_off;
    s32 fade;

    D_8001F590 = arg0;
    ptr = D_800907FC;
    step = flags & 0x7FFF;
    D_8001F58E = 0;
    tag = *ot;
    x = pos[0];
    y = ((pos[1] + D_8001F96C) << 1) + 0x170;

    if (step != 0) {
        if (step < 0xFF) {
            color = pos[2];
            sx = x - (step << 1);
            color &= 0xFEFEFE;
            i = 0;
            color >>= 1;
            do {
                pkt = func_800282E8(D_800907F8, sx, color, pkt, tag, 0x02000000, y);
                i++;
                tag = D_8008EB68;
                sx += step;
            } while (i < 5);
            pkt[0] = tag | 0x01000000;
            tag = (u32)pkt & 0xFFFFFF;
            pkt[1] = mode | 0x3C;
            pkt += 2;
        }
    } else {
        color = pos[3];
        D_8008EC7C = 1;
        color &= 0xFEFEFE;
        pkt = func_800282E8(ptr - 4, x, color >> 1, pkt, tag, 0x02000000, y);
        tag = D_8008EB68;
        D_8008EC7C = 0;
        pkt[1] = mode | 0x3C;
        pkt[0] = tag | 0x01000000;
        tag = (u32)pkt & 0xFFFFFF;
        width = D_8001F58E;
        xy = (x << 16) + ((u32)(y - width) >> 1);
        pkt += 2;
        if (flags & 0x8000) {
            u32 c70;
            xy += 0x10000;
            c70 = 0x707070;
            pkt[0] = tag | 0x08000000;
            tag = (u32)pkt & 0xFFFFFF;
            pkt[1] = 0x3A000000;
            xy2 = xy + 0x70000;
            w_off = width + 0x70000;
            pkt[2] = xy;
            pkt[3] = 0;
            pkt[4] = xy + width;
            pkt[5] = c70;
            pkt[6] = xy2;
            pkt[7] = c70;
            pkt[8] = xy + w_off;
            pkt += 9;

            pkt[1] = 0x3A707070;
            pkt[0] = tag | 0x08000000;
            tag = (u32)pkt & 0xFFFFFF;
            pkt[2] = xy2;
            pkt[3] = c70;
            pkt[4] = xy2 + width;
            pkt[5] = 0;
            pkt[6] = xy2 + 0x70000;
            pkt[7] = 0;
            pkt[8] = xy2 + w_off;
            pkt += 9;

            pkt[0] = tag | 0x01000000;
            tag = (u32)pkt & 0xFFFFFF;
            pkt[1] = mode | 0x5C;
            pkt += 2;
        }
    }

    fade = 0x40 - (flags << 3);
    if (fade >= 2) {
        fade = (u32)fade >> 1;
        pkt = func_800282E8(D_800907F8, x + 2, fade | (fade << 8) | (fade << 16), pkt, tag, 0x02000000, y + 4);
        tag = D_8008EB68;
        pkt[1] = mode | 0x5C;
        pkt[0] = tag | 0x01000000;
        tag = (u32)pkt & 0xFFFFFF;
        pkt += 2;
    }

    D_8008EB68 = tag;
    *ot = tag;
    return pkt;
}
#endif

#if N2O_FUNCTION == 0x80062D48
// 0x80062D48
extern s32 D_8008410C;
extern s32 D_800841E4;
extern s32 D_80090868;
s32 D_8001FFA8;
s32 D_8001F5FC;
s32 D_8001F600;

struct Unk_80062D48 {
    char pad_00[0x4C];   /* off 0x0 */
    s32 unk4C;           /* off 0x4C */
    char pad_50[0x1EC];  /* off 0x50 */
    u16 unk23C;          /* off 0x23C */
    char pad_23E[0x4A];  /* off 0x23E */
    u8 unk288;           /* off 0x288 */
    char pad_289[0x139]; /* off 0x289 */
    u16 unk3C2;          /* off 0x3C2 */
    char pad_3C4[0xC];   /* off 0x3C4 */
    s32 unk3D0;          /* off 0x3D0 */
};

void func_80062D48(void *arg0, s32 arg1, s32 arg2, u32 arg3) {
    struct Unk_80062D48 *obj = (struct Unk_80062D48 *)arg0;
    s32 value_a;
    s32 value_b;
    s32 value_c;
    s32 chosen;

    value_a = 0x28;
    switch (obj->unk288) {
    case 3:
        value_a -= 5;
        break;

    case 0:
        if (obj->unk4C > 0) {
            value_a = -0x14;
        } else if (obj->unk23C & 1) {
            value_a += 0x1a;
        }
        break;

    case 1:

    case 5:

    case 6: {
        s32 w = obj->unk3C2;
        chosen = -0x14;
        if ((w < 0) || ((w >= 2) && (w != 0x13))) {
            value_a = chosen;
        }
    } break;
    }

    if (arg3 >= 2) {
        chosen = D_8008410C;
    } else {
        chosen = D_800841E4;
    }
    value_b = D_8001FFA8;
    value_c = value_a - value_b;
    if (value_c >= 6) {
        value_c = 5;
    }
    if (value_c < (-5)) {
        value_c = -5;
        arg2++;
        arg2--;
    }
    D_8001FFA8 = value_b + value_c;
    D_8001F5FC = value_b + value_c;
    D_8001F600 = ((u32)(obj->unk3D0 - 0x170)) >> 1;
    func_80062A28(chosen, arg2, arg1 + 0x78, 0x8000, &D_80090868);
}
#endif

#if N2O_FUNCTION == 0x80062E7C
// 0x80062E7C
extern s32 D_8001F5A0;
extern s32 D_800200D0;
extern s32 D_8008418C;
extern s32 D_80084190;
extern char D_80090808[];
void func_8004DE38(void *);
void func_80062A28(s32, s32, s32, s32, void *);
s32 func_80062E7C(Unk067 *arg0, s32 arg1, s32 arg2, s32 arg3) {
    s32 flags;
    s32 *ptr;
    u16 *ptr2;
    u8 *ptr3;
    s32 value;
    long mode;
    s32 mask;
    s32 extra;
    s32 resource;
    unsigned long val;
    s32 amount;
    s32 result;
    amount = D_800200D0;
    extra = *(ptr = &(*((s32 *)(((u8 *)((void *)arg0)) + 0x2C8))));
    flags = extra;
    if (arg3 != 0) {
        mask = 0x8;
        extra = -0x21;
        value = -0x11;
        resource = D_80084190;
        mode = 1;
    } else {
        mask = 1;
        extra = -5;
        value = -3;
        resource = D_8008418C;
        mode = 2;
    }
    if ((flags & mask) == 0) {
        amount -= 5;
        *((s32 *)(((u8 *)((void *)arg0)) + 0x360)) = 0;

        ptr2 = (u16 *)(0x23C + ((u8 *)((void *)arg0)));

        if (amount < 0) {
            flags &= extra;
            result = 0xFF7F;
            *ptr2 &= result;
            *((s32 *)(((u8 *)((void *)arg0)) + 0x2C8)) = flags;
            return arg2;
        }
    } else {
        *((s32 *)(((u8 *)((void *)arg0)) + 0x360)) = arg3;
        *((s32 *)(((u8 *)((void *)arg0)) + 0x360)) = arg0->updateCount + 1;
        amount += 5;
        if ((amount) > 0x80U) {
            amount = 0x80;
        }
    }
    flags &= value;
    {
        u16 tmp = arg0->statusFlags;
        D_800200D0 = amount;
        amount = 0x80 - amount;
        arg0->statusFlags = tmp | 0x80;
    }
    *((s32 *)(((u8 *)((void *)arg0)) + 0x2C8)) = flags;
    if ((((*((u16 *)(((u8 *)((void *)arg0)) + 0x23C))) & 2) != 0) &&
        (arg3 != ((*((u8 *)(((u8 *)((void *)arg0)) + 0x31A))) & 1))) {
        *((s32 *)(((u8 *)((void *)arg0)) + 0x360)) = 0;
        return arg2;
    }
    result = 0x78;
    val = 0x170;
    mask = 0;
    if ((((*((u8 *)(((u8 *)((void *)arg0)) + 0x288))) == 0) && (mode != 0)) &&
        (((*((u16 *)(((u8 *)((void *)arg0)) + 0x23C))) & 2) == mask)) {
        if (((*((u16 *)(((u8 *)((void *)arg0)) + 0x23C))) & 1) == mask) {
            func_8004DE38(arg0);
            ptr3 = (u8 *)(((u8 *)((void *)arg0)) + 0x31A);
            *ptr3 = 1;
            *ptr3 = ((*ptr3) & mode) | 0x10;
        } else {
            *((u16 *)(((u8 *)((void *)arg0)) + 0x23C)) &= 0xFDFF;
        }
    }
    D_8001F5A0 = (((*((s32 *)(((u8 *)((void *)arg0)) + 0x3D0))) - val) >> 1);
    extra = arg1 + result;
    func_80062A28(resource, arg2, extra, (((u32)amount) >> 3) | 0x8000, D_80090808);
}
#endif

#if N2O_FUNCTION == 0x8006302C
// 0x8006302C
extern s32 D_80084170[];
extern u8 D_80090878[];
s32 D_8001F610;
extern void func_80062A28(s32, s32, s32, u32, void *);

void func_8006302C(u32 a0, s32 a1, s32 a2)
{
    u32 v = a0 >> 3;
    if (v > 0x80) {
        v = 0x80;
    }
    v = 0x80 - v;
    D_8001F610 = (((Unk067 *)D_8008E87C)->worldPos - 0x170) >> 1;
    func_80062A28(D_80084170[(a0 + 1) & 7], a1, a2, (v >> 3) | 0x8000, D_80090878);
}
#endif

#if N2O_FUNCTION == 0x800630A4
// 0x800630A4
s32 D_8001F61C;
s32 D_8001F620;
s32 D_8001F624;
s32 D_8001F628;
extern s32 D_80090888[];

extern void func_80062A28(s32, s32, s32, u32, void *);

void func_800630A4(u32 arg0, s32 arg1, s32 arg2, s32 arg3, u32 arg4, s32 arg5)
{
    if (arg0 >= 0x80) {
        arg0 = 0;
    } else {
        arg0 = 0x80 - arg0;
    }
    D_8001F624 = (arg4 & 0xFCFCFC) >> 2;
    D_8001F61C = arg3;
    D_8001F620 = 0;
    D_8001F628 = arg4;
    func_80062A28(arg5, arg1, arg2, (arg0 >> 3) | 0x8000, D_80090888);
}
#endif

#if N2O_FUNCTION == 0x80063114
// 0x80063114
extern s32 D_80084180;
extern s32 D_8008418C;
extern s32 func_80062A28(s32, s32, s32, u32, void *);

s32 func_80063114(u32 a0, s32 a1, s32 a2, Unk067 *a3)
{
    s32 t;

    if (a0 >= 0x100) {
        return a1;
    }
    if (a3->unk2C8 & 1) {
        t = D_8008418C;
    } else {
        t = D_80084180;
        if (a3->statusFlags & 0x2DB) {
            return a1;
        }
    }
    return func_80062A28(t, a1, a2, a0 >> 3, &D_80090898);
}
#endif

#if N2O_FUNCTION == 0x80063188
// 0x80063188
extern s32 D_80084114;
extern s32 *D_80090898;
extern s32 func_80062A28(s32, s32, s32, s32, void *);
void func_80063188(s32 arg0, s32 arg1) {
    func_80062A28(*(const s32 *)&D_80084114, arg0, arg1, 0, &D_80090898);
}
#endif

#if N2O_FUNCTION == 0x800631C4
// 0x800631C4
s32 D_8001FB14;
s32 func_800631C4(s32 arg0, s32 arg1, s32 arg2) {
    s32 t;
    if (arg1 & arg0) {
        t = D_8001FB14;
        if (arg2 & arg0) {
            t++;
            if (t < 0xAU) {
                D_8001FB14 = t;
                return 0;
            }
            D_8001FB14 = 8;
            return 1;
        }
        D_8001FB14 = 0;
        return 1;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80063C14
// 0x80063C14
void func_80063C14(void *arg0, u32 arg1) {
    s8 *ptr;
    u32 val1;
    s8 *ptr2;
    s8 *ptr3;
    val1 = arg1;
    *((u32 *)(((s8 *)arg0) + 0x74)) = val1;
    if (val1 >= 0x1E) {
        val1 = 0x1E;
    }
    arg1 = *((s32 *)(((s8 *)D_800909F4) + (val1 * 4)));
    *((s32 *)(((s8 *)arg0) + 0x2EC)) = arg1;
    *((s32 *)((ptr3 = (s8 *)arg0) + 0x2F0)) = arg1;
    func_8003BD24(arg0, 1);

    if ((*((u32 *)(ptr2 = (ptr = ((s8 *)arg0) + 0x4C)))) == 0) {
        *((u32 *)ptr) = 0x2800;
    }

    if ((*((u16 *)(((s8 *)arg0) + 0x368))) == 0) {
        func_800608D4(arg0);
    }
}
#endif

#if N2O_FUNCTION == 0x80063C98
// 0x80063C98
s32 D_800200D4;
s32 D_800200D8;
extern s16 D_80091350[];

void func_80063C98(void) {
    s16 *p = D_80091350;
    s16 v = 0x700;
    u32 i = 0;
    D_800200D4 = 0xC8;
    D_800200D8 = 0xC8;
    do {
        p[0] = v;
        p[8] = v;
        v += 0x190;
        i++;
        p++;
    } while (i < 8);
}
#endif

#if N2O_FUNCTION == 0x80063CD8
// 0x80063CD8
extern s32 func_8004D1C0();
extern s32 func_800608F4();
s32 D_8001F3B8;
s32 D_8001F3BC;
s32 D_8001F3C0;
s32 D_8001F3C4;
s32 D_8001FFE4;
s32 D_80020090;

void func_80063CD8(Unk067 *a) {
    a->unk364 = 0;
    *(s16 *)((u8 *)&a->statusFlags) = 0;
    a->unk28C = 0;
    a->unk1A6 = 0;
    a->stateCode = 1;
    D_80020090 = 0;
    func_8004D1C0(0);
    if (a->unk4C == -2) {
        a->unk4C = 0;
    }
    func_800608F4(a, D_8001FFE4);
    D_8001F3B8 = 0x1E;
    D_8001F3C0 = 0;
    D_8001F3C4 = 0xFF;
    D_8001F3BC = 0;
}
#endif

#if N2O_FUNCTION == 0x80063D58
// 0x80063D58
s32 D_8001FB28;
s32 D_80020104;
s32 D_80020108;
s32 D_8001EF80;
s32 D_8001F3B8;
s32 D_8001F3BC;
s32 D_8001F3C0;
s32 D_8001F3C4;
s32 D_8002010C;
extern u8 D_8008F5A2[];
extern u8 D_8008F5CC[];
void func_80063DF8(void);
struct Unk_80063D58 {
    char pad_00[0x4C];  /* off 0x0 */
    char unk4C[4];      /* off 0x4C */
    char pad_50[0x24];  /* off 0x50 */
    char unk74[4];      /* off 0x74 */
    char pad_78[0x14C]; /* off 0x78 */
    char unk1C4[2];     /* off 0x1C4 */
    char pad_1C6[0x76]; /* off 0x1C6 */
    char unk23C[2];     /* off 0x23C */
    char pad_23E[0x4A]; /* off 0x23E */
    u8 unk288;          /* off 0x288 */
    char pad_289[0x6F]; /* off 0x289 */
    char unk2F8[4];     /* off 0x2F8 */
    char unk2FC[4];     /* off 0x2FC */
    char pad_300[0x42]; /* off 0x300 */
    char unk342[2];     /* off 0x342 */
    char pad_344[0x2];  /* off 0x344 */
    char unk346[2];     /* off 0x346 */
    char pad_348[0x4];  /* off 0x348 */
    char unk34C[4];     /* off 0x34C */
    char unk350[4];     /* off 0x350 */
    char pad_354[0x10]; /* off 0x354 */
    char unk364[4];     /* off 0x364 */
};
void func_80063D58(char *arg0) {
    struct Unk_80063D58 *self = (struct Unk_80063D58 *)arg0;
    int value;
    func_80075CEC(0x140);
    value = *(s32 *)self->unk34C != 0;
    D_8001EF80 = 0x80;
    *(s32 *)self->unk364 = 0;
    if (value) {
        *(s32 *)self->unk34C = 0;
        *(s32 *)self->unk4C = *(s32 *)self->unk350;
        D_8001F3C4 = 0xFF;
        D_8001F3B8 = 0x1E;
        D_8001F3C0 = 0;
        D_8001F3BC = 0;
        *(s16 *)self->unk342 = 0x60;
        *(s16 *)self->unk346 = 0x3A;
        *(s32 *)self->unk74 = 0;
        *(s16 *)self->unk1C4 = 0;
        self->unk288 = 1;
        *(s32 *)self->unk2FC = 0;
        *(s32 *)self->unk2F8 = 0;
        *(u16 *)self->unk23C &= 0xFFBD;
        func_8004D1C0(0);
    }
}

void func_80064528(char *p, s16 b);
#endif

#if N2O_FUNCTION == 0x80063DF8
// 0x80063DF8
s32 D_8001FB28;
s32 D_80020104;
s32 D_80020108;
s32 D_8001EF80;
s32 D_8001F3B8;
s32 D_8001F3BC;
s32 D_8001F3C0;
s32 D_8001F3C4;
s32 D_8002010C;
extern u8 D_8008F5A2[];
extern u8 D_8008F5CC[];

void func_80063DF8(void) {
    s32 n = 0;
    u8 *a = D_8008F5A2;
    u8 *b = D_8008F5CC;
    s32 i = 0x14;
    D_80020104 = 0;
    D_80020108 = 0;
    do {
        if (*a != 0 || *b != 0) {
            n += 1;
        }
        a += 2;
        i -= 1;
        b += 2;
    } while (i != 0);
    D_8001FB28 = n;
}
#endif

#if N2O_FUNCTION == 0x80064528
// 0x80064528
extern s32 func_8004C504(s32, s32);
typedef struct Unk_80064528 {
    char pad_00[0x43];  /* off 0x0 */
    u8 unk43;           /* off 0x43 */
    char pad_44[0x8];   /* off 0x44 */
    s32 unk4C;          /* off 0x4C */
    char pad_50[0x24];  /* off 0x50 */
    s32 unk74;          /* off 0x74 */
    char pad_78[0x284]; /* off 0x78 */
    s32 unk2FC;         /* off 0x2FC */
    s32 unk300;         /* off 0x300 */
    char pad_304[0x64]; /* off 0x304 */
    s16 unk368;         /* off 0x368 */
    char pad_36A[0x16]; /* off 0x36A */
    s32 unk380;         /* off 0x380 */
} Unk_80064528;

extern s32 D_8001F3BC;
extern s32 D_8002010C;

void func_80064528(Unk_80064528 *self, s16 arg1) {
    s32 *ptr;
    s32 value;
    s32 c = 0x23;

    if (self->unk4C == 0) {
        if (self->unk43 == 0) {
            self->unk4C = c;
        }
    }
    D_8001F3BC = 0x16;
    ptr = &self->unk74;
    value = *ptr;
    D_8002010C = 0;
    self->unk368 = arg1;
    self->unk2FC = 0;
    self->unk300 = 0xC3;
    self->unk380 = value;
    ((void (*)(s32))func_8004C504)(0x3E);
}
#endif

#if N2O_FUNCTION == 0x80064590
// 0x80064590
struct Unk031 {
    u32 a;
    s32 b;
};
extern struct Unk031 D_80090528[];
extern u32 D_80090558[], D_80090564[];
struct Unk041 {
    s16 a, b;
    s8 c, d, e;
};
extern struct Unk041 D_8009137C[];
s32 insert_ranked_score(s32 arg0, u32 arg1) {
    u32 i, j;
    struct Unk031 *p;
    struct Unk041 *q;
    u32 *s;
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile u32 *d;
    s32 ret;
    p = D_80090528;
    i = 0;
    ret = arg0 + 1;
    q = &D_8009137C[arg0];
    q->b = 0;
    q->a = 0;
    q->c = 0;
    q->d = 0;
    q->e = 0;
    for (;;) {
        if (i >= 8) {
            return 0;
        }
        if (p->a < arg1) {
            s = D_80090558;
            j = i;
            if (i < 7) {
                d = D_80090564;
                do {
                    u32 x = *s;
                    u32 y = d[-2];
                    s -= 2;
                    j++;
                    d[-1] = x;
                    d[0] = y;
                    d -= 2;
                } while (j < 7);
            }
            p->a = arg1;
            p->b = 0;
            q->b = i + 1;
            return ret;
        }
        p++;
        i++;
    }
}
#endif

#if N2O_FUNCTION == 0x8006464C
// 0x8006464C
u32 insert_ranked_score(u32, u32);

s32 func_8006464C(Unk067 *p) {
    u32 s2 = *(u32 *)((u8 *)&p->unk1E0);
    u32 flags = p->pendingFlags;
    u32 s1 = p->unk1F8;
    u32 s0;

    if (!(flags & 1)) {
        s2 = 0;
    }
    if (!(flags & 2)) {
        s1 = 0;
    }
    if (s1 < s2) {
        s0 = insert_ranked_score(0u, s2);
        s0 |= insert_ranked_score(1u, s1);
    } else {
        s0 = insert_ranked_score(1u, s1);
        s0 |= insert_ranked_score(0u, s2);
    }
    if (s0 == 3u) {
        s0 = 1u;
    }
    p->pendingFlags = 0;
    return s0;
}
#endif

#if N2O_FUNCTION == 0x80064710
// 0x80064710
typedef struct { u8 b[16]; } Unk009;
extern Unk009 D_8009137C;
extern u8 *D_8008FF80;
extern void build_save_data_block(void *);

void func_80064710(Unk067 *arg0) {
    Unk185 *p = D_8008FF80;
    s32 v;
    build_save_data_block(((u8 *)p) + 0x3B0);
    p->unk39C = arg0->unk1E0;
    p->unk3A0 = *(s32*)((u8 *)&arg0->unk1F8);
    p->unk3A4 = arg0->lives;
    p->unk3A8 = arg0->unk20C;
    *(Unk009*)(((u8 *)p) + 0x38C) = D_8009137C;
    v = arg0->queuedWeapon;
    p->unk3AC = v;
    if (arg0->unk3B4 != 0) {
        p->unk3AC = v | 0x200;
    }
}
#endif

#if N2O_FUNCTION == 0x800647E8
// 0x800647E8
s32 func_8006464C(void);
s32 func_8004D1C0(s32);
void reset_player_gameplay_state(void *);

void func_800647E8(Unk067 *arg0) {
    s32 var_v1;

    var_v1 = 0;
    if (arg0->unk3B4 == 0) {
        var_v1 = func_8006464C();
    }
    arg0->unk394 = var_v1;
    if (var_v1 == 0) {
        arg0->unk1BC = 0;
        reset_player_gameplay_state(arg0);
        return;
    }
    arg0->unk346 = 0x3A;
    arg0->unk34A = 0x3A;
    func_8004D1C0(0);
    if (arg0->stateCode != 6) {
        arg0->stateCode = 6;
        arg0->unk289 = 5;
    }
    arg0->unk1BC = 0x3FC;
}
#endif

#if N2O_FUNCTION == 0x8006487C
// 0x8006487C
struct Unk_8006487C_2 {
    char pad_00[0x1E0]; /* off 0x0 */
    char unkF01C[4];  /* off 0x1E0 */
    char pad_1E4[0x10]; /* off 0x1E4 */
    u8 unkF01D;       /* off 0x1F4 */
    char pad_1F5[0x3];  /* off 0x1F5 */
    char unkF01E[4];  /* off 0x1F8 */
    char pad_1FC[0x10]; /* off 0x1FC */
    u8 unkF01F;       /* off 0x20C */
    char pad_20D[0x2F]; /* off 0x20D */
    char unkF022[2];  /* off 0x23C */
    char pad_23E[0x4A]; /* off 0x23E */
    u8 unkF029;       /* off 0x288 */
    char pad_289[0x3];  /* off 0x289 */
    char unkF02A[4];  /* off 0x28C */
    char pad_290[0x78]; /* off 0x290 */
    char unkF02F[4];  /* off 0x308 */
    char pad_30C[0x88]; /* off 0x30C */
    char unkF039[4];  /* off 0x394 */
    char pad_398[0x1C]; /* off 0x398 */
    char unkF03F[4];  /* off 0x3B4 */
    char pad_3B8[0x50]; /* off 0x3B8 */
    char unk408[4];  /* off 0x408 */
};
struct Unk_8006487C {
    char pad_00[0x388];   /* off 0x0 */
    char unkF037[4];    /* off 0x388 */
    char unkF038[0x10]; /* off 0x38C */
    char unkF03A[4];    /* off 0x39C */
    char unkF03B[4];    /* off 0x3A0 */
    char unkF03C[4];    /* off 0x3A4 */
    char unkF03D[4];    /* off 0x3A8 */
    char unkF03E[4];    /* off 0x3AC */
};
extern s32 D_8008FF80;
extern s32 D_8009137C;
extern s32 D_8008EC88;
s32 D_8001F154;
s32 D_8001F3B8;
s32 D_8001F3BC;
s32 D_8001F3C0;
s32 D_8001F3C4;

void func_8006487C(struct Unk_8006487C_2 *self) {
    struct Unk_8006487C *ptr = (struct Unk_8006487C *)D_8008FF80;
    s32 value;
    u32 flags;
    u32 value2;
    u32 value3;
    u32 value4;

    if (*(u32 *)ptr->unkF037 > 9) {
        *(u32 *)self->unkF01C = *(u32 *)ptr->unkF03A;
        *(u32 *)self->unkF01E = *(u32 *)ptr->unkF03B;
        value = *(s32 *)ptr->unkF03C;
        if ((u32)(value - 5) < 4) {
            value = 5;
        }
        self->unkF01D = value;
        value = *(s32 *)ptr->unkF03D;
        if ((u32)(value - 5) < 4) {
            value = 5;
        }
        self->unkF01F = value;
        memcpy((u8 *)&D_8009137C, ptr->unkF038, 16);
        value2 = *(u32 *)ptr->unkF03E;
        flags = value2 & 0xff;
        *(u32 *)self->unk408 = flags ? 3 : 1;
        value4 = value2 & 0x200;
        *(u32 *)self->unkF02F = flags;
        if (value4) {
            *(u32 *)self->unkF03F = 1;
        }
        *(u32 *)self->unkF02A = 0;
        func_80027C84((u8 *)self, 0, 0);
        func_80027C84((u8 *)self, 1, 0);
        *(u32 *)self->unkF02A = 1;
        func_800647E8((u8 *)self);
        value3 = *(u32 *)self->unkF039;
        D_8001F154 = 0x1e;
        if (value3) {
            *(u32 *)self->unkF02A = 0;
            self->unkF029 = 1;
            *(u16 *)self->unkF022 = *(u16 *)self->unkF022 & 0xfffb;
            D_8001F3C0 = 2;
            D_8001F3B8 = 0x1e;
            D_8001F3BC = 0x17;
            D_8001F3C4 = 1;
            func_80027C84((u8 *)self, 0, 0);
            func_80027C84((u8 *)self, 1, 0);
        }
        if (*(u32 *)self->unkF02F == 0) {
            D_8008EC88 = 1;
        } else {
            D_8008EC88 = 5;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80065090
// 0x80065090
struct Unk_80065090_2 {
    char pad_00[0x4]; /* off 0x0 */
    s32 unk4;         /* off 0x4 */
    char pad_08[0x8]; /* off 0x8 */
    u16 unk10;        /* off 0x10 */
    u16 unk12;        /* off 0x12 */
};

extern int func_800603B8;
void func_8004D1C0(s32);
void func_80063C98(u8 *);
void func_80063D58(u8 *);
void func_80063DF8(u8 *);
void func_80064528(u8 *, s32);
void SetFarColor(s32, s32, s32);
void func_80075CEC(s32);

extern s32 D_8001F3B8;
extern s32 D_8001F3BC;
extern s32 D_8001F3C0;
extern s32 D_8001F3C4;
extern u16 D_8001F3C8;
extern s32 D_80020090;
extern s32 D_80020120;
extern s32 D_80020124;
extern s32 D_8008EC88;
extern u8 D_80090624[];

struct Unk_80065090 {
    char pad_00[0xF6];    /* off 0x0 */
    char unkF6[2];        /* off 0xF6 */
    char pad_F8[0x7E];    /* off 0xF8 */
    char unk176[2];       /* off 0x176 */
    char pad_178[0x44];   /* off 0x178 */
    char unk1BC[2];       /* off 0x1BC */
    char pad_1BE[0x36];   /* off 0x1BE */
    u8 unk1F4;            /* off 0x1F4 */
    char pad_1F5[0x1];    /* off 0x1F5 */
    u8 unk1F6;            /* off 0x1F6 */
    char pad_1F7[0x15];   /* off 0x1F7 */
    u8 unk20C;            /* off 0x20C */
    char pad_20D[0x1];    /* off 0x20D */
    u8 unk20E;            /* off 0x20E */
    char pad_20F[0x2D];   /* off 0x20F */
    char unk23C[2];       /* off 0x23C */
    char pad_23E[0x52];   /* off 0x23E */
    char unk290[4];       /* off 0x290 */
    char pad_294[0x74];   /* off 0x294 */
    char unk308[4];       /* off 0x308 */
    char pad_30C[0x7];    /* off 0x30C */
    u8 unk313;            /* off 0x313 */
    char pad_314[0x32];   /* off 0x314 */
    char unk346[2];       /* off 0x346 */
    char pad_348[0x2];    /* off 0x348 */
    char unk34A[2];       /* off 0x34A */
    char unk34C[4];       /* off 0x34C */
    char pad_350[0x18];   /* off 0x350 */
    char unk368[2];       /* off 0x368 */
    char pad_36A[0x2A];   /* off 0x36A */
    char unk394[4];       /* off 0x394 */
    char pad_398[0x8];    /* off 0x398 */
    char unk3A0[4];       /* off 0x3A0 */
    char unk3A4[4];       /* off 0x3A4 */
    char pad_3A8[0x28];   /* off 0x3A8 */
    char unk3D0[4];       /* off 0x3D0 */
    char pad_3D4[0x1C];   /* off 0x3D4 */
    char unk3F0[4];       /* off 0x3F0 */
    char unk3F4[4];       /* off 0x3F4 */
    char pad_3F8[0x213A]; /* off 0x3F8 */
    char unk2532[2];      /* off 0x2532 */
    char pad_2534[0x1E];  /* off 0x2534 */
    char unk2552[2];      /* off 0x2552 */
};

void func_80065090(struct Unk_80065090 *self) {
    u32 value;
    struct Unk_80065090_2 *ptr;

    switch (*(s32 *)self->unk308) {
    case 2: {
        s32 val1 = *(s32 *)self->unk3F4;
        if (*(u16 *)self->unk368 == 0) {
            *(s16 *)self->unk176 = val1;
        }
    }
    case 0: {
        s32 val2 = *(s32 *)self->unk3F0;
        if (*(u16 *)self->unk368 == 0) {
            *(s16 *)self->unkF6 = val2;
        }
        break;
    }
    }

    *(s32 *)self->unk290 = 0;
    *(s32 *)self->unk3D0 = 0x170;
    ((void (*)(u8 *, s32)) & func_800603B8)((u8 *)self, 0);
    *(s32 *)self->unk3A0 = 0x140;
    *(s32 *)self->unk3A4 = 0x140;
    *(u16 *)self->unk23C &= 0xFFFD;
    func_80075CEC(0x140);

    if (*(s32 *)self->unk394 != 0) {
        *(s16 *)self->unk1BC = 0;
        D_8001F3C4 = 0xFF;
        D_8001F3B8 = 0x1E;
        D_8001F3C0 = 0;
        D_8001F3BC = 0x17;
        D_80020120 = 0;
        D_80020124 = 0;
    } else if (*(s32 *)self->unk34C != 0) {
        func_80063D58((u8 *)self);
    } else {
        D_8001F3C4 = 0xFF;
        D_8001F3B8 = 0x1E;
        D_8001F3C0 = 0;
        ptr = (struct Unk_80065090_2 *)D_80090624;
        if (*(s32 *)self->unk308 == 0) {
            D_8001F3C8 = 1;
        } else {
            D_8001F3C8 = 0;
            if (self->unk1F4 != 0) {
                D_8001F3C8 = 1;
            }
            if (self->unk20C != 0) {
                D_8001F3C8 |= 2;
            }
        }

        ptr->unk12 = ptr->unk10;
        value = self->unk1F6;
        if (self->unk1F4 == 0) {
            value = 0;
        }
        if (self->unk313 != 0 && value != 0 && value < 5) {
            value = 5;
            self->unk1F6 = value;
        }
        if (value >= 5) {
            func_80064528((u8 *)self, 1);
        } else {
            value = self->unk20E;
            if (self->unk20C == 0) {
                value = 0;
            }
            if (value >= 5) {
                func_80064528((u8 *)self, 2);
            } else {
                ptr->unk4 = 0x15;
                SetFarColor(0, 0, 0);
                *(s16 *)self->unk368 = 0;
            }
        }

        if (*(s32 *)self->unk308 != 0) {
            switch (*(u16 *)self->unk368) {
            case 0:
                if (self->unk1F4 != 0) {
                    *(s16 *)self->unk346 = 0;
                    *(u16 *)self->unk2532 |= 0x10;
                } else {
                    *(s16 *)self->unk346 = 0x3A;
                }
                if (self->unk20C != 0) {
                    *(s16 *)self->unk34A = 0;
                    *(u16 *)self->unk2552 |= 0x10;
                } else {
                    *(s16 *)self->unk34A = 0x3A;
                }
                break;
            case 1:
                *(s16 *)self->unk346 = 0;
                *(s16 *)self->unk34A = 0x3A;
                *(u16 *)self->unk2552 &= 0xFFEF;
                break;
            case 2:
                *(s16 *)self->unk346 = 0x3A;
                *(s16 *)self->unk34A = 0;
                *(u16 *)self->unk2532 &= 0xFFEF;
                break;
            }
        }

        func_8004D1C0(0);
        func_80063DF8((u8 *)self);
        D_80020090 = 0;
        D_8008EC88 <<= 1;
        func_80063C98((u8 *)self);
    }
}
#endif

#if N2O_FUNCTION == 0x8006665C
// 0x8006665C
extern unsigned char D_80090020[];
s32 func_8006D3BC();

void func_8006665C(Unk067 *p) {
    u8 a2;
    p->unk2DC = 0;
    p->unk2E0 = 0;
    p->shipTableValue = D_80090020[p->shipIndex & 7];
    a2 = D_80090020[p->tableIndex & 7];
    *(s16 *)((char *)&p->unk2558) = a2;
    if (*(s32 *)p != 0) {
        func_8006D3BC(p, p->shipTableValue, a2);
    }
}
#endif

#if N2O_FUNCTION == 0x800666C8
// 0x800666C8
extern void func_80027C84(void *, u8, s32);
extern void add_capped_counter_and_update_digits(void *, u8, s32);
extern void func_8006665C(void *);
extern void func_8006D4B0(void *);

void func_800666C8(void *arg0, void *arg1)
{
    Unk067 *base = (Unk067 *)arg0;
    u8 *q = ((u8 *)base) + 0xEB;
    u32 i = 0;
    u8 b;

    base->unk28C = 0;
    do {
        u8 *e;
        q += 0x80;
        b = (u8)i;
        ((u16 *)((u8 *)base))[284 + i] = (u16)((((u16 *)((u8 *)base))[282 + i] << 8) | 1);
        
        q[3] = 0;
        q[0x13] = 0;
        q[9] = 0;
        q[2] = 0; q[4] = 0;
        e = ((u8 *)base) + 0x18 * i;
        *(e + 0x1F6) = 0;
        *(s32 *)(e + 0x1E4) = 0;
        func_80027C84(base, b, 0);
        add_capped_counter_and_update_digits(base, b, 0);
        q += 0x80;
        i++;
    } while (i < 2);
    if (base->queuedWeapon != 0 && *((u8 *)&base->unk20C) != 0) {
        base->unk2552 = 0x10;
    }
    if (*((u8 *)&base->lives) != 0) {
        base->unk2532 = 0x10;
    }
    func_8006665C(base);
    *(u16 *)((u8 *)&base->unk1C4) = 0;
    func_8006D4B0(base);
}
#endif

#if N2O_FUNCTION == 0x800674CC
// 0x800674CC
typedef struct {
    char pad_00[0x74];    /* off 0x0 */
    s32 stage;            /* off 0x74 */
    char pad_78[0x210];   /* off 0x78 */
    s32 unkF029;        /* off 0x288 */
    s32 unkF02A;        /* off 0x28C */
    s32 unkF02B;        /* off 0x290 */
    char pad_294[0x68];   /* off 0x294 */
    s32 unkF02E;        /* off 0x2FC */
    char pad_300[0x46];   /* off 0x300 */
    s16 unkF032;        /* off 0x346 */
    char pad_348[2];      /* off 0x348 */
    s16 unkF033;        /* off 0x34A */
    char pad_34C[0x84];   /* off 0x34C */
    s32 unkF041;        /* off 0x3D0 */
    char pad_3D4[0x1B5E]; /* off 0x3D4 */
    s16 unkF024;       /* off 0x2532 */
    char pad_2534[0x1C];  /* off 0x2534 */
    s16 unkF026;       /* off 0x2552 */
} Unk_800674CC;
s32 D_8001FFE8;
extern s32 D_8008EC88;
void func_800674CC(void *arg0) {
    Unk_800674CC *p = (Unk_800674CC *)arg0;
    s32 v;
    s32 a;
    ((s32(*)(void))(&func_80060484))();
    func_80060208(p);
    p->unkF02B = 0;
    p->unkF041 = 0x170;
    ((s32(*)(void *, s32))(&func_800603B8))(p, 0);
    v = *(s32 *)((char *)p + 0x74);
    p->unkF029 = 5;
    *(s16 *)((char *)p + 0x2532) = 0;
    *(s16 *)((char *)p + 0x2552) = 0;
    *(s32 *)((char *)p + 0x2FC) = 0;
    D_8001F3C0 = 0x11;
    D_8001F3B8 = 0x1D;
    D_8001F3BC = 7;
    a = *(s32 *)((char *)p + 0x74);
    D_8008EC88 *= 2;
    D_8001FFE8 = v;
    func_800608F4(p, a);
    *(s16 *)((char *)p + 0x346) = 0x3A;
    *(s16 *)((char *)p + 0x34A) = 0x3A;
}
#endif

#if N2O_FUNCTION == 0x80067574
// 0x80067574
extern void reset_player_gameplay_state(void *);
extern void func_8004C4E0(s32);
typedef struct {
    u8 pad0[0x10];
    u32 flags10;
    u32 flags14;
    u8 pad18[0x420 - 0x18];
    u32 counter;
} Unk204;
void func_80067574(Unk204 *obj, s32 arg1) {
    u32 f;
    char counter2;
    u32 c;
    f = (*obj).flags10;

    if (counter2 = 1 & f) {
        c = obj->counter;
        if ((!(obj->flags14 & 1)) && (!(f & 8))) {
            c = 1;
        }
        if (0 != c) {
            if (f & 8) {
                counter2 = 1;
                c = (c + counter2) + arg1;
                if (c > 100) {
                    reset_player_gameplay_state(obj);
                    func_8004C4E0(0x29);
                }
            } else {
                c = 1;
            }
        }
        obj->counter = c;
    } else {
        obj->counter = 0;
    }
}
#endif

#if N2O_FUNCTION == 0x8006C30C
// 0x8006C30C
s32 func_80027C84(void *, s32, s32);
s32 func_8004D1C0();
extern s32 func_800603B8_call(void *, s32) __asm__("func_800603B8");
s32 func_800607C4(void *, s32);
s32 func_800608F4(void *, s32);
s32 SetFarColor(s32, s32, s32);
s32 func_80075CEC(s32);
s32 D_8001EF80, D_8001F1F0, D_8001F200, D_8001F214, D_8001F2BC, D_8001F3B8, D_8001F3C4;
extern s32 D_8008EC88;

typedef struct Unk_8006C30C_2 {
    s32 unkF001;     /* off 0x0 */
    char pad_4[0xC]; /* off 0x4 */
} Unk_8006C30C_2;
extern Unk_8006C30C_2 D_800912BC[4], D_800912C0[4];

typedef struct Unk_8006C30C {
    char pad_0[0x4C];     /* off 0x0 */
    s32 unkF04B;         /* off 0x4C */
    s32 unkF04C;         /* off 0x50 */
    char pad_54[0x20];    /* off 0x54 */
    s32 unkF04E;         /* off 0x74 */
    char pad_78[0x7D];    /* off 0x78 */
    s8 unkF5;          /* off 0xF5 */
    s16 unkF050;         /* off 0xF6 */
    char pad_F8[0x7D];    /* off 0xF8 */
    s8 unk175;         /* off 0x175 */
    s16 unkF010;        /* off 0x176 */
    char pad_178[0x26];   /* off 0x178 */
    s16 unkF013;        /* off 0x19E */
    char pad_1A0[0x6];    /* off 0x1A0 */
    s16 unkF015;        /* off 0x1A6 */
    char pad_1A8[0x14];   /* off 0x1A8 */
    s16 unkF017;        /* off 0x1BC */
    char pad_1BE[0x6];    /* off 0x1BE */
    s16 unkF018;        /* off 0x1C4 */
    char pad_1C6[0x4A];   /* off 0x1C6 */
    s32 unkF020;        /* off 0x210 */
    char pad_214[0x14];   /* off 0x214 */
    s16 unk228;        /* off 0x228 */
    char pad_22A[0x12];   /* off 0x22A */
    s16 unkF022;        /* off 0x23C */
    char pad_23E[0x14];   /* off 0x23E */
    s16 unkF023;        /* off 0x252 */
    char pad_254[0x4];    /* off 0x254 */
    s8 unkF027;         /* off 0x258 */
    s8 unkF028;         /* off 0x259 */
    char pad_25A[0x2E];   /* off 0x25A */
    s8 unkF029;         /* off 0x288 */
    char pad_289[0x3];    /* off 0x289 */
    s32 unkF02A;        /* off 0x28C */
    s32 unkF02B;        /* off 0x290 */
    char pad_294[0x64];   /* off 0x294 */
    s32 unkF02D;        /* off 0x2F8 */
    s32 unkF02E;        /* off 0x2FC */
    char pad_300[0x8];    /* off 0x300 */
    s32 unkF02F;        /* off 0x308 */
    char pad_30C[0x34];   /* off 0x30C */
    s16 unkF030;        /* off 0x340 */
    s16 unkF031;        /* off 0x342 */
    char pad_344[0x2];    /* off 0x344 */
    s16 unkF032;        /* off 0x346 */
    char pad_348[0x2];    /* off 0x348 */
    s16 unkF033;        /* off 0x34A */
    char pad_34C[0x14];   /* off 0x34C */
    s32 unk360;        /* off 0x360 */
    s32 unkF035;        /* off 0x364 */
    u16 unkF036;        /* off 0x368 */
    char pad_36A[0x36];   /* off 0x36A */
    s32 unkF03B;        /* off 0x3A0 */
    s32 unkF03C;        /* off 0x3A4 */
    char pad_3A8[0x28];   /* off 0x3A8 */
    s32 unkF041;        /* off 0x3D0 */
    char pad_3D4[0x1C];   /* off 0x3D4 */
    s32 unkF047;        /* off 0x3F0 */
    s32 unkF048;        /* off 0x3F4 */
    char pad_3F8[0x2152]; /* off 0x3F8 */
    s16 unkF025;       /* off 0x254A */
    char pad_254C[0x6];   /* off 0x254C */
    s16 unkF026;       /* off 0x2552 */
} Unk_8006C30C;

void reset_player_gameplay_state(Unk_8006C30C *self) {
    /* Field pointers preserve the original compiler's alias assumptions. */
    s32 *ptr;
    s16 *ptr_1;
    s8 *ptr_3;
    u16 value;
    s32 value_1;
    s32 i;
    s32 value_2;
    ptr = &self->unkF02A;
    *ptr = 0;
    ptr = &self->unkF020;
    *ptr = D_8001F2BC;
    func_80027C84(self, 2, 0);
    self->unkF02E = 0;
    self->unkF5 = 0;
    self->unk175 = 0;
    self->unkF050 = 0x500;
    self->unkF010 = 0x500;
    self->unkF02D = 0;
    func_800603B8_call(self, 0);
    self->unkF02B = 0;
    self->unkF041 = 0x170;
    self->unkF03B = 0x140;
    self->unkF03C = 0x140;
    func_80075CEC(0x140);
    value = self->unkF036;
    D_8001EF80 = 0x80;
    ptr = &self->unk360;
    *ptr = 0;
    if (value) {
        SetFarColor(0, 0, 0);
        self->unkF036 = 0;
        func_800608F4(self, self->unkF04E);
    }
    ptr_1 = &self->unkF032;
    *ptr_1 = 0x3a;
    ptr_1 = &self->unkF033;
    *ptr_1 = 0x3a;
    ptr = &self->unkF02F;
    *ptr = 0;
    ptr = &self->unkF04C;
    *ptr = 0;
    D_8001F3B8 = 0;
    ptr = &self->unkF02F;
    *ptr = 0;
    D_8001F3C4 = 0;
    ptr_1 = &self->unkF025;
    *ptr_1 = 0xb4;
    ptr_1 = &self->unkF023;
    *ptr_1 = 0x82;
    ptr = &self->unkF047;
    *ptr = 0x500;
    ptr = &self->unkF048;
    *ptr = 0x500;
    ptr_3 = &self->unkF029;
    *ptr_3 = 3;
    ptr = &self->unkF04B;
    value_2 = *ptr;
    ptr_1 = &self->unkF017;
    *ptr_1 = 0;
    ptr = &self->unkF035;
    *ptr = 1;
    ptr_1 = &self->unkF022;
    *ptr_1 = 4;
    ptr_1 = &self->unkF030;
    *ptr_1 = 0;
    ptr_1 = &self->unkF031;
    *ptr_1 = 0;
    ptr_1 = &self->unkF013;
    *ptr_1 = 0;
    ptr_1 = &self->unkF015;
    *ptr_1 = 0;
    if (value_2 != -1) {
        ptr = &self->unkF04B;
        *ptr = -2;
    }
    value_1 = 0;
    i = 0;
    ptr_3 = &self->unkF027;
    *ptr_3 = 0;
    ptr_3 = &self->unkF028;
    *ptr_3 = 0;
    ptr_1 = &self->unk228;
    *ptr_1 = 0;
    ptr_1 = &self->unkF018;
    *ptr_1 = 0;
    ptr_1 = &self->unkF026;
    *ptr_1 = 0;
    D_8001F1F0 = 1;
    D_8001F200 = 0xed8;
    D_8001F214 = 0;
    do {
        D_800912C0[i].unkF001 = value_1;
        D_800912BC[i].unkF001 = 0;
        i++;
        value_1 += 0x186;
    } while (i < 4);
    ptr = &self->unkF02A;
    *ptr = 1;
    func_8004D1C0(1);
    if (!(D_8008EC88 & 0xa)) {
        D_8008EC88 *= 2;
    }
    func_800607C4(self, 0x80);
}
#endif

#if N2O_FUNCTION == 0x8006D3BC
// 0x8006D3BC
extern char D_800909EC[];
extern char D_800909F0[];
void *func_8006CF4C(void *, void *, s32, void *);
void func_8006D3BC(Unk067 *arg0, s32 arg1, s32 arg2) {
    Unk067 *sp;
    s32 tmp1;
    s32 tmp2;
    s32 tmp3;
    char *ptr;
    sp = ((char *)arg0);
    tmp1 = arg1;
    tmp3 = arg2;
    if (tmp1 == 0) {
        tmp1 = 2;
    }
    if (tmp3 == 0) {
        tmp3 = 2;
    }
    if ((arg0->unk2DC != tmp1) || (sp->unk2E0 != tmp3)) {
        if (sp->unk2E0 == tmp3) {
            tmp2 = sp->unk2D8;
        } else {
            ptr = ((char *)sp);
            sp->unk2E0 = tmp3;
            tmp2 = (s32)(ptr + 0x7BC64);
            tmp2 = (s32)func_8006CF4C(sp, (void *)(tmp2 + 0x64000), tmp3, D_800909F0);
            *((s32 *)(0x2D8 + ((char *)sp))) = tmp2;
        }
        arg0->unk2D4 = (s32)func_8006CF4C(arg0, (void *)tmp2, tmp1, D_800909EC);
        arg0->unk2DC = tmp1;
    }
}
#endif

#if N2O_FUNCTION == 0x8006D488
// 0x8006D488
void func_8006D3BC(void *, u16, u16);
void func_8006D488(Unk067 *arg0) {
    func_8006D3BC(arg0, arg0->shipTableValue, arg0->unk2558);
}
#endif

#if N2O_FUNCTION == 0x8006D4B0
// 0x8006D4B0
void func_8006D4B0(s32 a) {
    func_800607C4(a, 0);
    func_800607C4(a, 1);
}
#endif

#if N2O_FUNCTION == 0x8006D4E8
// 0x8006D4E8
typedef struct {
    u16 a;
    u16 b;
} Unk228;
extern Unk228 D_80090E98[];
extern u16 D_80090EA4[];
extern u8 D_80090EE8[];
void func_80056C8C(u8 *);
/* FAKE: permuter temps (new_var) steer register allocation; do-while(0) wrapper changes block layout */
u16 func_8006D4E8(u8 c) {
    int val;
    int val2;
    u8 v1;
    int val3;
    s32 a3;
    u16 ret;
    ret = 0x61;
    val3 = 0x3F;
    v1 = (a3 = 0);
    ret = (c >= 0x5B) && (c < ret);
    if (0 == c) {
        if (c) {
            return 0;
        } else {
            return 0;
        }
    }
    if ((c >= 0x20) && (c < 0x30)) {
        v1 = 1;
    } else if ((c >= 0x30) && (c < 0x3A)) {
    } else if ((c >= 0x3A) && (c < 0x41)) {
        v1 = 0xB;
    } else {
        val2 = 1;
        if ((c >= 0x41) && (0x5B > c)) {
            a3 = val2;
        } else {
            val = 2;
            if ((c >= 0x5B) && (c < 0x61)) {
                v1 = 0x25;
            } else if ((c >= 0x61) && (c < 0x7B)) {
                a3 = val;
            } else if ((c >= 0x7B) && (c < 0x7F)) {
                v1 = val3;
            } else {
                func_80056C8C(D_80090EE8);
                return 0;
            }
        }
    }
    if (v1 != 0) {
        s32 tmp = c;
        s32 off = v1 + 0x1F;
        ret = D_80090EA4[tmp - off];
    } else if (c) {
        ret = (D_80090E98[a3].a + c) - D_80090E98[a3].b;
    } else {
        ret = (D_80090E98[a3].a + c) - D_80090E98[a3].b;
    }
    return ret;
}
#endif

#if N2O_FUNCTION == 0x8006D628
// 0x8006D628
s32 D_80020150;
s32 D_80020154;
s32 D_80020158;
s32 D_8002015C;

extern void func_80071DBC(s32);
extern s32 func_80071D0C(s32);

s32 func_8006D628(s32 n)
{
    func_80071DBC(0);
    while (--n > 0) {
        if (func_80071D0C(D_80020150) == 1) return 1;
        if (func_80071D0C(D_80020154) == 1) return 2;
        if (func_80071D0C(D_80020158) == 1) return 3;
        if (func_80071D0C(D_8002015C) == 1) return 4;
    }
    return 3;
}
#endif

#if N2O_FUNCTION == 0x8006D6CC
// 0x8006D6CC
s32 D_80020150, D_80020154, D_80020158, D_8002015C;
s32 D_80020160, D_80020164, D_80020168, D_8002016C;
s32 D_80020184, D_80020188, D_8002018C, D_80020190, D_80020194;
s32 func_80071D0C(s32);
void func_80071D9C(s32);
void func_80071DBC(s32);

void func_8006D6CC(void) {
    func_80071D0C(D_80020150);
    func_80071D0C(D_80020154);
    func_80071D0C(D_80020158);
    func_80071D0C(D_8002015C);
}
#endif

#if N2O_FUNCTION == 0x8006D714
// 0x8006D714
s32 func_80071D0C(s32);                             /* extern */
extern volatile s32 D_80020160, D_80020164, D_80020168, D_8002016C;

s32 func_8006D714(s32 n) {
    int count = n - 1;
    for (; count > 0; count--) {
        if (func_80071D0C(D_80020160) == 1) return 1;
        if (func_80071D0C(D_80020164) == 1) return 2;
        if (func_80071D0C(D_80020168) == 1) return 3;
        if (func_80071D0C(D_8002016C) == 1) return 4;
    }
    return 3;
}
#endif

#if N2O_FUNCTION == 0x8006D7AC
// 0x8006D7AC
s32 D_80020150, D_80020154, D_80020158, D_8002015C;
s32 D_80020160, D_80020164, D_80020168, D_8002016C;
s32 D_80020184, D_80020188, D_8002018C, D_80020190, D_80020194;
s32 func_80071D0C(s32);
void func_80071D9C(s32);
void func_80071DBC(s32);

void func_8006D7AC(void) {
    D_80020194 = 0;
    if (D_80020188 != 0) {
        func_80071D9C(D_80020184);
        D_80020188 = 0;
    }
    if (D_80020190 != 0) {
        func_80071D9C(D_8002018C);
        D_80020190 = 0;
    }
}
#endif

#if N2O_FUNCTION == 0x8006D804
// 0x8006D804
s32 D_80020170;
s32 D_80020178;

s32 func_8006D804(s32 arg0) {
    s32 value;

    func_8007E07C(D_80020170);
    func_8007E02C(D_80020178);
    value = func_8006D628(0x50000);
    if (value != 1) {
        if (value != 4)
            goto C8;
        func_8006D6CC();
        func_8007E08C(D_80020178);
        func_8007E07C(D_80020170);
        func_8006D7AC();
        if (arg0 != 0) {
            return 4;
        }
    }
    func_8006D6CC();
    func_8007E03C(D_80020178);
    value = func_8006D628(0x50000);
    if (value != 1) {
        if (value != 4)
            goto C8;
        func_8006D7AC();
        return 5;
    }
    return 1;
C8:
    func_8006D7AC();
    func_8006D6CC();
    return 6;
}
#endif

#if N2O_FUNCTION == 0x8006D8F0
// 0x8006D8F0
s32 D_80020160, D_80020164, D_80020168, D_8002016C;
s32 D_80020170, D_80020174, D_80020178;
s32 D_8001FD0C;
s32 D_800840D0, D_800840D4, D_8008414C;
extern u8 D_80090F38[];
extern char D_80090F00[], D_800913E8[];
s32 func_80071D0C(s32);
void func_800567AC(s32, s32, s32, s32);
void func_8006D7AC(void);

void func_8006D8F0(s32 a, s32 b) {
    s32 x = a & 1;
    s32 y = b & 3;
    D_80020174 = y;
    D_80020170 = x;
    D_80020178 = (x << 4) + y;
    func_800567AC((s32)D_800913E8, (s32)D_80090F00, x, y);
    func_8006D7AC();
}
#endif

#if N2O_FUNCTION == 0x8006D944
// 0x8006D944
s32 D_80020160, D_80020164, D_80020168, D_8002016C;
s32 D_80020170, D_80020174, D_80020178;
s32 D_8001FD0C;
s32 D_800840D0, D_800840D4, D_8008414C;
extern u8 D_80090F38[];
extern char D_80090F00[], D_800913E8[];
s32 func_80071D0C(s32);
void func_800567AC(s32, s32, s32, s32);
void func_8006D7AC(void);

void func_8006D944(void) {
    func_80071D0C(D_80020160);
    func_80071D0C(D_80020164);
    func_80071D0C(D_80020168);
    func_80071D0C(D_8002016C);
}
#endif

#if N2O_FUNCTION == 0x8006D98C
// 0x8006D98C

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80071CDC();                            /* extern */
M2C_UNK func_80071DBC(M2C_UNK);                     /* extern */
M2C_UNK func_8007E138();                            /* extern */

void func_8006D98C(void) {
    func_8007E138();
    func_80071CDC();
    func_80071DBC(0);
}
#endif

#if N2O_FUNCTION == 0x8006D9BC
// 0x8006D9BC
s32 func_80071CEC();
s32 func_80071D1C();
s32 func_80071D3C();
s32 func_80071D4C();
s32 func_8007E0CC();
s32 D_8001FCC8;
s32 D_80020150;
s32 D_80020154;
s32 D_80020158;
s32 D_8002015C;
s32 D_80020160;
s32 D_80020164;
s32 D_80020168;
s32 D_8002016C;

void func_8006D9BC(void) {
    D_8001FCC8 = 1;
    func_80071D3C();
    D_80020150 = func_80071CEC(0xF4000001, 4, 0x2000, 0);
    D_80020154 = func_80071CEC(0xF4000001, 0x8000, 0x2000, 0);
    D_80020158 = func_80071CEC(0xF4000001, 0x100, 0x2000, 0);
    D_8002015C = func_80071CEC(0xF4000001, 0x2000, 0x2000, 0);
    D_80020160 = func_80071CEC(0xF0000011, 4, 0x2000, 0);
    D_80020164 = func_80071CEC(0xF0000011, 0x8000, 0x2000, 0);
    D_80020168 = func_80071CEC(0xF0000011, 0x100, 0x2000, 0);
    D_8002016C = func_80071CEC(0xF0000011, 0x2000, 0x2000, 0);
    func_80071D1C(D_80020150);
    func_80071D1C(D_80020154);
    func_80071D1C(D_80020158);
    func_80071D1C(D_8002015C);
    func_80071D1C(D_80020160);
    func_80071D1C(D_80020164);
    func_80071D1C(D_80020168);
    func_80071D1C(D_8002016C);
    func_80071D4C();
    func_8007E0CC(0);
}
#endif

#if N2O_FUNCTION == 0x8006DB34
// 0x8006DB34
s32 D_8001FCC8;
s32 D_80020148;
s32 D_80020150;
s32 D_80020154;
s32 D_80020158;
s32 D_8002015C;
s32 D_80020160;
s32 D_80020164;
s32 D_80020168;
s32 D_8002016C;
void func_80071CFC(s32);
void func_80071D2C(s32);
void func_80071D3C(void);
void func_80071D4C(void);
void func_8007E170(void);

void func_8006DB34(void) {
    if (D_8001FCC8 != 0) {
        D_80020148 = 0;
        D_8001FCC8 = 0;
        func_8007E170();
        func_80071D2C(D_80020150);
        func_80071D2C(D_80020154);
        func_80071D2C(D_80020158);
        func_80071D2C(D_8002015C);
        func_80071D2C(D_80020160);
        func_80071D2C(D_80020164);
        func_80071D2C(D_80020168);
        func_80071D2C(D_8002016C);
        func_80071D3C();
        func_80071CFC(D_80020150);
        func_80071CFC(D_80020154);
        func_80071CFC(D_80020158);
        func_80071CFC(D_8002015C);
        func_80071CFC(D_80020160);
        func_80071CFC(D_80020164);
        func_80071CFC(D_80020168);
        func_80071CFC(D_8002016C);
        func_80071D4C();
    }
}
#endif

#if N2O_FUNCTION == 0x8006DC34
// 0x8006DC34
s32 D_8001FCC8;
s32 D_80020148;
void func_8006DC34(void) {
    if (D_8001FCC8 == 0) {
        func_8006D9BC();
    }
    D_80020148 = 1;
    func_8006D98C();
    func_8006D8F0(0, 0);
    func_8006D804(0);
}
#endif

#if N2O_FUNCTION == 0x8006DC80
// 0x8006DC80
s32 D_80020148;
s32 D_80020178;
extern char D_800913E8[];
s32 advance_memcard_probe(void) {
    u8 *p = ((u8 *)D_8008E87C) + 0x474;
    u8 *ptr;
    s32 r = 8;
    s32 i;
    u32 *q;
    switch (D_80020198) {
    case 0:
    case 1:
        break;
    case 2:
        if (D_80020148 == 0) {
            func_8006DC34(D_8008E87C);
        }
        break;
    case 3:
        func_8006D8F0(0, 0);
        r = func_8006D804(1);
        if (r != 5) {
            return r;
        }
        r = 8;
        break;
    case 4:
        func_80071DAC(D_800913E8);
        break;
    case 5:
        func_8006D7AC();
        func_8006D944();
        i = 32;
        q = (u32 *)p;
        for (i = 32; i != 0; i--) {
            *(q++) = 0;
        }
        break;
    case 6:
        func_8007E06C();
        func_8007E05C(D_80020178, 0, p);
        ptr = &p[1];
        r = func_8006D714(0x50000);
        if (r == 1) {
            if ((p[0] != 0x4D) || (*ptr != 0x43)) {
                r = 2;
            }
        }
        break;
    default:
        r = 2;
        break;
    }
    D_80020198++;
    return r;
}
#endif

#if N2O_FUNCTION == 0x8006DDE0
// 0x8006DDE0
u8 func_8006DDE0(u8 *p, s32 n) {
    s32 val;
    int val2;
    u8 pad[8];
    s32 sum;
    int val3;
    s32 val4;
    int val5;
    val2 = (sum = 0);
    n++;
    val3 = 1;
    n--;
    for (; val5 = val2 < n; val2++) {
        sum = (sum = sum);
        val5 = *(p++);
        sum = sum + ((unsigned long long)val5);
    }

    val4 = 0;
    if ((float)((float)(sum == val4))) {

        sum = val3;
    }
    val = sum;
    return val;
}
#endif

#if N2O_FUNCTION == 0x8006DE24
// 0x8006DE24
typedef struct {
    u8 b[24];
} Unk010;
typedef struct {
    u8 b[8];
} Unk011;
typedef struct {
    u8 type;
    u8 pad1;
    s8 x;
    s8 y;
    u8 v4;
    u8 v5;
    Unk011 b6;
    Unk010 bE;
    u8 v26;
    u8 v27;
    u8 pad28;
    u8 v29, v2A, v2B, v2C, v2D, v2E;
    u8 v2F;
    u8 flags;
    u8 v31;
    u8 pad32[2];
    s32 w[8];
    char name[8][3];
} Unk058;
typedef struct {
    s32 w;
    char name[4];
} Unk037;
extern u16 D_8008E884;
extern u16 D_8008E886;
extern u16 D_8008E888;
extern u16 D_8008E88A;
extern u16 D_8008E88C;
extern u16 D_8008E88E;
extern s32 D_8008FF7C;
extern s32 D_800903C0;
extern s32 D_800908D8;
extern s32 D_800908DC;
extern s32 D_80090C1C;
extern s32 D_80090C2C;
extern Unk010 D_80090404;
extern Unk011 D_800909EC;
extern Unk037 D_80090528[];
void func_80027C84(void *, s32, s32);
void func_8006665C(void *);

struct Unk_8006DE24 {
    char pad_00[0x4C];     /* off 0x0 */
    s32 unk4C;             /* off 0x4C */
    char pad_50[0x4E];     /* off 0x50 */
    u8 unk9E;              /* off 0x9E */
    char pad_9F[0x7F];     /* off 0x9F */
    u8 unk11E;             /* off 0x11E */
    char pad_11F[0xF1];    /* off 0x11F */
    s32 unk210;            /* off 0x210 */
    char pad_214[0xC8];    /* off 0x214 */
    s32 unk2DC;            /* off 0x2DC */
    s32 unk2E0;            /* off 0x2E0 */
    char pad_2E4[0x2C];    /* off 0x2E4 */
    u8 unk310;             /* off 0x310 */
    char pad_311[0x4D];    /* off 0x311 */
    u8 unk35E;             /* off 0x35E */
    u8 unk35F;             /* off 0x35F */
    char pad_360[0x1C];    /* off 0x360 */
    s32 ship_count;        /* off 0x37C */
    char pad_380[0x2D];    /* off 0x380 */
    u8 unk3AD;             /* off 0x3AD */
    char pad_3AE[0x15CA2]; /* off 0x3AE */
    s16 unk16050;          /* off 0x16050 */
    s16 unk16052;          /* off 0x16052 */
    char pad_16054[0xE38]; /* off 0x16054 */
    s16 unk16E8C;          /* off 0x16E8C */
    s16 unk16E8E;          /* off 0x16E8E */
};

s32 func_8006DE24(Unk058 *m) {
    struct Unk_8006DE24 *g;
    u32 t;
    u32 i;
    Unk037 *e;
    char *src;
    char *dst;
    char *end;
    u8 *q;
    u8 *r;
    s32 f;

    g = (struct Unk_8006DE24 *)D_8008E87C;
    if (m->type != 5) {
        return 1;
    }
    D_800908D8 = m->x;
    D_800908DC = m->y;
    t = m->flags;
    D_8008FF7C = t & 3;
    g->unk35F = (t >> 2) & 3;
    g->unk35E = (t >> 4) & 1;
    g->unk3AD = (t >> 5) & 1;
    g->unk310 = (t >> 6) & 1;
    t = m->v31;
    if (t >= 2) {
        if (t < 0x1F) {
            D_800903C0 = t;
        }
    }
    *(s16 *)((u8 *)g + 0x16050) = D_800908D8;
    *(s16 *)((u8 *)g + 0x16E8C) = D_800908D8;
    *(s16 *)((u8 *)g + 0x16052) = D_800908DC;
    *(s16 *)((u8 *)g + 0x16E8E) = D_800908DC;
    D_80090C1C = m->v4;
    D_80090C2C = m->v5;
    if (m->v2F >= 4) {
        g->ship_count = m->v2F;
    }
    D_80090404 = m->bE;
    D_800909EC = m->b6;
    e = D_80090528;
    for (i = 0, q = (u8 *)m, r = (u8 *)m; i < 8; i++) {
        dst = e->name;
        src = (char *)q + 0x54;
        end = (char *)q + 0x57;
        e->w = *(s32 *)(r + 0x34);
        do {
            *dst++ = *src++;
        } while (src < end);
        *dst = 0;
        e++;
        q += 3;
        r += 4;
    }
    g->unk210 = m->w[0];
    func_80027C84(g, 2, 0);
    D_8008E886 = m->v29;
    D_8008E888 = m->v2A;
    D_8008E88A = m->v2B;
    D_8008E88C = m->v2C;
    D_8008E88E = m->v2D;
    f = m->v2E & 1;
    D_8008E884 = f;
    if (f != 0) {
        g->unk4C = -1;
    } else if (g->unk4C == -1) {
        g->unk4C = -2;
    }
    g->unk9E = m->v26;
    g->unk11E = m->v27;
    g->unk2DC = 0;
    g->unk2E0 = 0;
    func_8006665C(g);
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8006E0F0
// 0x8006E0F0
typedef struct Unk_8006E0F0_2 {
    u8 unk0;           /* off 0x0 */
    u8 unk1;           /* off 0x1 */
    u8 unk2;           /* off 0x2 */
    u8 unk3;           /* off 0x3 */
    u8 unk4;           /* off 0x4 */
    u8 unk5;           /* off 0x5 */
    u8 unk6[8];        /* off 0x6 */
    u8 unkE[24];       /* off 0xE */
    u8 unk26;          /* off 0x26 */
    u8 unk27;          /* off 0x27 */
    u8 unk28;          /* off 0x28 */
    u8 unk29;          /* off 0x29 */
    u8 unk2A;          /* off 0x2A */
    u8 unk2B;          /* off 0x2B */
    u8 unk2C;          /* off 0x2C */
    u8 unk2D;          /* off 0x2D */
    u8 unk2E;          /* off 0x2E */
    u8 unk2F;          /* off 0x2F */
    u8 unk30;          /* off 0x30 */
    u8 unk31;          /* off 0x31 */
    char pad_32[2];    /* off 0x32 */
    s32 unk34[8];      /* off 0x34 */
    u8 unk54[24];      /* off 0x54 */
    char pad_6C[0x13]; /* off 0x6C */
    u8 unk7F;          /* off 0x7F */
} Unk_8006E0F0_2;

typedef union Unk_8006E0F0_3 {
    Unk_8006E0F0_2 unk0; /* off 0x0 */
    u8 unkF001[128];     /* off 0x0 */
    s32 unkF002[32];    /* off 0x0 */
} Unk_8006E0F0_3;

typedef struct Unk_8006E0F0_4 {
    s32 unk0;       /* off 0x0 */
    u8 unk4[3];     /* off 0x4 */
    char pad_07[1]; /* off 0x7 */
} Unk_8006E0F0_4;

extern void *D_8008E87C;
typedef struct Unk_8006E0F0 {
    char pad_00[0x4C];   /* off 0x0 */
    s32 unk4C;           /* off 0x4C */
    char pad_50[0x4E];   /* off 0x50 */
    u8 unk9E;            /* off 0x9E */
    char pad_9F[0x7F];   /* off 0x9F */
    u8 unk11E;           /* off 0x11E */
    char pad_11F[0x1C5]; /* off 0x11F */
    s32 unk2E4;          /* off 0x2E4 */
    char pad_2E8[0x28];  /* off 0x2E8 */
    u8 unk310;           /* off 0x310 */
    char pad_311[0x4D];  /* off 0x311 */
    u8 unk35E;           /* off 0x35E */
    u8 unk35F;           /* off 0x35F */
    char pad_360[0x1C];  /* off 0x360 */
    s32 unk37C;          /* off 0x37C */
    char pad_380[0x2D];  /* off 0x380 */
    u8 unk3AD;           /* off 0x3AD */
} Unk_8006E0F0;

extern u16 D_8008E886, D_8008E888, D_8008E88A, D_8008E88C, D_8008E88E;
extern s32 D_8008FF7C, D_800903C0, D_800908D8, D_800908DC, D_80090C1C, D_80090C2C, D_80090528;
extern s32 func_8006DDE0(void *, s32);
typedef struct Unk_8006E0F0_5 {
    u8 unk0[24]; /* off 0x0 */
} Unk_8006E0F0_5;
typedef struct Unk_8006E0F0_6 {
    u8 unk0[8]; /* off 0x0 */
} Unk_8006E0F0_6;
extern Unk_8006E0F0_5 D_80090404;
extern Unk_8006E0F0_6 D_800909EC;
void build_save_data_block(Unk_8006E0F0_3 *out) {
    u32 i, j;
    Unk_8006E0F0 *ptr;
    s32 *clear;
    Unk_8006E0F0_3 *dst, *words, *src;
    Unk_8006E0F0_4 *table;
    u8 *p;
    i = 32;
    ptr = (Unk_8006E0F0 *)D_8008E87C;
    clear = out->unkF002;
    do {
        *clear++ = 0;
    } while (--i);
    out->unk0.unk30 = D_8008FF7C | (ptr->unk35F << 2) | (ptr->unk35E << 4) | (ptr->unk3AD << 5) | (ptr->unk310 << 6);
    out->unk0.unk31 = D_800903C0;
    out->unk0.unk0 = 5;
    out->unk0.unk1 = 0;
    out->unk0.unk2 = D_800908D8;
    out->unk0.unk3 = D_800908DC;
    out->unk0.unk4 = D_80090C1C;
    out->unk0.unk5 = D_80090C2C;
    out->unk0.unk2F = ptr->unk37C;
    __builtin_memcpy(out->unk0.unkE, D_80090404.unk0, sizeof(D_80090404.unk0));
    __builtin_memcpy(out->unk0.unk6, D_800909EC.unk0, sizeof(D_800909EC.unk0));
    out->unk0.unk29 = D_8008E886;
    out->unk0.unk2A = D_8008E888;
    out->unk0.unk2B = D_8008E88A;
    out->unk0.unk2C = D_8008E88C;
    out->unk0.unk2D = D_8008E88E;
    src = out;
    if (ptr->unk4C == -1) {
        out->unk0.unk2E = 1;
    } else {
        out->unk0.unk2E = 0;
    }
    table = (Unk_8006E0F0_4 *)&D_80090528;
    j = 0;
    src->unk0.unk28 = ptr->unk2E4;
    dst = src;
    dst->unk0.unk26 = ptr->unk9E;
    dst->unk0.unk27 = ptr->unk11E;
    words = dst;
    do {
        u8 *read = table->unk4;
        p = dst->unk0.unk54;
        words->unk0.unk34[0] = table->unk0;
        do {
            *p++ = *read++;
        } while (p < &dst->unk0.unk54[3]);
        table++;
        dst = (Unk_8006E0F0_3 *)&dst->unkF001[3];
        j++;
        words = (Unk_8006E0F0_3 *)&words->unkF001[4];
    } while (j < 8);
    out->unk0.unk7F = -func_8006DDE0(out, 0x80);
}
#endif

#if N2O_FUNCTION == 0x8006E35C
// 0x8006E35C
extern Unk060 D_800909EC[];
s8 func_8006DDE0(u8 *,s32);
void func_8006E35C(Unk067 *a,u8 *b) {
u32 i; u8 *out=b; s32 n=32; s32 *p=(s32*)out; s32 c;
s32 *d; u8 *g;
do {*p++=0;}while(--n);
d=(s32*)((u8 *)&a->unk1E0); g=((u8 *)a);
out[0x34]=a->currentWeapon&3;
for(i=0;i<2;i++){
u8 *f=(u8*)d+0x16;
*(s32*)(out+4+i*4)=*d;
*(u16*)(out+0xC+i*2)=f[-2];
(out+i)[0x1C]=f[0];
out[0x36]=a->unkFF;
(out+i)[2]=g[0x9E];
(out+i)[0x10]=g[0xB1];
(out+i)[0x12]=g[0xB2];
(out+i)[0x14]=g[0xB3];
(out+i)[0x16]=g[0xB4];
(out+i)[0x18]=g[0xB5];
(out+i)[0x1A]=g[0xB6];
*(u16*)(out+0x1E + i*2)=*(u16*)(((u8 *)a)+0x230+i*2);
*(u16*)(out+0x22+i*2)=*(u16*)(((u8 *)a)+0x234+i*2);
g+=0x80; d+=6;
}
out[0x37]=a->shipCount;
*(s32*)(out+0x28)=a->unk74;
out[0x35]=a->queuedWeapon;
*(Unk060*)(out+0x2C)=D_800909EC[0];
c=a->queuedWeapon;
if(c==0) out[1]=1; else if(c==2)out[1]=3;else out[1]=2;
out[0]=42;
b[0x7F]=-func_8006DDE0(b,128);
}
#endif

#if N2O_FUNCTION == 0x8006E500
// 0x8006E500
struct Unk_8006E500_5 {
    char pad_00[8]; /* off 0x0 */
};
struct Unk_8006E500_2 {
    char pad_00[2];              /* off 0x0 */
    u8 unk2[2];                  /* off 0x2 */
    s32 unk4[2];                 /* off 0x4 */
    u16 unkC[2];                 /* off 0xC */
    u8 unk10[2];                 /* off 0x10 */
    u8 unk12[2];                 /* off 0x12 */
    u8 unk14[2];                 /* off 0x14 */
    u8 unk16[2];                 /* off 0x16 */
    u8 unk18[2];                 /* off 0x18 */
    u8 unk1A[2];                 /* off 0x1A */
    u8 unk1C[2];                 /* off 0x1C */
    u16 unk1E[2];                /* off 0x1E */
    u16 unk22[2];                /* off 0x22 */
    char pad_26[2];              /* off 0x26 */
    s32 unk28;                   /* off 0x28 */
    struct Unk_8006E500_5 unk2C; /* off 0x2C */
    u8 unk34;                    /* off 0x34 */
    u8 unk35;                    /* off 0x35 */
    u8 unk36;                    /* off 0x36 */
    u8 unk37;                    /* off 0x37 */
};
struct Unk_8006E500_3 {
    char pad_00[0x1E]; /* off 0x0 */
    u8 unk1E;          /* off 0x1E */
    char pad_1F[0x12]; /* off 0x1F */
    u8 unk31;          /* off 0x31 */
    u8 unk32;          /* off 0x32 */
    u8 unk33;          /* off 0x33 */
    u8 unk34;          /* off 0x34 */
    u8 unk35;          /* off 0x35 */
    u8 unk36;          /* off 0x36 */
    char pad_37[0x48]; /* off 0x37 */
    u8 unk7F;          /* off 0x7F */
};
struct Unk_8006E500_4 {
    s32 unk0;          /* off 0x0 */
    char pad_04[0x10]; /* off 0x4 */
    u8 unk14;          /* off 0x14 */
    char pad_15[1];    /* off 0x15 */
    u8 unk16;          /* off 0x16 */
    char pad_17[1];    /* off 0x17 */
};
struct Unk_8006E500 {
    char pad_00[0x74];               /* off 0x0 */
    s32 unk74;                       /* off 0x74 */
    char pad_78[8];                  /* off 0x78 */
    struct Unk_8006E500_3 unk80[2];  /* off 0x80 */
    char pad_180[0x60];              /* off 0x180 */
    struct Unk_8006E500_4 unk1E0[2]; /* off 0x1E0 */
    char pad_210[0x20];              /* off 0x210 */
    u16 unk230[2];                   /* off 0x230 */
    u16 unk234[2];                   /* off 0x234 */
    s16 unk238[2];                   /* off 0x238 */
    char pad_23C[0xB8];              /* off 0x23C */
    s32 unk2F4;                      /* off 0x2F4 */
    char pad_2F8[0x10];              /* off 0x2F8 */
    s32 unk308;                      /* off 0x308 */
    char pad_30C[0x70];              /* off 0x30C */
    s32 unk37C;                      /* off 0x37C */
    char pad_380[0x38];              /* off 0x380 */
    s32 unk3B8;                      /* off 0x3B8 */
    s32 unk3BC;                      /* off 0x3BC */
};
extern void func_800674CC(void *);
extern void func_800666C8(void *, void *);
extern struct Unk_8006E500_5 D_800909EC[];
void func_8006E500(struct Unk_8006E500 *arg0, struct Unk_8006E500_2 *arg1) {
    u32 i;
    u8 value;
    u16 value2;
    struct Unk_8006E500_4 *ptr2 = arg0->unk1E0;
    arg0->unk3B8 = 0;
    arg0->unk3BC = 0;
    arg0->unk74 = arg1->unk28;
    arg0->unk308 = arg1->unk35;
    arg0->unk2F4 = arg1->unk34;
    arg0->unk80[0].unk7F = arg1->unk36;
    value = arg1->unk37;
    if (value >= 4) {
        arg0->unk37C = value;
    }
    func_800674CC(arg0);
    {
        struct Unk_8006E500_3 *ptr3 = arg0->unk80;
        for (i = 0; i < 2; i++) {
            ptr2->unk0 = arg1->unk4[i];
            ptr2->unk14 = arg1->unkC[i];
            ptr2->unk16 = arg1->unk1C[i];
            ptr3->unk1E = arg1->unk2[i];
            ptr3->unk31 = arg1->unk10[i];
            ptr3->unk32 = arg1->unk12[i];
            ptr3->unk33 = arg1->unk14[i];
            ptr3->unk34 = arg1->unk16[i];
            ptr3->unk35 = arg1->unk18[i];
            ptr3->unk36 = arg1->unk1A[i];
            arg0->unk230[i] = arg1->unk1E[i];
            value2 = arg1->unk22[i];
            arg0->unk234[i] = value2;
            arg0->unk238[i] = (value2 << 8) | 1;
            ptr3++;
            ptr2++;
        }
    }
    {
        struct Unk_8006E500_5 *ptr = D_800909EC;
        *ptr = arg1->unk2C;
    }
    func_800666C8(arg0, D_800909EC);
}
#endif

#if N2O_FUNCTION == 0x8006E680
// 0x8006E680
s32 D_80020198;
s32 D_800201A4;
s32 D_800201A0;
s32 D_80020148;
extern s32 D_80090F08, D_800913E8;
extern char D_80090F10[];
extern void func_800567AC();
extern s32 func_8006D804(s32);
extern void func_8006D8F0(s32, s32);
extern void func_8006DC34(void *);
extern s32 func_8006DDE0(u8 *, s32);
extern s32 func_8006DE24(u8 *);
extern void func_8006E500(void *, u8 *);
extern s32 func_80071D5C(u8 *, s32);
extern s32 func_80071D6C(s32, s32, s32);
extern s32 func_80071D7C(s32, u8 *, s32);
extern s32 func_80071D9C(s32);
extern s32 func_80071DBC(s32);

struct Unk_8006E680 {
    char pad_00[0x319];  /* off 0x0 */
    u8 unk319;           /* off 0x319 */
    char pad_31A[0x11A]; /* off 0x31A */
    u8 unk434[0x80];     /* off 0x434 */
    u8 unk4B4[0x80];     /* off 0x4B4 */
};

s32 func_8006E680(struct Unk_8006E680 *arg0) {
    s32 result = 8;
    u8 *ptr1 = arg0->unk434;
    u8 *ptr2 = arg0->unk4B4;
    s32 i;
    s32 value;

    switch (D_80020198) {
    case 0:
    case 1:
        break;
    case 2:
        if (D_80020148 == 0) {
            func_8006DC34(arg0);
        }
        break;
    case 3:
        func_8006D8F0(0, 0);
        if (arg0->unk319 == 7) {
            result = func_8006D804(0);
        } else {
            result = func_8006D804(1);
        }
        if (result == 1) {
            result = 8;
        }
        break;
    case 4:
        func_800567AC(ptr1, &D_80090F08, &D_800913E8, D_80090F10);
        value = func_80071D5C(ptr1, 3);
        D_800201A0 = value;
        if (value < 0) {
            return 10;
        }
        if (arg0->unk319 == 7) {
            func_80071D9C(value);
            return 1;
        }
        break;
    case 5:
        i = 0;
        for (;;) {
            s32 count;
            if (i > 0x80) {
                break;
            }
            count = 5;
            do {
                func_80071D6C(D_800201A0, D_800201A4 + i, 0);
                if (func_80071D7C(D_800201A0, ptr2, 0x80) == 0x80 && func_8006DDE0(ptr2, 0x80) == 0) {
                    if (arg0->unk319 == 6) {
                        if (func_8006DE24(ptr2) != 0) {
                            break;
                        }
                    } else {
                        if (*ptr2 != '*') {
                            break;
                        }
                        func_8006E500(arg0, ptr2);
                    }
                    func_80071D9C(D_800201A0);
                    return 1;
                }
                count--;
                func_80071DBC(10);
            } while (count != 0);
            i += 0x80;
        }
        break;
    case 6:
        func_80071D9C(D_800201A0);
        return 10;
    }
    D_80020198++;
    return result;
}
#endif

#if N2O_FUNCTION == 0x8006E898
// 0x8006E898
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} Unk234;

s32 D_8001FD0C;
extern s32 D_800840D0[];
extern s32 D_800840D4[];
extern s32 D_8008414C[];
extern Unk234 D_80090F38[];

void func_800567AC();

void func_8006E898(void *arg0, s32 arg1) {
    Unk234 *p = &D_80090F38[arg1 & 7];

    if (p->unk0 == 0) {
        D_8001FD0C = 0;
        func_800567AC(arg0, D_800840D0[0], arg1 + 1);
    } else {
        D_8001FD0C = 1;
        if (p->unk3 != 3) {
            func_800567AC(arg0, D_800840D4[0], arg1 + 1, p->unk3, p->unk1 + 1, p->unk4);
        } else {
            func_800567AC(arg0, D_8008414C[0], arg1 + 1, p->unk1 + 1, p->unk4);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8006E950
// 0x8006E950
s32 func_8006E950(void) {
    return D_800201A8;
}
#endif

#if N2O_FUNCTION == 0x8006E95C
// 0x8006E95C
void func_800567AC(void *, void *, void *, void *);
s32 func_8006D804(s32);
void func_8006D8F0(s32, s32);
void func_8006DC34(u8 *);
s32 func_8006DDE0(u8 *, s32);
void func_8006E35C(u8 *, u8 *);
s32 func_80071D5C(void *, s32);
void func_80071D6C(s32, s32, s32);
s32 func_80071D7C(s32, u8 *, s32);
s32 func_80071D8C(s32, u8 *, s32);
void func_80071D9C(s32);

extern s32 D_80020148;
extern s32 D_80020198;
extern s32 D_800201A0;
extern s32 D_800201A4;
extern s32 D_80090F08;
extern s32 D_80090F10;
extern s32 D_800913E8;

s32 func_8006E95C(u8 *arg0)
{
    s32 ret;
    u8 *buf1;
    u8 *buf2;
    s32 tries;

    ret = 8;
    buf1 = arg0 + 0x434;
    buf2 = arg0 + 0x4B4;
    switch (D_80020198)
    {
    case 0:
    case 1:
        break;
    case 2:
        if (D_80020148 == 0)
        {
            func_8006DC34(arg0);
        }
        break;
    case 3:
        func_8006D8F0(0, 0);
        ret = func_8006D804(1);
        if (ret == 1)
        {
            ret = 8;
        }
        break;
    case 4:
        func_800567AC(buf2, &D_80090F08, &D_800913E8, &D_80090F10);
        D_800201A0 = func_80071D5C(buf2, 3);
        if (D_800201A0 < 0)
        {
            return 10;
        }
        break;
    case 5:
        {
            s32 k = D_800201A0;
            ret += k;
            ret -= k;
        }
        func_80071D6C(D_800201A0, D_800201A4, 0);
        func_80071D7C(D_800201A0, buf1, 0x80);
        if (func_8006DDE0(buf1, 0x80) == 0)
        {
            func_80071D6C(D_800201A0, D_800201A4 + 0x80, 0);
            func_80071D8C(D_800201A0, buf1, 0x80);
        }
        break;
    case 6:
        tries = 5;
        do
        {
            func_8006E35C(arg0, buf1);
            func_80071D6C(D_800201A0, D_800201A4, 0);
            ret = func_80071D8C(D_800201A0, buf1, 0x80);
            if (ret == 0x80)
            {
                func_80071D6C(D_800201A0, D_800201A4, 0);
                if (func_80071D7C(D_800201A0, buf1, 0x80) == ret)
                {
                    if (func_8006DDE0(buf1, 0x80) == 0)
                    {
                        ret = 1;
                        goto close;
                    }
                }
            }
            tries--;
        } while (tries != 0);
        ret = 2;
    close:
        func_80071D9C(D_800201A0);
        break;
    }
    D_80020198++;
    return ret;
}
#endif

#if N2O_FUNCTION == 0x8006EB58
// 0x8006EB58
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 unk2;
    u8 unk3;
    s32 unk4;
} Unk239;
typedef struct {
    u8 unk0;
    u8 unk1;
    u8 pad2[2];
    s32 unk4;
    u8 pad8[4];
    u16 unkC;
    u8 padE[0x1A];
    s32 unk28;
} Unk051;
typedef struct {
    u8 pad0[0x434];
    u8 path[0x80];
    Unk051 hdr;
} Unk006;
extern s32 D_80020148;
extern s32 D_80020198;
extern s32 D_8002019C;
extern s32 D_800201A0;
extern s32 D_800201A4;
extern s32 D_800201A8;
extern u8 D_80090F08;
extern u8 D_80090F10;
extern Unk239 D_80090F38[8];
extern u8 D_800913E8;
extern void func_800567AC(void *, void *, void *, void *);
extern s32 func_8006D804(s32);
extern void func_8006D8F0(s32, s32);
extern void func_8006DC34(void);
extern s32 func_8006DDE0(void *, s32);
extern s32 func_80071D5C(void *, s32);
extern void func_80071D6C(s32, s32, s32);
extern s32 func_80071D7C(s32, void *, s32);
extern void func_80071D9C(s32);
/* FAKE: permuter: no-op expressions steer instruction selection/scheduling; do-while(0) wrapper changes block layout; self-assignment forces a register move */
s32 func_8006EB58(Unk006 *arg0) {
    s32 ret;
    u32 offset;
    Unk051 *ptr;
    Unk051 *hdr;
    u8 *path;
    Unk006 *ptr2;
    Unk239 *ptr3;
    Unk239 *slot;
    u8 *path2;
    u8 unk02;
    ptr2 = arg0;
    ret = 8;
    path = (path = (path2 = arg0->path));
    hdr = &ptr2->hdr;
    switch (D_80020198) {
    case 0:
        break;

    case 1:
        if (D_80020148 == 0) {
            func_8006DC34();
        }
        break;

    case 2:
        func_8006D8F0(0, 0);
        ret = func_8006D804(1);
        if (1 == ret) {
            ret = 8;
        }
        break;

    case 4:
        func_800567AC(path, &D_80090F08, &D_800913E8, &D_80090F10);
        D_800201A0 = func_80071D5C(path, 3);
        if (D_800201A0 < 0) {
            return 10;
        }
        D_800201A4 = 0x200;
        D_8002019C = 7;
        break;

    case 5:

    case 6:

    case 7:

    case 8:

    case 9:

    case 10:

    case 11:

    case 12:
        if (arg0->path) {
            offset = 0;
            D_8002019C++;
            slot = &D_80090F38[D_8002019C & 7];
            D_800201A4 += 0x100;
        } else {
            offset = 0;
            D_8002019C++;
            slot = &D_80090F38[D_8002019C & 7];
            D_800201A4 += 0x100;
        }
        do {
            func_80071D6C(D_800201A0, D_800201A4 + offset, 0);
            if ((func_80071D7C(D_800201A0, hdr, 0x80) == 0x80) && (0 == func_8006DDE0(hdr, 0x80))) {
                unk02 = hdr->unk0;
                if (unk02 == 0x2A) {
                    D_800201A8++;
                    slot->unk0 = 1;
                    ptr = hdr;
                    ptr3 = slot;

                    ptr3->unk1 = hdr->unk28;
                    ptr3->unk3 = hdr->unk1;
                    ptr3->unk4 = ptr->unk4;

                    ptr3->unk2 = (long)ptr->unkC;
                }
                goto out;
            }
            offset = offset + 0x80;
        } while (offset < 0x81);
        (*slot).unk0 = 0;
        break;

    case 13:
        func_80071D9C(D_800201A0);
        ret = 1;
        break;
    }

out:
    D_80020198++;

    return ret;
}
#endif

#if N2O_FUNCTION == 0x8006ED60
// 0x8006ED60
void func_8006ED60(u8 *arg0, s32 arg1) {
    D_80020198 = 0;
    D_800201AC = arg1;
    arg0[0x319] = 4;
    D_8002014C = 8;
}
#endif

#if N2O_FUNCTION == 0x8006ED80
// 0x8006ED80
void func_8006ED80(void *arg0) {
    D_80020198 = 0;
    D_800201A8 = 0;
    *(u8 *)((u8 *)arg0 + 0x319) = 3;
    D_8002014C = 8;
}
#endif

#if N2O_FUNCTION == 0x8006EDA0
// 0x8006EDA0
/* Game block (N2oGameState); fields are offsets from the block base. */
struct Unk_8006EDA0 {
    char pad_00[0x74];   /* off 0x0 */
    s32 stage;           /* off 0x74 */
    char pad_78[0x168];  /* off 0x78 */
    s32 unk1E0;          /* off 0x1E0 */
    char pad_1E4[0x10];  /* off 0x1E4 */
    u8 unk1F4;           /* off 0x1F4 */
    char pad_1F5[0x113]; /* off 0x1F5 */
    s32 unk308;          /* off 0x308 */
    char pad_30C[0xD];   /* off 0x30C */
    u8 unk319;           /* off 0x319 */
};

/* One 8-byte record in the table at D_80090F38. */
struct Unk_8006EDA0_2 {
    u8 unk0;  /* off 0x0 */
    u8 unk1;  /* off 0x1 */
    u8 unk2;  /* off 0x2 */
    u8 unk3;  /* off 0x3 */
    s32 unk4; /* off 0x4 */
};

s32 D_80020160, D_80020164, D_80020168, D_8002016C;
s32 D_80020170, D_80020174, D_80020178;
s32 D_8001FD0C;
s32 D_800840D0, D_800840D4, D_8008414C;
s32 D_8002014C, D_800201A4, D_80020198;
extern u8 D_80090F38[];
extern char D_80090F00[], D_800913E8[];
s32 func_80071D0C(s32);
void func_800567AC(s32, s32, s32, s32);
void func_8006D7AC(void);

void func_8006EDA0(char *arg0, s32 arg1) {
    struct Unk_8006EDA0 *game;
    struct Unk_8006EDA0_2 *rec;
    s32 queued;

    game = (struct Unk_8006EDA0 *)arg0;
    game->unk319 = 5;
    D_8002014C = 8;
    D_800201A4 = (arg1 << 8) + 0x300;
    rec = (struct Unk_8006EDA0_2 *)(D_80090F38 + ((arg1 & 7) << 3));
    rec->unk4 = game->unk1E0;
    rec->unk2 = game->unk1F4;
    rec->unk1 = game->stage;
    rec->unk0 = 1;
    queued = game->unk308;
    if (queued == 0) {
        rec->unk3 = 1;
    } else {
        rec->unk3 = (queued == 2) ? 3 : 2;
    }
    D_80020198 = 0;
}
#endif

#if N2O_FUNCTION == 0x8006EE28
// 0x8006EE28
void func_8006EE28(u8 *arg0) {
    D_800201A4 = 0x200;
    D_80020198 = 0;
    arg0[0x319] = 6;
    D_8002014C = 8;
}
#endif

#if N2O_FUNCTION == 0x8006EE4C
// 0x8006EE4C
void func_8006EE4C(void *arg0) {
    D_800201A4 = 0x200;
    D_80020198 = 0;
    *(s8*)((s8*)arg0 + 0x319) = 7;
    D_8002014C = 8;
}
#endif

#if N2O_FUNCTION == 0x8006EE70
// 0x8006EE70
/* [agent=claude-11 model=claude-opus tier=claude] BEST=0 (9 insns) literal *(void**)0x8008E87C -> extern symbol D_8008E87C; gp store first (scheduling) */
s32 func_8006EE70(void) {
    D_80020198 = 0;
    ((Unk067 *)D_8008E87C)->unk319 = 1;
    D_8002014C = 8;
    return 1;
}
#endif

#if N2O_FUNCTION == 0x8006EE94
// 0x8006EE94
s32 func_8006EE94(void) {
    Unk067 *ptr = D_8008E87C;
    D_800201AC = 1;
    D_80020198 = 0;
    ptr->unk319 = 8;
    D_8002014C = 8;
    return 1;
}
#endif

#if N2O_FUNCTION == 0x8006EEC0
// 0x8006EEC0
void func_8006EEC0(s32 arg0, s32 arg1) {
    s32 temp_a1;
    
    temp_a1 = arg1 << 8;
    temp_a1 += 0x300;
    D_80020198 = 0;
    D_800201A4 = temp_a1;
    *(char*)((u32)D_8008E87C + 0x319) = 2;
    D_8002014C = 8;
}
#endif

#if N2O_FUNCTION == 0x8006EEF0
// 0x8006EEF0
extern s32 D_80020198;
extern s32 D_800201A4;
extern s32 D_800201AC;
typedef struct Unk_8006EEF0_2 {
    u8 pad_00[32]; /* off 0x0 */
} Unk_8006EEF0_2;
typedef struct Unk_8006EEF0_3 {
    u8 unk00[2];          /* off 0x0 */
    u8 unk02;             /* off 0x2 */
    u8 unk03;             /* off 0x3 */
    u8 unk04[0x5C];       /* off 0x4 */
    Unk_8006EEF0_2 unk60; /* off 0x60 */
} Unk_8006EEF0_3;
s32 D_80020148;
s32 D_800201A0;
extern Unk_8006EEF0_2 D_80090DF8;
extern u8 D_80090E18[];
extern char D_80090F08[];
extern char D_80090F10[];
extern u8 D_80090F20[];
extern char D_800913E8[];
void func_8006DC34(void);
void func_8006D8F0(s32, s32);
s32 func_8006D804(s32);
void func_800567AC(char *, char *, char *, char *);
s32 func_80071D5C(char *, s32);
s32 func_80071D6C(s32, s32, s32);
s32 func_80071D7C(s32, void *, s32);
s32 func_80071D8C(s32, void *, s32);
s32 func_80071D9C(s32);
void func_80071DBC(s32);
u16 func_8006D4E8(u8);
void build_save_data_block(void *);
s32 func_8006DDE0(void *, s32);

typedef union Unk_8006EEF0_4 {
    u32 unk00[32];          /* off 0x0 */
    Unk_8006EEF0_3 unk00_2; /* off 0x0 */
} Unk_8006EEF0_4;

typedef struct Unk_8006EEF0 {
    char pad_00[0x434]; /* off 0x0 */
    u8 unk434[0x80];    /* off 0x434 */
    char unk4B4[1];     /* off 0x4B4 */
} Unk_8006EEF0;
s32 memcard_save_state_step(u8 *arg0) {
    s32 ret;
    u8 *buf;
    char *path;
    s32 i;
    s32 n;
    u32 *p;
    u8 *q;
    u8 *s;
    u8 c;
    u16 w;
    s32 r;
    Unk_8006EEF0_3 *hdr;

    ret = 8;
    buf = ((Unk_8006EEF0 *)arg0)->unk434;
    path = ((Unk_8006EEF0 *)arg0)->unk4B4;
    switch (D_80020198) {
    case 0:
        break;
    case 2:
        if (D_80020148 == 0) {
            func_8006DC34();
        }
        break;
    case 3:
        func_8006D8F0(0, 0);
        ret = func_8006D804(1);
        if (ret == 1) {
            ret = 8;
        }
        break;
    case 4:
        D_800201A4 = 0x200;
        func_800567AC(path, D_80090F08, D_800913E8, D_80090F10);
        D_800201A0 = func_80071D5C(path, 3);
        if (D_800201A0 >= 0) {
            if (D_800201AC & 1) {
                D_80020198 = 0x14;
                return 8;
            }
            func_80071D9C(D_800201A0);
            return 9;
        }
        break;
    case 5:
        func_800567AC(path, D_80090F08, D_800913E8, D_80090F10);
        D_800201A0 = func_80071D5C(path, 0x10200);
        if (D_800201A0 < 0) {
            return 7;
        }
        func_80071D9C(D_800201A0);
        break;
    case 6:
        func_800567AC(path, D_80090F08, D_800913E8, D_80090F10);
        D_800201A0 = func_80071D5C(path, 2);
        if (D_800201A0 < 0) {
            return 2;
        }
        break;
    case 7:
        n = 0x20;
        p = ((Unk_8006EEF0_4 *)buf)->unk00;
        do {
            *p++ = 0;
        } while (--n != 0);
        hdr = &((Unk_8006EEF0_4 *)buf)->unk00_2;
        q = hdr->unk04;
        s = D_80090F20;
        hdr->unk00[0] = 'S';
        hdr->unk00[1] = 'C';
        hdr->unk02 = 0x11;
        hdr->unk03 = 1;
        do {
            c = *s++;
            w = func_8006D4E8(c);
            *q++ = w >> 8;
            *q++ = w;
        } while (c != 0);
        hdr->unk60 = D_80090DF8;
        func_80071D6C(D_800201A0, 0, 0);
        if (func_80071D8C(D_800201A0, buf, 0x80) != 0x80) {
            func_80071D9C(D_800201A0);
            return 2;
        }
        break;
    case 8:
        func_80071D6C(D_800201A0, 0x80, 0);
        if (func_80071D8C(D_800201A0, D_80090E18, 0x80) != 0x80) {
            func_80071D9C(D_800201A0);
            return 2;
        }
        D_80020198 = 0xB;
        return ret;
    case 0xB:
        if (D_800201AC & 2) {
            D_800201A4 = 0x200;
            break;
        }
        i = 5;
        while (1) {
            build_save_data_block(buf);
            func_80071D6C(D_800201A0, 0x200, 0);
            r = func_80071D8C(D_800201A0, buf, 0x80);
            if (r == 0x80) {
                func_80071D6C(D_800201A0, 0x200, 0);
                if (func_80071D7C(D_800201A0, buf, 0x80) == r && func_8006DDE0(buf, 0x80) == 0) {
                    break;
                }
            }
            func_80071DBC(10);
            if (--i == 0) {
                func_80071D9C(D_800201A0);
                return 2;
            }
        }
        D_800201A4 = 0x280;
        break;
    case 0xC:
        n = 0x20;
        p = ((Unk_8006EEF0_4 *)buf)->unk00;
        do {
            *p++ = 0;
        } while (--n != 0);
        func_80071D6C(D_800201A0, D_800201A4, 0);
        if (func_80071D8C(D_800201A0, buf, 0x80) != 0x80) {
            func_80071D9C(D_800201A0);
            return 2;
        }
        D_800201A4 += 0x80;
        if (D_800201A4 < 0x2000) {
            return 8;
        }
        func_80071D9C(D_800201A0);
        return 1;
    case 0x14:
    case 0x16:
        func_80071D6C(D_800201A0, D_800201A4, 0);
        break;
    case 0x15:
    case 0x17:
        if (func_80071D7C(D_800201A0, buf, 0x80) == 0x80) {
            if (func_8006DDE0(buf, 0x80) == 0) {
                D_80020198 = 0x1E;
                return 8;
            }
            D_800201A4 += 0x80;
        }
        break;
    case 0x18:
        build_save_data_block(buf);
        func_80071D6C(D_800201A0, 0x200, 0);
        func_80071D8C(D_800201A0, buf, 0x80);
        break;
    case 0x19:
        func_80071D9C(D_800201A0);
        return 1;
    case 0x1E:
        func_80071D6C(D_800201A0, 0x280, 0);
        func_80071D8C(D_800201A0, buf, 0x80);
        D_80020198 = 0x18;
        return 8;
    }
    D_80020198++;
    return ret;
}
#endif

#if N2O_FUNCTION == 0x8006F43C
// 0x8006F43C
extern void *D_8008E87C;
extern void func_8006DC34(void *);
extern void func_8006D944(void);
extern void func_8007E06C(void);
extern void func_8007E04C(s32, s32, void *);
extern s32 func_8006D714(s32);
extern void func_8006D7AC(void);
s32 D_80020148;
s32 D_80020178;
struct Unk_8006F43C {
    char pad_00[0x434]; /* off 0x0 */
    u8 unk434[0x80];    /* off 0x434 */
};

s32 func_8006F43C(void) {
    struct Unk_8006F43C *p = D_8008E87C;
    u8 *fill;
    u8 *buf;
    s32 i;
    u8 value;
    if (D_80020148 == 0) {
        func_8006DC34(p);
    }
    buf = p->unk434;
    value = 0xFF;
    i = 0x7F;
    fill = &p->unk434[0x7F];
    do {
        *fill = value;
        fill--;
        i--;
    } while (i >= 0);
    for (i = 0; i < 0x400; i++) {
        s32 r;
        func_8006D944();
        func_8007E06C();
        func_8007E04C(D_80020178, i, buf);
        r = func_8006D714(0x50000);
        if (r != 1) {
            return 2;
        }
    }
    func_8006D7AC();
    return 1;
}
#endif

#if N2O_FUNCTION == 0x8006F4FC
// 0x8006F4FC
s32 func_8006F4FC(void) {
    return D_8002014C;
}
#endif

#if N2O_FUNCTION == 0x8006F508
// 0x8006F508
extern void func_8006DC34(void *);
extern void func_8006D944(void);
extern void func_8007E06C(void);
extern void func_8007E04C(s32, s32, void *);
extern s32 func_8006D714(s32);
extern void func_8006D7AC(void);
extern s32 advance_memcard_probe(void);
extern s32 func_8006EB58(void *);
extern s32 func_8006E95C(void *);
extern s32 memcard_save_state_step(void *);
extern s32 func_8006E680(void *);
extern void func_8006DE24(void *);
extern void func_8006EE28(void *);
extern void *D_8008FF80;

s32 D_80020148;
s32 D_80020178;
extern s32 D_8002014C;

struct Unk_8006F508 {
    char pad_00[0x319]; /* off 0x0 */
    u8 unk319;          /* off 0x319 */
};

void func_8006F508(struct Unk_8006F508 *arg0, s32 arg1) {
    switch (arg1) {
    case 1:
        D_8002014C = advance_memcard_probe();
        break;
    case 3:
        D_8002014C = func_8006EB58(arg0);
        break;
    case 5:
        D_8002014C = func_8006E95C(arg0);
        break;
    case 4:
    case 8:
        D_8002014C = memcard_save_state_step(arg0);
        break;
    case 2:
    case 6:
    case 7:
        D_8002014C = func_8006E680(arg0);
        break;
    }
    if (D_8002014C != 8) {
        arg0->unk319 = 0;
    }
}
#endif

#if N2O_FUNCTION == 0x8006F5B4
// 0x8006F5B4
extern void func_8006DC34(void *);
extern void func_8006DE24(void *);
extern void func_8006EE28(void *);
extern void func_8006F508(void *, s32);
extern void *D_8008FF80;

s32 D_80020148 = 0;

void func_8006F5B4(void *arg0) {
    char *p = (char *)D_8008FF80;

    if (((Unk185 *)p)->unk388 >= 0xAU) {
        if (D_80020148 == 0) {
            func_8006DC34(arg0);
        }
        func_8006DE24(p + 0x3B0);
    } else {
        func_8006EE28(arg0);
        do {
            func_8006F508(arg0, *((u8 *)arg0 + 0x319));
        } while (*((u8 *)arg0 + 0x319) != 0);
    }
}
#endif

#if N2O_FUNCTION == 0x8006F644
// 0x8006F644
typedef struct Unk_8006F644 {
    u32 unk0;  /* off 0x0 */
    u8 **unk4; /* off 0x4 */
} Unk_8006F644;

extern Unk_8006F644 D_8008CE10[];
extern s32 D_8008EB6C;
extern s32 D_80091008[];

extern void func_8004D010(void);
extern void func_8004D038(void);
extern s32 func_800555C8(s32 *, u8 *, u32, s32);

void func_8006F644(s32 arg0, u8 *arg1, u8 *arg2) {
    s32 stk1[4];
    s32 pad[6];
    u8 *s1;
    u8 *p;
    u8 *out;
    u32 c;

    func_8004D038();
    s1 = arg1 + 0xDFE64;
    {
        s32 v = D_80091008[arg0];
        D_8008EB6C = arg0;
        stk1[1] = 0;
        stk1[2] = 0;
        stk1[3] = 0;
        stk1[0] = v;
    }
    if (func_800555C8(stk1, arg2, 0xA000, 0) != 0) {
        p = arg2;
        out = s1;
        do {
            c = *p++;
            if (c == '-') {
                c = 0;
            }
            if (c == 0) {
                break;
            }
            if (c == ';') {
                c = *p++;
                while (c != '\n') {
                    if (c == '\r' || c == 0) {
                        break;
                    }
                    c = *p++;
                }
            }
            if (c != '\n' && c != '\r' && c != ' ' && c != '\t') {
                u32 value_3 = 0;
                *out = c;
                p += 2;
                while (1) {
                    c = *p++;
                    c -= '0';
                    if (c >= 10) {
                        break;
                    }
                    value_3 *= 10;
                    value_3 += c;
                }
                if (value_3 != 0) {
                    u8 *entry;
                    u32 len;
                    u32 spaces;
                    while (c != '"') {
                        c = *p++;
                    }
                    entry = out;
                    out[1] = value_3;
                    out[2] = value_3 >> 8;
                    out[3] = 0;
                    out[4] = 0;
                    out += 5;
                    len = 0;
                    spaces = 0;
                    while (1) {
                        c = *p++;
                        if (c == '\t') {
                            c = ' ';
                        }
                        if (c == ' ') {
                            spaces++;
                        } else {
                            spaces = 0;
                        }
                        if (c == '"' || c == 0) {
                            break;
                        }
                        if (spaces < 2) {
                            *out++ = c;
                        }
                        len++;
                    }
                    len += 6;
                    *out = 0;
                    out = entry + len;
                    entry[3] = len;
                    entry[4] = len >> 8;
                }
            }
        } while (c != 0);
        out[0] = 0;
        out[1] = 0;
        out[2] = 0;
        out[3] = 0;
        {
            Unk_8006F644 *tbl = D_8008CE10;
            u32 value;
            do {
                value = tbl->unk0;
                if (value != 0) {
                    u8 **dst = tbl->unk4;
                    if (dst != NULL) {
                        u8 *ptr = s1;
                        u8 *result;
                        for (;;) {
                            u32 value_2 = *ptr;
                            if (value_2 == 0) {
                                result = NULL;
                                break;
                            }
                            if ((ptr[1] | (ptr[2] << 8)) == value) {
                                result = ptr + 5;
                                break;
                            }
                            ptr += ptr[3] | (ptr[4] << 8);
                        }
                        *dst = result;
                    }
                }
                tbl++;
            } while (value != 0);
        }
    }
    func_8004D010();
}
#endif

#if N2O_FUNCTION == 0x800706D8
// 0x800706D8
typedef struct {
    u32 tag;
    u32 code;
    u32 xy;
    u32 uv;
    u32 wh;
} Unk043;
s32 D_8001FDB8;
extern u16 D_80091040[];
extern u8 D_80091088[];
extern Unk043 *D_800910AC[];
s32 func_800706D8(u8 *str, s32 ret, u32 color) {
    Unk043 *ptr;
    Unk043 *ptr2;
    s32 i;
    s32 j;
    int val;
    u32 xy;
    int val2;
    u8 *s;
    u32 c;
    u32 w;
    u32 u;
    u16 *ptr3;
    u16 *ptr4;
    unsigned int val3;
    u32 uvbase;
    u32 val4;
    u8 *ptr5;
    Unk043 *ptr6;
    Unk043 *ptr7;
    if (D_8001FDB8 != 2) {
        u32 code;
        uvbase = 0x47DC0000;
        val4 = (color = color >> 8);
        if (val4 == 0) {
            if (val4) {
                color = 0x7F00;
            } else {
                color = 0x7F00;
            }
        } else {
            color &= 0x7F7F7F7F;
        }
        ptr4 = D_80091040;
        for (j = 0; j < 2; j++) {
            xy = 0x140014;
            ptr5 = str;
            s = ptr5;
            ptr2 = D_800910AC[j];
            ptr6 = (ptr6 = ptr2);
            for (i = 0; i < 30; i++) {
                c = *s;
                val = color | 0x64000000;
                ptr3 = ptr4;
                if (c != 0) {
                    val3 = c < 0xE;
                    s++;
                    if (val3) {
                        c = 0;
                    } else if ((c - '0') < 10) {
                        c = c - '0';
                    } else {
                        val2 = 'A';
                        if ((c - 'a') < 26) {
                            c = (c - 'a') + 10;
                        } else if ((c - val2) < 26) {
                            c = (c - val2) + 10;
                        } else {
                            c = 0;
                        }
                    }
                }
                if (c != 0) {
                    u = ptr3[c];
                    w = D_80091088[c];
                    ptr6->code = val;
                    ptr6->xy = (val2 = xy);
                    ptr6->uv = uvbase | u;
                    ptr6->wh = w | 0xF0000;
                    ptr6++;
                    xy += w;
                } else {
                    ptr6->code = 0x64000000;
                    ptr7 = ptr6;
                    ptr7->xy = xy;
                    ptr6->uv = uvbase;
                    ptr6->wh = 0;
                    ptr6++;
                    xy += 5;
                }
            }
        }
    }
    return ret;
}
#endif

#if N2O_FUNCTION == 0x80070814
// 0x80070814
extern u8 D_80084268[];
extern u8 D_800910C4[];
extern u32 *D_800910AC[];
extern u32 *D_800910B4[];
extern u32 *D_800910BC[];
extern u32 D_800910EC[];
void func_8005663C(void *, s32, s32, s32, s32);
void func_80056690(void *, s32, s32, s32, s32);

u32 *init_display_buffers_and_packets(u32 *p)
{
    u32 n, y, k, m, h, t;
    u32 *base;
    s32 i, j;
    u32 link, t2;
    u32 jj;
    u8 *q, *e;

    y = 0; n = 0; h = 0xF0; k = 0; m = 0;
loop:
    if (n < 2) {
        q = D_80084268 + m;
        e = D_800910C4 + k;
        func_8005663C(q, 0, y, 0x140, h);
        func_80056690(e, 0, y, 0x140, h);
        y = 0x100;
        k += 0x14;
        m += 0x5C;
        n++;
        q[0x17] = 1;
        q[0x18] = 0;
        *(s16 *)(e + 0xA) = 2;
        goto loop;
    }
    t = 0;
    base = p;
    i = 2;
    for (;;) {
        if (i == 0) goto out;
        if (!(t & 1)) p = base;
        link = 0xFFFFFF;
        p[0] = 0x1FFFFFF;
        link &= (u32)p;
        p[1] = 0;
        p += 2;
        D_800910AC[i & 1] = p;
        for (j = 0; j < 30; j++) {
            p[0] = link | 0x04000000;
            p[1] = 0x64000080;
            p[2] = 0;
            p[3] = 0x47DC0000;
            p[4] = 0;
            link = (u32)p & 0xFFFFFF;
            p += 5;
        }
        p[0] = link | 0x01000000;
        link = (u32)p & 0xFFFFFF;
        p[1] = D_8008F6AC | 0x17;
        p += 2;
        p[0] = link | 0x03000000;
        link = (u32)p & 0xFFFFFF;
        p[1] = 0x60080000;
        p[2] = 0x140014;
        p[3] = 0x140118;
        p += 4;
        D_800910B4[i & 1] = p;
        p[0] = link | 0x04000000;
        link = (u32)p & 0xFFFFFF;
        p[1] = 0x64808080;
        p[2] = 0x64003C;
        p[3] = 0x33580000;
        p[4] = 0x3300C8;
        p += 5;
        p[0] = link | 0x01000000;
        link = (u32)p & 0xFFFFFF;
        p[1] = D_8008F6AC | 6;
        p += 2;
        D_800910BC[i & 1] = p;
        t2 = 0xAA0030;
        for (jj = 0; jj < 32; jj++) {
            p[0] = link | 0x04000000;
            link = (u32)p & 0xFFFFFF;
            p[1] = 0x64808080;
            p[2] = t2;
            p[3] = 0x359800C8;
            p[4] = 0xD000C;
            p += 5;
            t2 += 7;
        }
        p[0] = link | 0x01000000;
        link = (u32)p & 0xFFFFFF;
        p[1] = D_8008F6AC | 6;
        D_800910EC[i & 1] = link;
        i--;
        p += 2;
    }
out:
    return p;
}
#endif

#if N2O_FUNCTION == 0x80070CD0
// 0x80070CD0
void func_80070CD0(s32 a) {
    func_80071DBC(0);
    init_display_buffers_and_packets(a + 0xDEC64);
    D_8001FDB8 = 2;
    func_8007207C(&func_80070B04[6]);
    D_8001FDB8 = 0;
    D_8001FDBC = 1;
}
#endif

#if N2O_FUNCTION == 0x80070D30
// 0x80070D30
extern s32 D_8009103C;
extern s32 func_800706D8();
extern s32 func_80072EE8();

void func_80070D30(void) {
    func_800706D8(&D_8009103C, 0, 0, 0, 0);
    D_8001FDB8 = 2;
    func_8007207C(0);
    func_80072EE8(0);
}
#endif

#if N2O_FUNCTION == 0x8007138C
// 0x8007138C
s32 D_8001FEFC;
s32 D_8001FF00;
void func_80072EE8(s32);
s32 func_80071DBC(s32);
void func_80072E50(s32);
void func_8004D384(void *);
u32 func_8002153C(void *);
void func_8004C4E0(s32);
void func_800733D4(void *, s32);
void func_80070D7C(void *, void *, void *);
void func_8007354C(void *);
void DrawOTag(void *);
void PutDispEnv(void *);

void func_8007138C(Unk067 *p) {
    u32 frame;
    s32 saved;
    u32 done;
    u32 count;
    u32 prev, cur;
    u8 *env;
    u8 *buf;

    func_80072EE8(0);
    frame = p->frame;
    saved = p->unk16050;
    p->unk15FF0 = 0x200;
    p->unk16E2C = 0x200;
    p->unk1604C = 0x200;
    p->unk16E88 = 0x200;
    p->unk16004 = 1;
    p->unk16E40 = 1;
    D_8001FEFC = 300;
    func_80071DBC(0);
    func_80072E50(0);
    func_80071DBC(5);
    done = 0;
    count = 0;
    D_8001FF00 = 0;
    do {
        func_8004D384(p);
        prev = p->unk10;
        cur = func_8002153C(p);
        p->unk10 = cur;
        p->unk14 = prev;
        if ((cur & 0x40) && (D_8001FF00 & 8)) {
            D_8001FEFC--;
        }
        if ((cur & 0x10) && (D_8001FF00 & 1)) {
            D_8001FEFC += 3;
        }
        cur &= ~prev;
        if (count > 20) {
            if ((cur & 0x1000) && done == 0) {
                func_8004C4E0(0x1B);
                done = 1;
            }
        } else {
            count++;
        }
        if ((D_8001FF00 & 7) == 4 && done == 0) {
            done = 1;
        }
        if (done) {
            done++;
            D_8001FEFC = 300;
        }
        env = ((u8 *)p) + ((frame & 1) * 0xE3C + 0x15FEC);
        buf = ((u8 *)p) + ((frame & 1) * 0x32000 + 0x17C64);
        func_80071DBC(0);
        func_80072EE8(0);
        if (count == 3) {
            func_80072E50(1);
        }
        PutDispEnv(env + 0x5C);
        func_800733D4(env + 0x70, 0x1BB);
        func_80070D7C(p, buf, env);
        func_8007354C(env);
        DrawOTag(env + 0x758);
        frame ^= 1;
    } while (done < 4);
    p->unk15FF0 = 0x170;
    p->unk16E2C = 0x170;
    p->unk1604C = 0x170;
    p->unk16E88 = 0x170;
    p->unk16050 = saved;
    p->unk16E8C = saved;
    func_80072EE8(0);
    func_80072E50(1);
}
#endif

#if N2O_FUNCTION == 0x80071B90
// 0x80071B90
void func_80071B90(void *arg0, s32 arg1, s32 arg2) {
    if (*(s32 *)((char *)arg0 + 0x290) == 0) {
        func_80071670(arg0, arg1, arg2, 0);
    } else {
        arg2 = func_80071670(arg0, arg1, arg2, 1);
        func_80071670(arg0, arg1, arg2, 2);
    }
}
#endif

#if N2O_FUNCTION == 0x80071BFC
// 0x80071BFC
char *func_80071BFC(char *s, int c, int n) {
    char *r = 0;
    if (s != 0) {
        r = s;
        if (n <= 0) {
            return 0;
        }
        do {
            *s++ = c;
        } while (--n > 0);
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x80071C2C
// 0x80071C2C
extern u32 D_80092BC0;

s32 rand(void) {
    D_80092BC0 = D_80092BC0 * 0x41C64E6D + 0x3039;
    return (D_80092BC0 >> 16) & 0x7FFF;
}

void srand(u32 a) {
    D_80092BC0 = a;
}
#endif

#if N2O_FUNCTION == 0x80071C5C
// 0x80071C5C
extern u32 D_80092BC0;

s32 rand(void) {
    D_80092BC0 = D_80092BC0 * 0x41C64E6D + 0x3039;
    return (D_80092BC0 >> 16) & 0x7FFF;
}

void srand(u32 a) {
    D_80092BC0 = a;
}
#endif

#if N2O_FUNCTION == 0x80071C6C
// 0x80071C6C
/* identical to func_8001A334 (matched), with its names changed by decomp.wtf */
int func_80071C6C(char *s1, char *s2)
{
    int r;
    int a, b, c;
    u8 *t;
    if (s1 == 0 || s2 == 0) {
        r = 0;
        if (s1 != s2) {
            r = -1;
            if (s1 != 0) r = 1;
        }
        return r;
    }
    for (;;) {
        b = *(s8 *)s2;
        a = *(s8 *)s1;
        t = (u8 *)((s32)s1 + a);
        t = (u8 *)((s32)t - a);
        c = *t;
        s2++;
        if (a != b) break;
        s1++;
        if (c == 0) return 0;
    }
    return *(s8 *)s1 - *(s8 *)(s2 - 1);
}
#endif

#if N2O_FUNCTION == 0x80071D5C
// 0x80071D5C
/* libmatch: identical to slus-01320/func_801E6474 (matched), names swapped */
register s32 bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_80071D5C(void) { bios_entry=(void *)0xB0; bios_selector = 0x32; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x80071DBC
// 0x80071DBC
extern vu32 *D_80084914, *D_80084918;
extern vu32 D_8008491C;
extern vs32 D_80084920;
s32 func_80071F34(s32, s32);
s32 func_80071DBC(s32 mode) {
    extern vs32 D_80085A4C;
    vs32 v;
    u32 stat;
    u32 diff;
    register s32 a0 __asm__("$2");
    s32 a1;
    stat = *D_80084914;
    do { v = *D_80084918; } while (v != *D_80084918);
    diff = (v - D_8008491C) & 0xFFFF;
    if (mode < 0) return D_80085A4C;
    if ((u32)mode != 1) {
        if (mode > 0) { a0 = D_80084920; a0--; a0 += mode; }
        else { a0 = D_80084920; }
        a1 = 0;
        if (mode > 0) a1 = mode - 1;
        func_80071F34(a0, a1);
        stat = *D_80084914;
        func_80071F34(D_80085A4C + 1, 1);
        if (stat & 0x400000) {
            if ((s32)(stat ^ *D_80084914) >= 0) {
                do {} while (!((stat ^ *D_80084914) & 0x80000000));
            }
        }
        D_80084920 = D_80085A4C;
        do { D_8008491C = *D_80084918; } while (D_8008491C != *D_80084918);
    }
    return diff;
}
#endif

#if N2O_FUNCTION == 0x80071F34
// 0x80071F34
void func_80056CA4(void *);
void func_80071FCC(s32);
void func_80071FDC(s32, s32);
#define G (*(volatile s32 *)&D_80085A4C)

void func_80071F34(s32 a, s32 b) {
    volatile s32 n = b << 15;
    while (G < a) {
        if (--n == -1) {
            func_80056CA4(&D_8008DCE4);
            func_80071FCC(0);
            func_80071FDC(3, 0);
            return;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80071FEC
// 0x80071FEC

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern M2C_UNK func_80085990;

void func_80071FEC(void) {
    M2C_FIELD(M2C_FIELD(&func_80085990, void **, 0x7C), M2C_UNK (**)(), 0xC)();
}
#endif

#if N2O_FUNCTION == 0x8007201C
// 0x8007201C

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern M2C_UNK func_80085990;

void func_8007201C(void) {
    M2C_FIELD(M2C_FIELD(&func_80085990, void **, 0x7C), M2C_UNK (**)(), 8)();
}
#endif

#if N2O_FUNCTION == 0x8007204C
// 0x8007204C

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern M2C_UNK func_80085990;

void func_8007204C(void) {
    M2C_FIELD(M2C_FIELD(&func_80085990, void **, 0x7C), M2C_UNK (**)(), 4)();
}
#endif

#if N2O_FUNCTION == 0x8007207C
// 0x8007207C
typedef void (*Fn2)(s32, s32);
void func_8007207C(s32 a) {
    (*(Fn2 **)(D_80085990 + 0x7C))[5](4, a);
}
void func_800720B0(void) {
    (*(FuncPtr **)(D_80085990 + 0x7C))[5]();
}
#endif

#if N2O_FUNCTION == 0x800720B0
// 0x800720B0
typedef void (*Fn2)(s32, s32);
void func_8007207C(s32 a) {
    (*(Fn2 **)(D_80085990 + 0x7C))[5](4, a);
}
void func_800720B0(void) {
    (*(FuncPtr **)(D_80085990 + 0x7C))[5]();
}
#endif

#if N2O_FUNCTION == 0x80072110
// 0x80072110
void func_80072110(void) {
    (*(FuncPtr **)(D_80085990 + 0x7C))[6]();
}
#endif

#if N2O_FUNCTION == 0x80072140
// 0x80072140
/* machine-generated by m2c: a starting point, not a match */
extern u16 D_80084986;

u16 func_80072140(void) {
    return D_80084986;
}
#endif

#if N2O_FUNCTION == 0x80072150
// 0x80072150
/* libmatch: identical to slpm-86033/func_800B7E48 (matched), names swapped */
extern s32 D_80085A14;
extern s32 D_80085A14;
u16 func_80072150(void) { return *(u16 *)D_80085A14; }
#endif

#if N2O_FUNCTION == 0x80072168
// 0x80072168
extern volatile u16 *func_80085A14;
u16 func_80072168(u16 a) {
    u16 old = *func_80085A14;
    *func_80085A14 = a;
    return old;
}
#endif

#if N2O_FUNCTION == 0x80072180
// 0x80072180
extern u16 D_80084984[];
extern u8 D_800849C0[];
extern u16 *D_80085A10;
extern vu16 *D_80085A14;
extern s32 *D_80085A18;
extern s32 *D_80085A0C;
void func_80071D4C(void);
void dispatch_interrupts_overlay(void);
void func_80072688(u16 *, s32);
s32 func_800726AC(u8 *);
void func_80072734(s32 *);
void func_8007276C(u8 *);
s32 func_8007277C(void);

u8 *func_80072180(void) {
    u16 *a;
    vu16 *b;
    if (D_80084984[0] != 0) {
        return 0;
    }
    a = D_80085A10;
    b = D_80085A14;
    *b = 0;
    *a = *b;
    *D_80085A18 = 0x33333333;
    func_80072688(D_80084984, 0x41A);
    if (func_800726AC((u8 *)D_80084984 + 0x38) != 0) {
        dispatch_interrupts_overlay();
    }
    *(u8 **)D_800849C0 = D_800849C0 + 0xFDC;
    func_8007276C(D_800849C0 - 4);
    *(u16 *)(D_800849C0 - 0x3C) = 1;
    D_80085A0C[5] = func_8007277C();
    D_80085A0C[1] = ((s32 (*)(void))func_8007289C)();
    func_80072734(D_80085A0C);
    func_80071D4C();
    return D_800849C0 - 0x3C;
}
#endif

#if N2O_FUNCTION == 0x80072258
// 0x80072258
extern Unk071 D_80084984;
extern char D_8008DD28[], D_8008DD44[];
extern s32 func_80056C8C();
extern void func_8007274C(void);
extern vu16 *D_80085A10, *D_80085A14;
extern s32 D_80085A1C;
extern s32 irqCounterArray[] __asm__("func_80085990+0x8C");
void dispatch_interrupts_overlay(void) {
    vu16 *ptr, *val, *val2, *val3;
    unsigned short en2;
    void (*(*val4)[11])(void);
    s32 i;
    int val5;
    u16 mask;
    short val6;
    s32 *cp;
    s32 n, old;
    if (D_80084984.en == 0) {
        en2 = D_80084984.en;
        if (!en2) {
            val2 = D_80085A10;
            func_80056C8C(D_8008DD28, *val2);
            func_8007274C();
        } else {
            func_80056C8C(D_8008DD28, *D_80085A10);
            func_8007274C();
        }
    }
    D_80084984.busy = 1;
    while ((mask = (D_80084984.mask & (*(ptr = D_80085A10))) & *D_80085A14) != 0) {
        for (i = 0; mask && i <= 10; i++, (float)(mask = mask >> 1)) {
            if (mask & 1) {
                *D_80085A10 = ~(1 << i);
                if (D_80084984.h[i]) {
                    (*(&D_80084984.h))[i]();
                }
            }
        }
    }
    mask = (mask = *D_80085A10 & *D_80085A14);
    val6 = mask;
    val5 = 1;
    if (val6) {
        if (en2 = val5) {
        }
        cp = irqCounterArray;
        n = *cp;
        old = n++;
        *cp = n;
        if (old > 0x800) {
            val3 = &*D_80085A14;
            ptr = D_8008DD44;
            func_80056C8C(ptr, *D_80085A10, *val3);
            D_80085A1C = 0;
            *D_80085A10 = 0;
        }
    } else {
        D_80085A1C = 0;
    }
    (&D_80084984)->busy = 0;
    func_8007274C();
}
#endif

#if N2O_FUNCTION == 0x80072428
// 0x80072428
/* identical to func_8001AA90 (matched), with its names changed by decomp.wtf */
extern s32 D_80084988[];
extern volatile u16 *D_80085A14;
void func_80071FCC(s32);
void func_80071FDC(s32, s32);
register s32 * volatile irqbase2 __asm__("$5");

s32 func_80072428(s32 index, s32 callback) {
 register s32 *base __asm__("$5");
 register u8 *state __asm__("$6");
 register u32 offset __asm__("$2");
 s32 *entry;
 s32 old;
 u32 mask;
 irqbase2=D_80084988;
 base=irqbase2; offset=index<<2; entry=(s32 *)(offset+(u32)base); old=*entry;
 if(callback!=old) {
 state=(u8 *)base-4;
 if(*(u16 *)((u8 *)base-4)) {
 mask=*D_80085A14;
 *D_80085A14=0;
 if(callback) {
 s32 bit=1<<index;
 *entry=callback; mask|=bit;
 *(volatile u16 *)(state+0x30)|=bit;
 } else {
 s32 bit=~(1<<index);
 *entry=0; mask&=bit;
 *(volatile u16 *)((u8 *)base+0x2c)&=bit;
 }
 if(index==0) {
 func_80071FCC(callback==0);
 func_80071FDC(3,callback==0);
 }
 if(index==4)func_80071FDC(0,callback==0);
 if(index==5)func_80071FDC(1,callback==0);
 if(index==6)func_80071FDC(2,callback==0);
 *D_80085A14=mask;
 }
 } return old;
}
#endif

#if N2O_FUNCTION == 0x80072570
// 0x80072570
typedef struct {
    u16 active;
    u8 pad[48];
    u16 saved;
    u32 control;
} Unk053;
extern Unk053 D_80084984;
extern volatile u16 *D_80085A14;
extern volatile u16 *D_80085A10;
extern volatile u32 *D_80085A18;
void func_80071D3C(void);
void func_8007275C(void);
Unk053 *func_80072570(void) {
    Unk053 *p = &D_80084984;
    volatile u16 *irq;
    volatile u16 *ptr;
    volatile u16 *mask;
    /* FAKE: do { } while (0) wrapper kept: removing it changes the compiled code */
    do {
        if (!p->active) {
            return 0;
        }
        do {
            if (p->active) {
                break;
            }
            p++;
        } while (1);
    } while (0);
    func_80071D3C();
    irq = D_80085A14;
    p->saved = *irq;
    p->control = *D_80085A18;
    ptr = &(*irq);
    mask = D_80085A10;
    *D_80085A14 = 0;
    *mask = *ptr;
    *D_80085A18 = (*D_80085A18) & 0x77777777;
    func_8007275C();
    (*p).active = 0;
    return p;
}
#endif

#if N2O_FUNCTION == 0x80072610
// 0x80072610
extern Unk089 D_80084984[];
extern u8 func_80085990[];
Unk089 *func_80072610(void) {
    u8 *f382;
    Unk089 *s = D_80084984;
    u16 **ptr;
    u16 *ptr2;
    Unk089 *ptr3;
    u16 *ptr4;
    s32 **ptr5;
    u8 *ptr6;
    u16 f02;
    u16 *a;
    u8 *ptr7;
    f02 = D_80084984->f0;
    ptr7 = func_80085990;
    if (0 != f02) {

        /* FAKE: empty do{}while(0) kept: removing it changes the compiled code */
        do {
        } while (0);

        return 0;
    }
    a = ptr7 + 0x84;

    f382 = D_80084984->f38;
    ptr = (u16 **)a;
    func_8007276C(f382);
    ptr2 = *ptr;

    ptr4 = ptr2;
    a = ptr4;
    ptr3 = D_80084984;
    ptr6 = func_80085990;
    do {
        ptr5 = (s32 **)(0x88 + ptr6);
        s->f0 = 1;
        *a = (ptr3 = ptr3)->f32;
        *(*ptr5) = D_80084984->f34;
    } while ((unsigned short)0);
    func_80071D4C(a);
    return D_80084984;
}
#endif

#if N2O_FUNCTION == 0x80072688
// 0x80072688
/* identical to func_80027CE4 (matched), with its names changed by decomp.wtf */
void func_80072688(s32 *arg0, s32 arg1) {
    s32 *val1;
    s32 val2;

    val1 = arg0;
    val2 = arg1 - 1;
    if (arg1 != 0) {
        do {
            *val1 = 0;
            val2 -= 1;
            val1 += 1; // Changed from +=4 to +=1 to increment by word size
        } while (val2 != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x80072734
// 0x80072734
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
s32 func_80072734(void) { bios_entry=(void *)0xA0; bios_selector=0x72; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8007277C
// 0x8007277C
extern void func_8007286C(void *, s32);
extern void func_8007201C(s32, void *);
extern void func_800727D4(void);
extern void func_80072840(s32, u32);
u32 D_80085A2C[8];
extern s32 D_80085A4C;
extern s32 *D_80085A50;

void *func_8007277C(void) {
    *D_80085A50 = 0x107;
    D_80085A4C = 0;
    func_8007286C(D_80085A2C, 8);
    func_8007201C(0, func_800727D4);
    return func_80072840;
}
#endif

#if N2O_FUNCTION == 0x800727D4
// 0x800727D4
extern void (*D_80085A2C[8])(void);
extern s32 D_80085A4C;

void func_800727D4(void) {
    void (**p)(void);
    s32 i = 0;
    p = D_80085A2C;
    D_80085A4C += 1;
    do {
        if (*p != 0) {
            (*p)();
        }
        i++;
        p++;
    } while (i < 8);
}
#endif

#if N2O_FUNCTION == 0x80072840
// 0x80072840
u32 D_80085A2C[8];
void func_80072840(s32 arg0, u32 arg1) {
    if (arg1 != D_80085A2C[arg0]) {
        D_80085A2C[arg0] = arg1;
    }
}
#endif

#if N2O_FUNCTION == 0x8007286C
// 0x8007286C
/* identical to func_80027CE4 (matched), with its names changed by decomp.wtf */
void func_8007286C(s32 *arg0, s32 arg1) {
    s32 *val1;
    s32 val2;

    val1 = arg0;
    val2 = arg1 - 1;
    if (arg1 != 0) {
        do {
            *val1 = 0;
            val2 -= 1;
            val1 += 1; // Changed from +=4 to +=1 to increment by word size
        } while (val2 != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x8007289C
// 0x8007289C
#undef func_8007289C
extern void func_80072B14(s32 *, s32);
extern void func_8007201C(s32, void *);
extern void func_800728E8(void);
extern void func_80072A68(void);
void *func_8007289C(void) {
func_80072B14(D_80085A60,8);
*D_80085A5C=0;
func_8007201C(3,func_800728E8);
return func_80072A68;
}
#endif

#if N2O_FUNCTION == 0x800728E8
// 0x800728E8
extern s32 D_80085A80;
extern char D_8008DD64[], D_8008DD80[];
void func_80056C8C();
void func_800728E8(void) {
u32 one, mask; u32 flags; s32 i; void (**p)(void); void (**base)(void); void (*fn)(void);
flags = (*(vu32 *)D_80085A5C >>24)&127;
if(flags) {
one=1; mask=0xFFFFFF;
base=(void (**)(void))D_80085A60;
do {
i=0;
if (!flags) goto reread;
p=base;
for(;flags && i<7;i++) {
if(flags&1) {
*(vu32 *)D_80085A5C &= (one<<(i+24))|mask;
fn=*p; if(fn) fn();
}
p++; flags>>=1;
}
reread:
flags=(*(vu32 *)D_80085A5C>>24)&127;
}while(flags);
}
if((*(vu32 *)D_80085A5C&0xFF000000)==0x80000000 || (*(vu32 *)D_80085A5C&0x8000)) {
func_80056C8C(D_8008DD64,*(vu32 *)D_80085A5C);
for(i=0;i<7;i++) func_80056C8C(D_8008DD80,i,*(s32 *)(i*16+D_80085A80));
}
}
#endif

#if N2O_FUNCTION == 0x80072B14
// 0x80072B14
/* identical to func_80027CE4 (matched), with its names changed by decomp.wtf */
void func_80072B14(s32 *arg0, s32 arg1) {
    s32 *val1;
    s32 val2;

    val1 = arg0;
    val2 = arg1 - 1;
    if (arg1 != 0) {
        do {
            *val1 = 0;
            val2 -= 1;
            val1 += 1; // Changed from +=4 to +=1 to increment by word size
        } while (val2 != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x80072B3C
// 0x80072B3C

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_80085A8C;

s32 func_80072B3C(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_80085A8C;
    D_80085A8C = arg0;
    return temp_v0;
}
#endif

#if N2O_FUNCTION == 0x80072B50
// 0x80072B50

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_80085A8C;

s32 func_80072B50(void) {
    return D_80085A8C;
}
#endif

#if N2O_FUNCTION == 0x80072CE0
// 0x80072CE0
extern u8 func_80085AA0[];
extern char D_8008DDFC[];
u8 gpu_set_debug_level(u8 x) {
    u8 *ptr;
    void (**ret)(void *, u8, u8, u8);
    int val;
    char *ptr2;
    u8 *p = ((u8 *)func_80085AA0) + 0x4E;
    void (*val2)(void *, u8, u8, u8);
    u8 val3;
    u8 val4;
    int val5;
    vu8 *ptr3;
    u8 *ptr4;
    u8 *ptr5;
    u8 *ptr6;
    void (**val6)(void *, u8, u8, u8);
    int val7;
    int val8;
    u8 *ptr7;
    void (**val9)(void *, u8, u8, u8);
    void (**val10)(void *, u8, u8, u8);
    u8 old = p[0];
    val4 = val3;

    if (func_80085AA0 || val4) {
        ptr6 = (vu8 *)(((u8 *)func_80085AA0) + 0x4E);
        ptr3 = ptr6;
        val3 = x;
        val7 = 0x48;
        *ptr3 = val3;
    } else {
        ptr3 = ptr6;
        val3 = x;
        *ptr3 = val3;
    }
    if (val3 != 0) {
        val8 = 2;
        val5 = -val8;
        ptr4 = p;
        ptr7 = ptr4;
        ptr6 = ptr7;
        ret = (void (**)(void *, u8, u8, u8))(((u8 *)func_80085AA0) + val7);
        val9 = ret;
        val10 = val9;
        ptr2 = D_8008DDFC;
        ptr5 = (u8 *)func_80085AA0;
        val3 = ptr6[val5];
        val = 0x4E;
        val6 = val10;
        val2 = *val6;
        ptr = ptr5;
        ptr = ptr + val;
        val2((void *)ptr2, ptr[0], val3, (((u8 *)func_80085AA0) + 0x4E)[1]);
    }
    return old;
}
#endif

#if N2O_FUNCTION == 0x80072D3C
// 0x80072D3C
extern Unk068 *D_80085AE4;
extern void (*D_80085AE8)(char *, ...);
extern u8 D_80085AED[];
extern char D_8008DE28[];
extern void func_8007204C();
s32 func_80072D3C(int arg0) {
    u8 *ptr;
    int val;
    u8 *p = D_80085AED;
    s32 val2;
    unsigned char val3;
    int val4;
    int val5;
    u8 old;
    u8 lvl;
    int val6;
    void (*fn342)(s32);
    val4 = p[0];
    val3 = val4;
    val2 = arg0;
    old = val3;
    val = val2;
    val4 = val;
    p = (u8 *)(((s32)p) + val4);
    p = (u8 *)(((s32)p) - val4);
    val2 = (s32)p;
    arg0 += val2;
    arg0 = arg0 - val2;
    if (2 <= p[1]) {
        if (lvl || val) {
            lvl = p[1];
            D_80085AE8(D_8008DE28, arg0);
        } else if (val2) {

            D_80085AE8(D_8008DE28, arg0);

        } else {
            D_80085AE8(D_8008DE28, arg0);
        }
        /* FAKE: if (1) wrapper kept: removing it changes the compiled code */
    }
    ptr = p;
    lvl = ptr[0];
    val4 = arg0;
    val4 = val4 != lvl;
    val5 = val4;
    val6 = val5;
    if (val6) {
        fn342 = D_80085AE4->fn34;
        fn342(1);
        val3 = 2;
        p[0] = arg0;
        func_8007204C(val3, 0);
    }
    return old;
}
#endif

#if N2O_FUNCTION == 0x80072DE0
// 0x80072DE0
extern u8 D_80085AEE[];
s32 func_80072DE0(void)
{
    return D_80085AEE[0];
}
#endif

#if N2O_FUNCTION == 0x80072DF0
// 0x80072DF0
extern volatile u8 D_80085AEE[];
extern u8 func_80085AA0[];
s32 func_80072DF0(s32 func) {
    s32 *ptr;
    int old;
    void (**val)(void *, ...);
    s32 val2;
    int val3;

    ptr = D_80085AEE;
    if ((D_80085AEE[0] >= 2)) {
        val3 = 0x48;
        (*((void (**)(void *, ...))(val3 + func_80085AA0)))(&D_8008DE3C, func);
    }
    old = *((s32 *)(0xA + D_80085AEE));
    ptr = (ptr = (s32 *)(0xA + D_80085AEE));
    *ptr = func;

    return old;
}
#endif

#if N2O_FUNCTION == 0x80072E50
// 0x80072E50
extern u8 D_80085AEE[];
extern u8 D_8008DE58[];
extern void (*D_80085AE8)(void *, s32);
extern s32 **D_80085AE4;
extern void func_80075A8C(void *, s32, s32);
void func_80072E50(s32 a) {
    u8 *p = D_80085AEE;
    if (p[0] >= 2U) {
        D_80085AE8(D_8008DE58, a);
    }
    if (a == 0) {
        func_80075A8C(p + 0x6A, -1, 0x14);
    }
    ((void (*)(s32))((s32 *)D_80085AE4)[4])(a != 0 ? 0x3000000 : 0x3000001);
}
#endif

#if N2O_FUNCTION == 0x80072EE8
// 0x80072EE8

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern u8 D_80085AEE;
extern s32 D_8008DE6C;
extern s32 func_80085AA0;

void func_80072EE8(s32 arg0) {
    if ((u8)D_80085AEE >= 2U) {
        M2C_FIELD(&func_80085AA0, s32(**)(s32 *, s32), 0x48)(&D_8008DE6C, arg0);
    }
    M2C_FIELD(M2C_FIELD(&func_80085AA0, void **, 0x44), s32(**)(s32), 0x3C)(arg0);
}
#endif

#if N2O_FUNCTION == 0x80072F50
// 0x80072F50
/* libmatch: identical to slus-01320-fe/DebugPrintRect (matched), names swapped */
typedef union {
    u8 level;
    s16 bounds[3];
} DebugState;
extern DebugState D_80085AEE;
extern s32 (*D_80085AE8)();
extern char D_8008DE80[];
extern char D_8008DEA0[];
extern char D_8008DE8C[];
void func_80072F50(char *name, s16 *r) {
    DebugState *ptr;
    DebugState *ptr2;
    int val;
    s16 *ptr3;
    DebugState *ptr4;
    s16 *ptr5;
    char *ptr6;
    int val2;
    s16 val3;
    int level2;
    char *fmt;
    s16 val4;
    DebugState *ptr7;
    ptr3 = r;
    ptr2 = &D_80085AEE;
    ptr4 = &D_80085AEE;
    if (ptr2) {
        /* FAKE: empty do{}while(0) kept: removing it changes the compiled code */
        do {
        } while (0);
    } else {
        ptr2 = (ptr7 = ptr4);
    }
    level2 = ptr2->level;
    switch (level2) {
    case 1:
        ptr = ptr2;
        val4 = ptr3[2];
        if ((((((((ptr3[2] > ptr2->bounds[1]) || ((ptr3[2] + ptr3[0]) > ptr->bounds[1])) ||
                 (ptr3[1] > ptr->bounds[2])) ||
                ((ptr3[level2] + ptr3[3]) > ptr->bounds[2])) ||
               (val4 <= 0)) ||
              ((level2 = ptr3[0]) < 0)) ||
             (ptr3[1] < 0)) ||
            (r[3] <= 0)) {
            fmt = D_8008DE80;
        } else {
            level2 = 1;
            return;
        }
        break;

    case 2:
        fmt = D_8008DEA0;
        break;

    default:
        return;
    }

    ptr6 = name;
    ptr5 = r;
    D_80085AE8(fmt, ptr6);
    val3 = ptr5[1];
    val2 = 0;
    val = 2;
    {
        int x = r[val2];
        int y = val3;
        int w = r[val];
        int h = r[3];
        if (r) {
            D_80085AE8(D_8008DE8C, x, y, w, h);
        } else {
            D_80085AE8(D_8008DE8C, x, y, w, h);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8007306C
// 0x8007306C
extern int D_8008DEA4;
struct Unk256 { int pad0; int pad4; int (*fn)(int, int, int, int); int arg; };
extern struct Unk256 *D_80085AE4;

void func_8007306C(s32 a, u8 b, u8 c, u8 d) {
    func_80072F50(&D_8008DEA4, a);
    D_80085AE4->fn(D_80085AE4->arg, a, 8, (d << 16) | (c << 8) | b);
}
#endif

#if N2O_FUNCTION == 0x800730FC
// 0x800730FC
extern s32 D_8008DEB0;
extern char D_80081D80[];
extern s32 func_80072F50(void *, s32);

void func_800730FC(s32 a, u8 b, u8 c, u8 d) {
    Unk073 *o;
    s32 w, t;
    func_80072F50(&D_8008DEB0, a);
    t = d << 16;
    w = 0x80000000 | (c << 8);
    o = *(Unk073 **)(D_80081D80 + 0x3D64);
    o->fn(o->a0C, a, 8, (t | w) | b);
}
#endif

#if N2O_FUNCTION == 0x80073194
// 0x80073194
typedef struct { s32 pad0; s32 pad4; void (*fn)(); s32 pad[3]; s32 h18; s32 h1C; s32 h20; } Unk256;
extern Unk256 *D_80085AE4;
extern void (*D_80085AE8)();
extern u8 D_80085AEE;
extern char D_8008DEBC[], D_8008DEC8[], D_8008DED4[], D_8008DEE0[];
extern s32 D_80085B84[];
extern s32 D_80085B8C[];
extern s32 D_80085B98[];
extern s32 D_80085BAC[];
extern void func_80072F50();
typedef struct { s32 w; s16 a; s16 b; } Unk219;

void func_80073194(s32 a, s32 b) {
    func_80072F50(D_8008DEBC, a);
    D_80085AE4->fn(D_80085AE4->h20, a, 8, b);
}

void func_800731F4(s32 a, s32 b) {
    func_80072F50(D_8008DEC8, a);
    D_80085AE4->fn(D_80085AE4->h1C, a, 8, b);
}

void func_80073254(Unk219 *p, u16 x, s32 y) {
    func_80072F50(D_8008DED4, p);
    if (p->a != 0) {
        if (p->b == 0) return;
        D_80085B8C[1] = (y << 16) | x;
        D_80085B8C[0] = p->w;
        D_80085B8C[2] = *(s32 *)&p->a;
        D_80085AE4->fn(D_80085AE4->h18, D_80085B84, 0x14, 0);
    }
}

void func_80073310(u32 *p, s32 n) {
    if (D_80085AEE >= 2) {
        D_80085AE8(D_8008DEE0, p, n);
    }
    n--;
    while (n != 0) {
        n--;
        ((u8 *)p)[3] = 0;
        *p = (*p & 0xFF000000) | ((u32)(p + 1) & 0xFFFFFF);
        p++;
    }
    D_80085BAC[0] = ((u32)D_80085B98 & 0xFFFFFF) | 0x4000000;
    *p = (u32)D_80085BAC & 0xFFFFFF;
}
#endif

#if N2O_FUNCTION == 0x800731F4
// 0x800731F4
extern s32 D_8008DEC8;
extern s32 func_80072F50(void *, void *);

void func_800731F4(s32 a, s32 b) {
    Unk074 *o;
    func_80072F50(&D_8008DEC8, (void *)a);
    o = *(Unk074 **)(0x80081D80 + 0x3D64);
    o->fn(o->a1C, (void *)a, 8, b);
}
#endif

#if N2O_FUNCTION == 0x800733D4
// 0x800733D4
extern u8 D_80085AEE;
extern u32 D_80085B98[];
extern u32 D_80085BAC[];
extern u8 D_8008DEF8[];
extern u8 func_80085AA0[];
u32 *func_800733D4(u32 *a, s32 b) {
    u8 **ptr;
    if (D_80085AEE >= 2) {
        (*((void (**)(void *, u32 *, s32))(func_80085AA0 + 0x48)))(D_8008DEF8, a, b);
    }
    if (D_80085AEE) {
        ptr = &(*((u8 **)(func_80085AA0 + 0x44)));
        (*((void (**)(u32 *, s32))((*ptr) + 0x2C)))(a, b);
        D_80085BAC[0] = (((u32)D_80085B98) & 0xFFFFFF) | 0x04000000;
        *a = ((u32)D_80085BAC) & 0xFFFFFF;
        return a;
    } else {
        ptr = &(*((u8 **)(func_80085AA0 + 0x44)));
        (*((void (**)(u32 *, s32))((*ptr) + 0x2C)))(a, b);
        D_80085BAC[0] = (((u32)D_80085B98) & 0xFFFFFF) | 0x04000000;
        *a = ((u32)D_80085BAC) & 0xFFFFFF;
        return a;
    }
}
#endif

#if N2O_FUNCTION == 0x80073480
// 0x80073480
typedef struct { s32 p[5]; void (*f14)(void *, s32); s32 q[9]; void (*f3C)(s32); } Unk260;
extern Unk260 *D_80085AE4;
void func_80073480(u8 *a) {
    s32 s = a[3];
    D_80085AE4->f3C(0);
    D_80085AE4->f14(a + 4, s);
}
#endif

#if N2O_FUNCTION == 0x800734DC
// 0x800734DC

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern u8 D_80085AEE;
extern s32 D_8008DF10;
extern s32 func_80085AA0;

void DrawOTag(s32 arg0) {
    if ((u8)D_80085AEE >= 2U) {
        M2C_FIELD(&func_80085AA0, s32(**)(s32 *, s32), 0x48)(&D_8008DF10, arg0);
    }
    M2C_FIELD(M2C_FIELD(&func_80085AA0, void **, 0x44), s32(**)(s32, s32, s32, s32), 8)
    (M2C_FIELD(M2C_FIELD(&func_80085AA0, void **, 0x44), s32 *, 0x18), arg0, 0, 0);
}
#endif

#if N2O_FUNCTION == 0x8007354C
// 0x8007354C
extern u8 D_80085AEE[];
extern u8 D_8008DF24[];
extern void func_80073F44(void *, void *);
extern void func_80075ABC(void *, void *, s32);

void *func_8007354C(u32 *arg1) {
    u8 *p = &D_80085AEE[0];
    void *s0;
    if (*p >= 2) {
        (*(void (**)(void *, u32 *))&D_80085AEE[(-0x80085AEE) + 0x80085AE8])(D_8008DF24, arg1);
    }
    s0 = arg1 + 7;
    func_80073F44(s0, arg1);
    arg1[7] |= 0xFFFFFF;
    {
        Unk078 *q = *(Unk078 **)&D_80085AEE[(-0x80085AEE) + 0x80085AE4];
        q->fn(q->arg, s0, 0x40, 0);
    }
    func_80075ABC(p + 0xE, arg1, 0x5C);
    return arg1;
}
#endif

#if N2O_FUNCTION == 0x8007360C
// 0x8007360C
extern u8 D_80081D80[];
extern u8 D_8008DF24[];
s32 func_80073F44(void *, void *);
s32 func_80075ABC(void *, void *, s32);

void func_8007360C(u32 arg0, u32 *arg1) {
    u8 *p = &((Unk169 *)D_80081D80)->unk3D6E;
    void *s0;
    if (*p >= 2) {
        (*(void (**)(void *, u32, u32 *))&((Unk169 *)D_80081D80)->putDrawEnvFn)(&D_8008DF24[0x18], arg0, arg1);
    }
    s0 = arg1 + 7;
    func_80073F44(s0, arg1);
    arg1[7] = (arg1[7] & 0xFF000000) | (arg0 & 0xFFFFFF);
    {
        Unk078 *q = *(Unk078 **)&D_80081D80[0x3D64];
        q->fn(q->arg, s0, 0x40, 0);
    }
    func_80075ABC(p + 0xE, arg1, 0x5C);
}
#endif

#if N2O_FUNCTION == 0x800736E4
// 0x800736E4
s32 func_80056C8C(a, b, c, d)
s32 a, b, c, d;
{
    return 0;
}

extern s32 D_80085AFC;
extern void func_80075ABC();

s32 func_800736E4(s32 a) {
    func_80075ABC(a, &D_80085AFC, 0x5C);
    return a;
}
#endif

#if N2O_FUNCTION == 0x80073B4C
// 0x80073B4C
extern void func_80075ABC();
extern s32 D_80085B58;

s32 func_80073B4C(s32 arg0) {
    func_80075ABC(arg0, &D_80085B58, 0x14);
    return arg0;
}
#endif

#if N2O_FUNCTION == 0x80073B80
// 0x80073B80
typedef struct {
    char pad[0x38];
    u32 (*fn)(void);
} Unk250;

extern Unk250 *D_80085AE4;

u32 func_80073B80(void) {
    return D_80085AE4->fn() >> 31;
}
#endif

#if N2O_FUNCTION == 0x80073BB0
// 0x80073BB0
s32 func_80074320(s32 arg0);                        /* extern */

void func_80073BB0(Unk173 *arg0, s32 arg1) {
    arg0->unk3 = 2;
    arg0->unk4 = func_80074320(arg1);
    arg0->unk8 = 0;
}
#endif

#if N2O_FUNCTION == 0x80073BE8
// 0x80073BE8
s32 func_800741D4(s16, s16);
s32 func_8007426C(s16, s16);
s32 func_80074304(s16, s16);
s32 build_gpu_draw_mode_command(s32, s32, u16);
s32 func_80074320(void *);

void func_80073BE8(u8 *p, u16 *r) {
    p[3] = 2;
    ((Unk174 *)p)->unk4 = func_800741D4(r[0], r[1]);
    ((Unk174 *)p)->unk8 = func_8007426C(r[0] + r[2] - 1, r[1] + r[3] - 1);
}

void func_80073C68(u8 *p, s16 *r) {
    p[3] = 2;
    ((Unk175 *)p)->unk4 = func_80074304(r[0], r[1]);
    ((Unk175 *)p)->unk8 = 0;
}

void func_80073CA8(u8 *p, s32 a, s32 b) {
    u32 v;
    p[3] = 2;
    v = 0xE6000000;
    if (a) {
        v = 0xE6000002;
    }
    ((Unk176 *)p)->unk4 = v | (b != 0);
    ((Unk176 *)p)->unk8 = 0;
}

void func_80073CD0(u8 *p, s32 a) {
    p[3] = 2;
    if (a) {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000001;
    } else {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000000;
    }
    ((Unk177 *)p)->unk8 = 0;
}

void func_80073CF8(u8 *p, s32 a, s32 b, u16 c, void *d) {
    p[3] = 2;
    ((Unk178 *)p)->unk4 = build_gpu_draw_mode_command(a, b, c);
    ((Unk178 *)p)->unk8 = func_80074320(d);
}
#endif

#if N2O_FUNCTION == 0x80073C68
// 0x80073C68
s32 func_800741D4(s16, s16);
s32 func_8007426C(s16, s16);
s32 func_80074304(s16, s16);
s32 build_gpu_draw_mode_command(s32, s32, u16);
s32 func_80074320(void *);

void func_80073BE8(u8 *p, u16 *r) {
    p[3] = 2;
    ((Unk174 *)p)->unk4 = func_800741D4(r[0], r[1]);
    ((Unk174 *)p)->unk8 = func_8007426C(r[0] + r[2] - 1, r[1] + r[3] - 1);
}

void func_80073C68(u8 *p, s16 *r) {
    p[3] = 2;
    ((Unk175 *)p)->unk4 = func_80074304(r[0], r[1]);
    ((Unk175 *)p)->unk8 = 0;
}

void func_80073CA8(u8 *p, s32 a, s32 b) {
    u32 v;
    p[3] = 2;
    v = 0xE6000000;
    if (a) {
        v = 0xE6000002;
    }
    ((Unk176 *)p)->unk4 = v | (b != 0);
    ((Unk176 *)p)->unk8 = 0;
}

void func_80073CD0(u8 *p, s32 a) {
    p[3] = 2;
    if (a) {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000001;
    } else {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000000;
    }
    ((Unk177 *)p)->unk8 = 0;
}

void func_80073CF8(u8 *p, s32 a, s32 b, u16 c, void *d) {
    p[3] = 2;
    ((Unk178 *)p)->unk4 = build_gpu_draw_mode_command(a, b, c);
    ((Unk178 *)p)->unk8 = func_80074320(d);
}
#endif

#if N2O_FUNCTION == 0x80073CA8
// 0x80073CA8
s32 func_800741D4(s16, s16);
s32 func_8007426C(s16, s16);
s32 func_80074304(s16, s16);
s32 build_gpu_draw_mode_command(s32, s32, u16);
s32 func_80074320(void *);

void func_80073BE8(u8 *p, u16 *r) {
    p[3] = 2;
    ((Unk174 *)p)->unk4 = func_800741D4(r[0], r[1]);
    ((Unk174 *)p)->unk8 = func_8007426C(r[0] + r[2] - 1, r[1] + r[3] - 1);
}

void func_80073C68(u8 *p, s16 *r) {
    p[3] = 2;
    ((Unk175 *)p)->unk4 = func_80074304(r[0], r[1]);
    ((Unk175 *)p)->unk8 = 0;
}

void func_80073CA8(u8 *p, s32 a, s32 b) {
    u32 v;
    p[3] = 2;
    v = 0xE6000000;
    if (a) {
        v = 0xE6000002;
    }
    ((Unk176 *)p)->unk4 = v | (b != 0);
    ((Unk176 *)p)->unk8 = 0;
}

void func_80073CD0(u8 *p, s32 a) {
    p[3] = 2;
    if (a) {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000001;
    } else {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000000;
    }
    ((Unk177 *)p)->unk8 = 0;
}

void func_80073CF8(u8 *p, s32 a, s32 b, u16 c, void *d) {
    p[3] = 2;
    ((Unk178 *)p)->unk4 = build_gpu_draw_mode_command(a, b, c);
    ((Unk178 *)p)->unk8 = func_80074320(d);
}
#endif

#if N2O_FUNCTION == 0x80073CD0
// 0x80073CD0
s32 func_800741D4(s16, s16);
s32 func_8007426C(s16, s16);
s32 func_80074304(s16, s16);
s32 build_gpu_draw_mode_command(s32, s32, u16);
s32 func_80074320(void *);

void func_80073BE8(u8 *p, u16 *r) {
    p[3] = 2;
    ((Unk174 *)p)->unk4 = func_800741D4(r[0], r[1]);
    ((Unk174 *)p)->unk8 = func_8007426C(r[0] + r[2] - 1, r[1] + r[3] - 1);
}

void func_80073C68(u8 *p, s16 *r) {
    p[3] = 2;
    ((Unk175 *)p)->unk4 = func_80074304(r[0], r[1]);
    ((Unk175 *)p)->unk8 = 0;
}

void func_80073CA8(u8 *p, s32 a, s32 b) {
    u32 v;
    p[3] = 2;
    v = 0xE6000000;
    if (a) {
        v = 0xE6000002;
    }
    ((Unk176 *)p)->unk4 = v | (b != 0);
    ((Unk176 *)p)->unk8 = 0;
}

void func_80073CD0(u8 *p, s32 a) {
    p[3] = 2;
    if (a) {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000001;
    } else {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000000;
    }
    ((Unk177 *)p)->unk8 = 0;
}

void func_80073CF8(u8 *p, s32 a, s32 b, u16 c, void *d) {
    p[3] = 2;
    ((Unk178 *)p)->unk4 = build_gpu_draw_mode_command(a, b, c);
    ((Unk178 *)p)->unk8 = func_80074320(d);
}
#endif

#if N2O_FUNCTION == 0x80073CF8
// 0x80073CF8
s32 func_800741D4(s16, s16);
s32 func_8007426C(s16, s16);
s32 func_80074304(s16, s16);
s32 build_gpu_draw_mode_command(s32, s32, u16);
s32 func_80074320(void *);

void func_80073BE8(u8 *p, u16 *r) {
    p[3] = 2;
    ((Unk174 *)p)->unk4 = func_800741D4(r[0], r[1]);
    ((Unk174 *)p)->unk8 = func_8007426C(r[0] + r[2] - 1, r[1] + r[3] - 1);
}

void func_80073C68(u8 *p, s16 *r) {
    p[3] = 2;
    ((Unk175 *)p)->unk4 = func_80074304(r[0], r[1]);
    ((Unk175 *)p)->unk8 = 0;
}

void func_80073CA8(u8 *p, s32 a, s32 b) {
    u32 v;
    p[3] = 2;
    v = 0xE6000000;
    if (a) {
        v = 0xE6000002;
    }
    ((Unk176 *)p)->unk4 = v | (b != 0);
    ((Unk176 *)p)->unk8 = 0;
}

void func_80073CD0(u8 *p, s32 a) {
    p[3] = 2;
    if (a) {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000001;
    } else {
        ((Unk177 *)p)->gp0MaskSettingCmd = 0xE6000000;
    }
    ((Unk177 *)p)->unk8 = 0;
}

void func_80073CF8(u8 *p, s32 a, s32 b, u16 c, void *d) {
    p[3] = 2;
    ((Unk178 *)p)->unk4 = build_gpu_draw_mode_command(a, b, c);
    ((Unk178 *)p)->unk8 = func_80074320(d);
}
#endif

#if N2O_FUNCTION == 0x80073D4C
// 0x80073D4C
/* cc-variant: cc281 */
s32 build_gpu_draw_mode_command(u8,u8,u16);
s32 func_800741D4(s16,s16);
s32 func_8007426C(s16,s16);
s32 func_80074304(s16,s16);
s32 func_80074320(void *);
extern s16 D_80085AF0,D_80085AF2;
void func_80073D4C(u8 *out,u8 *input) {
struct {s16 x,y,w,h;} rect; s32 n; u8 *p,*r;
r=input;p=out;
*(s32*)(p+4)=func_800741D4(*(s16*)r,*(s16*)(r+2));
*(s32*)(p+8)=func_8007426C(*(u16*)(r+4)+*(u16*)r-1,*(u16*)(r+2)+*(u16*)(r+6)-1);
*(s32*)(p+12)=func_80074304(*(s16*)(r+8),*(s16*)(r+10));
*(s32*)(p+16)=build_gpu_draw_mode_command(r[23],r[22],*(u16*)(r+20));
*(s32*)(p+20)=func_80074320(r+12);
*(u32*)(p+24)=0xE6000000;
n=7;
if(r[24]){
rect.x=*(u16*)r;rect.y=*(u16*)(r+2);rect.w=*(u16*)(r+4);rect.h=*(u16*)(r+6);
rect.w=rect.w<0?0:rect.w>D_80085AF0-1?*(u16*)&D_80085AF0-1:(u16)rect.w;
rect.h=rect.h<0?0:rect.h>D_80085AF2-1?*(u16*)&D_80085AF2-1:(u16)rect.h;
rect.x-=*(u16*)(r+8);rect.y-=*(u16*)(r+10);
((u32*)p)[n++]=0x60000000|(r[27]<<16)|(r[26]<<8)|r[25];
((u32*)p)[n++]=*(u32*)&rect.x;((u32*)p)[n++]=*(u32*)&rect.w;
}p[3]=n-1;
}
#endif

#if N2O_FUNCTION == 0x80073F44
// 0x80073F44
/* cc-variant: cc281 */
s32 build_gpu_draw_mode_command(u8,u8,u16);
s32 func_800741D4(s16,s16);
s32 func_8007426C(s16,s16);
s32 func_80074304(s16,s16);
s32 func_80074320(void *);
extern s16 D_80085AF0,D_80085AF2;
void func_80073F44(u8 *out,u8 *input) {
struct {s16 x,y,w,h;} rect; s32 n; u8 *p,*r;
r=input;p=out;
*(s32*)(p+4)=func_800741D4(*(s16*)r,*(s16*)(r+2));
*(s32*)(p+8)=func_8007426C(*(u16*)(r+4)+*(u16*)r-1,*(u16*)(r+2)+*(u16*)(r+6)-1);
*(s32*)(p+12)=func_80074304(*(s16*)(r+8),*(s16*)(r+10));
*(s32*)(p+16)=build_gpu_draw_mode_command(r[23],r[22],*(u16*)(r+20));
*(s32*)(p+20)=func_80074320(r+12);
*(u32*)(p+24)=0xE6000000;
n=7;
if(r[24]){
rect.x=*(u16*)r;rect.y=*(u16*)(r+2);rect.w=*(u16*)(r+4);rect.h=*(u16*)(r+6);
rect.w=rect.w<0?0:rect.w>D_80085AF0-1?*(u16*)&D_80085AF0-1:(u16)rect.w;
rect.h=rect.h<0?0:rect.h>D_80085AF2-1?*(u16*)&D_80085AF2-1:(u16)rect.h;
if((rect.x&0x3F)||(rect.w&0x3F)){
rect.x-=*(u16*)(r+8);rect.y-=*(u16*)(r+10);
((u32*)p)[n++]=0x60000000|(r[27]<<16)|(r[26]<<8)|r[25];
((u32*)p)[n++]=*(u32*)&rect.x;((u32*)p)[n++]=*(u32*)&rect.w;
}else{
((u32*)p)[n++]=0x02000000|(r[27]<<16)|(r[26]<<8)|r[25];
((u32*)p)[n++]=*(u32*)&rect.x;((u32*)p)[n++]=*(u32*)&rect.w;
}
}p[3]=n-1;
}
#endif

#if N2O_FUNCTION == 0x800741B4
// 0x800741B4
u32 build_gpu_draw_mode_command(s32 dfe, s32 dtd, s32 tpage)
{
    return (0xe1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9ff));
}
#endif

#if N2O_FUNCTION == 0x800741D4
// 0x800741D4
extern s16 D_80085AF0, D_80085AF2;
extern u16 width_u __asm__("D_80085AF0");
extern u16 height_u __asm__("D_80085AF2");
u32 func_800741D4(s32 x,s32 y) {
 register s32 a __asm__("$2");
 register s32 b __asm__("$6");
 register s32 test __asm__("$2");
 test=x<<16; b=test>>16;
 a=0;
 if (b >= 0) {
 test=b > D_80085AF0-1;
 b=width_u;
 if (test) a=b-1;
 else a=x;
 }
 x=a;
 test=y<<16; b=test>>16;
 if (b >= 0) {
 test=b > D_80085AF2-1;
 b=height_u;
 if(test) y=b-1;
 } else y=0;
 { register u32 c __asm__("$3"); c=y&1023; c=c<<10; a=x&1023; x=0xE3000000; a=a|x; return c|a; }
}
#endif

#if N2O_FUNCTION == 0x8007426C
// 0x8007426C
/* libmatch: identical to slus-01320/gpu_encode_draw_area_bottom_right (matched), names swapped */
/* libmatch: identical to slus-00637/gpu_encode_draw_area_top_left (matched), names swapped */
extern s16 D_80085AF0, D_80085AF2;
extern u16 width_u __asm__("D_80085AF0");
extern u16 height_u __asm__("D_80085AF2");
u32 func_8007426C(s32 x,s32 y) {
 register s32 a __asm__("$2");
 register s32 b __asm__("$6");
 register s32 test __asm__("$2");
 test=x<<16; b=test>>16;
 a=0;
 if (b >= 0) {
 test=b > D_80085AF0-1;
 b=width_u;
 if (test) a=b-1;
 else a=x;
 }
 x=a;
 test=y<<16; b=test>>16;
 if (b >= 0) {
 test=b > D_80085AF2-1;
 b=height_u;
 if(test) y=b-1;
 } else y=0;
 { register u32 c __asm__("$3"); c=y&1023; c=c<<10; a=x&1023; x=0xE4000000; a=a|x; return c|a; }
}
#endif

#if N2O_FUNCTION == 0x80074304
// 0x80074304
/* identical to func_800256D4 (matched), with its names changed by decomp.wtf */
s32 func_80074304(s32 arg0, s32 arg1) {
    s32 tmp1;
    s32 tmp2;
    arg1 &= 0x7FF;
    arg1 <<= 11;
    arg0 &= 0x7FF;
    tmp2 = arg0 | 0xE5000000;
    tmp1 = arg1;
    return tmp1 | tmp2;
}
#endif

#if N2O_FUNCTION == 0x80074320
// 0x80074320

u32 func_80074320(Unk084 *arg0) {
    s32 sp[4];

    if (arg0 != NULL) {
        sp[0] = arg0->w >> 3;
        sp[2] = (-arg0->x & 0xFF) >> 3;
        sp[1] = arg0->h >> 3;
        sp[3] = (-arg0->y & 0xFF) >> 3;
        return 0xE2000000 | (sp[1] << 15) | (sp[0] << 10) | (sp[3] << 5) | sp[2];
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x800743A0
// 0x800743A0
extern s32 *D_80085BC4;

s32 func_800743A0(void) {
    return *D_80085BC4;
}
#endif

#if N2O_FUNCTION == 0x800743B8
// 0x800743B8
extern void func_80075434(void);
extern s32 func_80075468(void);
extern s32 **D_80085BD4;
extern s32 *D_80085BD8;
extern s32 *D_80085BDC;
extern s32 *D_80085BE0;

s32 func_800743B8(s32 *arg0, s32 arg1) {
    *D_80085BE0 |= 0x08000000;
    *D_80085BDC = 0;
    *D_80085BD4 = arg0 + (arg1 - 1);
    *D_80085BD8 = arg1;
    *D_80085BDC = 0x11000002;
    func_80075434();
    while (*D_80085BDC & 0x01000000) {
        if (func_80075468() != 0) {
            return -1;
        }
    }
    return arg1;
}
#endif

#if N2O_FUNCTION == 0x800746C8
// 0x800746C8
extern s16 D_80085AF0, D_80085AF2;
extern volatile u32 *volatile D_80085BC8, *volatile D_80085BCC, *D_80085BD0;

/* FAKE: volatile locals force loads/stores; volatile casts of locals/fields force loads/stores */
s32 func_800746C8(s16 *r, u32 *data) {
    s32 aux1, words, blocks, remain, flag, n;
    u16 value, sample;
    u32 *aux2;
    func_80075434();
    n = r[2];
    flag = 0;
    sample = *(volatile u16 *)&r[2];
    if (n >= 0) {
        value = sample;
        sample = *(volatile u16 *)&D_80085AF0;
        if (n > D_80085AF0) value = sample;
    } else value = 0;
    r[2] = value;
    n = r[3];
    sample = *(volatile u16 *)&r[3];
    if (n >= 0) {
        value = sample;
        sample = *(volatile u16 *)&D_80085AF2;
        if (n > D_80085AF2) value = sample;
    } else value = 0;
    r[3] = value;
    aux1 = r[2] * r[3] + 1;
    aux1 += (u32)aux1 >> 31;
    words = aux1 >> 1;
    remain = aux1 >> 5;
    if (words <= 0) return -1;
    aux1 = remain;
    n = aux1;
    remain = words - (n << 4);
    blocks = n;
    while (!(*(volatile u32 *)D_80085BC4 & 0x04000000)) {
        if (func_80075468()) return -1;
    }
    *(volatile u32 *)D_80085BC4 = 0x04000000;
    *(volatile u32 *)D_80085BC0 = 0x01000000;
    *(volatile u32 *)D_80085BC0 = flag ? 0xb0000000 : 0xa0000000;
    aux2 = (u32 *)r;
    *(volatile u32 *)D_80085BC0 = aux2[0];
    *(volatile u32 *)D_80085BC0 = aux2[1];
    while (--remain != -1) *(volatile u32 *)D_80085BC0 = *data++;
    if (blocks) {
        *(volatile u32 *)D_80085BC4 = 0x04000002;
        *D_80085BC8 = (u32)data;
        *D_80085BCC = ((blocks << 1) << 15) | 16;
        *D_80085BD0 = 0x01000201;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80074904
// 0x80074904
/* via=libmatch:same:slus-00637/func_800190DC */
/* libmatch: identical to slus-00637/func_800190DC (matched), names swapped */
typedef struct Unk_800190DC {
    u32 unk0; /* off 0x0 */
    union {
        u32 unk4;       /* off 0x4 */
        s16 unkF049[2]; /* off 0x4 */
    } unkF049;          /* off 0x4 */
} Unk_800190DC;
void func_80075434(void);
s32 func_80074904(Unk_800190DC *rect, u32 *data);
s32 func_80075468(void);
extern s16 D_80085AF0, D_80085AF2;
extern volatile u32   *volatile D_80085BC8, *volatile D_80085BCC, *D_80085BD0;
s32 func_80074904(Unk_800190DC *r, u32 *data) {
    s32 aux, words, blocks, remain, n;
    u16 value, sample, above;
    func_80075434();
    n = r->unkF049.unkF049[0];
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    sample = *(volatile u16 *)&r->unkF049.unkF049[0];
    if (n >= 0) {
        value = sample;
        /* FAKE: volatile temp kept: removing it changes the compiled code */
        sample = *(volatile u16 *)&D_80085AF0;
        if (n > D_80085AF0)
            value = sample;
    } else
        value = 0;
    r->unkF049.unkF049[0] = value;
    n = r->unkF049.unkF049[1];
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    sample = *(volatile u16 *)&r->unkF049.unkF049[1];
    if (n >= 0) {
        value = sample;
        above = n > D_80085AF2;
        /* FAKE: volatile temp kept: removing it changes the compiled code */
        sample = *(volatile u16 *)&D_80085AF2;
        if (above)
            value = sample;
    } else
        value = 0;
    r->unkF049.unkF049[1] = value;
    aux = r->unkF049.unkF049[0] * r->unkF049.unkF049[1] + 1;
    aux += (u32)aux >> 31;
    words = aux >> 1;
    remain = aux >> 5;
    if (words <= 0)
        return -1;
    aux = remain;
    n = aux;
    remain = words - (n << 4);
    blocks = n;
    while (!(*D_80085BC4 & 0x04000000))
        if (func_80075468())
            return -1;
    *D_80085BC4 = 0x04000000;
    *D_80085BC0 = 0x01000000;
    *D_80085BC0 = 0xC0000000;
    *D_80085BC0 = r->unk0;
    *D_80085BC0 = r->unkF049.unk4;
    while (!(*D_80085BC4 & 0x08000000))
        if (func_80075468())
            return -1;
    {
        int end = (int)data - 1;
        end -= (int)data;
        if (--remain != -1)
            do {
                *data++ = *D_80085BC0;
            } while (--remain != end);
    }
    if (blocks) {
        *D_80085BC4 = 0x04000003;
        *D_80085BC8 = (u32)data;
        *D_80085BCC = (blocks << 16) | 16;
        *D_80085BD0 = 0x01000200;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80074B84
// 0x80074B84
extern u8 D_80092C18[];

u8 func_80074BA8(s32 a) {
    return D_80092C18[a];
}

s32 func_80074BBC(u32 *a, s32 n) {
    s32 i = n - 1;
    *D_80085BC4 = 0x04000000;
    if (n != 0) {
        do {
            u32 v = *a++;
            i--;
            *D_80085BC0 = v;
        } while (i != -1);
    }
    return 0;
}

void func_80074B84(u32 a) {
    *D_80085BC4 = a;
    D_80092C18[a >> 24] = a;
}
#endif

#if N2O_FUNCTION == 0x80074BA8
// 0x80074BA8
extern u8 D_80092C18[];

u8 func_80074BA8(s32 a) {
    return D_80092C18[a];
}

s32 func_80074BBC(u32 *a, s32 n) {
    s32 i = n - 1;
    *D_80085BC4 = 0x04000000;
    if (n != 0) {
        do {
            u32 v = *a++;
            i--;
            *D_80085BC0 = v;
        } while (i != -1);
    }
    return 0;
}

void func_80074B84(u32 a) {
    *D_80085BC4 = a;
    D_80092C18[a >> 24] = a;
}
#endif

#if N2O_FUNCTION == 0x80074BBC
// 0x80074BBC
extern u8 D_80092C18[];

u8 func_80074BA8(s32 a) {
    return D_80092C18[a];
}

s32 func_80074BBC(u32 *a, s32 n) {
    s32 i = n - 1;
    *D_80085BC4 = 0x04000000;
    if (n != 0) {
        do {
            u32 v = *a++;
            i--;
            *D_80085BC0 = v;
        } while (i != -1);
    }
    return 0;
}

void func_80074B84(u32 a) {
    *D_80085BC4 = a;
    D_80092C18[a >> 24] = a;
}
#endif

#if N2O_FUNCTION == 0x80074BFC
// 0x80074BFC

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 *D_80085BC4;
extern s32 *D_80085BC8;
extern s32 *D_80085BCC;
extern s32 *D_80085BD0;

void func_80074BFC(s32 arg0) {
    *D_80085BC4 = 0x04000002;
    *D_80085BC8 = arg0;
    *D_80085BCC = 0;
    *D_80085BD0 = 0x01000401;
}
#endif

#if N2O_FUNCTION == 0x80074C44
// 0x80074C44
u32 func_80074C44(u32 a)
{
    *(u32 *)D_80085BC4 = a | 0x10000000;
    return *(u32 *)D_80085BC0 & 0xFFFFFF;
}
#endif

#if N2O_FUNCTION == 0x80074C74
// 0x80074C74


void func_80074C74(s32 a, s32 b, s32 c)
{
    func_80074C98((void (*)(s32 *, s32))a, (s32 *)b, 0, c);
}
#endif

#if N2O_FUNCTION == 0x80074C98
// 0x80074C98
extern u8 D_800951D8[];
extern u8 D_800951DC[];
extern u8 D_800951E0[];
extern s32 D_800951E4[];
extern Unk080 D_80085AEC;
extern vs32 D_80085BE4;
extern vs32 D_80085BE8;
extern vs32 D_80085BEC;
extern vu32 *D_80085BD0;
void func_80075434(void);
s32 func_80075468(void);
void func_80074F48(void);
s32 func_80072168(s32);
void func_8007204C(s32, void (*)(void));
s32 func_80074C98(void (*fn)(s32 *, s32), s32 *buf, s32 len, s32 arg) {
    u8 *ptr;
    unsigned long val;
    int val2;
    s32 i;
    u8 *ptr2;
    s32 val3;
    unsigned char enabled;
    Unk080 *q;
    s32 *ptr3;
    volatile s32 *ptr4;
    s32 val4;
    vs32 *ptr5;
    s32 s;
    func_80075434();
    while (((D_80085BE4 + 1) & 0x3F) == D_80085BE8) {
        if (func_80075468()) {
            return -1;
        }
        func_80074F48();
    }

    if (!D_800951DC) {
        s = func_80072168(0);
        q = &D_80085AEC;
    } else {
        s = func_80072168(0);
        q = &D_80085AEC;
    }
    D_80085BEC = s;
    enabled = q->b;
    q->c = 1;
    if (!enabled || (D_80085BE4 == D_80085BE8 && !(*D_80085BD0 & 0x1000000) && !q->d)) {
        while (!(val2 = (val = *(ptr5 = &(*((vu32 *)D_80085BC4)))) & 0x4000000)) {
        }

        val3 = arg;
        fn(buf, val3);
        func_80072168(D_80085BEC);
        return 0;
    }
    func_8007204C(2, func_80074F48);
    if (len) {
        for (i = 0; (len / 4) > i; i++) {
            u8 *base = (3 * (32 * D_80085BE4)) + (ptr = D_800951E4);
            s32 off = i * 4;
            s32 value = buf[i];
            ptr4 = (volatile s32 *)(0 ^ (off + ((int)base)));
            *ptr4 = buf[i];
        }
        ptr2 = D_800951DC + (D_80085BE4 * 96);
        ptr3 = D_800951E4 + (24 * D_80085BE4);
        *((s32 **)ptr2) = ptr3;
    } else {
        *((s32 **)(D_800951DC + D_80085BE4 * 96)) = buf;
    }
    buf = (ptr5 = &D_80085BE4);
    *((s32 *)(D_800951E0 - (-((*buf) * 96)))) = arg;
    *((void (**)(s32 *, s32))(D_800951D8 + D_80085BE4 * 96)) = fn;
    val3 = D_80085BEC;
    D_80085BE4 = (val4 = 1 + (*buf)) & 0x3F;
    func_80072168(val3);
    func_80074F48();
    return 63 & (D_80085BE4 - D_80085BE8);
}
#endif

#if N2O_FUNCTION == 0x80074F48
// 0x80074F48
extern volatile Unk079 D_800951D8[];
extern vu32 *D_80085BD0;
extern vs32 D_80085BE4, D_80085BE8;
extern void (*volatile D_80085AF8)(void);
extern vs32 D_80085AF4;
extern s32 D_80085BF0;
extern void func_8007204C(s32, s32);
s32 func_80072168(s32);

s32 func_80074F48(void) {
    u32 mask, busy;
    vs32 *c, *p;
    void (*f)(void);
    if (*D_80085BD0 & 0x1000000) return 1;
    D_80085BF0 = func_80072168(0);
    if (D_80085BE4 != D_80085BE8 && !(*D_80085BD0 & 0x1000000)) {
        mask = 0x4000000;
        busy = 0x1000000;
        do {
            if (((D_80085BE8 + 1) & 63) == D_80085BE4 && D_80085AF8 == 0) func_8007204C(2, 0);
            {
                vu32 *q = (vu32 *)D_80085BC4;
                if (!(*q & mask)) {
                    u32 m = 0x4000000;
                    do {} while (!(*q & m));
                }
            }
            D_800951D8[D_80085BE8].func(D_800951D8[D_80085BE8].param, D_800951D8[D_80085BE8].size);
            D_80085BE8 = (D_80085BE8 + 1) & 63;
        } while (D_80085BE4 != D_80085BE8 && !(*D_80085BD0 & busy));
    }
    func_80072168(D_80085BF0);
    if (D_80085BE4 == D_80085BE8 && !(*D_80085BD0 & 0x1000000)) {
        c = &D_80085AF4;
        c = (vs32 *)((s32)c + (s32)mask);
        c = (vs32 *)((s32)c - (s32)mask);
        if (c[0]) {
            f = (void (*)(void))c[1];
            if (f) {
                p = c - 2;
                p = (vs32 *)((s32)p + (s32)mask);
                p = (vs32 *)((s32)p - (s32)mask);
                p[2] = 0;
                f();
            }
        }
    }
    return (D_80085BE4 - D_80085BE8) & 63;
}
#endif

#if N2O_FUNCTION == 0x800751A8
// 0x800751A8
/* cc-variant: cc281 */
extern s32 *D_80085BD0;
extern s32 D_80085BE4;
extern vs32 D_80085BE8;
extern s32 D_80085BF4;
extern s32 D_80092C18;
extern s32 D_800951D8;
s32 func_80072168(s32);
s32 func_800755AC(s32);
void func_80075A8C(void *, s32, s32);

s32 func_800751A8(s32 arg0) {
    s32 t = func_80072168(0);
    D_80085BE8 = 0;
    D_80085BF4 = t;
    D_80085BE4 = D_80085BE8;
    switch (arg0 & 7) {
    case 0:
    case 5:
        *D_80085BD0 = 0x401;
        *D_80085BE0 |= 0x800;
        *D_80085BC4 = 0;
        func_80075A8C(&D_80092C18, 0, 0x100);
        func_80075A8C(&D_800951D8, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_80085BD0 = 0x401;
        *D_80085BE0 |= 0x800;
        *D_80085BC4 = 0x2000000;
        *D_80085BC4 = 0x1000000;
        break;
    }
    func_80072168(D_80085BF4);
    if ((arg0 & 7) == 0) {
        return func_800755AC(arg0);
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x800752F8
// 0x800752F8
extern s32 D_80085BE4;
extern s32 D_80085BE8;
extern vu32 *D_80085BD0;
extern void func_80074F48(void);
extern void func_80075434(void);
extern s32 func_80075468(void);

s32 func_800752F8(s32 arg0) {
    s32 n;

    if (arg0 == 0) {
        func_80075434();
        while (D_80085BE4 != D_80085BE8) {
            func_80074F48();
            if (func_80075468() != 0) {
                return -1;
            }
        }
        while ((*D_80085BD0 & 0x1000000) || !(*(vu32 *)D_80085BC4 & 0x4000000)) {
            if (func_80075468() != 0) {
                return -1;
            }
        }
        return 0;
    }
    n = (D_80085BE4 - D_80085BE8) & 0x3F;
    if (n != 0) {
        func_80074F48();
    }
    if ((*D_80085BD0 & 0x1000000) || !(*(vu32 *)D_80085BC4 & 0x4000000)) {
        if (n == 0) {
            return 1;
        }
    }
    return n;
}
#endif

#if N2O_FUNCTION == 0x80075434
// 0x80075434

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80071DBC(M2C_UNK);                         /* extern */
extern s32 D_80085BF8;
extern s32 D_80085BFC;

void func_80075434(void) {
    D_80085BF8 = func_80071DBC(-1) + 0xF0;
    D_80085BFC = 0;
}
#endif

#if N2O_FUNCTION == 0x80075468
// 0x80075468
extern s32 func_80071DBC(s32);
extern s32 func_80072168(s32);
extern void func_80056C8C(void *, s32, s32, s32, s32);
extern vs32 *D_80085BC8, *D_80085BD0;
extern vs32 D_80085BE4, D_80085BE8;
extern s32 D_80085BF4, D_80085BF8;
extern char D_8008DF70[];
extern s32 D_80085BFC[];
s32 func_80075468(void) {
 s32 t; vs32 *p; s32 old; s32 count;
 if(D_80085BF8 < func_80071DBC(-1) || (count=D_80085BFC[0], old=count, D_80085BFC[0]=++count, old > 0xF0000)) {
 p=(vs32*)D_80085BC4; *p;
 func_80056C8C(D_8008DF70,(D_80085BE4-D_80085BE8)&0x3F,*p,*D_80085BD0,*D_80085BC8);
 t=func_80072168(0); D_80085BE8=0; D_80085BF4=t; D_80085BE4=D_80085BE8;
 *D_80085BD0=0x401; *(vs32*)D_80085BE0|=0x800; *(vs32*)D_80085BC4=0x02000000; *(vs32*)D_80085BC4=0x01000000;
 func_80072168(D_80085BF4); return -1;
 } return 0;
}
#endif

#if N2O_FUNCTION == 0x800755AC
// 0x800755AC
s32 func_800755AC(s32 a) {
*(vu32*)D_80085BC4=0x10000007;
if((*(vu32*)D_80085BC0&0xFFFFFF)!=2) {
*(vu32*)D_80085BC0=(*(vu32*)D_80085BC4&0x3FFF)|0xE1001000;
*(vu32*)D_80085BC0;
return 0;
}
switch(a&8) { case 0: return 1; default: *(vu32*)D_80085BC4=0x09000001;return 2; }
}
#endif

#if N2O_FUNCTION == 0x8007564C
// 0x8007564C
extern s32 D_8008DFA4[];
extern s32 func_80071DBC(s32);
extern vu32 *D_80085BD0;
extern s32 D_80085BF8;
extern s32 D_80085BFC;
extern s32 *D_80085AE4;
extern void func_80075A64(void);
extern s32 func_80075468();
extern void func_80072F50(void *, s32);
extern void func_8007204C(s32, void *);

s32 func_8007564C(s32 a0, s32 a1) {
    func_80072F50(D_8008DFA4, a0);
    D_80085BF8 = func_80071DBC(-1) + 0xF0;
    D_80085BFC = 0;
    while (*D_80085BD0 & 0x1000000 || !(*(vu32 *)D_80085BC4 & 0x4000000)) {
        if (func_80075468() != 0) {
            return -1;
        }
    }
    func_8007204C(2, func_80075A64);
    ((void (*)(s32, s32))((s32 *)D_80085AE4)[8])(a0, a1);
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80075738
// 0x80075738
extern s32 D_8008DEC8[];
extern s32 func_80071DBC(s32);
extern vu32 *D_80085BD0;
extern s32 D_80085BF8;
extern s32 D_80085BFC;
extern s32 *D_80085AE4;
extern void func_80075A64(void);
extern s32 func_80075468();
extern void func_80072F50(void *, s32);
extern void func_8007204C(s32, void *);

s32 func_80075738(s32 a0, s32 a1) {
    func_80072F50(D_8008DEC8, a0);
    D_80085BF8 = func_80071DBC(-1) + 0xF0;
    D_80085BFC = 0;
    while (*D_80085BD0 & 0x1000000 || !(*(vu32 *)D_80085BC4 & 0x4000000)) {
        if (func_80075468() != 0) {
            return -1;
        }
    }
    func_8007204C(2, func_80075A64);
    ((void (*)(s32, s32))((s32 *)D_80085AE4)[7])(a0, a1);
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80075824
// 0x80075824
extern s32 D_8008DED4[];
extern s32 func_80071DBC(s32);
extern s32 D_80085B8C[];
extern void func_80072F50(void *, void *);
extern s32 func_80075468(void);
extern void func_80075A64(void);
extern void func_8007204C(s32, void *);
extern Unk188 *D_80085AE4;
extern vu32 *D_80085BD0;
extern s32 D_80085BF8,D_80085BFC;
struct Unk213 {s32 a,b,c;};
register struct Unk213 *packet_base __asm__("$4");
s32 func_80075824(Unk059 *arg,s32 a1,s32 a2) {
func_80072F50(D_8008DED4,arg);
D_80085BF8=func_80071DBC(-1)+0xF0;D_80085BFC=0;
while ((*D_80085BD0 & 0x1000000)||!(*(vu32 *)D_80085BC4 & 0x4000000)) {if(func_80075468())return -1;}
func_8007204C(2,func_80075A64);
if(arg->b==0)return -1;
if(arg->c!=0) {
Unk188 *table=D_80085AE4;
s32 packed=(a2<<16)|(a1&0xffff);
s32 first=arg->a;
packet_base=(struct Unk213 *)D_80085B8C;
packet_base->b=packed;packet_base->a=first;packet_base->c=*(s32 *)&arg->b;
table->fn((char*)packet_base-8);
return 0;
}
return -1;
}
#endif

#if N2O_FUNCTION == 0x80075A64
// 0x80075A64

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8007204C(M2C_UNK, M2C_UNK *);          /* extern */
extern M2C_UNK func_80074F48;

void func_80075A64(void) {
    func_8007204C(2, &func_80074F48);
}
#endif

#if N2O_FUNCTION == 0x80075A8C
// 0x80075A8C
/* identical to func_80026E5C (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void func_80075A8C(s8 *arg0, s8 arg1, s32 arg2) {
    s32 val1;
    s8 *val2;

    val2 = arg0;
    val1 = arg2 - 1;
    if (arg2 != 0) {
        do {
            *val2 = arg1;
            val1 -= 1;
            val2 += 1;
        } while (val1 != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x80075ABC
// 0x80075ABC

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

u8 *func_80075ABC(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 val1;
    u8 *tmp1;
    u8 *val2;
    u8 *val3;
    u8 *val4;
    u8 tmp2;

    val2 = arg0;
    val3 = arg1;
    val1 = arg2;
    val4 = NULL;
    if (val2 != NULL) {
        tmp1 = val2;
        if (val1 > 0) {
            do {
                tmp2 = *val3;
                val3 += 1;
                val1 -= 1;
                *val2 = tmp2;
                val2 += 1;
            } while (val1 > 0);
        }
        val4 = tmp1;
    }
    return val4;
}
#endif

#if N2O_FUNCTION == 0x800761FC
// 0x800761FC
/* identical to func_800291A8 (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80076220(M2C_UNK, s32);                /* extern */

void func_800761FC(s32 arg0) {
    func_80076220(1, arg0);
}
#endif

#if N2O_FUNCTION == 0x8007655C
// 0x8007655C

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern u8 D_80089E34;

u8 func_8007655C(void) {
    return D_80089E34;
}
#endif

#if N2O_FUNCTION == 0x8007656C
// 0x8007656C
extern u8 D_80089E44;
extern u8 D_80089E45;
u8 func_8007656C(void) { return D_80089E44; }
u8 func_8007657C(void) { return D_80089E45; }
#endif

#if N2O_FUNCTION == 0x8007657C
// 0x8007657C
extern u8 D_80089E44;
extern u8 D_80089E45;
u8 func_8007656C(void) { return D_80089E44; }
u8 func_8007657C(void) { return D_80089E45; }
#endif

#if N2O_FUNCTION == 0x8007658C
// 0x8007658C

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_80089E40;

s32 *func_8007658C(void) {
    return &D_80089E40;
}
#endif

#if N2O_FUNCTION == 0x80076598
// 0x80076598
/* identical to func_800139F0 (matched), with its names changed by decomp.wtf */
register volatile s32 cd_status __asm__("$3");
s32 func_80076598(s32 arg0) {
 if(arg0==2) { func_80077DE8(); return 1; }
 if(func_80077E34()!=0) return 0;
 if(arg0==1) {
 cd_status=func_80077CF8();
 if(cd_status!=0) return 0;
 }
 return 1;
}
#endif

#if N2O_FUNCTION == 0x80076604
// 0x80076604
extern void *D_80089E4C[];
extern void *D_80089ECC[];
extern u8 D_8008E014;
extern s32 D_80089E30;

void func_80076604(void) {
    func_80077C24();
}

s32 func_80076624(s32 a) {
    s32 *p = &D_80089E30;
    s32 t = *p;
    *p = a;
    return t;
}

void *func_80076638(u8 a) {
    void *r;
    if (a < 0x1C) {
        r = D_80089E4C[a];
    } else {
        r = &D_8008E014;
    }
    return r;
}

void *func_8007666C(u8 a) {
    void *r;
    if (a < 7) {
        r = D_80089ECC[a];
    } else {
        r = &D_8008E014;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x80076624
// 0x80076624
extern void *D_80089E4C[];
extern void *D_80089ECC[];
extern u8 D_8008E014;
extern s32 D_80089E30;

void func_80076604(void) {
    func_80077C24();
}

s32 func_80076624(s32 a) {
    s32 *p = &D_80089E30;
    s32 t = *p;
    *p = a;
    return t;
}

void *func_80076638(u8 a) {
    void *r;
    if (a < 0x1C) {
        r = D_80089E4C[a];
    } else {
        r = &D_8008E014;
    }
    return r;
}

void *func_8007666C(u8 a) {
    void *r;
    if (a < 7) {
        r = D_80089ECC[a];
    } else {
        r = &D_8008E014;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x80076638
// 0x80076638
extern void *D_80089E4C[];
extern void *D_80089ECC[];
extern u8 D_8008E014;
extern s32 D_80089E30;

void func_80076604(void) {
    func_80077C24();
}

s32 func_80076624(s32 a) {
    s32 *p = &D_80089E30;
    s32 t = *p;
    *p = a;
    return t;
}

void *func_80076638(u8 a) {
    void *r;
    if (a < 0x1C) {
        r = D_80089E4C[a];
    } else {
        r = &D_8008E014;
    }
    return r;
}

void *func_8007666C(u8 a) {
    void *r;
    if (a < 7) {
        r = D_80089ECC[a];
    } else {
        r = &D_8008E014;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x8007666C
// 0x8007666C
extern void *D_80089E4C[];
extern void *D_80089ECC[];
extern u8 D_8008E014;
extern s32 D_80089E30;

void func_80076604(void) {
    func_80077C24();
}

s32 func_80076624(s32 a) {
    s32 *p = &D_80089E30;
    s32 t = *p;
    *p = a;
    return t;
}

void *func_80076638(u8 a) {
    void *r;
    if (a < 0x1C) {
        r = D_80089E4C[a];
    } else {
        r = &D_8008E014;
    }
    return r;
}

void *func_8007666C(u8 a) {
    void *r;
    if (a < 7) {
        r = D_80089ECC[a];
    } else {
        r = &D_8008E014;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x800766A0
// 0x800766A0
/* identical to func_8002218C (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK cd_command_sync_overlay();                            /* extern */

void func_800766A0(void) {
    cd_command_sync_overlay();
}
#endif

#if N2O_FUNCTION == 0x800766C0
// 0x800766C0
/* identical to func_8002218C (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_800774C8();                            /* extern */

void func_800766C0(void) {
    func_800774C8();
}
#endif

#if N2O_FUNCTION == 0x800766E0
// 0x800766E0

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_80089E24;

s32 func_800766E0(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_80089E24;
    D_80089E24 = arg0;
    return temp_v0;
}
#endif

#if N2O_FUNCTION == 0x800766F4
// 0x800766F4

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_80089E28;

s32 func_800766F4(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_80089E28;
    D_80089E28 = arg0;
    return temp_v0;
}
#endif

#if N2O_FUNCTION == 0x80076708
// 0x80076708
extern u8 D_80089E34;
s32 func_80077790(s32, s32, s32, s32);
s32 func_80076708(char a0, s32 a1, s32 a2) {
    u32 c = a0 & 255;
    unsigned long val;
    s32 *tbl = D_80089D9C;
    s32 saved = D_80089E24;
    int i = 3;
    s32 *p = tbl + (a0 & 255);
    s32 val2;
    s32 r = 0;
    int val3;
    int val4;
    s32 val5;
    int val6;
    s32 m;
    s32 val7;
    do {
        goto dummy_label_285815;
    dummy_label_285815:;
        val6 = 1;
        m = -val6;
        D_80089E24 = 0;
        if ((c != 1) && (16 & D_80089E34)) {
            func_80077790(1, (unsigned int)0, 0, 0);
        }
        val2 = 0;
        val5 = a2;
        if (((a1 == (val5 * ((long long)0))) || ((*p) == 0)) || (func_80077790(2, a1, val5, val2) == val2)) {
            val7 = saved;
            D_80089E24 = val7;
            val3 = (unsigned short)0;
            val = a0;
            val4 = val & 255;
            if (func_80077790(val4, a1, a2, 0) == val3) {
                goto done;
            }
        }
    } while ((--i) != m);
    D_80089E24 = (val2 = saved);
    r = -1;
done:
    return r + 1;
}
#endif

#if N2O_FUNCTION == 0x80076844
// 0x80076844
s32 func_80077790(s32,s32,s32,s32);
extern u8 D_80089E34;
s32 func_80076844(unsigned char a,s32 b) {
s32 i; u32 id=a & 255; s32 *tbl=D_80089D9C; s32 saved=D_80089E24; s32 one; s32 neg; s32 *p; s32 r;
i=3; one=1; p=tbl+id; r=0; neg=-one;
do {
D_80089E24=0;
if(id!=one && (D_80089E34&16)) func_80077790(1,0,0,0);
if(b && *p && func_80077790(2,b,0,0)) continue;
D_80089E24=saved;
if(!func_80077790((u8)a,b,0,1)) goto done;
}while(--i!=neg);
D_80089E24=saved; r=-1;
done: return r+1;
}
#endif

#if N2O_FUNCTION == 0x80076978
// 0x80076978
extern u8 D_80089E34;
s32 cd_command_sync_overlay(s32, s32);
s32 func_80077790(s32, s32, s32, s32);
s32 func_80076978(s32 a0, s32 a1, s32 a2)
{
 s32 original; s32 one=1; s32 idx=a0&255; s32 saved=D_80089E24; s32 n; s32 neg=-1; s32 r; unsigned long index;
 original=a0; n=3;
 do {
 D_80089E24=0;
 if(idx != (short)one && (D_80089E34&16)) func_80077790(1,0,0,0);
 index=idx;
 if(a1==0 || D_80089D9C[index]==0 || func_80077790(2,a1,a2,0)==0) {
 D_80089E24=saved;
 if(func_80077790(original&255,a1,a2,0)==0) {r=0; goto done;}
 }
 n-=1;
 }while(n!=(short)neg);
 r=-1; D_80089E24=saved;
 done:
 if(r==0) r=cd_command_sync_overlay(0,a2)==2; else r=0;
 return r;
}
#endif

#if N2O_FUNCTION == 0x80076AC4
// 0x80076AC4
/* identical to func_8002A224 (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80077B9C();                            /* extern */

s32 func_80076AC4(void) {
    func_80077B9C();
    return 1;
}
#endif

#if N2O_FUNCTION == 0x80076AE4
// 0x80076AE4
/* identical to func_8002A244 (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_8007817C();                                /* extern */

s32 func_80076AE4(void) {
    return func_8007817C() == 0;
}
#endif

#if N2O_FUNCTION == 0x80076B04
// 0x80076B04
/* identical to func_8002A244 (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_8007827C();                                /* extern */

s32 func_80076B04(void) {
    return func_8007827C() == 0;
}
#endif

#if N2O_FUNCTION == 0x80076B24
// 0x80076B24
/* identical to func_8002A284 (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8007204C(M2C_UNK, s32);                /* extern */

void func_80076B24(s32 arg0) {
    func_8007204C(3, arg0);
}
#endif

#if N2O_FUNCTION == 0x80076B48
// 0x80076B48
/* identical to func_8002218C (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK CD_datasync();                            /* extern */

void func_80076B48(void) {
    CD_datasync();
}
#endif

#if N2O_FUNCTION == 0x80076B68
// 0x80076B68
/* identical to func_8002A2C8 (matched), with its names changed by decomp.wtf */
u8 *func_80076B68(s32 i, u8 *p) {
    s32 q, m, s, f;
    i += 150;
    q = i / 75;
    f = i - q * 75;
    m = q / 60;
    s = q - m * 60;
    p[2] = (f / 10) * 16 + f % 10;
    p[1] = (s / 10) * 16 + s % 10;
    p[0] = (m / 10) * 16 + m % 10;
    return p;
}
#endif

#if N2O_FUNCTION == 0x80076C6C
// 0x80076C6C
s32 func_80076C6C(void *arg0) {
    u8 byte0;
    u8 byte1;
    u8 byte2;

    byte0 = *(u8 *)arg0;
    byte1 = *(u8 *)(arg0 + 1);
    byte2 = *(u8 *)(arg0 + 2);
    return (((((((byte0 >> 4) * 0xA) + (byte0 & 0xF)) * 0x3C) + (((byte1 >> 4) * 0xA) + (byte1 & 0xF))) * 0x4B) +
            (((byte2 >> 4) * 0xA) + (byte2 & 0xF))) -
           0x96;
}
#endif

#if N2O_FUNCTION == 0x80077248
// 0x80077248
s32 func_80071DBC(s32 mode);
s32 func_80056CA4(char *);
s32 func_80056C8C(char *, ...);
s32 func_80076CEC(void);
void func_80077C24(void);
s32 func_80071DBC(s32);
s32 func_80072140(void);

extern void (*D_80089E28)(u8, u8 *);
extern u8 D_80089E45;
extern char *D_80089E4C[];
extern char *D_80089ECC[];
extern volatile u8 *D_8008A0EC;
extern volatile u8 D_8008A104[];
extern char D_8008E160[];
extern char D_8008E170[];
extern char D_8008E1E8[];
extern u8 D_80092D30[];
extern u8 D_80092D38[];
extern volatile s32 D_80092D48;
extern s32 D_80092D4C;
extern char *D_80092D50;
s32 cd_command_sync_overlay(s32 mode, u8 *result) {
    char **cmd;
    char *aux1;
    char **intr_s;
    char **aux2;
    s32 aux3;
    volatile u8 *st;
    char *aux4;
    int aux5;
    volatile u8 *st1;
    s32 two;
    s32 ret;
    s32 intr;
    u8 ostat;
    s32 i;
    int aux6;
    int cnt;
    volatile u8 *aux7;
    u8 *src;
    s32 c;
    s32 x;
    char *aux8;
    s32 y;
    s32 aux9;
    char **aux10;
    char *z;
    u8 *dst;
    s32 old;
    int aux11;
    if (!D_8008A104) {
    }
    aux10 = D_80089E4C;
    D_80092D48 = func_80071DBC(-1) + 0x3C0;
    cmd = aux10;
    intr_s = D_80089ECC;
    st = D_8008A104;
    st1 = st + 1;
    two = 2;
    aux4 = D_8008E1E8;
    D_80092D4C = 0;
    D_80092D50 = aux4;
    while (1) {
        if ((D_80092D48 < func_80071DBC(-1)) || ((cnt = D_80092D4C, old = cnt++, D_80092D4C = cnt, old > 0x3C0000))) {
            func_80056CA4(D_8008E160);
            aux1 = D_8008E170;
            x = st[0];
            y = st[1];
            aux2 = &D_80092D50;
            aux8 = intr_s[y];
            z = aux8;
            func_80056C8C(aux1, *aux2, cmd[D_80089E45], intr_s[x], z);
            func_80077C24();
            ret = -1;
        } else {
            ret = 0;
        }
        if (ret) {
            return -1;
        }
        if (func_80072140()) {
            ostat = (aux11 = *D_8008A0EC);
            aux6 = 3;
            ostat = ostat & aux6;
            while (intr = func_80076CEC()) {
                if ((intr & 4) && D_80089E28) {
                    D_80089E28(*st1, D_80092D38);
                }
                if ((2 & intr) && D_80089E24) {

                    ((void (*)(u8, u8 *))D_80089E24)(*st, D_80092D30);
                }
            }

            if (st) {
                *D_8008A0EC = ostat;
            } else {
                *D_8008A0EC = ostat;
            }
        }
        c = *st;
        aux9 = two;
        aux7 = st;
        aux11 = c == aux9;
        if (aux11 || (c == 5)) {
            aux3 = aux9;
            *st = aux3;
            dst = result;
            src = D_80092D30;
            aux5 = 7;
            if (dst) {
                for (i = aux5; (-1) != i; i--) {
                    *(dst++) = *(src++);
                }
            }
            return c;
        }
        if (mode) {
            return 0;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x800774C8
// 0x800774C8
/* libmatch: identical to slus-01320-fe/func_800B3A54 (matched), names swapped */
/* libmatch: identical to slus-00637/cd_ready_main (matched), names swapped */
/* Main executable VSync samples GPU status/root counter and waits for an interval. */
s32 func_80071DBC(s32 mode);
s32 func_80056CA4(char *);
s32 func_80056C8C(char *, ...);
s32 func_80076CEC(void);
void func_80077C24(void);
s32 func_80072140(void);
extern u8 D_80092D40[];
extern void (*D_80089E28)(u8, u8 *);
extern u8 D_80089E45;
extern char *D_80089E4C[];
extern char *D_80089ECC[];
extern volatile u8 *D_8008A0EC;
extern volatile u8 D_8008A104[];
extern char D_8008E160[];
extern char D_8008E170[];
extern char D_8008E1F0[];
extern u8 D_80092D30[];
extern u8 D_80092D38[];
extern volatile s32 D_80092D48;
extern s32 D_80092D4C;
extern char *D_80092D50;

s32 func_800774C8(s32 mode, u8 *result) {
    char **cmd;
    char *aux1;
    char **intr_s;
    char **aux2;
    s32 aux3;
    volatile u8 *st;
    char *aux4;
    int aux5;
    volatile u8 *st1;
    volatile u8 *st2;
    s32 two;
    s32 ret;
    s32 intr;
    u8 ostat;
    s32 i;
    int aux6;
    int cnt;
    volatile u8 *aux7;
    u8 *src;
    s32 c;
    s32 x;
    char *aux8;
    s32 y;
    s32 aux9;
    char **aux10;
    char *z;
    u8 *dst;
    s32 old;
    int aux11;

    if (!D_8008A104) {
    }

    aux10 = D_80089E4C;
    D_80092D48 = func_80071DBC(-1) + 0x3C0;
    cmd = aux10;
    intr_s = D_80089ECC;
    st = D_8008A104;
    st1 = st + 1;
    st2 = st + 2;
    two = 2;
    aux4 = D_8008E1F0;
    D_80092D4C = 0;
    D_80092D50 = aux4;

    while (1) {
        if ((D_80092D48 < func_80071DBC(-1)) || ((cnt = D_80092D4C, old = cnt++, D_80092D4C = cnt, old > 0x3C0000))) {
            func_80056CA4(D_8008E160);
            aux1 = D_8008E170;
            x = st[0];
            y = st[1];
            aux2 = &D_80092D50;
            aux8 = intr_s[y];
            z = aux8;
            func_80056C8C(aux1, *aux2, cmd[D_80089E45], intr_s[x], z);
            func_80077C24();
            ret = -1;
        } else {
            ret = 0;
        }

        if (ret) {
            return -1;
        }

        if (func_80072140()) {
            ostat = (aux11 = *D_8008A0EC);
            aux6 = 3;
            ostat = ostat & aux6;

            while (intr = func_80076CEC()) {
                if ((intr & 4) && D_80089E28) {
                    D_80089E28(*st1, D_80092D38);
                }
                if ((2 & intr) && D_80089E24) {
                    ((void (*)(u8, u8 *))D_80089E24)(*st, D_80092D30);
                }
            }

            *D_8008A0EC = ostat;
        }

        c = *st2;
        if (c) {
            st[2] = 0;
            src = D_80092D40;
            if (result) {
                dst = result;
                for (i = 7; i != -1; i--) {
                    *dst++ = *src++;
                }
            }
            return c;
        }

        c = st2[-1];
        if (c) {
            st[1] = 0;
            dst = result;
            src = D_80092D38;
            if (dst) {
                for (i = 7; i != -1; i--) {
                    *dst++ = *src++;
                }
            }
            return c;
        }

        if (mode) {
            return 0;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80077B9C
// 0x80077B9C
extern s8 *D_8008A0EC;
extern u8 *D_8008A0F0;
extern u8 *D_8008A0F4;
extern u8 *D_8008A0F8;

s32 func_80077B9C(Unk179 *arg0) {
    *D_8008A0EC = 2;
    *D_8008A0F4 = arg0->unk0[0];
    *D_8008A0F8 = arg0->unk1;
    *D_8008A0EC = 3;
    *D_8008A0F0 = arg0->unk2;
    *D_8008A0F4 = arg0->unk3;
    *D_8008A0F8 = 0x20;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80077C24
// 0x80077C24
extern volatile u8 *D_8008A0EC;
extern volatile u8 *D_8008A0F4;
extern volatile u8 *D_8008A0F8;
extern volatile s32 *D_8008A0FC;
extern Unk087 D_8008A104;
void func_80077C24(void) {
    volatile Unk087 *aux1;
    int aux2;
    volatile s32 *aux3;
    volatile u8 **aux4;
    int aux5;
    int aux6;
    int aux7;
    volatile u8 *aux8;
    int aux9;
    volatile u8 *aux10;
    Unk087 *aux11;
    unsigned int pad;
    int aux12;
    volatile u8 *aux13;
    int aux14;
    unsigned int aux15;
    volatile u8 *aux16;
    int aux17;
    int aux18;
    volatile u8 *aux19;
    int aux20;
    {
        *D_8008A0EC = 1;
        if (((*D_8008A0F8) & 7) != 0) {
            do {
                aux5 = !D_8008A0F8;
                pad = 1;
                aux17 = aux5;
                aux18 = aux17;
                if (aux18) {
                    aux6 = pad;

                    *D_8008A0EC = aux6;

                    aux19 = D_8008A0F8;
                    aux8 = aux19;
                    *aux8 = 7;
                    aux13 = D_8008A0F4;
                    *aux13 = 7;
                } else {
                    aux7 = 1;
                    *D_8008A0EC = (aux12 = aux7);
                    *D_8008A0F8 = 7;
                    aux4 = &D_8008A0F4;
                    aux14 = (aux9 = 7);
                    *(*aux4) = aux14;
                }
            } while (0 != ((*D_8008A0F8) & ((0, 7))));
        }
        {
            if (D_8008A0F8) {
                aux1 = &D_8008A104;
            } else {
                aux11 = &D_8008A104;
                aux1 = aux11;
            }
        }
        aux1->c = 0;
        aux1->b = aux1->c;
    }
    if (D_8008A0F8) {
        pad = 2;
        aux10 = D_8008A0EC;
        aux9 = 0;
        aux15 = pad;
        (*aux1).a = aux15;
        *aux10 = aux9;
        *D_8008A0F8 = 0;
        aux20 = 0x1325;
        *D_8008A0FC = 0x1325;
    } else {
        pad = 2;
        aux10 = D_8008A0EC;
        aux9 = 0;
        aux15 = pad;
        (*aux1).a = aux15;
        aux2 = 0x1325;
        *aux10 = aux9;
        *D_8008A0F8 = 0;
        aux20 = aux2;
        *D_8008A0FC = 0x1325;
    }
}
#endif

#if N2O_FUNCTION == 0x80077CF8
// 0x80077CF8
extern volatile u8 *D_8008A0EC;
extern volatile u8 *D_8008A0F0;
extern volatile u8 *D_8008A0F4;
extern volatile u8 *D_8008A0F8;
extern u8 *D_8008A100;

s32 func_80077CF8(void) {
    u8 sp[4];

    if (((Unk184 *)D_8008A100)->unk1B8 == 0) {
        if (((Unk184 *)D_8008A100)->unk1BA == 0) {
            ((Unk184 *)D_8008A100)->unk180 = 0x3FFF;
            ((Unk184 *)D_8008A100)->unk182 = 0x3FFF;
        }
    }
    ((Unk184 *)D_8008A100)->unk1B0 = 0x3FFF;
    ((Unk184 *)D_8008A100)->unk1B2 = 0x3FFF;
    ((Unk184 *)D_8008A100)->unk1AA = 0xC001;
    sp[2] = 0x80;
    sp[0] = 0x80;
    sp[3] = 0;
    sp[1] = 0;
    *D_8008A0EC = 2;
    *D_8008A0F4 = sp[0];
    *D_8008A0F8 = sp[1];
    *D_8008A0EC = 3;
    *D_8008A0F0 = sp[2];
    *D_8008A0F4 = sp[3];
    *D_8008A0F8 = 0x20;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80077DE8
// 0x80077DE8
extern s32 D_80089E24;
extern s32 D_80089E28;
extern s32 D_80089E34;
extern s32 D_80089E38;
extern void func_80071FEC();
extern void func_8007201C();
extern void func_80078374();

void func_80077DE8(void) {
    D_80089E28 = 0;
    D_80089E24 = 0;
    D_80089E38 = 0;
    D_80089E34 = 0;
    func_80071FEC();
    func_8007201C(2, func_80078374);
}
#endif

#if N2O_FUNCTION == 0x80077E34
// 0x80077E34
/* via=libmatch:exact:slus-01320/cdrom_init_controller */
/* libmatch: identical to slus-01320/cdrom_init_controller (matched), names swapped */
s32 func_80056C8C(s32 *, s32 *);
s32 func_80071FEC();
s32 func_8007201C(s32, s32 *);
s32 cd_command_sync_overlay(s32, s32);
s32 func_80077790(s32, s32, s32, s32);
s32 func_80056CA4(s32 *);
extern s32 D_8008E250;
extern s32 D_8008E25C;
extern s32 D_80089E24;
extern s32 D_80089E28;
extern s32 D_80089E34;
extern s32 D_80089E38;
extern s8 *D_8008A0EC;
extern s8 *D_8008A0F4;
extern u8 *D_8008A0F8;
extern s32 *D_8008A0FC;
extern s32 D_8008A104;
extern s32 D_8008A108;
extern s32 func_80078374;
s32 func_80077E34(void) {
    s8 *aux1;
    unsigned short aux2;
    double aux3;
    int aux4;
    int aux5;
    unsigned long aux6;
    u8 *aux7;
    int aux8;
    s8 *aux9;
    unsigned long aux10;
    s32 *aux11;
    s8 *aux12;
    int aux13;
    s8 *aux14;
    int aux15;
    int aux16;
    long aux17;
    s32 *aux18;
    int aux19;
    int aux20;
    s8 *aux21;
    int aux22;
    s32 aux23;
    int aux24;
    s8 *aux25;
    s32 *aux26;
    int aux27;
    u8 *aux28;
    int aux29;
    s8 *aux30;
    s32 *aux31;
    int aux32;
    s8 *aux33;
    s8 *aux34;
    int aux35;
    s8 *aux36;
    long long aux37;
    u8 *aux38;
    s32 *aux39;
    unsigned long aux40;
    s8 *aux41;
    s8 *aux42;
    int aux43;
    s32 aux44;
    aux31 = aux39;
    func_80056CA4(&D_8008E250);
    aux26 = &func_80078374;
    aux25 = &D_8008A108;
    aux21 = aux25;
    {
        func_80056C8C(&D_8008E25C, aux21);
        aux20 = (aux24 = 0);
        aux2 = (aux37 = (D_80089E45 = aux20));
        aux23 = (D_80089E24 = (D_80089E28 = (aux44 = (D_80089E44 = aux2))));
        D_80089E34 = (D_80089E38 = aux23);
    };
    {
        aux16 = 0;
        func_80071FEC();
        func_8007201C(2, aux26);
        aux6 = (*D_8008A0EC = (unsigned long)1);
        aux42 = (s8 *)(&D_8008A104);
        aux4 = 2;
        aux29 = aux6;
        aux30 = (aux41 = aux42);
        aux12 = aux30;
        aux15 = *D_8008A0F8;
        aux44 = aux15;
        if (7 & (aux40 = aux44)) {

            aux43 = 1 != 0;

            {
                if (aux15) {
                } else {
                }
                do {
                    {
                        aux20 = 1;
                        *D_8008A0EC = 1;
                        *D_8008A0F8 = (unsigned char)7;
                        *D_8008A0F4 = 7;
                    }
                } while (7 & (*D_8008A0F8));
            }
        }
        aux29 = 1;
        aux10 = (unsigned long)1;
        aux38 = (u8 *)aux12;
        aux28 = (aux21 = (aux42 = aux38));
        aux36 = aux42;
        if (aux29) {
            aux42[2] = 0;
            aux12 = aux42;
        }
        aux32 = -1;
        aux12 = 2 + aux12;
        aux35 = (aux15 = aux3);
        aux14 = aux42;
        aux22 = 0;
        aux1 = aux14 - (-0);
        aux7 = aux1;
        *((u8 *)(aux38 + 1)) = (u8)(*((volatile u8 *)aux12));
        aux3 = aux22;
        aux7 = (s8 *)aux7;
        aux5 = aux35;
        aux25 = D_8008A0EC;
        aux29 = (aux35 = 0U);
        aux9 = aux12;
        *aux7 = 2;
        *aux25 = 0;
        *D_8008A0F8 = (aux16 = 0);
        aux35++;
        aux35--;
        *D_8008A0FC = 0x1325;
        func_80077790(1, aux13 = aux35 * 0, 0, 0);
        aux17 = aux32;
        aux19 = 0;
        if (0x10 & D_80089E34) {

            if (aux7 = D_8008A0F8) {
                func_80077790(aux13 = 1, aux16, 0, 0);
            } else {
                func_80077790(1, aux19, 0, 0);
            }
        }
        aux23 = (int)0xC;
        aux29 = aux23;
        aux44 = func_80077790(0xA, 0, 0, 0);
        aux33 = aux12;
        if (aux44 == 0) {
            aux15 = 0;
            aux29 = func_80077790(aux29, aux15, aux15, aux15);
            aux16 = 1;
            aux29 = (aux29 = (aux29 = aux29));
            aux29 = (aux8 = aux29 == aux15);
            aux29 = (aux16 = -aux16);
            if (aux8) {
                if (aux33) {
                    aux35 = aux15;
                } else {
                    aux35 = aux15;
                }
                if (2 == cd_command_sync_overlay(aux35, 0)) {
                    if (aux9) {
                        return aux15;
                    } else {
                        do {

                            do {
                                return aux15;
                            } while (aux15);

                        } while (aux15);
                    }
                }
                if (aux36 || aux8) {
                    return aux17;
                } else {
                    return aux17;
                }
            }
            return aux29;
            D_80089E34++;
            D_80089E34--;
        }
    }
    return (short)(-1);
    aux34 = aux12;
    if (aux34) {
    } else {
        return -((long long)1);
    }
}
#endif

#if N2O_FUNCTION == 0x80078014
// 0x80078014
s32 func_80071DBC(s32);
void func_80056CA4(void *);
void func_80056C8C(void *, ...);
void func_80077C24(void);
extern s32 *D_8008A130;
extern u8 D_80089E45;
extern char *D_80089E4C[];
extern char *D_80089ECC[];
extern volatile u8 D_8008A104[];
extern char D_8008E160[];
extern char D_8008E170[];
extern char D_8008E268[];
extern volatile s32 D_80092D48;
extern s32 D_80092D4C;
extern char *D_80092D50;
s32 CD_datasync(s32 mode) {
    char **cmd;
    char **intr_s;
    volatile u8 *st;
    s32 lim;
    s32 ret;
    s32 x;
    char **ptr;
    s32 y;
    char *z;
    s32 cnt;
    s32 old;
    D_80092D48 = func_80071DBC(-1) + 0x3C0;
    lim = 0x3C0000;
    cmd = D_80089E4C;
    st = D_8008A104;
    intr_s = D_80089ECC;
    D_80092D4C = 0;
    D_80092D50 = D_8008E268;
    while (1) {
        if ((D_80092D48 < func_80071DBC(-1)) || ((cnt = D_80092D4C, old = cnt++, D_80092D4C = cnt, old > lim))) {
            func_80056CA4(D_8008E160);
            ptr = &D_80092D50;
            x = st[0];
            y = st[1];
            z = intr_s[y];
            func_80056C8C(D_8008E170, *ptr, cmd[D_80089E45], intr_s[x], z);
            func_80077C24();
            ret = -1;
        } else {
            ret = 0;
        }
        if (ret) {
            return -1;
        }
        if ((*D_8008A130) & 0x1000000) {
            if (mode) {
                return 1;
            }
        } else {
            return 0;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8007817C
// 0x8007817C
extern vu8 *D_8008A0EC;
extern vu8 *D_8008A0F8;
extern vu32 *D_8008A0FC;
extern vu32 *D_8008A120;
extern vu32 *D_8008A124;
extern vu32 *D_8008A128;
extern vu32 *D_8008A12C;
extern vu32 *D_8008A130;

s32 func_8007817C(s32 arg0, s32 arg1) {
    *D_8008A0EC = 0;
    *D_8008A0F8 = 0x80;
    *D_8008A120 = 0x20943;
    *D_8008A0FC = 0x1323;
    *D_8008A124 |= 0x8000;
    *D_8008A128 = arg0;
    *D_8008A12C = arg1 | 0x10000;
    while (!(*D_8008A0EC & 0x40)) {
    }
    *D_8008A130 = 0x11000000;
    if (*D_8008A130 & 0x1000000) {
        do {
        } while (*D_8008A130 & 0x1000000);
    }
    *D_8008A0FC = 0x1325;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8007827C
// 0x8007827C
extern vu8 *D_8008A0EC;
extern vu8 *D_8008A0F8;
extern vu32 *D_8008A0FC;
extern vu32 *D_8008A120;
extern vu32 *D_8008A124;
extern vu32 *D_8008A128;
extern vu32 *D_8008A12C;
extern vu32 *D_8008A130;
extern s32 D_8008A0D0;
extern u8 D_8008A105;
extern void (*D_80089E28)(s32, void *);
extern char D_80092D30[];
extern char D_80092D38[];
extern s32 func_80076CEC(void);

s32 func_8007827C(s32 a0, s32 a1) {
    vs32 sp0;

    *D_8008A0EC = 0;
    *D_8008A0F8 = 0x80;
    *D_8008A120 = 0x21020843;
    *D_8008A0FC = 0x1325;
    *D_8008A124 |= 0x8000;
    *D_8008A128 = a0;
    *D_8008A12C = a1 | 0x10000;
    if (!(*D_8008A0EC & 0x40)) {
        do {
        } while (!(*D_8008A0EC & 0x40));
    }
    *D_8008A130 = 0x11400100;
    sp0 = *D_8008A130;
    return 0;
}

void func_80078368(s32 a0) {
    D_8008A0D0 = a0;
}

void func_80078374(void) {
    s32 r;
    u8 m;

    m = *D_8008A0EC & 3;
    while ((r = func_80076CEC()) != 0) {
        if (r & 4) {
            if (D_80089E28 != 0) {
                D_80089E28(*(&D_8008A105), D_80092D38);
            }
        }
        if (r & 2) {
            if (D_80089E24 != 0) {
                ((void (*)(s32, void *))D_80089E24)(*(&D_8008A105 - 1), D_80092D30);
            }
        }
    }
    *D_8008A0EC = m;
}
#endif

#if N2O_FUNCTION == 0x80078368
// 0x80078368
extern s32 D_8008A0D0;

void func_80078368(s32 arg0) {
    D_8008A0D0 = arg0;
}
#endif

#if N2O_FUNCTION == 0x80078374
// 0x80078374
extern vu8 *D_8008A0EC;
extern u8 D_8008A105[];
extern void (*D_80089E28)(s32, void *);
extern char D_80092D30[];
extern char D_80092D38[];
extern s32 func_80076CEC(void);

void func_80078374(void) {
    s32 r;
    u8 m;
    u8 *p;
    u8 *q;

    m = *D_8008A0EC & 3;
    p = D_8008A105;
    q = p - 1;
    while ((r = func_80076CEC()) != 0) {
        if (r & 4) {
            if (D_80089E28 != 0) {
                D_80089E28(*p, D_80092D38);
            }
        }
        if (r & 2) {
            if (D_80089E24 != 0) {
                ((void (*)(s32, void *))D_80089E24)(*q, D_80092D30);
            }
        }
    }
    *D_8008A0EC = m;
}
#endif

#if N2O_FUNCTION == 0x8007844C
// 0x8007844C
/* via=libmatch:exact:owner-alternate-sles-008-09/CdSearchFile */
/* libmatch: identical to owner-alternate-sles-008-09/CdSearchFile (matched), names swapped */
/* Ensure the directory's CD file records are cached; 1 on success, -1 on failure. */
s32 func_80078AAC(s32 directory);
typedef struct {
    u8 minute;
    u8 second;
    u8 sector;
    u8 track;
} Unk017;
typedef struct {
    Unk017 pos;
    u32 size;
    s8 name[16];
} Unk016;
extern int D_8008A140;
extern int D_80089E3C;
extern int D_80089E30;
extern char D_8008E274[];
extern char D_8008E290[];
extern char D_8008E2A8[];
extern char D_8008E2C4[];
extern char D_8008E2E4[];
extern char D_8008E2F0[];
extern Unk016 D_80092D60[];
int CD_newmedia();
int func_80078A08(int dir, s8 *name);
int func_80078AAC(int dir);
int func_80078724(s8 *a, s8 *b);
int func_80056C8C();
/* FAKE: permuter temps (new_var) steer register allocation; no-op expressions steer instruction selection/scheduling; register keyword steers allocation; volatile casts of locals/fields force loads/stores */
Unk016 *func_8007844C(Unk016 *fp, s8 *name) {
    s8 *p;
    s8 *q;
    s8 buf[16];
    int val;
    int dir;
    int i;
    u8 c;
    int sep;
    int fail;
    if (D_8008A140 != D_80089E3C) {
        if (CD_newmedia() == 0) {
            return 0;
        }
        D_8008A140 = D_80089E3C;
    }
    if (name[0] != '\\') {
        return 0;
    }
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    *(volatile s8 *)buf = 0;
    dir = 1;
    p = name;
    i = 0;
    sep = '\\';
    fail = -1;
    do {
        q = buf;
        c = *p;
        if ((*p) != sep) {
            int inner = '\\';
            do {
                if (c == 0) {
                    goto out;
                }
                p++;
                *(q++) = c;
                c = *p;
            } while ((*p) != inner);
        }
        if ((*p) == 0) {
            break;
        }
        p++;
        *q = 0;
        dir = func_80078A08(dir, buf);
        if (dir == fail) {
            buf[0] = 0;
            break;
        }
        i++;
    } while (i < 8);
out:
    if (i >= 8) {
        if (D_80089E30 > 0) {
            func_80056C8C(D_8008E274, name, i);
        }
        if (i) {
            return 0;
        } else {
            return 0;
        }
    }

    if (buf[0] == 0) {
        if (D_80089E30 > 0) {

            func_80056C8C(D_8008E290, name);
        }
        return 0;
    }
    *q = 0;
    val = dir;
    if (func_80078AAC(val) == 0) {
        if (D_80089E30 > 0) {
            func_80056C8C(D_8008E2A8);
        }
        return 0;
    }
    if (D_80089E30 > 1) {
        func_80056C8C(D_8008E2C4, buf);
    }
    for (i = 0; i < 64; i++) {
        if (D_80092D60[i].name[0] == 0) {
            break;
        }
        if (func_80078724(D_80092D60[i].name, buf)) {
            if (1 < D_80089E30) {
                func_80056C8C(D_8008E2E4, buf);
            }
            *fp = D_80092D60[i];
            return &D_80092D60[i];
        }
    }

    if (D_80089E30 > 0) {
        func_80056C8C(D_8008E2F0, buf);
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80078724
// 0x80078724
/* identical to func_8002BE84 (matched), with its names changed by decomp.wtf */
s32 compare_strings_n_nullsafe(s32, s32, s32);
s32 func_80078724(s32 a, s32 b) {
    return compare_strings_n_nullsafe(a, b, 0xC) == 0;
}
#endif

#if N2O_FUNCTION == 0x80078744
// 0x80078744
extern u8 D_80093360[];
extern u8 D_80093364[];
extern u8 D_80093368[];
extern u8 D_80094960[];
extern s32 D_80089E30;
extern s32 D_8008A13C;
extern char D_8008E300[];
extern char D_8008E32C[];
extern char D_8008E334[];
extern char D_8008E364[];
extern char D_8008E388[];
extern char D_8008E3A8[];
extern char D_8008E3BC[];
s32 func_80078D48(s32, s32, void *);
s32 compare_strings_n_nullsafe(void *, void *, s32);
void func_80056C8C(char *, ...);
void func_80075ABC(void *, void *, s32, s32);

typedef struct {
    u8 b[4];
} Unk253;

s32 CD_newmedia(void) {
    u8 *buf = D_80094960;
    s32 r = func_80078D48(1, 0x10, buf);
    Unk253 stk1;
    Unk253 *aux15 = &stk1;
    u8 *aux6;
    u8 *aux7;
    u8 *end;
    u8 *table;
    u8 *names;
    u8 *aux17;
    u8 *aux23;
    u8 *aux26;
    volatile u8 *aux22;
    volatile u8 *aux25;
    s32 *aux4;
    s32 aux3;
    s32 aux20;
    s32 aux21;
    int aux5;
    int aux8;
    int aux9;
    int aux11;
    int aux12;
    int aux14;
    int aux16;
    int aux18;
    int aux19;
    unsigned int aux10;
    unsigned int aux24;
    unsigned char aux13;
    u8 aux1;
    u8 aux2;
    char aux8c;

    if (r != 1) {
        if (D_80089E30 > 0) {
            func_80056C8C(D_8008E300);
        }
        return 0;
    }

    if (compare_strings_n_nullsafe(buf + 1, D_8008E32C, 5) != 0) {
        if (D_80089E30 > 0) {
            func_80056C8C(D_8008E334);
        }
        return 0;
    }

    aux10 = 0x100u;
    aux12 = (u32)(aux26 = buf + (aux5 = 0x8C));
    stk1 = *((Unk253 *)(aux5 = aux12));
    aux13 = aux10;
    aux13 = aux12 | aux13;
    aux3 = r;
    aux20 = *((s32 *)(&stk1));
    aux23 = buf;
    aux8 = 1;
    aux12 = aux13;
    aux6 = aux23;

    if (func_80078D48(aux8, aux20, aux6) != aux3) {
        if (D_80089E30 > 0) {
            if (D_80094960) {
                if (aux15) {
                    func_80056C8C(D_8008E364, *((s32 *)aux15));
                } else {
                    aux4 = (s32 *)aux15;
                    func_80056C8C(D_8008E364, *aux4);
                }
            } else {
                aux4 = (s32 *)aux15;
                func_80056C8C(D_8008E364, *aux4);
            }
        }
        return 0;
    }

    aux7 = aux6;

    if (D_80089E30 >= 2) {
        func_80056C8C(D_8008E388);
    }

    end = aux7;
    aux22 = aux7;
    end = end + 0x800;
    aux5 = 0;

    if (aux7 < end) {
        table = D_80093368;
        names = table + 4;
        aux17 = end;

        for (;;) {
            if (0 == aux7[0]) {
                goto records_end;
            }

            {
                int off = aux5 * 44;
                register u8 *nm;
                unsigned n1;

                if (aux9 = 0) {
                }

                *((Unk253 *)((off + (u32)table))) = *((Unk253 *)(aux7 + 2));
                nm = (u8 *)(off + (u32)names);
                n1 = aux5 + 1;
                aux25 = &aux7[0];
                aux6 = aux25;
                aux1 = aux7[6];
                aux2 = (*((s32 *)(D_80093364 + off)) = aux1);
                *((s32 *)(D_80093360 + off)) = (aux24 = n1);
                r = 8;
                aux18 = 0;
                func_80075ABC(nm, aux7 + r, *aux6, aux5);
                nm[aux11 = *aux6] = 0;
                aux7 += aux7[aux18] + ((aux7[0] & 1) + r);

                if (D_80089E30 > (aux11 = 2 - 1)) {
                    func_80056C8C(D_8008E3A8, *((s32 *)(D_80093368 + off)), *((s32 *)(D_80093360 + off)),
                                  *((s32 *)(off + D_80093364)), nm);
                }

                aux5 = aux24;
                if ((0x80 <= aux5) || (aux7 >= aux17)) {
                    goto records_end;
                }
            }
        }
    }

records_end:
    aux21 = aux5;

    if (0x80 > aux21) {
        aux14 = 0;
        aux16 = aux5;
        *((s32 *)(D_80093364 + (11 * ((aux16 * 2) * 2)))) = 0;
    }

    D_8008A13C = 0;

    if (2 <= D_80089E30) {
        func_80056C8C(D_8008E3BC, aux5);
    }

    return 1;
}
#endif

#if N2O_FUNCTION == 0x80078A08
// 0x80078A08
/* identical to func_8002C168 (matched), with its names changed by decomp.wtf */
extern s32 D_80093314[];
s32 func_80071C6C(s32, void *);

s32 func_80078A08(s32 a, s32 b) {
    s32 i = 0;
    char *q = (char *)D_80093314 + 0x58;
    s32 off = 0;
    for (; i < 0x80; i++) {
        s32 v = *(s32 *)((char *)D_80093314 + 0x50 + off);
        if (v == 0) break;
        if (v == a) {
            if (func_80071C6C(b, q) == 0) { q += 0x2C; return i + 1; }
        }
        q += 0x2C;
        off += 0x2C;
    }
    return -1;
}
#endif

#if N2O_FUNCTION == 0x80078AAC
// 0x80078AAC
extern s32 func_80056C8C(void *, ...);
typedef struct { s32 v; } __attribute__((packed)) UnalignedWord;
extern s32 D_8008A13C, D_80089E30;
extern char D_8008E3E0[], D_8008E424[], D_8008E440[];
extern s32 D_8008E400;
extern u16 D_8008E41C;
extern s16 D_8008E420;
extern s8 D_8008E422;
extern u8 D_80092D60[], D_80094960[];
extern char D_8009333C[];
s32 func_80078D48(s32,s32,void*);
void func_80075ABC(void*,void*,u8);
void func_80076B68(s32,void*);
s32 func_80078AAC(s32 arg0) {
u8 *s0,*s3,*q; u8 *s5; u8 *s4; s32 s1,s2; s32 h,b; UnalignedWord t;
if(arg0==D_8008A13C)return 1;
if(func_80078D48(1,*(s32*)(D_8009333C+arg0*44),D_80094960)!=1){
if(D_80089E30>0)func_80056C8C(D_8008E3E0); return -1;
}
s0=D_80094960;
if(D_80089E30>=2)func_80056C8C(&D_8008E400);
s2=0;
if(s0<s0+0x800){
s5=D_80092D60;s3=s5+8;s1=0;s4=s5;
while(1){
if(!*s0)break;
if(s4 || s5)t=*(UnalignedWord*)(s0+2);else t=*(UnalignedWord*)(s0+2);
func_80076B68(t.v,s4);
q=s5+4;*(UnalignedWord*)(s1+(s32)q)=*(UnalignedWord*)(s0+10);
switch(s2){
case 0:*(u16*)(s5+8)=D_8008E41C;break;
case 1:h=D_8008E420;b=D_8008E422;*(volatile s16*)(s5+32)=h;*(volatile s8*)(s5+34)=b;break;
default:func_80075ABC(s3,s0+33,s0[32]);s3[s0[32]]=0;break;
}
if(D_80089E30>=2)func_80056C8C(D_8008E424,D_80092D60[s1],D_80092D60[s1+1],D_80092D60[s1+2],*(s32*)(D_80092D60+s1+4),s3);
s3+=24;s1+=24;s0+=*s0;s4+=24;s2++;
if(s2>=64 || s0>=(u8*)&D_80095160)break;
}}
D_8008A13C=arg0;
if(s2<64)D_80092D60[s2*24+8]=0;
if(D_80089E30>=2)func_80056C8C(D_8008E440,s2);
return 1;
}
#endif

#if N2O_FUNCTION == 0x80078D48
// 0x80078D48

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80076708(s32, s32 *, s32); /* extern */
s32 func_80076B68(s32, s32 *);      /* extern */
s32 func_800793EC(s32, s32, s32);   /* extern */
s32 func_800794EC(s32, s32);        /* extern */

s32 func_80078D48(s32 arg0, s32 arg1, s32 arg2) {
    s32 stk1;

    func_80076B68(arg1, &stk1);
    func_80076708(2, &stk1, 0);
    func_800793EC(arg0, arg2, 0x80);
    return func_800794EC(0, 0) == 0;
}
#endif

#if N2O_FUNCTION == 0x80078DBC
// 0x80078DBC
s32 compare_strings_n_nullsafe(s8 *a, s8 *b, s32 n) {
    if (a == 0 || b == 0) {
        s32 r = 0;
        if (a != b) {
            r = -1;
            if (a) r = 1;
        }
        return r;
    }
    while (--n >= 0) {
        if (*a != *b++) break;
        if (*a++ == 0) return 0;
    }
    if (n < 0) return 0;
    return *a - b[-1];
}
#endif

#if N2O_FUNCTION == 0x80078E3C
// 0x80078E3C

extern Unk082 D_8008A150;
extern s32 D_8008A170;
extern s32 D_8008E464;
extern void (*D_8008A14C)(s32,s32);
extern s32 func_80071DBC(s32);
extern void func_8007909C(void);
extern void func_80079168(s32);
extern void func_80076B24(void *);
extern void func_80076B48(s32);
extern void func_80076B04(void *,s32);
extern void func_80076AE4(void *,s32);
extern s32 func_80076C6C(void *);
extern void func_80056CA4(void *);
extern void func_800766E0(s32);
extern void func_800766F4(s32);
#define HIDE(p,x) p=(void*)((s32)p+(s32)x);p=(void*)((s32)p-(s32)x)
void cd_read_data_ready_overlay(u8 intr,s32 result) {
 s32 buf[4]; volatile Unk082 *p, *r, *t, *u; s32 *q;
 p=&D_8008A150; HIDE(p,result);
 p->result=result;
 if(intr==1) {
 if(p->left>0) {
 if(p->count==512) {
 if(p->flags&1) {func_80076B24(0);func_80076B04(buf,3);func_80076B48(0);func_80076B24(func_8007909C);}
 else func_80076AE4(buf,3);
 {s32 n=func_80076C6C(buf);
 q=&D_8008A170; HIDE(q,result);
 if(n!=*q) {func_80056CA4(&D_8008E464);u=(Unk082*)((s8*)q-32);HIDE(u,result);u->left=-1;}}
 }
 q=(s32*)D_8008A180; HIDE(q,result);
 if(*q&1)func_80076B04((void*)q[-10],q[-8]);
 else {func_80076AE4((void*)q[-10],q[-8]);r=(Unk082*)((s8*)q-48);HIDE(r,result);r->buffer=(s32*)q[-10]+q[-8];r->left=r->left-1;r->sector=r->sector+1;}
 }
 } else p->left=-1;
 {s32 n=func_80071DBC(-1);
 t=&D_8008A150;HIDE(t,result);t->time=n;}
 if(t->left<0)func_80079168(1);
 if(func_80071DBC(-1)>t->start+1200)t->left=-1;
 if(t->left==0 || func_80071DBC(-1)>t->start+1200) {
 func_800766E0(t->cb24);func_800766F4(t->cb28);
 if(t->flags&1)func_80076B24((void*)t->cb2c);
 func_80076844(9,0);
 if(D_8008A14C){s32 event=5;if(t->left==0)event=2;D_8008A14C(event,result);}
 }
}
#endif

#if N2O_FUNCTION == 0x8007909C
// 0x8007909C
extern s32 D_8008A150[];
extern void (*D_8008A14C)(s32,s32);
/* FAKE: volatile locals force loads/stores */
void func_8007909C(void) {
volatile s32 *p = D_8008A150;
void (*cb)(s32,s32);
s32 t, u;
p=(volatile s32 *)((s32)p+u);
p=(volatile s32 *)((s32)p-u);
t=p[4];
u=p[2];
u+=t<<2;
p[2]=u;
p[5]=p[5]-1;
p[8]=p[8]+1;
if(p[5]==0) {
func_800766E0(p[9]);
func_800766F4(p[10]);
if(p[12]&1) func_80076B24(p[11]);
func_80076844(9,0);
cb=D_8008A14C;
if(cb)cb(2,p[13]);
}
}
#endif

#if N2O_FUNCTION == 0x80079168
// 0x80079168
extern volatile s32 D_8008A150[];
extern volatile s32 D_8008A15C[];
extern s32 func_80071DBC();
extern s32 func_800766E0();
extern s32 func_800766F4();
extern s32 func_80076B24();
extern s32 func_8007655C();
extern s32 func_8007656C();
extern s32 func_8007658C();
extern s32 func_80076604();
extern s32 func_80076708();
extern s32 func_80076C6C();
extern s32 func_80056CA4();
extern void cd_read_data_ready_overlay();
extern void func_8007909C();
s32 func_80079168(s32 a0) {
    volatile s32 *p;
    s32 val;
    volatile s32 *q;
    volatile s32 *e;
    volatile s32 *e2;
    volatile s32 *cd_error_ptr;
    s32 v;
    volatile s32 *ptr;
    s32 t;
    int val2;
    u8 buf[4];
    func_800766E0(0);
    func_800766F4(0);
    p = D_8008A180;
    p = (volatile s32 *)(((s32)p) + a0);
    p = (volatile s32 *)(((s32)p) - a0);
    if ((*p) & 1) {
        func_80076B24(0);
    }
    if (func_8007655C() & 16) {
        v = func_80071DBC(-1);
        if (!(v & 63)) {
            func_80056CA4(&D_8008E47C);
        }
        func_80076844(1, 0);
        t = func_80071DBC(-1);
        if (!t) {
            cd_error_ptr = p - 12;
        } else {
            cd_error_ptr = -12 + p;
        }
        cd_error_ptr[7] = t;
        cd_error_ptr[5] = -1;
        return cd_error_ptr[5];
    }
    if (a0) {
        func_80056CA4(&D_8008E494);
        func_80076708(9, 0, 0);
        v = func_8007658C();
        if (!func_80076708(2, v, 0)) {
            e2 = p - 12;
            e2 = (volatile s32 *)(((s32)e2) + a0);
            e2 = (volatile s32 *)(((s32)e2) - a0);
            val = -1;
            e2[5] = val;
            return p[-7];
        }
    }
    func_80076604();
    q = D_8008A15C;
    q = (volatile s32 *)(((s32)q) + a0);
    q = (volatile s32 *)(((s32)q) - a0);
    buf[0] = (val2 = *q);
    val2 = val2 & 255;
    if ((val2 != func_8007656C()) || a0) {
        if (!func_80076708(14, buf, 0)) {
            e = q - 3;
            e = (volatile s32 *)(((s32)e) + val2);
            e = (volatile s32 *)(((s32)e) - val2);
            val = -1;
            e[5] = val;
            return e[5];
        }
    }
    v = func_80076C6C(func_8007658C());
    p = D_8008A150;
    p = (volatile s32 *)(((s32)p) + v);
    ((volatile s32 *)(((s32)p) - v))[8] = v;
    func_800766F4(cd_read_data_ready_overlay);
    ptr = (volatile s32 *)(((s32)p) - v);
    if (ptr[12] & 1) {
        func_80076B24(func_8007909C);
    }
    ptr[2] = ptr[1];
    func_80076844(6, 0);
    ptr[5] = ptr[0];
    ptr[6] = func_80071DBC(-1);
    return ptr[5];
}
#endif

#if N2O_FUNCTION == 0x80079358
// 0x80079358
/* identical to func_8002CAB8 (matched), with its names changed by decomp.wtf */
extern void D_8008A174(void);
void func_80079358(void)
{
  s32 *p = (s32 *) (((u8 *) D_8008A174) + 12);
  s32 *q;
  if ((*p) & 1)
  {
    func_80076B48(0);
    q = p - 12;
  }
  else
  {
    q = p - 12;
  }
  q[5] = 0;
  func_800766E0(p[-3]);
  func_800766F4(p[-2]);
  if ((*p) & 1)
  {
    p = q;
    func_80076B24(p[11]);
  }
  func_80076844(9, 0);
}
#endif

#if N2O_FUNCTION == 0x800793EC
// 0x800793EC
extern volatile s32 D_8008A150[];
s32 func_8007655C(void);
s32 func_800766E0(s32);
s32 func_800766F4(s32);
s32 func_80076B24(s32);
s32 func_80076978(s32, s32, s32);
s32 func_80079168(s32);

#define HIDE(x, v) x = (volatile s32 *)((s32)x + v); x = (volatile s32 *)((s32)x - v)

s32 func_800793EC(s32 a, s32 b, s32 c)
{
    volatile s32 *p;
    volatile s32 *r;
    s32 m;
    s32 v;

    p = D_8008A150;
    HIDE(p, c);
    p[3] = c;
    m = p[3] & 0x30;
    if (m == 0) {
        goto zero;
    }
    if (m == 0x20) {
        goto twenty;
    }
    v = 0x246;
    goto other;
zero:
    p[4] = 0x200;
    goto done;
twenty:
    p[4] = 0x249;
    goto done;
other:
    m = (s32)D_8008A150;
    m += b;
    m -= b;
    ((volatile s32 *)m)[4] = v;
done:
    r = D_8008A150;
    HIDE(r, (s32)p);
    r[3] |= 0x20;
    r[1] = b;
    r[0] = a;
    r[9] = func_800766E0(0);
    r[10] = func_800766F4(0);
    if (r[12] & 1) {
        r[11] = func_80076B24(0);
    }
    r[7] = func_80071DBC(-1);
    if (func_8007655C() & 0xE0) {
        func_80076978(9, 0, 0);
    }
    return func_80079168(0) > 0;
}
#endif

#if N2O_FUNCTION == 0x800794EC
// 0x800794EC
extern s32 D_8008A16C[];
s32 func_80071DBC(s32);
void func_800766C0(s32, s32);
void func_80079168(s32);

s32 func_800794EC(s32 arg0, s32 arg1) {
    s32 r;
    s32 t;
    do {
        r = -1;
        if (func_80071DBC(-1) <= D_8008A16C[0] + 0x4B0) {
            if (D_8008A16C[-2] < 0 || (t = func_80071DBC(-1), D_8008A16C[-1] + 0x3C < t)) {
                func_80079168(1);
                r = D_8008A16C[-7];
            } else {
                r = D_8008A16C[-2];
            }
        }
    } while (arg0 == 0 && r > 0);
    func_800766C0(1, arg1);
    return r;
}
#endif

#if N2O_FUNCTION == 0x800795B4
// 0x800795B4

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_8008A14C;

s32 func_800795B4(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_8008A14C;
    D_8008A14C = arg0;
    return temp_v0;
}
#endif

#if N2O_FUNCTION == 0x800795C8
// 0x800795C8
void func_800795C8(s32 arg0) {
    long val;
    int val2;
    int val3;
    int val4;
    int val5;
    int val6;
    int val7;
    volatile s32 *p;
    unsigned int val8;
    int val9;
    s32 val10;
    s32 val11;
    int val12;
    int val13;
    unsigned int val14;
    s32 val15;
    int val16;
    volatile s32 *ptr;
    volatile s32 *ptr2;
    s32 old;
    val = arg0;
    val4 = val8;
    val15 = (long long)0x30;
    old = 1;
    val7 = 0x30;

    val9 = 4;
    old = val9;
    val16 = val15;

    val15 = val7;
    p = &D_8008A180[val15 / 4];
    val9 = val16;
    val12 = 1;
    val10 = old;
    val9 = val9 / val10;
    val4 = (val3 = val9);
    p = &(*p);
    val11 = val;
    old = val11;
    if (val12) {
        val2 = -val3;
        val6 = val2;
        p = p + val6;
        val14 = old;
        ptr2 = p;
        val3 = val6;
        val5 = val3;
        val5 = (val15 = *ptr2);
        val8 = val5;
        old = val5;
        val13 = val3;
        p = val13 + p;
    }
    *(p + val9) = val14;
}
#endif

#if N2O_FUNCTION == 0x800795EC
// 0x800795EC
extern s32 func_80076978(s32, s32, u8 *);
extern void func_80071DBC(s32);

s32 func_800795EC(s32 arg0) {
    u8 stk1;
    s32 r;
    s32 i;

    func_80076978(1, 0, &stk1);
    if (stk1 & 0x10) {
        return 0x10;
    }
    r = func_80076978(0x13, 0, &stk1);
    if (arg0 == 1) {
        if (stk1 == 2) {
            if (r == 0) {
                return 5;
            }
            return 2;
        }
        return 5;
    }
    for (i = 0; i < 10; i++) {
        if (stk1 & 2) {
            if (stk1 == 2 && r != 0) {
                return 2;
            }
            do {
                func_80071DBC(0x1E);
                r = func_80076978(0x13, 0, &stk1);
            } while (stk1 != 2 || r == 0);
            return 2;
        }
        func_80071DBC(0x1E);
        r = func_80076978(0x13, 0, &stk1);
    }
    return 5;
}
#endif

#if N2O_FUNCTION == 0x80079708
// 0x80079708
extern s32 func_80076708(s32, u8 *, u8 *);
extern s32 func_800766C0(s32, u8 *);
extern void func_80076B68(s32, u8 *);
extern void func_80076AE4(u8 *, s32);
extern s32 compare_strings_n_nullsafe(u8 *, void *, s32);
extern void func_80056C8C(void *);
extern u8 D_8008E4B4[];
extern u8 D_8008E4C4[];

s32 func_80079708(void) {
    u8 stk1[8];
    u8 stk2[0x800];
    u8 stk3[8];
    s32 r;
    s32 i;
    u32 t;

    func_80076708(1, 0, stk3);
    if (stk3[0] & 0x10) {
        return 0x10;
    }
    func_80076B68(0x10, stk1);
    func_80076708(0x1B, stk1, 0);
    i = 0;
    while ((r = func_800766C0(0, stk3)) != 1 && ++i < 10) {
        func_80076708(0x1B, stk1, 0);
    }
    if (r != 1) {
        if (stk3[0] & 0x10) {
            return 0x10;
        }
        if ((stk3[0] & 1) && (stk3[1] & 0x40)) {
            func_80056C8C(D_8008E4B4);
            return 1;
        }
        t = stk3[0] & 2;
        return t != 0;
    }
    func_80076708(9, 0, 0);
    func_80076AE4(stk2, 0x200);
    r = compare_strings_n_nullsafe(stk2 + 1, D_8008E4C4, 5);
    if (r) {
        return 1;
    }
    return 2;
}
#endif

#if N2O_FUNCTION == 0x8007985C
// 0x8007985C
typedef struct {
    s32 w0;
    u16 h4;
    u16 h6;
    s32 w8;
    volatile s32 wC;
    s32 w10;
    s32 w14;
    u16 arr[24];
} Unk248;
extern s32 D_8008A198;
extern s32 D_8008A19C;
extern s32 D_8008A1A0;
extern s32 D_8008A1A4;
extern s32 D_8008A1A8;
extern s32 D_8008A5F8;
extern s32 D_8008A628;
extern s32 D_8008A66C;
extern s32 D_8008A670;
extern s32 D_8008A67C;
extern void func_80071FEC(void);
extern void func_80079944(void);
extern s32 func_800799BC(s32);
extern void func_8007A2C8(s32, s32, s32);
void func_8007985C(s32 arg0) {
    unsigned long val2;
    s32 *ptr;
    Unk248 *ptr2;
    s32 i;
    u16 *p;
    Unk248 *s;
    s32 tmp;
    u8 *ptr3;
    s32 val3;
    int pad2;
    int pad;
    int val4;
    int val5;
    Unk248 *ptr4;
    func_80071FEC();

    func_800799BC(arg0);

    if (arg0 == 0) {
        u16 val = 0xC000;
        i = 0x17;
        ptr3 = (u8 *)func_8008A1B0;
        p = (u16 *)(ptr3 + 0x46);
        do {
            *(p--) = val;
            i--;
        } while (i >= 0);
    }
    ptr = func_8008A1B0;
    { func_80079944(); }
    val3 = arg0;
    p = ptr;
    s = (Unk248 *)p;
    s = (Unk248 *)(((s32)s) + arg0);
    s = ((s32)s) - val3;
    tmp = D_8008A67C;
    D_8008A1A0 = 0;
    D_8008A1A4 = 0;
    pad = 0;
    s->w0 = 0;
    ptr4 = s;
    val4 = 0;
    s->h4 = pad;
    ptr4->h6 = 0;
    s->w8 = pad;
    s->wC = val4;
    D_8008A1A8 = tmp;
    { func_8007A2C8(0xD1, tmp, pad); }
    val5 = pad;
    val2 = val4;
    D_8008A66C = val5;
    D_8008A670 = val2;
    gAllocatorBlockTable = val2;
    D_8008A19C = val5;
    D_8008A628 = val2;
    D_8008A198 = pad;
    ((Unk248 *)ptr)->w14 = val5;
    ptr2 = (Unk248 *)ptr;
    ptr2->w10 = val2;
    D_8008A5F8 = val5;
}
#endif

#if N2O_FUNCTION == 0x80079944
// 0x80079944
s32 func_80071CEC(s32, s32, s32, s32);
s32 func_80071D1C(s32);
s32 func_80071D3C();
s32 func_80071D4C();
s32 func_8007A4FC(void *);
s32 func_80071CFC(s32);
s32 func_80071D2C(s32);
extern s32 D_8008A194;
extern s32 D_8008A5FC;
extern s32 D_8008A644;
extern s32 D_8008A648;
extern s32 D_8008A634;
extern s32 D_8008A66C;
extern s32 D_8008A670;
extern void *gAllocatorBlockTable;
extern char func_80079C3C[];

void func_80079944(void) {
    if (D_8008A5FC == 0) {
        D_8008A5FC = 1;
        func_80071D3C();
        func_8007A4FC(func_80079C3C + 0x1C0);
        D_8008A194 = func_80071CEC(0xF0000009, 0x20, 0x2000, 0);
        func_80071D1C(D_8008A194);
        func_80071D4C();
    }
}

void func_8007A494(void) {
    volatile s32 i;
    volatile s32 x;
    x = 0xD;
    for (i = 0; i < 0x3C; i++) {
        x = x * 0xD;
    }
}

void func_8007A54C(void) {
    if (D_8008A5FC == 1) {
        D_8008A5FC = 0;
        func_80071D3C();
        D_8008A644 = 0;
        D_8008A648 = 0;
        func_8007A4FC(0);
        func_80071CFC(D_8008A194);
        func_80071D2C(D_8008A194);
        func_80071D4C();
    }
}

s32 func_8007A5CC(s32 a, s32 *b) {
    s32 r = a;
    if (r <= 0) return 0;
    b[0] = 0x40001010;
    gAllocatorBlockTable = b;
    D_8008A670 = 0;
    D_8008A66C = r;
    b[1] = (0x10000 << D_8008A634) - 0x1010;
    return r;
}
#endif

#if N2O_FUNCTION == 0x800799BC
// 0x800799BC
void func_8007A494(void);
s32 func_800799BC(s32 reset_mode);
extern s32 *D_8008A61C;
extern volatile u16 *_spu_RXX;
extern s16 D_8008A624;
extern s32 D_8008A628;
extern s32 D_8008A62C;
extern s32 D_8008A630;
extern s32 D_8008A634;
extern s32 D_8008A638;
extern s32 D_8008A63C;
extern s32 D_8008A640;
extern volatile s32 D_8008A644;
extern volatile s32 D_8008A648;
extern u8 D_8008A64C[];
extern volatile s16 D_800951C4[];
extern char D_8008E4D4[];
extern char D_8008E4E4[];
void func_8007A494(void);
void func_80056C8C(char *, char *);
void func_80079C3C(u8 *, s32);
s32 func_800799BC(s32 arg0) {
    unsigned long aux1;
    int aux2;
    unsigned char aux3;
    unsigned int timeout;
    s32 ret;
    s32 i;
    int aux4;
    s32 aux5;
    *D_8008A61C = (*D_8008A61C) | 0xB0000;
    D_8008A628 = 0;
    D_8008A62C = 0;
    D_8008A624 = 0;
    _spu_RXX[0xC0] = 0;
    _spu_RXX[0xC1] = 0;
    _spu_RXX[0xD5] = 0;

    func_8007A494();
    _spu_RXX[0xC0] = 0;

    _spu_RXX[0xC1] = 0;
    timeout = 0;
    while (_spu_RXX[0xD7] & 0x7FF) {
        timeout++;
        if (timeout > 0xF00U) {
            /* FAKE: do { } while (0) wrapper kept: removing it changes the compiled code */
            do {
                func_80056C8C(D_8008E4D4, D_8008E4E4);
            } while (0);
            { break; }
        }
    }

    D_8008A630 = 2;
    D_8008A634 = 3;
    D_8008A638 = 8;
    aux1 = 0;
    i = 0xC3;
    D_8008A63C = 7;
    _spu_RXX[0xD6] = 4;
    _spu_RXX[0xC2] = 0;
    _spu_RXX[i] = 0;
    aux3 = aux1;
    _spu_RXX[0xC6] = 0xFFFF;
    _spu_RXX[0xC7] = (aux1 = 0xFFFF);
    _spu_RXX[0xCC] = aux3;
    ret = (int)0xCD;
    _spu_RXX[(int)((unsigned short)ret)] = 0;
    for (i = 0; i < 10; i++) {
        D_800951C4[i] = 0;
    }

    if (arg0 == 0) {
        D_8008A624 = 0x200;
        i = 0xCB;
        _spu_RXX[0xC8] = 0;
        _spu_RXX[0xC9] = 0;
        aux4 = 0xCA;
        _spu_RXX[aux4] = 0;
        _spu_RXX[i] = 0;
        _spu_RXX[0xD8 & 0xFFFFFFFF] = 0;
        _spu_RXX[0xD9] = 0;
        _spu_RXX[0xDA] = 0;
        _spu_RXX[0xDB] = 0;
        ret = 0;
        func_80079C3C(D_8008A64C, 0x10);
        for (i = 0; i < 24; i++) {
            _spu_RXX[((i << 1) << 2) + (ret = 0)] = ret;
            _spu_RXX[(i << 3) - (-1)] = 0;
            _spu_RXX[(i << 3) + 2] = 0x3FFF;
            _spu_RXX[(aux5 = (i << 1) << 2) + 3] = 0x200;
            _spu_RXX[(i << 3) + 4] = 0;
            aux2 = i << 2;
            _spu_RXX[(aux2 << 1) + 5] = 0;
        }

        _spu_RXX[0xC4] = 0xFFFF;
        _spu_RXX[0xC5] = 0xFF;
        func_8007A494();
        func_8007A494();
        func_8007A494();
        func_8007A494();
        _spu_RXX[0xC6] = 0xFFFF;
        _spu_RXX[0xC7] = 0xFF;
        func_8007A494();
        func_8007A494();
        func_8007A494();
        func_8007A494();
    }
    ret = 0;
    if (D_8008E4E4) {
        D_8008A640 = 1;
        aux2 = 0;
        _spu_RXX[0xD5] = 0xC000;
        D_8008A644 = aux2;
        D_8008A648 = aux2;
        return aux2;
    } else {
        D_8008A640 = 1;
        aux2 = 0;
        _spu_RXX[0xD5] = 0xC000;
        D_8008A644 = aux2;
        D_8008A648 = aux2;
        return aux2;
    }
}
#endif

#if N2O_FUNCTION == 0x80079C3C
// 0x80079C3C
extern Unk092 *_spu_RXX;
extern u16 D_8008A624;
extern char D_8008E4D4[];
extern char D_8008E4F4[];
extern char D_8008E508[];
extern void func_8007A494();
extern void func_80056C8C();
void func_80079C3C(u16 *input, u32 n) {
    int aux1;
    u16 *src;
    int aux2;
    int aux3;
    u16 aux4;
    s32 i;
    int aux5;
    int aux6;
    u32 j;
    s32 cnt;
    register u16 t;
    register u16 idx;
    src = input;
    idx = 0x7FF;
    idx = _spu_RXX->r1AE & idx;
    _spu_RXX->r1A6 = D_8008A624;
    func_8007A494();
    while (n != 0) {
        cnt = 0x40;
        if (n < 0x41) {
            cnt = n;
        }
        aux1 = 0;
        for (i = aux1; i < cnt; i += 2) {
            _spu_RXX->r1A8 = *(src++);
        }

        t = _spu_RXX->r1AA;
        _spu_RXX->r1AA = (t & 0xFFCF) | 0x10;
        func_8007A494();
        j = _spu_RXX->r1AE;
        if (j & 0x400) {
            j = (aux2 = 0);
            while (1) {
                j++;
                if (j >= 0xF01) {
                    func_80056C8C(D_8008E4D4, D_8008E4F4);
                    break;
                }
                if (!(_spu_RXX->r1AE & 0x400)) {
                    break;
                }
            }
        }
        aux3 = cnt;
        func_8007A494();
        n = n - aux3;
        func_8007A494();
    }

    t = _spu_RXX->r1AA;
    j = 0;
    _spu_RXX->r1AA = (aux4 = t) & 0xFFCF;
    aux3 = 0xFFFF;
    aux6 = (_spu_RXX->r1AE & 0x7FF) != idx;
    if (aux6) {
        while (1) {
            cnt = idx;
            j++;
            if (j >= 0xF01) {

                func_80056C8C(D_8008E4D4, D_8008E508);
                break;
            }
            aux5 = 0x7FF;
            aux1 = _spu_RXX->r1AE;
            aux1 = aux1 & aux5;
            if (aux1 == (cnt & aux3)) {
                break;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80079EB8
// 0x80079EB8
extern Unk077 *_spu_RXX;
extern vs32 *D_8008A610;
extern vs32 *D_8008A614;
extern vs32 *D_8008A618;
extern s32 D_8008A65C;
void func_8007A46C(void);
void func_8007A494(void);

void func_80079EB8(s32 a, s16 b, s32 c) {
    _spu_RXX->a6 = b;
    func_8007A494();
    _spu_RXX->aa |= 0x30;
    func_8007A494();
    func_8007A46C();
    *D_8008A610 = a;
    *D_8008A614 = (c << 16) | 0x10;
    D_8008A65C = 1;
    *D_8008A618 = 0x1000200;
}
#endif

#if N2O_FUNCTION == 0x8007A1E0
// 0x8007A1E0
extern u16 D_8008A624;
extern s32 D_8008A628;
extern s32 D_8008A634;
void func_80079C3C(s32, s32);
void func_80079F60();

s32 func_8007A1E0(s32 a, s32 b) {
    if (D_8008A628 == 0) {
        func_80079F60(2, D_8008A624 << D_8008A634);
        func_80079F60(1);
        func_80079F60(3, a, b);
    } else {
        func_80079C3C(a, b);
    }
    return b;
}
#endif

#if N2O_FUNCTION == 0x8007A264
// 0x8007A264
extern u16 D_8008A624;
extern s32 D_8008A634;
void func_80079F60();

s32 func_8007A264(s32 a, s32 b) {
    func_80079F60(2, D_8008A624 << D_8008A634);
    func_80079F60(0);
    func_80079F60(3, a, b);
    return b;
}
#endif

#if N2O_FUNCTION == 0x8007A2C8
// 0x8007A2C8
extern u8 *_spu_RXX;

void func_8007A2C8(s32 a, u32 b, s32 c) {
    if (c == 0) {
        *(u16 *)(_spu_RXX + a * 2) = b;
    } else {
        *(u16 *)(_spu_RXX + a * 2) = b >> D_8008A634;
    }
}
#endif

#if N2O_FUNCTION == 0x8007A444
// 0x8007A444

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 *D_8008A620;

void func_8007A444(void) {
    *D_8008A620 = (*D_8008A620 & 0xF0FFFFFF) | 0x20000000;
}
#endif

#if N2O_FUNCTION == 0x8007A46C
// 0x8007A46C

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 *D_8008A620;

void func_8007A46C(void) {
    *D_8008A620 = (*D_8008A620 & 0xF0FFFFFF) | 0x22000000;
}
#endif

#if N2O_FUNCTION == 0x8007A494
// 0x8007A494
s32 func_80071D3C();
s32 func_80071D4C();
s32 func_8007A4FC(void *);
s32 func_80071CFC(s32);
s32 func_80071D2C(s32);
extern s32 D_8008A194;
extern s32 D_8008A5FC;
extern s32 D_8008A644;
extern s32 D_8008A648;
extern s32 D_8008A634;
extern s32 D_8008A66C;
extern s32 D_8008A670;
extern void *gAllocatorBlockTable;

void func_8007A494(void) {
    volatile s32 i;
    volatile s32 x;
    x = 0xD;
    i = 0;
    while (i < 0x3C) {
        x = x * 0xD;
        i = i + 1;
    }
}

void func_8007A54C(void) {
    if (D_8008A5FC == 1) {
        D_8008A5FC = 0;
        func_80071D3C();
        D_8008A644 = 0;
        func_8007A4FC((void *)(D_8008A648 = 0));
        func_80071CFC(D_8008A194);
        func_80071D2C(D_8008A194);
        func_80071D4C();
    }
}

s32 func_8007A5CC(s32 a, s32 *b) {
    s32 r = a;
    if (r > 0) {
        b[0] = 0x40001010;
        gAllocatorBlockTable = b;
        D_8008A670 = 0;
        D_8008A66C = r;
        b[1] = (0x10000 << D_8008A634) - 0x1010;
    } else {
        r = 0;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x8007A4FC
// 0x8007A4FC

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8007204C(M2C_UNK, s32);                /* extern */

void func_8007A500(s32 arg0) {
    func_8007204C(4, arg0);
}
#endif

#if N2O_FUNCTION == 0x8007A52C
// 0x8007A52C

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8007985C(M2C_UNK);                     /* extern */

void func_8007A52C(void) {
    func_8007985C(0);
}
#endif

#if N2O_FUNCTION == 0x8007A54C
// 0x8007A54C
s32 func_80071CFC(s32);
s32 func_80071D2C(s32);
s32 func_80071D3C(void);
s32 func_80071D4C(void);
s32 func_8007A4FC(s32);
void func_8007A54C(void) {
    if (D_8008A5FC == 1) {
        D_8008A5FC = 0;
        func_80071D3C();
        *(volatile s32 *)&D_8008A644 = 0;
        *(volatile s32 *)&D_8008A648 = 0;
        func_8007A4FC(0);
        func_80071CFC(D_8008A194);
        func_80071D2C(D_8008A194);
        func_80071D4C();
    }
}
#endif

#if N2O_FUNCTION == 0x8007A5CC
// 0x8007A5CC
extern s32 D_8008A634;
extern s32 D_8008A66C;
extern s32 D_8008A670;
extern void *gAllocatorBlockTable;

s32 func_8007A5CC(s32 a, s32 *b) {
    s32 r = a;
    s32 s;
    if (r > 0) {
        s = D_8008A634;
        b[0] = 0x40001010;
        gAllocatorBlockTable = b;
        D_8008A670 = 0;
        D_8008A66C = r;
        b[1] = (0x10000 << s) - 0x1010;
        return r;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8007A62C
// 0x8007A62C
typedef struct { u32 flags; u32 size; } Unk057;
extern s32 D_8008A1A4;
extern s32 D_8008A1A8;
extern s32 D_8008A63C;
extern s32 D_8008A66C;
extern s32 D_8008A670;
#define TBL ((Unk057 *)gAllocatorBlockTable)
void func_8007A8FC();
u32 func_8007A62C(s32 size) {
    s32 i = 0;
    s32 found = -1;
    s32 slack;
    Unk057 *b;
    Unk057 *n;
    if (D_8008A1A4 == 0) slack = 0;
    else slack = (0x10000 - D_8008A1A8) << D_8008A634;
    if (size & ~D_8008A63C) size += D_8008A63C;
    size >>= D_8008A634;
    size <<= D_8008A634;
    if (TBL[0].flags & 0x40000000) found = 0;
    else {
        func_8007A8FC();
        if (i < D_8008A66C) {
            do {
                if ((TBL[i].flags & 0x40000000) || ((TBL[i].flags & 0x80000000) && TBL[i].size >= size)) {
                    found = i; break;
                }
                i++;
            } while (i < D_8008A66C);
        }
    }
    if (found == -1) return -1;
    b = (Unk057*)((found << 3) + (u32)gAllocatorBlockTable);
    if (b->flags & 0x40000000) {
        s32 k;
        if (found >= D_8008A66C) return -1;
        if (b->size - slack < size) return -1;
        k = found + 1;
        n = (Unk057*)((k << 3) + (u32)gAllocatorBlockTable);
        n->flags = ((*(volatile u32 *)&b->flags & 0x0FFFFFFF) + size) | 0x40000000;
        n->size = b->size - size;
        D_8008A670 = k;
        b->size = size;
        b->flags = b->flags & 0x0FFFFFFF;
        func_8007A8FC();
        return TBL[found].flags;
    } else {
        unsigned old = b->size;
        if (size < old && D_8008A670 < D_8008A66C) {
            u32 new_flags = b->flags + size;
            Unk057 *m = (Unk057*)((D_8008A670 << 3) + (u32)gAllocatorBlockTable);
            u32 f = m[0].flags;
            u32 s = m[0].size;
            m->flags = new_flags | 0x80000000;
            m->size = old - size;
            D_8008A670++;
            m[1].flags = f;
            m[1].size = s;
        }
        TBL[found].size = size;
        TBL[found].flags = TBL[found].flags & 0x0FFFFFFF;
        func_8007A8FC();
        return TBL[found].flags;
    }
}
#endif

#if N2O_FUNCTION == 0x8007A8FC
// 0x8007A8FC
extern s32 D_8008A670;
void func_8007A8FC(void) {
    s32 i;
    s32 j;
    s32 n;
    u32 t;
    u32 k;
    i = 0;
    if (D_8008A670 >= 0) {
        u32 sign = 0x80000000;
        unsigned int empty = 0x2FFFFFFF;
        u32 mask = 0x0FFFFFFF;
        Unk064 *base = (Unk064 *)gAllocatorBlockTable;
        n = D_8008A670;
        for (; i <= n;) {
            if (base[i].a & sign) {
                j = i + 1;
                {
                    Unk064 *scanp = (Unk064 *)((j * 8) + ((u32)base));
                scan:
                    if ((scanp++)->a == empty) {
                        j++;
                        goto scan;
                    }
                }
                if ((base[j].a & sign) && ((base[j].a & mask) == ((base[i].a & mask) + base[i].b))) {
                    /* FAKE: do { } while (0) wrapper kept: removing it changes the compiled code */
                    do {
                        base[j].a = empty;
                    } while (0);
                    base[i].b = base[i].b + base[j].b;
                    continue;
                }
            }
            i++;
        }
    }
    for (i = 0; i <= D_8008A670; i++) {
        if (((Unk064 *)gAllocatorBlockTable)[i].b == 0) {
            ((Unk064 *)gAllocatorBlockTable)[i].a = 0x2FFFFFFF;
        }
    }

    for (i = 0; i <= D_8008A670; i++) {
        if (((Unk064 *)gAllocatorBlockTable)[i].a & 0x40000000) {
            break;
        }
        for (j = i + 1; j <= D_8008A670; j++) {
            if (((Unk064 *)gAllocatorBlockTable)[j].a & 0x40000000) {
                break;
            }
            if ((((Unk064 *)gAllocatorBlockTable)[j].a & 0x0FFFFFFF) <
                (((Unk064 *)gAllocatorBlockTable)[i].a & 0x0FFFFFFF)) {
                t = ((Unk064 *)gAllocatorBlockTable)[i].a;
                k = ((Unk064 *)gAllocatorBlockTable)[i].b;
                ((Unk064 *)gAllocatorBlockTable)[i].a = ((Unk064 *)gAllocatorBlockTable)[j].a;
                ((Unk064 *)gAllocatorBlockTable)[i].b = ((Unk064 *)gAllocatorBlockTable)[j].b;
                ((Unk064 *)gAllocatorBlockTable)[j].a = t;
                ((Unk064 *)gAllocatorBlockTable)[j].b = k;
            }
        }
    }

    for (i = 0; i <= D_8008A670; i++) {
        if (((Unk064 *)gAllocatorBlockTable)[i].a & 0x40000000) {
            break;
        }
        if (((Unk064 *)gAllocatorBlockTable)[i].a == 0x2FFFFFFF) {
            Unk064 *last = (Unk064 *)((D_8008A670 * 8) + ((u32)gAllocatorBlockTable));
            ((Unk064 *)gAllocatorBlockTable)[i].a = last->a;
            ((Unk064 *)gAllocatorBlockTable)[i].b = last->b;
            D_8008A670 = i;
            break;
        }
    }

    for (i = D_8008A670 - 1; i >= 0; i--) {
        if (!(((Unk064 *)gAllocatorBlockTable)[i].a & 0x80000000)) {
            break;
        }
        ((Unk064 *)gAllocatorBlockTable)[i].a = (((Unk064 *)gAllocatorBlockTable)[i].a & 0x0FFFFFFF) | 0x40000000;
        ((Unk064 *)gAllocatorBlockTable)[i].b =
            ((Unk064 *)gAllocatorBlockTable)[i].b + ((Unk064 *)gAllocatorBlockTable)[D_8008A670].b;
        D_8008A670 = i;
    }
}
#endif

#if N2O_FUNCTION == 0x8007ACCC
// 0x8007ACCC
s32 func_8007ACCC(u32 a) {
    u32 *p, *q;
    u32 f;
    u32 m1, m2, m3;
    p = gAllocatorBlockTable;
    if (p == 0) {
        return 0;
    }
    m1 = 0x80000000; m2 = 0x40000000; m3 = 0x0FFFFFFF;
    q = p;
    for (;; q += 2) {
        f = q[0];
        if (f & m1) {
            continue;
        }
        if (f & m2) {
            break;
        }
        f &= m3;
        if (f >= a) {
            return 1;
        }
        if (a < f + q[1]) {
            return 1;
        }
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8007AD4C
// 0x8007AD4C
s32 func_8007AD4C(u32 a) {
    u32 *p, *q;
    u32 f;
    u32 m1, m2, m3;
    a = a << D_8008A634;
    p = gAllocatorBlockTable;
    if (p == 0) {
        return 0;
    }
    m1 = 0x80000000; m2 = 0x40000000; m3 = 0x0FFFFFFF;
    q = p;
    for (;; q += 2) {
        f = q[0];
        if (f & m1) {
            continue;
        }
        if (f & m2) {
            break;
        }
        f &= m3;
        if (f >= a) {
            return 1;
        }
        if (a < f + q[1]) {
            return 1;
        }
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8007B2BC
// 0x8007B2BC
extern void *_spu_RXX;

void func_8007B2BC(Unk180 *arg0) {
    s32 flags;
    s32 is_zero;

    flags = *(s32 *)arg0;
    is_zero = (flags == 0);

    if (is_zero || (flags & 1)) {
        ((Unk147 *)_spu_RXX)->unk1C0 = arg0->unk4;
    }
    if (is_zero || (flags & 2)) {
        ((Unk147 *)_spu_RXX)->unk1C2 = arg0->unk6;
    }
    if (is_zero || (flags & 4)) {
        ((Unk147 *)_spu_RXX)->unk1C4 = arg0->unk8;
    }
    if (is_zero || (flags & 8)) {
        ((Unk147 *)_spu_RXX)->unk1C6 = arg0->unkA;
    }
    if (is_zero || (flags & 0x10)) {
        ((Unk147 *)_spu_RXX)->unk1C8 = arg0->unkC;
    }
    if (is_zero || (flags & 0x20)) {
        ((Unk147 *)_spu_RXX)->unk1CA = arg0->unkE;
    }
    if (is_zero || (flags & 0x40)) {
        ((Unk147 *)_spu_RXX)->unk1CC = arg0->unk10;
    }
    if (is_zero || (flags & 0x80)) {
        ((Unk147 *)_spu_RXX)->unk1CE = arg0->unk12;
    }
    if (is_zero || (flags & 0x100)) {
        ((Unk147 *)_spu_RXX)->unk1D0 = arg0->unk14;
    }
    if (is_zero || (flags & 0x200)) {
        ((Unk147 *)_spu_RXX)->unk1D2 = arg0->unk16;
    }
    if (is_zero || (flags & 0x400)) {
        ((Unk147 *)_spu_RXX)->unk1D4 = arg0->unk18;
    }
    if (is_zero || (flags & 0x800)) {
        ((Unk147 *)_spu_RXX)->unk1D6 = arg0->unk1A;
    }
    if (is_zero || (flags & 0x1000)) {
        ((Unk147 *)_spu_RXX)->unk1D8 = arg0->unk1C;
    }
    if (is_zero || (flags & 0x2000)) {
        ((Unk147 *)_spu_RXX)->boxMinX = arg0->unk1E;
    }
    if (is_zero || (flags & 0x4000)) {
        ((Unk147 *)_spu_RXX)->unk1DC = arg0->unk20;
    }
    if (is_zero || (flags & 0x8000)) {
        ((Unk147 *)_spu_RXX)->unk1DE = arg0->unk22;
    }
    if (is_zero || (flags & 0x10000)) {
        ((Unk147 *)_spu_RXX)->unk1E0 = arg0->unk24;
    }
    if (is_zero || (flags & 0x20000)) {
        ((Unk147 *)_spu_RXX)->unk1E2 = arg0->unk26;
    }
    if (is_zero || (flags & 0x40000)) {
        ((Unk147 *)_spu_RXX)->unk1E4 = arg0->unk28;
    }
    if (is_zero || (flags & 0x80000)) {
        ((Unk147 *)_spu_RXX)->unk1E6 = arg0->unk2A;
    }
    if (is_zero || (flags & 0x100000)) {
        ((Unk147 *)_spu_RXX)->unk1E8 = arg0->unk2C;
    }
    if (is_zero || (flags & 0x200000)) {
        ((Unk147 *)_spu_RXX)->unk1EA = arg0->unk2E;
    }
    if (is_zero || (flags & 0x400000)) {
        ((Unk147 *)_spu_RXX)->unk1EC = arg0->unk30;
    }
    if (is_zero || (flags & 0x800000)) {
        ((Unk147 *)_spu_RXX)->unk1EE = arg0->unk32;
    }
    if (is_zero || (flags & 0x01000000)) {
        ((Unk147 *)_spu_RXX)->unk1F0 = arg0->unk34;
    }
    if (is_zero || (flags & 0x02000000)) {
        ((Unk147 *)_spu_RXX)->unk1F2 = arg0->unk36;
    }
    if (is_zero || (flags & 0x04000000)) {
        ((Unk147 *)_spu_RXX)->unk1F4 = arg0->unk38;
    }
    if (is_zero || (flags & 0x08000000)) {
        ((Unk147 *)_spu_RXX)->unk1F6 = arg0->unk3A;
    }
    if (is_zero || (flags & 0x10000000)) {
        ((Unk147 *)_spu_RXX)->unk1F8 = arg0->unk3C;
    }
    if (is_zero || (flags & 0x20000000)) {
        ((Unk147 *)_spu_RXX)->boxMinZ = arg0->unk3E;
    }
    if (is_zero || (flags & 0x40000000)) {
        ((Unk147 *)_spu_RXX)->unk1FC = arg0->unk40;
    }
    if (is_zero || (flags < 0)) {
        ((Unk147 *)_spu_RXX)->unk1FE = arg0->unk42;
    }
}
#endif

#if N2O_FUNCTION == 0x8007B78C
// 0x8007B78C

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_8007AD4C(s32);                             /* extern */
extern s32 D_8008A1A4;
extern s32 D_8008A1A8;

s32 func_8007B78C(s32 arg0) {
    if ((arg0 != 0) && (func_8007AD4C(D_8008A1A8) == 0)) {
        D_8008A1A4 = 1;
        return 1;
    }
    D_8008A1A4 = 0;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8007B7DC
// 0x8007B7DC
extern s32 func_8007B80C();

s32 func_8007B7DC(s32 a, s32 b) {
    return func_8007B80C(a, b, 0xCC, 0xCD);
}
#endif

#if N2O_FUNCTION == 0x8007BACC
// 0x8007BACC
extern s32 func_80079F60();
extern s32 func_8007AD4C(s32);
extern void func_8007BC6C(s32);
extern s32 D_8008A194;
extern char D_8008A1F8[];
extern s32 D_8008A628;
extern s32 D_8008A634;
extern volatile s32 D_8008A644;
extern s32 D_8008A67C[];

s32 func_8007BACC(u32 arg0) {
    volatile s32 stk1 = 0;
    u32 s1, s2;
    s32 s3, s4, s5 = 0;

    if (arg0 >= 10 || func_8007AD4C(D_8008A67C[arg0]) != 0) {
        return -1;
    }
    if (arg0 == 0) {
        s1 = 0x10 << D_8008A634;
        s2 = 0xFFF0 << D_8008A634;
    } else {
        s32 a = D_8008A67C[arg0];
        s1 = (0x10000 - a) << D_8008A634;
        s2 = a << D_8008A634;
    }
    s4 = D_8008A628;
    if (s4 == 1) {
        D_8008A628 = 0;
        s5 = 1;
    }
    s3 = 1;
    if (D_8008A644 != 0) {
        stk1 = D_8008A644;
        D_8008A644 = 0;
    }
    do {
        arg0 = 0x400;
        if (s1 < 0x401U) {
            arg0 = s1;
            s3 = 0;
        }
        func_80079F60(2, s2);
        func_80079F60(1);
        func_80079F60(3, D_8008A1F8, arg0);
        func_8007BC6C(D_8008A194);
        s1 -= 0x400;
        s2 += 0x400;
    } while (s3 != 0);
    if (s5 != 0) {
        D_8008A628 = s4;
    }
    if (stk1 != 0) {
        D_8008A644 = stk1;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8007BC7C
// 0x8007BC7C
extern s32 D_8008A198;
extern s32 D_8008A5F8;
extern u8 *_spu_RXX;
extern u16 D_800951C4[];
extern s32 func_8008A1B0[];
/* FAKE: permuter: volatile locals force loads/stores; volatile casts of locals/fields force loads/stores */
s32 func_8007BC7C(s32 arg0, s32 arg1) {
    u8 *ptr;
    u8 *ptr2;
    s32 val;
    volatile u16 *ptr3;
    u8 *ptr4;
    volatile u16 *ptr5;
    unsigned val2;
    u32 hi;
    u8 *ptr6;
    arg1 &= 0xFFFFFF;
    hi = (u32)arg1;
    hi = hi >> 16;
    ptr4 = (u8 *)func_8008A1B0;
    switch (arg0) {
    case 1:
        if (1 & D_8008A5F8) {
            volatile u16 *p = D_800951C4;
            p = (volatile u16 *)(((s32)p) + arg1);
            p = (volatile u16 *)(((s32)p) - arg1);
            p[0] = arg1;
            p[1] = hi;
            *((volatile s32 *)(ptr4 + 0x14)) |= 1;
            *((volatile s32 *)(ptr4 + 0x10)) |= arg1;
            if (p[2] & arg1) {
                p[2] &= ~arg1;
            }
            if (p[3] & hi) {
                p[3] &= ~hi;
            }
        } else {
            u32 v = D_8008A198 | arg1;
            ptr5 = (volatile u16 *)(_spu_RXX + 0x188);
            ptr6 = _spu_RXX;
            *ptr5 = arg1;
            ptr = ptr6;
            ptr3 = (volatile u16 *)(ptr + 0x18A);
            *ptr3 = hi;
            D_8008A198 = v;
        }
        break;

    case 0:
        if (D_8008A5F8 & 1) {
            volatile u16 *p = D_800951C4;
            u32 not_arg1;
            p = (volatile u16 *)(((s32)p) - arg1);
            p = (volatile u16 *)((unsigned)p + arg1);
            p[2] = arg1;
            p[3] = hi;
            *((volatile s32 *)(ptr4 + 0x14)) |= 1;
            ptr2 = (u8 *)func_8008A1B0;
            ptr2 = ptr2 + 0x10;
            not_arg1 = ~arg1;
            *((volatile s32 *)ptr2) &= not_arg1;
            if (p[0] & arg1) {
                p[0] &= not_arg1;
            }
            if (p[1] & hi) {
                p[1] &= ~hi;
            }
        } else {
            val = arg1;
            val2 = hi;
            *((volatile u16 *)(_spu_RXX + 0x18C)) = val;
            *((volatile u16 *)(_spu_RXX + 0x18E)) = val2;
            D_8008A198 = D_8008A198 & (~val);
        }
        break;
    }
}
#endif

#if N2O_FUNCTION == 0x8007BE3C
// 0x8007BE3C
void func_8007BE3C(s32 *p) {
    func_8007C40C(p);
    func_8007BC7C(1, *p);
}
#endif

#if N2O_FUNCTION == 0x8007BE6C
// 0x8007BE6C
extern s32 D_8008A640;
extern s32 D_8008A644;
extern s32 func_8007A1E0();

u32 func_8007BE6C(s32 arg0, u32 arg1) {
    if (arg1 > 0x7EFF0U) {
        arg1 = 0x7EFF0;
    }
    func_8007A1E0(arg0, arg1);
    if (D_8008A644 == 0) {
        D_8008A640 = 0;
    }
    return arg1;
}
#endif

#if N2O_FUNCTION == 0x8007BECC
// 0x8007BECC
extern u16 func_8007A30C(s32, s32);
extern volatile u16 D_8008A624;
extern volatile s32 D_8008A634;

s32 func_8007BECC(s32 a) {
    s32 r;
    if ((u32)(a - 0x1010) <= 0x7EFE8U) {
        u16 v = func_8007A30C(-1, a);
        D_8008A624 = v;
        r = D_8008A624 << D_8008A634;
    } else {
        r = 0;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x8007BF2C
// 0x8007BF2C
extern s32 D_8008A19C;
extern s32 D_8008A628;
void func_8007BF2C(s32 a) {
    s32 v;
    switch (a) {
    case 0: v = 0; break;
    case 1: v = 1; break;
    default: v = 0; break;
    }
    D_8008A19C = a;
    D_8008A628 = v;
}
#endif

#if N2O_FUNCTION == 0x8007BF5C
// 0x8007BF5C
u16 func_8007A30C(s32, s32);
s32 func_80071D0C(s32);
extern volatile u16 D_8008A624;
extern s32 D_8008A634;
extern s32 D_8008A194;
extern s32 D_8008A19C;
extern s32 D_8008A640;
extern s32 _spu_RXX;

s32 func_8007BECC(s32 a) {
    s32 r = 0;
    if ((u32)(a - 0x1010) <= 0x7EFE8U) {
        D_8008A624 = func_8007A30C(-1, a);
        r = D_8008A624 << D_8008A634;
    }
    return r;
}

s32 func_8007BF5C(s32 a) {
    s32 v;
    if (D_8008A19C == 1 || D_8008A640 == 1) {
        return 1;
    }
    v = func_80071D0C(D_8008A194);
    if (a == 1) {
        while (v == 0) {
            v = func_80071D0C(D_8008A194);
        }
        v = 1;
        D_8008A640 = v;
    } else if (v == 1) {
        D_8008A640 = v;
    }
    return v;
}

void func_8007C38C_set_table_entry_and_warmup(s32 a, s32 b, s32 c) {
    volatile s32 i;
    volatile s32 x;
    s16 *p = (s16 *)((a << 4) + _spu_RXX);
    p[0] = b & 0x7FFF;
    p[1] = c & 0x7FFF;
    x = 1;
    for (i = 0; i < 2; i++) {
        x = x * 0xD;
    }
}
#endif

#if N2O_FUNCTION == 0x8007C00C
// 0x8007C00C
typedef struct { s16 left; s16 right; } Unk245;
typedef struct { Unk245 volume; s32 reverb; s32 mix; } Unk244;
typedef struct { u32 mask; Unk245 mvol; Unk245 mvolmode; Unk245 mvolx; Unk244 cd; Unk244 ext; } Unk243;
extern volatile u16 *_spu_RXX;

void spu_set_common_attributes(Unk243 *attr)
{
    u32 mask;
    s32 all;
    u16 vl, vr;
    u32 ml, mr;
    s32 sl, sr;
    u16 u;

    vl = 0;
    vr = 0;
    mask = attr->mask;
    all = (mask == 0);

    if (all || (mask & 1)) {
        if (all || (mask & 4)) {
            switch (attr->mvolmode.left) {
            case 1: ml = 0x8000; break;
            case 2: ml = 0x9000; break;
            case 3: ml = 0xA000; break;
            case 4: ml = 0xB000; break;
            case 5: ml = 0xC000; break;
            case 6: ml = 0xD000; break;
            case 7: ml = 0xE000; break;
            case 0:
            default:
                vl = attr->mvol.left;
                ml = 0;
                break;
            }
        } else {
            vl = attr->mvol.left;
            ml = 0;
        }
        if (ml) {
            sl = attr->mvol.left;
            u = *(volatile u16 *)&attr->mvol.left;
            vl = 0x7F;
            if (sl < 0x80) {
                vl = 0;
                if (sl >= 0) {
                    if (u) vl = u;
                    else vl = u;
                }
            }
        }
        _spu_RXX[0xC0] = (vl & 0x7FFF) | ml;
    }

    if (all || (mask & 2)) {
        if (all || (mask & 8)) {
            switch (attr->mvolmode.right) {
            case 1: mr = 0x8000; break;
            case 2: mr = 0x9000; break;
            case 3: mr = 0xA000; break;
            case 4: mr = 0xB000; break;
            case 5: mr = 0xC000; break;
            case 6: mr = 0xD000; break;
            case 7: mr = 0xE000; break;
            case 0:
            default:
                vr = attr->mvol.right;
                mr = 0;
                break;
            }
        } else {
            vr = attr->mvol.right;
            mr = 0;
        }
        if (mr) {
            sr = attr->mvol.right;
            u = *(volatile u16 *)&attr->mvol.right;
            vr = 0x7F;
            if (sr < 0x80) {
                vr = 0;
                if (sr >= 0) {
                    if (u) vr = u;
                    else vr = u;
                }
            }
        }
        _spu_RXX[0xC1] = (vr & 0x7FFF) | mr;
    }

    if (all || (mask & 0x40)) _spu_RXX[0xD8] = attr->cd.volume.left;
    if (all || (mask & 0x80)) _spu_RXX[0xD9] = attr->cd.volume.right;
    if (all || (mask & 0x400)) _spu_RXX[0xDA] = attr->ext.volume.left;
    if (all || (mask & 0x800)) _spu_RXX[0xDB] = attr->ext.volume.right;

    if (all || (mask & 0x100)) {
        if (attr->cd.reverb == 0) _spu_RXX[0xD5] &= ~4;
        else _spu_RXX[0xD5] |= 4;
    }
    if (all || (mask & 0x200)) {
        if (attr->cd.mix == 0) _spu_RXX[0xD5] &= ~1;
        else _spu_RXX[0xD5] |= 1;
    }
    if (all || (mask & 0x1000)) {
        if (attr->ext.reverb == 0) _spu_RXX[0xD5] &= ~8;
        else _spu_RXX[0xD5] |= 8;
    }
    if (all || (mask & 0x2000)) {
        if (attr->ext.mix == 0) _spu_RXX[0xD5] &= ~2;
        else _spu_RXX[0xD5] |= 2;
    }
    u = 0;
}
#endif

#if N2O_FUNCTION == 0x8007C38C
// 0x8007C38C
extern s32 _spu_RXX;

void func_8007C38C_set_table_entry_and_warmup(s32 a, s32 b, s32 c) {
    volatile s32 i;
    volatile s32 x;
    volatile s16 *p;

    b &= 0x7FFF;
    p = (volatile s16 *)((a << 4) + _spu_RXX);
    p[0] = b;
    p[1] = c & 0x7FFF;

    x = 1;
    i = 0;
    while (i < 2) {
        x = x * 0xD;
        i = i + 1;
    }
}
#endif

#if N2O_FUNCTION == 0x8007CA98
// 0x8007CA98
u16 func_8007CA98(u16 a0, u16 a1, u16 a2, u16 a3) {
    s32 d;
    s32 ad;
    u32 m;
    s32 q;
    s32 r;
    s32 i;
    u32 s;
    int val;
    u32 k;
    u32 lo;
    u32 v;
    u32 f;
    u32 stk1;
    s32 n;
    s32 p0 = (a0 << 7) + a1;
    s32 p1 = (a2 << 7) + a3;
    d = p1 - p0;
    ad = d;
    if (d < 0) {
        i = d;
        ad = -i;
    }
    q = ad / 1536;
    r = ad % 1536;
    v = ((0, ((a2 << 7) + a3) - p0)) >= 0;
    if (v) {
        s = 0x1000 << q;
    } else {
        if (r != 0) {
            if (r) {
                if (r) {
                    q++;
                    r = 1536 - r;
                } else {
                    q++;
                    r = 1536 - r;
                }
            } else {

                q++;

                r = 1536 - r;
            }
        }
        s = 0x1000 >> q;
    }
    s = (u16)s;
    d = s;
    k = 0x103B;
    val = 0;
    lo = d << 12;
    ad = -d;
    i = val;
    m = r < 0 ? -r : r;
    n = m >> 5;
    f = m & 31;
    stk1 = d * k;
    if (n != 0) {
        do {
            p1 = d * (p0 = k);
            lo = p1;
            k *= 0x103B;
            k >>= 12;
            i++;
            stk1 = d * k;
        } while (i < n);
    }
    m = 0x3FFF;
    v = (lo + (((stk1 - lo) >> 5) * f)) >> 12;
    if (v >= 0x4000) {
        v = m;
    }
    return v;
}
#endif

#if N2O_FUNCTION == 0x8007CBD0
// 0x8007CBD0
u32 func_8007CBD0(s32 arg0,s32 arg1,s32 arg2) {
register s32 orig __asm__("$24")=arg0;
register s32 xcopy __asm__("$4");
register s32 nx __asm__("$6")=arg2;
register s32 hi __asm__("$3");
register s32 i __asm__("$10");
register s32 shift __asm__("$15");
register u32 scale __asm__("$14");
register u32 t __asm__("$8");
register u32 x __asm__("$6");
register u32 base __asm__("$12");
register u32 step __asm__("$9");
register u32 a __asm__("$11");
register u32 b __asm__("$7");
register s32 j __asm__("$4");
register s32 row __asm__("$13");
register s32 idx __asm__("$2"); u32 lo,up;
xcopy=nx; nx=~nx; hi=0; i=15; nx &=65535;
for(;i>=0;i--) if(!((nx>>i)&1)){hi=i;break;}
shift=hi-12; { register s32 one __asm__("$2")=1; scale=one<<hi; } t=4096; i=0; x=xcopy&65535;
for(;i<48;i++){
base=scale*t; t=t*4155; t>>=12;
j=0; row=i<<5; a=0; { register u32 product __asm__("$3")=scale*t; { register u32 delta __asm__("$2")=product-base; step=delta>>5; } } b=step;
for(;j<32;j++){
lo=base+a; up=base+b; lo>>=12; up>>=12;
if(x<lo){}else if(x<up){idx=row+j;goto done;}
b+=step;a+=step;
}}
idx=1536;
done:
{ register s32 q __asm__("$3"); register s32 rem __asm__("$4"); q=idx; if(idx<0) q=idx+127; q >>=7; rem=idx-q*128; idx=(orig&65535)+q; q=shift*12; idx+=q; q=(arg1&65535)+rem; return (idx<<8)|q; }
}
#endif

#if N2O_FUNCTION == 0x8007CCFC
// 0x8007CCFC
extern char *_spu_RXX;
register volatile s16 *store_ptr __asm__("$2");
void func_8007CCFC(int a, int b) {
store_ptr=(volatile s16 *)_spu_RXX;
store_ptr[0xC2]=a; store_ptr[0xC3]=b;
store_ptr=(volatile s16 *)((char *)func_8008A1B0+4);
store_ptr[0]=a; store_ptr[1]=b;
}
#endif

#if N2O_FUNCTION == 0x8007CD2C
// 0x8007CD2C
extern s32 D_80091490;
s32 func_8007CD2C(s32 arg0) {
    unsigned int val;
    unsigned int val2;
    int val3;
    unsigned int val4;
    s32 tmp1;
    int val6;
    s32 val7;
    unsigned int val8;
    s32 val9;
    unsigned int val10;
    unsigned int val11;
    unsigned int val12;
    s32 val13;
    val8 = (val8 = val);

    val13 = tmp1;
    if (val2 || val13) {
        val7 = (val7 = (unsigned int)D_80091490);

        tmp1 = val7;

    } else {
        val7 = (val7 = D_80091490);
        tmp1 = val7;
    }

    val12 = val8;
    if (val12) {

        val2 = tmp1;

        val9 = arg0;
    } else {
        val2 = tmp1;
        val9 = arg0;
    }

    val6 = val8;
    val8 = val6;
    val = val9;
    D_80091490 = val8;
    val4 = val2;
    val8 = val4;
    val6 = val8;
    val10 = val6;
    return val7 = val10;
}
#endif

#if N2O_FUNCTION == 0x8007CD44
// 0x8007CD44
extern void *D_8008A9AC;
extern s32 D_80091468;

/* FAKE: volatile locals force loads/stores */
void func_8007CD44(void)
{
    volatile s16 *p = (volatile s16 *)D_8008A9AC;
    p[5] = 0x40;
    p[7] = 0x88;
    p[4] = 0xD;
    p[5] = 0;
    func_8007CDB8(0xA);
    p[5] = 2;
    func_8007CDB8(0xA);
    p[5] = 0x2002;
    func_8007CDB8(0xA);
    p[5] = 0;
    D_80091468 = 0;
}
#endif

#if N2O_FUNCTION == 0x8007CDB8
// 0x8007CDB8
void func_8007CDB8(volatile s32 arg0)
{
    register s32 v __asm__("$2");
    register s32 ps __asm__("$14");
    register s32 pr __asm__("$15");
    register s32 ls __asm__("$24");
    register s32 lr __asm__("$25");
    v = arg0;
    ps = arg0;
    pr = ps - 1;
    *(s32 *)(void *)&arg0 = pr;
    if (v == 0) {
        return;
    }
    do {
        v = arg0;
        ls = arg0;
        lr = ls - 1;
        *(s32 *)(void *)&arg0 = lr;
    } while (v != 0);
}
#endif

#if N2O_FUNCTION == 0x8007DD30
// 0x8007DD30
void func_8007DD30(void) {
    D_80091454 = (char *)&func_8007D5AC + 0x6AC;
    D_80091458 = (char *)&func_8007D5AC + 0x73C;
    D_80091450 = 0;
    D_8009145C = 0;
}
#endif

#if N2O_FUNCTION == 0x8007DE2C
// 0x8007DE2C
/* cc-variant: slots */
extern volatile s32 *D_8008A9B0;
s32 func_8007DE2C(void) {
    volatile s32 *p;
    func_8007CD44();
    func_80071D3C();
    func_8007E01C(1, &D_80091450);
    func_8007E00C(1, &D_80091450);
    p = D_8008A9B0;
    p[0] = -2;
    p[1] |= 1;
    func_8007CD2C(0);
    func_80071FDC(3, 0);
    func_80071D4C();
    return 1;
}
#endif

#if N2O_FUNCTION == 0x8007DEAC
// 0x8007DEAC
/* cc-variant: slots */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80071D3C();                            /* extern */
M2C_UNK func_80071D4C();                            /* extern */
M2C_UNK func_80071FDC(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8007E01C(M2C_UNK, M2C_UNK *);          /* extern */

void func_8007DEAC(void) {
    func_80071D3C();
    func_80071FDC(3, 1);
    func_8007E01C(1, &D_80091450);
    func_80071D4C();
}
#endif

#if N2O_FUNCTION == 0x8007DEF0
// 0x8007DEF0

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_80091460;

void func_8007DEF0(void) {
    D_80091460 = 1;
}
#endif

#if N2O_FUNCTION == 0x8007DF00
// 0x8007DF00

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_80091460;

void func_8007DF00(void) {
    D_80091460 = 0;
}
#endif

#if N2O_FUNCTION == 0x8007DF0C
// 0x8007DF0C
/* cc-variant: slots */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8007DD64();                            /* extern */

void func_8007DF0C(void) {
    func_8007DD64();
}
#endif

#if N2O_FUNCTION == 0x8007DF2C
// 0x8007DF2C
/* cc-variant: slots */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8007DE2C();                            /* extern */

void func_8007DF2C(void) {
    func_8007DE2C();
}
#endif

#if N2O_FUNCTION == 0x8007DF4C
// 0x8007DF4C
/* cc-variant: slots */

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8007DEAC();                            /* extern */

void func_8007DF4C(void) {
    func_8007DEAC();
}
#endif

#if N2O_FUNCTION == 0x8007DF6C
// 0x8007DF6C
void func_8007DE0C(void);
void func_8007DF6C(void)
{
    func_8007DE0C();
}
#endif

#if N2O_FUNCTION == 0x8007DF8C
// 0x8007DF8C
void func_8007DF8C(void) {
    func_8007DEF0();
}
#endif

#if N2O_FUNCTION == 0x8007DFAC
// 0x8007DFAC
void func_8007DFAC(void) {
    func_8007DF00();
}
#endif

#if N2O_FUNCTION == 0x8007DFCC
// 0x8007DFCC
char *bzero_overlay_n2o(char *s, int n) {
    char *r = 0;
    if (s != 0) {
        r = s;
        if (n <= 0) {
            return 0;
        }
        do {
            *s++ = 0;
        } while (--n > 0);
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x8007E05C
// 0x8007E05C
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");

void func_8007E05C(void) {
    bios_entry = (void *)0xB0;
    bios_selector = 0x4F;
    goto *bios_entry;
}
#endif

#if N2O_FUNCTION == 0x8007E08C
// 0x8007E08C

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_8007E04C(s32, M2C_UNK, M2C_UNK);       /* extern */
M2C_UNK func_8007E06C();                            /* extern */

void func_8007E08C(s32 arg0) {
    func_8007E06C();
    func_8007E04C(arg0, 0x3F, 0);
}
#endif

#if N2O_FUNCTION == 0x8007E0CC
// 0x8007E0CC

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80071D3C();                            /* extern */
M2C_UNK func_80071D4C();                            /* extern */
M2C_UNK func_80071FCC(M2C_UNK);                     /* extern */
s32 func_8007E1A8();                                /* extern */
M2C_UNK func_8007E6CC_stub(s32);                         /* extern */
M2C_UNK func_8007E794();                            /* extern */
M2C_UNK func_8007E828();                            /* extern */
M2C_UNK func_8007E898();                            /* extern */

void func_8007E0CC(s32 arg0) {
    s32 var_s0;

    var_s0 = arg0;
    func_80071FCC(0);
    func_80071D3C();
    if (func_8007E1A8() == 0) {
        var_s0 = 0;
    }
    func_8007E6CC_stub(var_s0);
    func_8007E898();
    func_8007E794();
    func_8007E828();
    func_80071D4C();
}
#endif

#if N2O_FUNCTION == 0x8007E138
// 0x8007E138

#ifndef M2C_DEFINES
#define M2C_DEFINES
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

M2C_UNK func_80071D3C();                            /* extern */
M2C_UNK func_80071D4C();                            /* extern */
M2C_UNK func_80071FCC(M2C_UNK);                     /* extern */
M2C_UNK func_8007E6DC();                            /* extern */

void func_8007E138(void) {
    func_80071D3C();
    func_8007E6DC();
    func_80071FCC(0);
    func_80071D4C();
}
#endif

#if N2O_FUNCTION == 0x8007E170
// 0x8007E170
extern s32 func_8007E6EC();
extern s32 D_8007E8CC();
extern s32 D_8008A9CC;
void func_8007E170(void) {
    func_8007E6EC();
    D_8007E8CC();
}
void func_8007E19C(s32 a) {
    D_8008A9CC = a;
}
#endif

#if N2O_FUNCTION == 0x8007E19C
// 0x8007E19C
extern s32 D_8008A9CC;
void func_8007E19C(s32 arg0) {
    D_8008A9CC = arg0;
}
#endif

#if N2O_FUNCTION == 0x8007E1A8
// 0x8007E1A8
extern void func_8007E65C();
extern void func_80071D3C();
extern void func_8007E514();
extern void func_80071D4C();
extern void func_80071FCC();
extern void func_8007E350();
extern void func_8007E5B8();
extern void func_8007E4EC();
extern void func_8007E500();
extern void func_8007E3C8();

s32 func_8007E1A8(void) {
    return D_8008A9CC;
}

void func_8007E1B8(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4DC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

void func_8007E250(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4AC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

s32 func_8007E2E8(void) {
    func_8007E4BC();
    func_80071FCC(0);
    func_8007E4EC();
    return 1;
}

void func_8007E318(void) {
    func_8007E500();
    func_8007E4CC();
    func_8007E3C8();
    D_8008A9CC = 0;
}
#endif

#if N2O_FUNCTION == 0x8007E1B8
// 0x8007E1B8
extern void func_8007E65C();
extern void func_80071D3C();
extern void func_8007E514();
extern void func_80071D4C();
extern void func_80071FCC();
extern void func_8007E350();
extern void func_8007E5B8();
extern void func_8007E4EC();
extern void func_8007E500();
extern void func_8007E3C8();

s32 func_8007E1A8(void) {
    return D_8008A9CC;
}

void func_8007E1B8(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4DC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

void func_8007E250(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4AC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

s32 func_8007E2E8(void) {
    func_8007E4BC();
    func_80071FCC(0);
    func_8007E4EC();
    return 1;
}

void func_8007E318(void) {
    func_8007E500();
    func_8007E4CC();
    func_8007E3C8();
    D_8008A9CC = 0;
}
#endif

#if N2O_FUNCTION == 0x8007E250
// 0x8007E250
extern void func_8007E65C();
extern void func_80071D3C();
extern void func_8007E514();
extern void func_80071D4C();
extern void func_80071FCC();
extern void func_8007E350();
extern void func_8007E5B8();
extern void func_8007E4EC();
extern void func_8007E500();
extern void func_8007E3C8();

s32 func_8007E1A8(void) {
    return D_8008A9CC;
}

void func_8007E1B8(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4DC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

void func_8007E250(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4AC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

s32 func_8007E2E8(void) {
    func_8007E4BC();
    func_80071FCC(0);
    func_8007E4EC();
    return 1;
}

void func_8007E318(void) {
    func_8007E500();
    func_8007E4CC();
    func_8007E3C8();
    D_8008A9CC = 0;
}
#endif

#if N2O_FUNCTION == 0x8007E2E8
// 0x8007E2E8
extern void func_8007E65C();
extern void func_80071D3C();
extern void func_8007E514();
extern void func_80071D4C();
extern void func_80071FCC();
extern void func_8007E350();
extern void func_8007E5B8();
extern void func_8007E4EC();
extern void func_8007E500();
extern void func_8007E3C8();

s32 func_8007E1A8(void) {
    return D_8008A9CC;
}

void func_8007E1B8(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4DC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

void func_8007E250(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4AC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

s32 func_8007E2E8(void) {
    func_8007E4BC();
    func_80071FCC(0);
    func_8007E4EC();
    return 1;
}

void func_8007E318(void) {
    func_8007E500();
    func_8007E4CC();
    func_8007E3C8();
    D_8008A9CC = 0;
}
#endif

#if N2O_FUNCTION == 0x8007E318
// 0x8007E318
extern void func_8007E65C();
extern void func_80071D3C();
extern void func_8007E514();
extern void func_80071D4C();
extern void func_80071FCC();
extern void func_8007E350();
extern void func_8007E5B8();
extern void func_8007E4EC();
extern void func_8007E500();
extern void func_8007E3C8();

s32 func_8007E1A8(void) {
    return D_8008A9CC;
}

void func_8007E1B8(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4DC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

void func_8007E250(s32 a, s32 b, s32 c, s32 d) {
    func_8007E65C();
    func_80071D3C();
    func_8007E514();
    func_80071D4C();
    func_80071FCC(0);
    func_8007E350();
    func_8007E4AC(a, b, c, d);
    func_8007E5B8();
    D_8008A9CC = 1;
}

s32 func_8007E2E8(void) {
    func_8007E4BC();
    func_80071FCC(0);
    func_8007E4EC();
    return 1;
}

void func_8007E318(void) {
    func_8007E500();
    func_8007E4CC();
    func_8007E3C8();
    D_8008A9CC = 0;
}
#endif

#if N2O_FUNCTION == 0x8007E350
// 0x8007E350
extern s32 func_80071D3C(), func_80071D4C(), func_8007E00C(), func_8007E01C();
extern void func_8007E400();
register volatile s32 callback_mode __asm__("$4");
register s32 * volatile callback_words __asm__("$3");
s32 func_8007E350(void) {
 s32 *q;
 func_80071D3C();
 callback_mode=1;
 callback_words=D_80095164;
 q=callback_words-1;
 callback_words[0]=(s32)func_8007E400;
 callback_words[1]=(s32)both_flag_words_bit0_set;
 D_80095160=0;
 D_8009516C=0;
 func_8007E01C(callback_mode,q);
 func_8007E00C(1,q);
 func_80071D4C();
 return 1;
}
#endif

#if N2O_FUNCTION == 0x8007E3C8
// 0x8007E3C8
extern int D_80095160;
extern u16 *D_8008A9D0;
extern u32 *D_8008A9D4;
s32 func_8007E3C8(void) {
    func_80071D3C();
    func_8007E01C(1, &D_80095160);
    func_80071D4C();
    return 1;
}
s32 func_8007E400(void) {
    volatile s32 n;
    D_8008A9D0[5] = 0;
    n = 10;
    while (--n != -1) {
    }
    return 0;
}
s32 both_flag_words_bit0_set(void) {
    u32 *p = D_8008A9D4;
    return (p[1] & 1) && (p[0] & 1);
}
#endif

#if N2O_FUNCTION == 0x8007E400
// 0x8007E400
extern u8 *D_8008A9D0;
s32 func_8007E400(void) {
    volatile s32 n[4];
    *(u16*)(D_8008A9D0 + 0xA) = 0;
    n[0] = 10;
    while (--n[0] != -1) {
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8007E468
// 0x8007E468
extern s32 *D_8008A9D4; s32 both_flag_words_bit0_set(void) { s32 *p=D_8008A9D4; if(!(p[1]&1)) goto no; if(p[0]&1) goto yes; no:return 0; yes:return 1; }
#endif

#if N2O_FUNCTION == 0x8007E4AC
// 0x8007E4AC
/* libmatch: identical to slus-00196-movie/func_800AAF4C (matched), names swapped */
register s32 bios_service asm("$9");
register void *bios_vector asm("$10");
void func_8007E4AC(void) { bios_vector = (void *)0xB0; bios_service = 0x12; goto *bios_vector; }
#endif

#if N2O_FUNCTION == 0x8007E6EC
// 0x8007E6EC
/* via=libmatch:exact:scus-94579/func_80056924 */
/* libmatch: identical to scus-94579/func_80056924 (matched), names swapped */
register int sel __asm__("$9");
register void *ent __asm__("$10");
void func_8007E6EC(void) { ent = (void *)0xB0; sel = 0x4C; goto *ent; }
#endif

#if N2O_FUNCTION == 0x8008C498
// 0x8008C498
/* The build supplies this table from the player's supported disc. */
extern void * const code_pointer_table_8008C498[30];
#endif
