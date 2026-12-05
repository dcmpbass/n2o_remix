/* See decomp/LICENSE for the terms for this file.
 */

#include "board_context.h"

#ifndef N2O_FUNCTION
#error Define N2O_FUNCTION to the original virtual address
#endif

#if N2O_FUNCTION == 0x80012F9C
// 0x80012F9C
extern void *D_8001B208;
void *CdSearchFile(void *, u8 *);
s32 func_8001A334(u8 *, void *);
void *lookup_cached_file_by_basename(void *out, u8 *name) {
 u8 *base=D_8001B208, *entry, *shortname=name, *scan; u32 count; register u32 i __asm__("$16"); s32 result; u8 c; char pad[8];
 if (*(s32 *)base) {
 entry=base+12;
 if(name) { scan=name; do { c=*scan++ & 255; if(c==92) shortname=scan; entry=base+12; } while(c); }
 count=*(u32 *)(base+4);
 i=0; if(count) {
 do {
 result=func_8001A334(shortname,entry+8);
 if(!result) break;
 i++;
 entry+=24;
 } while(i<count);
 if(result) goto fallback;
 *(Unk195 *)out=*(Unk195 *)entry;
 *(s32 *)((u8 *)out+4)=*(s32 *)(entry+4);
 return entry;
 } }
fallback: return CdSearchFile(out,name);
}
#endif

#if N2O_FUNCTION == 0x8001309C
// 0x8001309C
void func_8001309C(void) {
    func_8001A654();
    cd_init();
}
#endif

#if N2O_FUNCTION == 0x800130C4
// 0x800130C4
void func_800130C4(void) {
    u16 buf[4];

    buf[1] = 0;
    buf[0] = 0;
    buf[2] = 0x400;
    buf[3] = 0x200;
    func_80017844(buf, 0, 0, 0);
    vsync_main(0);
    func_80017844(buf, 0, 0, 0);
    vsync_main(0);
}
#endif

#if N2O_FUNCTION == 0x8001312C
// 0x8001312C
void func_8001796C(Unk081 *, u32 *);
s32 func_800176C0(s32);

s32 load_tim_image(s32 *p, Unk081 *prect, Unk081 *crect, s32 sync)
{
    s32 flag;
    s32 ret;

    p++;
    ret = 2;
    flag = *p;
    if ((flag & 7) >= 3) {
        while (1) {
        }
    }
    p++;
    if (flag & 8) {
        ret = p[2] == 0x10100;
        crect->w = ((u16 *)p)[4];
        crect->h = ((u16 *)p)[5];
        crect->x = 0x300;
        crect->y = 0x1FF;
        func_8001796C(crect, (u32 *)(p + 3));
        func_800176C0(0);
        p = (s32 *)((u8 *)p + p[0]);
    }
    prect->w = ((u16 *)p)[4];
    prect->h = ((u16 *)p)[5];
    prect->x = 0x280;
    prect->y = 0;
    func_8001796C(prect, (u32 *)(p + 3));
    if (sync) {
        func_800176C0(0);
    }
    return ret;
}
#endif

#if N2O_FUNCTION == 0x8001322C
// 0x8001322C
void func_80016B74(void *, s32, s32, s32, s32);
void func_80016C28(void *, s32, s32, s32, s32);

typedef struct {
    s16 pad0;
    s16 h2;
    s16 pad4;
    s16 h6;
    u8 pad8[0xC];
    s16 h14;
    s16 pad16;
    u8 b18;
    u8 b19;
    u8 b1A;
    u8 b1B;
} Unk197;

typedef struct {
    u8 pad0[8];
    s16 h8;
    s16 hA;
    s16 hC;
    s16 hE;
} Unk198;

void func_8001322C(Unk197 *a0, Unk198 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6)
{
    func_80016B74(a0, 0, a4, a2, a3);
    func_80016C28(a1, 0, a4, a2, a3);
    a1->hC = 0x100;
    a1->h8 = a5;
    a1->hA = a6;
    a1->hE = a3;
    a0->h2 = 0;
    a0->h6 = 0x200;
    a0->b18 = 0;
    a0->b19 = 0;
    a0->b1A = 0;
    a0->b1B = 0;
    a0->h14 = 0;
}
#endif

#if N2O_FUNCTION == 0x800132F8
// 0x800132F8
typedef struct {
    u8 a[8];
} Unk008;
extern Unk008 D_8001CAD0;
extern void setup132() __asm__("func_80010880+0xF4");
extern void load_tim_image();
extern void func_8001322C();
extern void func_80017628();
extern void func_800176C0();
extern void func_80017C58();
extern void func_80017D24();
extern void func_80017EF0();
void func_800132F8(s32 a, s32 w, s32 h, s32 unused, s32 tex, s32 mode, s32 flag) {
    u8 env[96];
    u8 disp[24];
    Unk083 rect = {0, 256, w, h};
    Unk008 uv;
    Unk083 rect2;
    struct {
        u32 p[11];
        u32 tile[4];
    } pk;
    s32 t1, t2;
    u32 base, color, gray;
    u32 tag0, tag2, tag7;
    s32 m;

    uv = D_8001CAD0;
    t1 = 0x8a;
    t2 = 0x8c;
    if (!flag) {
        t1 = 10;
        t2 = 11;
    }
    setup132(a, tex);
    load_tim_image(tex, &rect, &uv, 1);
    rect2.x = 0;
    rect2.y = 256;
    rect2.w = w;
    rect2.h = h;
    func_8001322C(env, disp, 320, 240, 256, 0, 0);
    func_80017D24(env);
    gray = 0x808080;
    base = (u32)pk.p & 0xffffff;
    tag7 = base + 8;
    tag0 = tag7 | 0x1000000;
    tag7 = base + 28;
    tag2 = tag7 | 0x6000000;
    tag7 = base + 36;
    pk.p[0] = tag0;
    pk.p[2] = tag2;
    pk.p[1] = t1 | 0xe1000000;
    m = mode != 2;
    m = -m;
    color = (m & gray) | 0x64000000;
    pk.p[3] = color;
    pk.p[7] = tag7 | 0x1000000;
    pk.p[8] = t2 | 0xe1000000;
    pk.p[9] = 0x4ffffff;
    pk.p[10] = color;
    func_80017628(0);
    func_80017D24(env);
    pk.tile[0] = 0x3000000;
    pk.tile[1] = 0x60000000;
    pk.tile[2] = 0;
    pk.tile[3] = 0x1000182;
    func_80017C58(pk.tile);
    func_80017EF0(disp);
    func_80017D24(env);
    env[24] = 0;
    func_80017628(1);
    func_800176C0(0);
}
#endif

#if N2O_FUNCTION == 0x800134FC
// 0x800134FC
/* v1.00 attempt 1 for func_800134FC (glm-tier-1g5-1) */
extern s32 func_80013B60(s32, void *, s32);
extern s32 func_800167C4(s32, s32, s32);
extern s32 func_800168C4(s32, s32);
extern s32 func_800140C4(void *);
extern s32 func_80013FC0(s32, void *);
extern s32 D_8001B218;
extern u8 D_8001B310[];
extern u8 D_8001B33C[];
extern u32 D_8001B358;
extern s32 D_8001B354;

typedef struct { s32 a, b, c, d; } Unk012;
typedef struct { s32 a, b; } Unk013;

s32 func_800134FC(void)
{
    u8 pad[24];
    Unk012 *src;
    Unk012 *dst;
    Unk012 *end;
    s32 n;

    if (func_80013B60(2, D_8001B310, 0) == 0)
        return 0;
    if (func_800167C4(1, D_8001B218, 0x80) == 0)
        return 0;
    while (func_800168C4(1, 0) > 0)
        ;
    src = (Unk012 *)D_8001B218;
    dst = (Unk012 *)D_8001B33C;
    end = src + 8;
    do {
        *dst = *src;
        src++;
        dst++;
    } while (src != end);
    *(Unk013 *)dst = *(Unk013 *)src;

    n = func_800140C4(D_8001B310);
    func_80013FC0(n + 1, D_8001B310);
    if (func_80013B60(2, D_8001B310, 0) == 0)
        return 0;
    return func_800167C4((D_8001B358 + 0x7FF) >> 11, D_8001B354, 0x80);
}
#endif

#if N2O_FUNCTION == 0x80013610
// 0x80013610
extern s32 D_8001B314[];
extern s32 D_8001B318[];
extern s32 D_8001B31C[];
extern s32 D_8001B320[];
extern s32 D_8001B34C[];

extern void func_8001A748(void);
extern void func_8001A2E4(void);
extern void func_8001A2A4(void *, s32, void *);

void func_80013610(void)
{
    func_8001A748();
    D_8001B314[0] = 0;
    D_8001B318[0] = 0x3C;
    D_8001B31C[0] = 5;
    D_8001B320[0] = 2;
    func_8001A2E4();
    func_8001A2A4(D_8001B34C, 4, D_8001B314);
}
#endif

#if N2O_FUNCTION == 0x80013680
// 0x80013680
void func_80013680(void) {
    while (func_800168C4(1, 0) > 0);
}
#endif

#if N2O_FUNCTION == 0x800136AC
// 0x800136AC
extern s32 D_8001B3C4;
void func_800136AC(void) {
    s32 temp = D_8001B3C4 - 1;
    D_8001B3C4 = temp;
    if (temp < 0) {
        func_8001A2E4();
        func_8001A6E4(0);
        func_8001A2C4();
    }
}
#endif

#if N2O_FUNCTION == 0x800136F8
// 0x800136F8
extern int func_80012EC4(),lookup_cached_file_by_basename(),func_800132F8(),func_800134FC(),func_80013610(),func_80013680(),cd_init(),func_800139F0(),func_80013A7C(),gpu_reset_graph_main(),gpu_set_debug_level_main(),func_80017628(),vsync_main(),func_8001A654(),func_8001A6E4(),func_8001B1B4();
extern char D_80010B6C[];
extern s32 *D_8001B208;
extern s32 D_8001B20C[], D_8001B218,D_8001B3C4;
extern s16 D_8001B22C[];
extern Unk194 D_8001B310;
void func_800136F8(void) {
Unk194 local;
char pad[12];
s32 index;
s32 *base;
func_80012EC4();
index=0;
base=D_8001B208;
base[0]=0;
base[0x388/4]=0;
func_8001A654();func_80013A7C(0);vsync_main(0);gpu_reset_graph_main(3);
func_80017628(0);func_8001B1B4(0);gpu_set_debug_level_main(0);vsync_main(0);
func_800132F8(D_80010B6C,320,240,0,D_8001B218,0,0);
vsync_main(0);func_80017628(1);
for (;;) {
D_8001B22C[0]=0;D_8001B22C[1]=0;
func_8001A654();cd_init();D_8001B3C4=500;
func_8001A6E4(0);
if(index==0) D_8001B3C4=500;
while(!lookup_cached_file_by_basename(&local,D_8001B20C[index])) {}
D_8001B310=local;D_8001B22C[0]=0;D_8001B3C4=500;
while(!func_800134FC()) {}
D_8001B3C4=500;index^=1;
func_80013680();func_8001A6E4(0);func_80013610();func_800139F0(0);
}
}
#endif

#if N2O_FUNCTION == 0x80013894
// 0x80013894
/* identical to func_80022118 (matched), with its names changed by decomp.wtf */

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

void func_80013894(void) {

}
#endif

#if N2O_FUNCTION == 0x8001389C
// 0x8001389C
s32 func_8001389C(s32 arg0, ...) {
    return 1;
}
#endif

#if N2O_FUNCTION == 0x800138B4
// 0x800138B4
extern void (*func_80010880[])(void);
extern char D_00000000[];
extern s32 D_8001B1E4;
void func_80012EC4(void) {
    void (**p)(void);
    s32 n;
    if (!D_8001B1E4) {
        D_8001B1E4 = 1;
        p = func_80010880;
        n = (s32)D_00000000;
        while (n) {
            (*p++)();
            --n;
        }
    }
}
s32 func_800139F0(s32);
s32 func_80013B38(void *);
s32 func_80013B4C(void *);
s32 func_8001698C(void *);
s32 func_800169A0(s32);
s32 func_8001389C(void *);
extern s32 func_80013938, func_80013960, func_80013988;
extern char D_8001CAD8[];
s32 cd_init(void) {
    s32 count = 4;
    void *ptr;

    while (func_800139F0(1) != 1) {
        if (--count == -1) {
            func_8001389C(D_8001CAD8);
            return 0;
        }
    }
    func_80013B38(&func_80013938);
    ptr = &func_80013988;
    func_80013B4C(&func_80013960);
    func_8001698C(ptr);
    func_800169A0(0);
    return 1;
}
#endif

#if N2O_FUNCTION == 0x80013938
// 0x80013938
void func_80013938(void) {
    bios_deliver_event(0xF0000003, 0x20);
}
#endif

#if N2O_FUNCTION == 0x80013960
// 0x80013960
void func_80013960(void) {
    bios_deliver_event(0xF0000003, 0x40);
}
#endif

#if N2O_FUNCTION == 0x80013988
// 0x80013988
void func_80013988(void) {
    bios_deliver_event(0xF0000003, 0x40);
}
#endif

#if N2O_FUNCTION == 0x800139B4
// 0x800139B4
/* identical to func_800241B0 (matched), with its names changed by decomp.wtf */

extern u8 D_8001B460;

u8 func_800139B4(void) {
    return D_8001B460;
}
#endif

#if N2O_FUNCTION == 0x800139C4
// 0x800139C4
/* identical to func_800241B0 (matched), with its names changed by decomp.wtf */


extern s32 D_80017702;

u8 func_800139C4(void) {
    return *(u8 *)((s8 *)&D_80017702 + 0x3D6E);
}
#endif

#if N2O_FUNCTION == 0x800139D4
// 0x800139D4
/* identical to func_800241B0 (matched), with its names changed by decomp.wtf */

extern u8 D_8001B471;

u8 func_800139D4(void) {
    return D_8001B471;
}
#endif

#if N2O_FUNCTION == 0x800139E4
// 0x800139E4
/* identical to func_80029CEC (matched), with its names changed by decomp.wtf */
extern s32 D_8001B104[];

s32 *func_800139E4(void) {
    return &D_8001B104[0x368 / sizeof(s32)];
}
#endif

#if N2O_FUNCTION == 0x800139F0
// 0x800139F0
register volatile s32 cd_status __asm__("$3");
s32 func_800139F0(s32 arg0) {
 if(arg0==2) { func_80015240(); return 1; }
 if(cd_init_main()!=0) return 0;
 if(arg0==1) {
 cd_status=func_80015150();
 if(cd_status!=0) return 0;
 }
 return 1;
}
#endif

#if N2O_FUNCTION == 0x80013A5C
// 0x80013A5C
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

M2C_UNK D_8001507C();                            /* extern */

void func_80013A5C(void) {
    D_8001507C();
}
#endif

#if N2O_FUNCTION == 0x80013A7C
// 0x80013A7C
struct Unk_80013A7C {
    char pad_00[0x5A0]; /* off 0x0 */
    s32 unk5A0;         /* off 0x5A0 */
};

extern s32 D_8001AEBC;

s32 func_80013A7C(s32 arg0) {
    struct Unk_80013A7C *ptr = (struct Unk_80013A7C *)&D_8001AEBC;
    s32 result = ptr->unk5A0;
    ptr->unk5A0 = arg0;
    return result;
}
#endif

#if N2O_FUNCTION == 0x80013A90
// 0x80013A90
extern void *D_8001B478[];
extern void *D_8001CAF8;

void *func_80013A90(u8 a) {
    void *result;
    
    if (a < 0x1C) {
        result = D_8001B478[a];
    } else {
        result = &D_8001CAF8;
    }
    return result;
}
#endif

#if N2O_FUNCTION == 0x80013AC4
// 0x80013AC4
extern void *D_8001B4F8[];
extern void *D_8001CAF8;

void *func_80013AC4(u8 arg0) {
    void *result;
    if (arg0 < 7) {
        result = D_8001B4F8[arg0];
    } else {
        result = &D_8001CAF8;
    }
    return result;
}
#endif

#if N2O_FUNCTION == 0x80013AF8
// 0x80013AF8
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

M2C_UNK D_800146A0();                            /* extern */

void func_80013AF8(void) {
    D_800146A0();
}
#endif

#if N2O_FUNCTION == 0x80013B18
// 0x80013B18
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

M2C_UNK D_80014920();                            /* extern */

void func_80013B18(void) {
    D_80014920();
}
#endif

#if N2O_FUNCTION == 0x80013B38
// 0x80013B38
extern s32 D_8001B450;
s32 func_80013B38(s32 arg0) {
    s32 result = D_8001B450;
    D_8001B450 = arg0;
    return result;
}
#endif

#if N2O_FUNCTION == 0x80013B4C
// 0x80013B4C
/* identical to func_80027D0C (matched), with its names changed by decomp.wtf */
extern s32 D_8001AEB4;

struct Unk_80013B4C {
    char pad_00[0x5A0]; /* off 0x0 */
    s32 unk5A0;         /* off 0x5A0 */
};

s32 func_80013B4C(s32 arg0) {
    struct Unk_80013B4C *ptr = (struct Unk_80013B4C *)&D_8001AEB4;
    s32 value = ptr->unk5A0;

    ptr->unk5A0 = arg0;
    return value;
}
#endif

#if N2O_FUNCTION == 0x80013B60
// 0x80013B60
extern u8 D_8001B460;
extern s32 D_8001B3C8[], D_8001B450;
s32 func_80014BE8(s32, s32, s32, s32);
s32 func_80013B60(char a0, s32 a1, s32 a2) {
    u32 c = a0 & 255;
    unsigned long val;
    s32 *tbl = D_8001B3C8;
    s32 saved = D_8001B450;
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
        val6 = 1;
        m = -val6;
        D_8001B450 = 0;
        if ((c != 1) && (16 & D_8001B460)) {
            func_80014BE8(1, (unsigned int)0, 0, 0);
        }
        val2 = 0;
        val5 = a2;
        if (((a1 == (val5 * ((long long)0))) || ((*p) == 0)) || (func_80014BE8(2, a1, val5, val2) == val2)) {
            val7 = saved;
            D_8001B450 = val7;
            val3 = (unsigned short)0;
            val = a0;
            val4 = val & 255;
            if (func_80014BE8(val4, a1, a2, 0) == val3) {
                goto done;
            }
        }
    } while ((--i) != m);
    D_8001B450 = (val2 = saved);
    r = -1;
done:
    return r + 1;
}
#endif

#if N2O_FUNCTION == 0x80013C9C
// 0x80013C9C
extern s32 D_8001B450;
extern u8 D_8001B460;
extern s32 D_8001B3C8[];
extern s32 func_80014BE8(s32,s32,s32,s32);
s32 func_80013C9C(unsigned char a,s32 b) {
s32 i; u32 id=a & 255; s32 *tbl=D_8001B3C8; s32 saved=D_8001B450; s32 one; s32 neg; s32 *p; s32 r;
i=3; one=1; p=tbl+id; r=0; neg=-one;
do {
D_8001B450=0;
if(id!=one && (D_8001B460&16)) func_80014BE8(1,0,0,0);
if(b && *p && func_80014BE8(2,b,0,0)) continue;
D_8001B450=saved;
if(!func_80014BE8((u8)a,b,0,1)) goto done;
}while(--i!=neg);
D_8001B450=saved; r=-1;
done: return r+1;
}
#endif

#if N2O_FUNCTION == 0x80013DD0
// 0x80013DD0
/* v1.00 attempt 1 for func_80013DD0 (glm-tier-1g5-1): transplant of matched twin func_8002A0D8 */
extern s32 D_8001B3C8[];
extern s32 D_8001B450;
extern u8 D_8001B460;
s32 func_800146A0(s32, s32);
s32 func_80014BE8(s32, s32, s32, s32);
s32 func_80013DD0(s32 a0, s32 a1, s32 a2) {
    s32 val;
    s32 one = 1;
    s32 idx = a0 & 255;
    s32 saved = D_8001B450;
    s32 n;
    s32 neg = -1;
    s32 r;
    unsigned long val2;
    val = a0;
    n = 3;
    do {
        D_8001B450 = 0;
        if ((idx != ((short)one)) && (D_8001B460 & 16)) {
            func_80014BE8(1, 0, 0, 0);
        }
        val2 = idx;
        if (((a1 == 0) || (D_8001B3C8[val2] == 0)) || (func_80014BE8(2, a1, a2, 0) == 0)) {
            D_8001B450 = saved;
            if (func_80014BE8(val & 255, a1, a2, 0) == 0) {
                r = 0;
                goto done;
            }
        }
        n -= 1;
    } while (n != ((short)neg));
    r = -1;
    D_8001B450 = saved;
done:
    if (r == 0) {
        r = func_800146A0(0, a2) == 2;
    } else {
        r = 0;
    }

    return r;
}
#endif

#if N2O_FUNCTION == 0x80013F1C
// 0x80013F1C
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

M2C_UNK D_80014FF4();                            /* extern */

s32 func_80013F1C(void) {
    D_80014FF4();
    return 1;
}
#endif

#if N2O_FUNCTION == 0x80013F3C
// 0x80013F3C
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

s32 D_800155D4();                                /* extern */

s32 func_80013F3C(void) {
    return D_800155D4() == 0;
}
#endif

#if N2O_FUNCTION == 0x80013F5C
// 0x80013F5C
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

s32 D_800156D4();                                /* extern */

s32 func_80013F5C(void) {
    return D_800156D4() == 0;
}
#endif

#if N2O_FUNCTION == 0x80013F7C
// 0x80013F7C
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

M2C_UNK D_8001A6B4(M2C_UNK, s32);                /* extern */

void func_80013F7C(s32 arg0) {
    D_8001A6B4(3, arg0);
}
#endif

#if N2O_FUNCTION == 0x80013FA0
// 0x80013FA0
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

M2C_UNK D_8001546C();                            /* extern */

void func_80013FA0(void) {
    D_8001546C();
}
#endif

#if N2O_FUNCTION == 0x80013FC0
// 0x80013FC0
/* identical to func_8002A2C8 (matched), with its names changed by decomp.wtf */
u8 *func_80013FC0(s32 i, u8 *p) {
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

#if N2O_FUNCTION == 0x800140C4
// 0x800140C4
/* identical to func_8002A3CC (matched), with its names changed by decomp.wtf */


s32 func_800140C4(void *arg0) {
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

#if N2O_FUNCTION == 0x800146A0
// 0x800146A0
s32 func_80013894(char *);
s32 func_8001389C(char *, ...);
s32 func_80014144(void);
void func_8001507C(void);
s32 vsync_main(s32);
s32 func_8001A7A8(void);
extern void (*D_8001B450)(u8, u8 *);
extern void (*D_8001B454)(u8, u8 *);
extern u8 D_8001B471;
extern char *D_8001B478[];
extern char *D_8001B4F8[];
extern volatile u8 *D_8001B718;
extern volatile u8 D_8001B730[];
extern char D_8001CC44[];
extern char D_8001CC54[];
extern char D_8001CCCC[];
extern u8 D_8001D33C[];
extern u8 D_8001D344[];
extern volatile s32 D_8001D354;
extern s32 D_8001D358;
extern char *D_8001D35C;

struct Unk_800146A0 {
    volatile u8 unk0; /* off 0x0 */
    volatile u8 unk1; /* off 0x1 */
};

s32 func_800146A0(s32 arg0, u8 *result) {
    char **ptr2;
    char *aux1;
    char **ptr3;
    char **aux2;
    s32 aux3;
    struct Unk_800146A0 *ptr;
    char *aux4;
    int aux5;
    u8 *ptr4;
    s32 value;
    s32 value2;
    s32 flags;
    u8 value3;
    s32 i;
    int aux6;
    int count;
    u8 *aux7;
    u8 *src;
    s32 c;
    s32 x;
    char *aux8;
    s32 y;
    s32 aux9;
    char **aux10;
    char *z;
    u8 *dst;
    s32 value4;
    int aux11;

    aux10 = D_8001B478;
    D_8001D354 = vsync_main(-1) + 0x3C0;
    ptr2 = aux10;
    ptr3 = D_8001B4F8;
    ptr = (struct Unk_800146A0 *)D_8001B730;
    ptr4 = &ptr->unk1;
    value = 2;
    aux4 = D_8001CCCC;
    D_8001D358 = 0;
    D_8001D35C = aux4;

    while (1) {
        if ((D_8001D354 < vsync_main(-1)) ||
            ((count = D_8001D358, value4 = count++, D_8001D358 = count, value4 > 0x3C0000))) {
            func_80013894(D_8001CC44);
            aux1 = D_8001CC54;
            x = ptr->unk0;
            y = ptr->unk1;
            aux2 = &D_8001D35C;
            aux8 = ptr3[y];
            z = aux8;
            func_8001389C(aux1, *aux2, ptr2[D_8001B471], ptr3[x], z);
            func_8001507C();
            value2 = -1;
        } else {
            value2 = 0;
        }

        if (value2) {
            return -1;
        }

        if (func_8001A7A8()) {
            value3 = (aux11 = *D_8001B718);
            aux6 = 3;
            value3 = value3 & aux6;

            while (flags = func_80014144()) {
                if ((flags & 4) && D_8001B454) {
                    D_8001B454(*ptr4, D_8001D344);
                }
                if ((2 & flags) && D_8001B450) {
                    D_8001B450(ptr->unk0, D_8001D33C);
                }
            }

            *D_8001B718 = value3;
        }

        c = ptr->unk0;
        aux9 = value;
        aux7 = (u8 *)ptr;
        aux11 = c == aux9;

        if (aux11 || (c == 5)) {
            aux3 = aux9;
            ptr->unk0 = aux3;
            dst = result;
            src = D_8001D33C;
            aux5 = 7;

            if (dst) {
                for (i = aux5; (-1) != i; i--) {
                    *(dst++) = *(src++);
                }
            }

            return c;
        }

        if (arg0) {
            return 0;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80014920
// 0x80014920
struct Unk_80014920 {
    volatile u8 unk0; /* off 0x0 */
};

s32 vsync_main(s32 mode);
s32 func_80013894(char *);
s32 func_8001389C(char *, ...);
s32 func_80014144(void);
void func_8001507C(void);
s32 func_8001A7A8(void);

extern void (*D_8001B450)(u8, u8 *);
extern u8 D_8001D34C[];
extern void (*D_8001B454)(u8, u8 *);
extern u8 D_8001B471;
extern char *D_8001B478[];
extern char *D_8001B4F8[];
extern volatile u8 *D_8001B718;
extern struct Unk_80014920 D_8001B730[];
extern char D_8001CC44[];
extern char D_8001CC54[];
extern char D_8001CCD4[];
extern u8 D_8001D33C[];
extern u8 D_8001D344[];
extern volatile s32 D_8001D354;
extern s32 D_8001D358;
extern char *D_8001D35C;

s32 cd_ready_main(s32 arg0, u8 *arg1) {
    char **ptr;
    char *value_1;
    char **ptr_2;
    char **value_2;
    struct Unk_80014920 *ptr_5;
    char *value_4;
    u8 *ptr_3;
    struct Unk_80014920 *ptr_4;
    s32 ret;
    s32 flags;
    u8 value_12;
    s32 i;
    int value_6;
    int cnt;
    u8 *src;
    s32 c;
    s32 x;
    char *value_8;
    s32 y;
    char **value_10;
    char *z;
    u8 *dst;
    s32 old;
    int value_11;

    value_10 = D_8001B478;
    D_8001D354 = vsync_main(-1) + 0x3C0;
    ptr = value_10;
    ptr_2 = D_8001B4F8;
    ptr_5 = D_8001B730;
    ptr_3 = &ptr_5[1].unk0;
    ptr_4 = &ptr_5[2];
    value_4 = D_8001CCD4;
    D_8001D358 = 0;
    D_8001D35C = value_4;

    while (1) {
        if ((D_8001D354 < vsync_main(-1)) || ((cnt = D_8001D358, old = cnt++, D_8001D358 = cnt, old > 0x3C0000))) {
            func_80013894(D_8001CC44);
            value_1 = D_8001CC54;
            x = ptr_5[0].unk0;
            y = ptr_5[1].unk0;
            value_2 = &D_8001D35C;
            value_8 = ptr_2[y];
            z = value_8;
            func_8001389C(value_1, *value_2, ptr[D_8001B471], ptr_2[x], z);
            func_8001507C();
            ret = -1;
        } else {
            ret = 0;
        }

        if (ret) {
            return -1;
        }

        if (func_8001A7A8()) {
            value_12 = (value_11 = *D_8001B718);
            value_6 = 3;
            value_12 = value_12 & value_6;

            while (flags = func_80014144()) {
                if ((flags & 4) && D_8001B454) {
                    D_8001B454(*ptr_3, D_8001D344);
                }
                if ((2 & flags) && D_8001B450) {
                    D_8001B450(ptr_5->unk0, D_8001D33C);
                }
            }

            *D_8001B718 = value_12;
        }

        c = ptr_4->unk0;
        if (c) {
            ptr_5[2].unk0 = 0;
            src = D_8001D34C;
            if (arg1) {
                dst = arg1;
                for (i = 7; i != -1; i--) {
                    *dst++ = *src++;
                }
            }
            return c;
        }

        c = ptr_4[-1].unk0;
        if (c) {
            ptr_5[1].unk0 = 0;
            dst = arg1;
            src = D_8001D344;
            if (dst) {
                for (i = 7; i != -1; i--) {
                    *dst++ = *src++;
                }
            }
            return c;
        }

        if (arg0) {
            return 0;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80014FF4
// 0x80014FF4
typedef struct Unk_80014FF4 {
    char pad_00[0x18]; /* off 0x0 */
    s8 *unk18;         /* off 0x18 */
    u8 *unk1C;         /* off 0x1C */
    u8 *unk20;         /* off 0x20 */
    u8 *unk24;         /* off 0x24 */
} Unk_80014FF4;
typedef struct Unk_80014FF4_2 {
    u8 unk00; /* off 0x0 */
    u8 unk01; /* off 0x1 */
    u8 unk02; /* off 0x2 */
    u8 unk03; /* off 0x3 */
} Unk_80014FF4_2;
extern s32 D_8001B700;
s32 func_80014FF4(Unk_80014FF4_2 *arg0) {
    Unk_80014FF4 *obj = (Unk_80014FF4 *)&D_8001B700;
    *obj->unk18 = 2;
    *obj->unk20 = arg0->unk00;
    *obj->unk24 = arg0->unk01;
    *obj->unk18 = 3;
    *obj->unk1C = arg0->unk02;
    *obj->unk20 = arg0->unk03;
    *obj->unk24 = 0x20;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8001507C
// 0x8001507C
struct Unk_8001507C {
    volatile u8 unk0; /* off 0x0 */
    volatile u8 unk1; /* off 0x1 */
    volatile u8 unk2; /* off 0x2 */
};

extern volatile u8 *D_8001B718;
extern volatile u8 *D_8001B720;
extern volatile u8 *D_8001B724;
extern volatile s32 *D_8001B728;
extern struct Unk_8001507C D_8001B730;

void func_8001507C(void) {
    struct Unk_8001507C *ptr;
    u8 **ptr_2;
    int value_5;
    int value_6;
    int value_7;
    u8 *ptr_3;
    int value_9;
    u8 *ptr_4;
    struct Unk_8001507C *ptr_5;
    unsigned int value;
    int value_12;
    u8 *ptr_6;
    int value_14;
    unsigned int value_15;
    u8 *ptr_7;
    {
        *D_8001B718 = 1;
        if (((*D_8001B724) & 7) != 0) {
            do {
                value_5 = !D_8001B724;
                value = 1;
                if (value_5) {
                    value_6 = value;

                    *D_8001B718 = value_6;

                    ptr_7 = D_8001B724;
                    ptr_3 = ptr_7;
                    *ptr_3 = 7;
                    ptr_6 = D_8001B720;
                    *ptr_6 = 7;
                } else {
                    value_7 = 1;
                    *D_8001B718 = (value_12 = value_7);
                    *D_8001B724 = 7;
                    ptr_2 = &D_8001B720;
                    value_14 = (value_9 = 7);
                    *(*ptr_2) = value_14;
                }
            } while (0 != ((*D_8001B724) & 7));
        }
        if (D_8001B724) {
            ptr = &D_8001B730;
        } else {
            ptr_5 = &D_8001B730;
            ptr = ptr_5;
        }
        ptr->unk2 = 0;
        ptr->unk1 = ptr->unk2;
    }
    if (D_8001B724) {
        value = 2;
        ptr_4 = D_8001B718;
        value_9 = 0;
        value_15 = value;
        ptr->unk0 = value_15;
        *ptr_4 = value_9;
        *D_8001B724 = 0;
        *D_8001B728 = 0x1325;
    } else {
        value = 2;
        ptr_4 = D_8001B718;
        value_9 = 0;
        value_15 = value;
        ptr->unk0 = value_15;
        *ptr_4 = value_9;
        *D_8001B724 = 0;
        *D_8001B728 = 0x1325;
    }
}
#endif

#if N2O_FUNCTION == 0x80015150
// 0x80015150
extern volatile u8 *D_8001B718;
extern volatile u8 *D_8001B71C;
extern volatile u8 *D_8001B720;
extern volatile u8 *D_8001B724;
extern u8 *D_8001B72C;

s32 func_80015150(void) {
    u8 sp[4];

    if (((Unk184 *)D_8001B72C)->unk1B8 == 0) {
        if (((Unk184 *)D_8001B72C)->unk1BA == 0) {
            ((Unk184 *)D_8001B72C)->unk180 = 0x3FFF;
            ((Unk184 *)D_8001B72C)->unk182 = 0x3FFF;
        }
    }
    ((Unk184 *)D_8001B72C)->unk1B0 = 0x3FFF;
    ((Unk184 *)D_8001B72C)->unk1B2 = 0x3FFF;
    ((Unk184 *)D_8001B72C)->unk1AA = 0xC001;
    sp[2] = 0x80;
    sp[0] = 0x80;
    sp[3] = 0;
    sp[1] = 0;
    *D_8001B718 = 2;
    *D_8001B720 = sp[0];
    *D_8001B724 = sp[1];
    *D_8001B718 = 3;
    *D_8001B71C = sp[2];
    *D_8001B720 = sp[3];
    *D_8001B724 = 0x20;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80015240
// 0x80015240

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

M2C_UNK func_8001A654();                            /* extern */
M2C_UNK func_8001A684(M2C_UNK, M2C_UNK *);          /* extern */
extern s32 D_8001B450;
extern s32 D_8001B454;
extern s32 D_8001B460;
extern s32 D_8001B464;
extern M2C_UNK func_800157CC;

void func_80015240(void) {
    D_8001B454 = 0;
    D_8001B450 = 0;
    D_8001B464 = 0;
    D_8001B460 = 0;
    func_8001A654();
    func_8001A684(2, &func_800157CC);
}
#endif

#if N2O_FUNCTION == 0x8001528C
// 0x8001528C
/* via=libmatch:exact:slus-01320/cdrom_init_controller */
/* libmatch: identical to slus-01320/cdrom_init_controller (matched), names swapped */
s32 func_8001389C(s32 *, s32 *);
s32 func_8001A654();
s32 func_8001A684(s32, s32 *);
s32 func_800146A0(s32, s32);
s32 func_80014BE8(s32, s32, s32, s32);
s32 func_80013894(s32 *);
extern s32 D_8001CD34;
extern s32 D_8001CD40;
extern s32 D_8001B450;
extern s32 D_8001B454;
extern s32 D_8001B460;
extern s32 D_8001B464;
extern s8 D_8001B470;
extern s8 D_8001B471;
extern s8 *D_8001B718;
extern s8 *D_8001B720;
extern u8 *D_8001B724;
extern s32 *D_8001B728;
extern s32 D_8001B730;
extern s32 D_8001B734;
extern s32 func_800157CC;
s32 cd_init_main(void) {
    s8 *ptr_1;
    unsigned short value_2;
    double value_3;
    int value_4;
    int value_5;
    unsigned long value_6;
    u8 *ptr_7;
    int value_8;
    s8 *ptr_9;
    unsigned long value_10;
    s32 *ptr_11;
    s8 *ptr_12;
    int value_13;
    s8 *ptr_14;
    int value_15;
    int value_16;
    long value_17;
    s32 *ptr_18;
    int value_19;
    int value_20;
    s8 *ptr_21;
    int value_22;
    s32 value_23;
    int value_24;
    s8 *ptr_25;
    s32 *ptr_26;
    int value_27;
    u8 *ptr_28;
    int value_29;
    s8 *ptr_30;
    s32 *ptr_31;
    int value_32;
    s8 *ptr_33;
    s8 *ptr_34;
    int value_35;
    s8 *ptr_36;
    long long value_37;
    u8 *ptr_38;
    s32 *ptr_39;
    unsigned long value_40;
    s8 *ptr_41;
    s8 *ptr_42;
    int value_43;
    s32 value_44;
    ptr_31 = ptr_39;
    func_80013894(&D_8001CD34);
    ptr_26 = &func_800157CC;
    ptr_25 = &D_8001B734;
    ptr_21 = ptr_25;
    {
        func_8001389C(&D_8001CD40, ptr_21);
        value_20 = (value_24 = 0);
        value_2 = (value_37 = (D_8001B471 = value_20));
        value_23 = (D_8001B450 = (D_8001B454 = (value_44 = (D_8001B470 = value_2))));
        D_8001B460 = (D_8001B464 = value_23);
    };
    {
        value_16 = 0;
        func_8001A654();
        func_8001A684(2, ptr_26);
        value_6 = (*D_8001B718 = (unsigned long)1);
        ptr_42 = (s8 *)(&D_8001B730);
        value_4 = 2;
        value_29 = value_6;
        ptr_30 = (ptr_41 = ptr_42);
        ptr_12 = ptr_30;
        value_15 = *D_8001B724;
        value_44 = value_15;
        if (7 & (value_40 = value_44)) {

            {
                do {
                    {
                        value_20 = 1;
                        *D_8001B718 = 1;
                        *D_8001B724 = (unsigned char)7;
                        *D_8001B720 = 7;
                    }
                } while (7 & (*D_8001B724));
            }
        }
        value_29 = 1;
        value_10 = (unsigned long)1;
        ptr_38 = (u8 *)ptr_12;
        ptr_28 = (ptr_21 = (ptr_42 = ptr_38));
        ptr_36 = ptr_42;
        if (value_29) {
            ptr_42[2] = 0;
            ptr_12 = ptr_42;
        }
        value_32 = -1;
        ptr_12 = 2 + ptr_12;
        value_35 = (value_15 = value_3);
        ptr_14 = ptr_42;
        value_22 = 0;
        ptr_1 = ptr_14;
        ptr_7 = ptr_1;
        /* FAKE: volatile temp kept: removing it changes the compiled code */
        *((u8 *)(ptr_38 + 1)) = (u8)(*((volatile u8 *)ptr_12));
        value_3 = value_22;
        ptr_7 = (s8 *)ptr_7;
        value_5 = value_35;
        ptr_25 = D_8001B718;
        value_29 = (value_35 = 0U);
        ptr_9 = ptr_12;
        *ptr_7 = 2;
        *ptr_25 = 0;
        *D_8001B724 = (value_16 = 0);
        *D_8001B728 = 0x1325;
        func_80014BE8(1, value_13 = value_35 * 0, 0, 0);
        value_17 = value_32;
        value_19 = 0;
        if (0x10 & D_8001B460) {

            if (ptr_7 = D_8001B724) {
                func_80014BE8(value_13 = 1, value_16, 0, 0);
            } else {
                func_80014BE8(1, value_19, 0, 0);
            }
        }
        value_23 = (int)0xC;
        value_29 = value_23;
        value_44 = func_80014BE8(0xA, 0, 0, 0);
        ptr_33 = ptr_12;
        if (value_44 == 0) {
            value_15 = 0;
            value_29 = func_80014BE8(value_29, value_15, value_15, value_15);
            value_16 = 1;
            value_29 = (value_8 = value_29 == value_15);
            value_29 = (value_16 = -value_16);
            if (value_8) {
                if (ptr_33) {
                    value_35 = value_15;
                } else {
                    value_35 = value_15;
                }
                if (2 == func_800146A0(value_35, 0)) {
                    if (ptr_9) {
                        return value_15;
                    } else {
                        do {

                            do {
                                return value_15;
                            } while (value_15);

                        } while (value_15);
                    }
                }
                if (ptr_36 || value_8) {
                    return value_17;
                } else {
                    return value_17;
                }
            }
            return value_29;
        }
    }
    return (short)(-1);
    ptr_34 = ptr_12;
    if (ptr_34) {
    } else {
        return -((long long)1);
    }
}
#endif

#if N2O_FUNCTION == 0x8001546C
// 0x8001546C
typedef struct Unk_8001546C {
    volatile u8 unk0; /* off 0x0 */
    volatile u8 unk1; /* off 0x1 */
} Unk_8001546C;

s32 vsync_main(s32);
void func_80013894(void *);
void func_8001389C(void *, ...);
void func_8001507C(void);
extern s32 *D_8001B75C;
extern u8 D_8001B471;
extern char *D_8001B478[];
extern char *D_8001B4F8[];
extern Unk_8001546C D_8001B730;
extern char D_8001CC44[];
extern char D_8001CC54[];
extern char D_8001CD4C[];
extern s32 D_8001D354;
extern s32 D_8001D358;
extern char *D_8001D35C;

s32 func_8001546C(s32 arg0) {
    char **q;
    char **r;
    Unk_8001546C *p;
    s32 limit;
    s32 result;
    s32 index0;
    char **ptr;
    s32 index1;
    char *value;
    s32 count;
    s32 previous;
    D_8001D354 = vsync_main(-1) + 0x3C0;
    limit = 0x3C0000;
    q = D_8001B478;
    p = &D_8001B730;
    r = D_8001B4F8;
    D_8001D358 = 0;
    D_8001D35C = D_8001CD4C;
    while (1) {
        if ((D_8001D354 < vsync_main(-1)) ||
            ((count = D_8001D358, previous = count++, D_8001D358 = count, previous > limit))) {
            func_80013894(D_8001CC44);
            ptr = &D_8001D35C;
            index0 = p->unk0;
            index1 = p->unk1;
            value = r[index1];
            func_8001389C(D_8001CC54, *ptr, q[D_8001B471], r[index0], value);
            func_8001507C();
            result = -1;
        } else {
            result = 0;
        }
        if (result) {
            return -1;
        }
        if ((*D_8001B75C) & 0x1000000) {
            if (arg0) {
                return 1;
            }
        } else {
            return 0;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x800155D4
// 0x800155D4
extern vu8 *D_8001B718;
extern vu8 *D_8001B724;
extern vu32 *D_8001B74C;
extern vu32 *D_8001B728;
extern vu32 *D_8001B750;
extern vu32 *D_8001B754;
extern vu32 *D_8001B758;
extern vu32 *D_8001B75C;

s32 func_800155D4(s32 a0, s32 a1)
{
    *D_8001B718 = 0;
    *D_8001B724 = 0x80;
    *D_8001B74C = 0x20943;
    *D_8001B728 = 0x1323;
    *D_8001B750 |= 0x8000;
    *D_8001B754 = a0;
    *D_8001B758 = a1 | 0x10000;
    while (!(*D_8001B718 & 0x40));
    *D_8001B75C = 0x11000000;
    while (*D_8001B75C & 0x1000000);
    *D_8001B728 = 0x1325;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x800156D4
// 0x800156D4
extern vu8 *D_8001B718;
extern vu8 *D_8001B724;
extern vu32 *D_8001B74C;
extern vu32 *D_8001B728;
extern vu32 *D_8001B750;
extern vu32 *D_8001B754;
extern vu32 *D_8001B758;
extern vu32 *D_8001B75C;

s32 func_800156D4(s32 a0, s32 a1) {
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 tmp;

    *D_8001B718 = 0;
    *D_8001B724 = 0x80;
    *D_8001B74C = 0x21020843;
    *D_8001B728 = 0x1325;
    *D_8001B750 |= 0x8000;
    *D_8001B754 = a0;
    *D_8001B758 = a1 | 0x10000;
    while (!(*D_8001B718 & 0x40))
        ;
    *D_8001B75C = 0x11400100;
    tmp = *D_8001B75C;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x800157C0
// 0x800157C0
extern s32 D_8001B6FC;

void func_800157C0(s32 arg0) {
    D_8001B6FC = arg0;
}
#endif

#if N2O_FUNCTION == 0x800157CC
// 0x800157CC
extern volatile u8 *D_8001B718;
extern u8 D_8001B731[];
extern void (*D_8001B454)(s32, void *);
extern void (*D_8001B450)(s32, void *);
extern char D_8001D33C[];
extern char D_8001D344[];
extern s32 func_80014144(void);

void func_800157CC(void) {
    s32 tmp1;
    u8 tmp2;
    u8 *p;
    u8 *q;

    p = D_8001B731;
    q = p - 1;
    tmp2 = *D_8001B718 & 3;
    while ((tmp1 = func_80014144()) != 0) {
        if (tmp1 & 4) {
            if (D_8001B454 != 0) {
                D_8001B454(*p, D_8001D344);
            }
        }
        if (!(tmp1 & 2)) {
            continue;
        }
        if (D_8001B450 == 0) {
            continue;
        }
        D_8001B450(*q, D_8001D33C);
    }
    *D_8001B718 = tmp2;
}
#endif

#if N2O_FUNCTION == 0x800158A4
// 0x800158A4
typedef struct Unk_800158A4_3 {
    s8 unk00[0x5F8]; /* off 0x0 */
} Unk_800158A4_3;

typedef union Unk_800158A4_2 {
    volatile s8 unk00; /* off 0x0 */
    s8 unk00_2[16];    /* off 0x0 */
} Unk_800158A4_2;

typedef struct Unk_800158A4 {
    u32 pad_00[2]; /* off 0x0 */
    s8 unk08[16];  /* off 0x8 */
} Unk016;

extern s32 D_8001B76C;
extern s32 D_8001B468;
extern s32 D_8001B45C;
extern char D_8001CD58[];
extern char D_8001CD74[];
extern char D_8001CD8C[];
extern char D_8001CDA8[];
extern char D_8001CDC8[];
extern char D_8001CDD4[];
extern Unk_800158A4_3 D_8001D374;

s32 cd_newmedia_main();
s32 func_80015E60(s32 value3, s8 *arg1);
s32 func_80015F04(s32 value3);
s32 func_80015B7C(s8 *a, s8 *b);
s32 func_8001389C();

Unk016 *CdSearchFile(Unk016 *arg0, s8 *arg1) {
    s8 *ptr;
    s8 *ptr2;
    Unk_800158A4_2 value;
    int value2;
    int value3;
    int i;
    u8 value4;
    int value5;
    int value6;
    Unk016 *ptr3;
    s8 *ptr4;
    s32 index;

    if (D_8001B76C != D_8001B468) {
        if (cd_newmedia_main() == 0) {
            return 0;
        }
        D_8001B76C = D_8001B468;
    }
    if (arg1[0] != '\\') {
        return 0;
    }
    /* Preserve the required volatile first-byte initialization. */
    value.unk00 = 0;
    value3 = 1;
    ptr = arg1;
    i = 0;
    value5 = '\\';
    value6 = -1;
    do {
        ptr2 = value.unk00_2;
        value4 = *ptr;
        if ((*ptr) != value5) {
            int value7 = '\\';
            do {
                if (value4 == 0) {
                    goto end;
                }
                ptr++;
                *(ptr2++) = value4;
                value4 = *ptr;
            } while ((*ptr) != value7);
        }
        if ((*ptr) == 0) {
            break;
        }
        ptr++;
        *ptr2 = 0;
        value3 = func_80015E60(value3, value.unk00_2);
        if (value3 == value6) {
            value.unk00_2[0] = 0;
            break;
        }
        i++;
    } while (i < 8);
end:
    if (i >= 8) {
        if (D_8001B45C > 0) {
            func_8001389C(D_8001CD58, arg1, i);
        }
        return 0;
    }

    if (value.unk00_2[0] == 0) {
        if (D_8001B45C > 0) {
            func_8001389C(D_8001CD74, arg1);
        }
        return 0;
    }
    *ptr2 = 0;
    value2 = value3;
    if (func_80015F04(value2) == 0) {
        if (D_8001B45C > 0) {
            func_8001389C(D_8001CD8C);
        }
        return 0;
    }
    if (D_8001B45C > 1) {
        func_8001389C(D_8001CDA8, value.unk00_2);
    }

    i = 0;
    {
        s8 *ptr5 = D_8001D374.unk00;
        ptr3 = (Unk016 *)(ptr5 - 8);
        ptr4 = ptr3->unk08;
        index = 0;
        for (i = 0; i <= 0x3F; ptr3++, ptr4 += 24, i++, index += 24) {
            if (D_8001D374.unk00[index] == 0) {
                break;
            }
            if (func_80015B7C(ptr4, value.unk00_2)) {
                Unk016 *ptr6 = arg0;
                if (D_8001B45C >= 2) {
                    func_8001389C(D_8001CDC8, value.unk00_2);
                }
                *ptr6 = *ptr3;
                return ptr3;
            }
        }
    }

    if (D_8001B45C > 0) {
        func_8001389C(D_8001CDD4, value.unk00_2);
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80015B7C
// 0x80015B7C
/* identical to func_8002BE84 (matched), with its names changed by decomp.wtf */
s32 D_8001A3A4(s32, s32, s32);
s32 func_80015B7C(s32 a, s32 b) {
    return D_8001A3A4(a, b, 0xC) == 0;
}
#endif

#if N2O_FUNCTION == 0x80015B9C
// 0x80015B9C
typedef struct {
    u8 b[4];
} Unk253;
extern u8 D_8001D96C[];
extern u8 D_8001D970[];
extern u8 D_8001D974[];
extern u8 D_8001EF6C[];
extern s32 D_8001B45C;
extern s32 D_8001B768;
extern char D_8001CDE4[];
extern char D_8001CE10[];
extern char D_8001CE18[];
extern char D_8001CE48[];
extern char D_8001CE6C[];
extern char D_8001CE8C[];
extern char D_8001CEA0[];
s32 func_800161A0(s32, s32, void *);
s32 func_8001A3A4(void *, void *, s32);
void func_8001389C(char *, ...);
void func_8001A2F4(void *, void *, s32, s32);
s32 cd_newmedia_main(void) {
    u8 aux1;
    u8 aux2;
    s32 aux3;
    s32 *aux4;
    Unk253 stk1;
    int aux5;
    u8 *aux6;
    u8 *aux7;
    char aux8;
    int aux9;
    unsigned int aux10;
    int aux11;
    int aux12;
    unsigned char aux13;
    int aux14;
    Unk253 *aux15;
    u8 *buf = D_8001EF6C;
    int aux16;
    u8 *aux17;
    int aux18;
    int aux19;
    s32 aux20;
    int aux21;
    u8 *aux22;
    u8 *end;
    u8 *table, *names;
    u8 *aux23;
    unsigned int aux24;
    u8 *aux25;
    u8 *aux26;
    s32 r = func_800161A0(1, 0x10, buf);
    aux15 = &stk1;
    if (r != 1) {
        if (D_8001B45C > 0) {
            {
                func_8001389C(D_8001CDE4);
            }
        }
        return 0;
    }
    if (func_8001A3A4(buf + 1, D_8001CE10, 5) != 0) {
        if (D_8001B45C > 0) {
            func_8001389C(D_8001CE18);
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
    if (func_800161A0(aux8, aux20, aux6) != aux3) {
        if (D_8001B45C > 0) {
            if (D_8001EF6C) {
                if (aux15) {
                    func_8001389C(D_8001CE48, *((s32 *)aux15));
                } else {
                    func_8001389C(D_8001CE48, inline_fn(aux15));
                }
            } else {
                aux4 = (s32 *)aux15;
                func_8001389C(D_8001CE48, *aux4);
            }
        }
        return 0;
    }
    aux7 = aux6;
    if (D_8001B45C >= 2) {
        func_8001389C(D_8001CE6C);
    }
    end = aux7;
    aux22 = aux7;
    end = end + 0x800;
    aux5 = 0;
    if (aux7 < end) {
        table = D_8001D974;
        names = table + 4;
        aux17 = end;
        for (;;) {
            {
            }
            if (0 == aux7[0]) {
                goto records_end;
            }
            {
                int off = aux5 * 44;
                u8 *nm;
                unsigned n1;
                if (aux9 = 0) {
                }
                *((Unk253 *)((off + (u32)table))) = *((Unk253 *)(aux7 + 2));
                nm = (u8 *)(off + (u32)names);
                n1 = aux5 + 1;
                aux25 = &aux7[0];
                aux6 = aux25;
                aux1 = aux7[6];
                aux2 = (*((s32 *)(D_8001D970 + off)) = aux1);
                *((s32 *)(D_8001D96C + off)) = (aux24 = n1);
                r = 8;
                aux18 = 0;
                func_8001A2F4(nm, aux7 + r, *aux6, aux5);
                nm[aux11 = *aux6] = 0;
                aux7 += aux7[aux18] + ((aux7[0] & 1) + r);
                if (D_8001B45C > (aux11 = 2 - 1)) {
                    func_8001389C(D_8001CE8C, *((s32 *)(D_8001D974 + off)), *((s32 *)(D_8001D96C + off)),
                                  *((s32 *)(off + D_8001D970)), nm);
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
        *((s32 *)(D_8001D970 + (11 * ((aux16 * 2) * 2)))) = 0;
    }
    D_8001B768 = 0;
    if (2 <= D_8001B45C) {
        func_8001389C(D_8001CEA0, aux5);
    }
    return 1;
}
#endif

#if N2O_FUNCTION == 0x80015E60
// 0x80015E60
/* identical to func_8002C168 (matched), with its names changed by decomp.wtf */
void D_8001D920(s32, u8, u8, u8);
s32 func_8001A334(s32, void *);

s32 func_80015E60(s32 a, s32 b) {
    s32 i = 0;
    char *q = (char *)D_8001D920 + 0x58;
    s32 off = 0;
    for (; i < 0x80; i++) {
        s32 v = *(s32 *)((char *)D_8001D920 + 0x50 + off);
        if (v == 0) break;
        if (v == a) {
            if (func_8001A334(b, q) == 0) { q += 0x2C; return i + 1; }
        }
        q += 0x2C;
        off += 0x2C;
    }
    return -1;
}
#endif

#if N2O_FUNCTION == 0x80015F04
// 0x80015F04
/* libmatch: identical to slus-01320-fe/func_800AA244 (matched), names swapped */
/* libmatch: identical to slus-00637/func_8002C20C (matched), names swapped */
extern s32 func_8001389C(s32, ...);
extern s32 D_8001CEE4;
typedef struct { s32 v; } __attribute__((packed)) UnalignedWord;
extern s32 D_8001B768, D_8001B45C;
extern char D_8001CEC4[], D_8001CF08[], D_8001CF24[];
extern u16 D_8001CF00;
extern s16 D_8001CF04;
extern s8 D_8001CF06;
extern u8 D_8001D36C[], D_8001EF6C[], D_8001F76C[];
extern char D_8001D948[];
s32 func_800161A0(s32,s32,void*);
void func_8001A2F4(void*,void*,u8);
void func_80013FC0(s32,void*);
s32 func_80015F04(s32 arg0) {
u8 *s0,*s3,*q; register u8 *s5 __asm__("$21"); register u8 *s4 __asm__("$20"); s32 s1,s2; s32 h,b; UnalignedWord t;
if(arg0==D_8001B768)return 1;
if(func_800161A0(1,*(s32*)(D_8001D948+arg0*44),D_8001EF6C)!=1){
if(D_8001B45C>0)func_8001389C(D_8001CEC4); return -1;
}
s0=D_8001EF6C;
if(D_8001B45C>=2)func_8001389C(&D_8001CEE4);
s2=0;
if(s0<s0+0x800){
s5=D_8001D36C;s3=s5+8;s1=0;s4=s5;
while(1){
if(!*s0)break;
t=*(UnalignedWord*)(s0+2);
func_80013FC0(t.v,s4);
q=s5+4;*(UnalignedWord*)(s1+(s32)q)=*(UnalignedWord*)(s0+10);
switch(s2){
case 0:*(u16*)(s5+8)=D_8001CF00;break;
case 1:h=D_8001CF04;b=D_8001CF06;*(volatile s16*)(s5+32)=h;*(volatile s8*)(s5+34)=b;break;
default:func_8001A2F4(s3,s0+33,s0[32]);s3[s0[32]]=0;break;
}
if(D_8001B45C>=2)func_8001389C(D_8001CF08,D_8001D36C[s1],D_8001D36C[s1+1],D_8001D36C[s1+2],*(s32*)(D_8001D36C+s1+4),s3);
s3+=24;s1+=24;s0+=*s0;s4+=24;s2++;
if(s2>=64 || s0>=D_8001F76C)break;
}}
D_8001B768=arg0;
if(s2<64)D_8001D36C[s2*24+8]=0;
if(D_8001B45C>=2)func_8001389C(D_8001CF24,s2);
return 1;
}
#endif

#if N2O_FUNCTION == 0x800161A0
// 0x800161A0
s32 func_800161A0(s32 arg0, s32 arg1, s32 arg2) {
    u8 buf[8];

    func_80013FC0(arg1, buf);
    func_80013B60(2, buf, 0);
    func_800167C4(arg0, arg2, 0x80);
    return !func_800168C4(0, 0);
}
#endif

#if N2O_FUNCTION == 0x80016214
// 0x80016214
/* libmatch: identical to owner-alternate-sles-008-09/func_800162AC (matched), names swapped */
/* libmatch: identical to slus-00637/cd_read_data_ready_overlay (matched), names swapped */
extern vs32 D_8001B7AC[];
s32 func_80013C9C(u8, s32);

extern Unk082 D_8001B77C;
extern s32 D_8001B79C;
extern s32 D_8001CF48;
extern void (*D_8001B778)(s32, s32);
extern s32 vsync_main(s32);
extern void func_80016474(void);
extern void func_80016540(s32);
extern void func_80013F7C(void *);
extern void func_80013FA0(s32);
extern void func_80013F5C(void *, s32);
extern void func_80013F3C(void *, s32);
extern s32 func_800140C4(void *);
extern void func_80013894(void *);
extern void func_80013B38(s32);
extern void func_80013B4C(s32);
#define HIDE(p, x)                                                                                                     \
    p = (void *)((s32)p + (s32)x);                                                                                     \
    p = (void *)((s32)p - (s32)x)
void func_80016214(u8 intr, s32 result) {
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    s32 buf[4];
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile Unk082 *p, *r, *t, *u;
    s32 *q;
    p = &D_8001B77C;
    HIDE(p, result);
    p->result = result;
    if (intr == 1) {
        if (p->left > 0) {
            if (p->count == 512) {
                if (p->flags & 1) {
                    func_80013F7C(0);
                    func_80013F5C(buf, 3);
                    func_80013FA0(0);
                    func_80013F7C(func_80016474);
                } else
                    func_80013F3C(buf, 3);
                {
                    s32 n = func_800140C4(buf);
                    q = &D_8001B79C;
                    HIDE(q, result);
                    if (n != *q) {
                        func_80013894(&D_8001CF48);
                        u = (Unk082 *)((s8 *)q - 32);
                        HIDE(u, result);
                        u->left = -1;
                    }
                }
            }
            q = (s32 *)D_8001B7AC;
            HIDE(q, result);
            if (*q & 1)
                func_80013F5C((void *)q[-10], q[-8]);
            else {
                func_80013F3C((void *)q[-10], q[-8]);
                r = (Unk082 *)((s8 *)q - 48);
                HIDE(r, result);
                r->buffer = (s32 *)q[-10] + q[-8];
                r->left = r->left - 1;
                r->sector = r->sector + 1;
            }
        }
    } else
        p->left = -1;
    {
        s32 n = vsync_main(-1);
        t = &D_8001B77C;
        HIDE(t, result);
        t->time = n;
    }
    if (t->left < 0)
        func_80016540(1);
    if (vsync_main(-1) > t->start + 1200)
        t->left = -1;
    if (t->left == 0 || vsync_main(-1) > t->start + 1200) {
        func_80013B38(t->cb24);
        func_80013B4C(t->cb28);
        if (t->flags & 1)
            func_80013F7C((void *)t->cb2c);
        func_80013C9C(9, 0);
        if (D_8001B778) {
            s32 event = 5;
            if (t->left == 0)
                event = 2;
            D_8001B778(event, result);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80016474
// 0x80016474
typedef struct Unk_80016474 {
    char pad_00[0x08];  /* off 0x0 */
    volatile s32 unk08; /* off 0x8 */
    char pad_0C[0x04];  /* off 0xC */
    s32 unk10;          /* off 0x10 */
    volatile s32 unk14; /* off 0x14 */
    char pad_18[0x08];  /* off 0x18 */
    volatile s32 unk20; /* off 0x20 */
    s32 unk24;          /* off 0x24 */
    s32 unk28;          /* off 0x28 */
    s32 unk2C;          /* off 0x2C */
    s32 unk30;          /* off 0x30 */
    s32 unk34;          /* off 0x34 */
} Unk_80016474;

extern s32 D_8001B77C[];
extern void (*D_8001B778)(s32, s32);

void func_80016474(void) {
    Unk_80016474 *ptr = (Unk_80016474 *)D_8001B77C;
    void (*cb)(s32, s32);
    s32 value, value2;

    ptr = (Unk_80016474 *)((s32)ptr + value2);
    ptr = (Unk_80016474 *)((s32)ptr - value2);
    value = ptr->unk10;
    value2 = ptr->unk08;
    value2 += value << 2;
    ptr->unk08 = value2;
    ptr->unk14 = ptr->unk14 - 1;
    ptr->unk20 = ptr->unk20 + 1;
    if (ptr->unk14 == 0) {
        func_80013B38(ptr->unk24);
        func_80013B4C(ptr->unk28);
        if (ptr->unk30 & 1)
            func_80013F7C(ptr->unk2C);
        func_80013C9C(9, 0);
        cb = D_8001B778;
        if (cb)
            cb(2, ptr->unk34);
    }
}
#endif

#if N2O_FUNCTION == 0x80016540
// 0x80016540
/* libmatch: identical to owner-alternate-sles-008-09/func_800165D8 (matched), names swapped */
/* libmatch: identical to slus-00637/func_80079168 (matched), names swapped */
extern vs32 D_8001B7AC[];
extern s32 D_8001CF60;
s32 func_80013C9C(u8, s32);
extern s32 D_8001CF78;
extern volatile s32 D_8001B77C[];
extern volatile s32 D_8001B788[];
extern s32 vsync_main();
extern s32 func_80013B38();
extern s32 func_80013B4C();
extern s32 func_80013F7C();
extern s32 func_800139B4();
extern s32 func_800139C4();
extern s32 func_800139E4();
extern s32 func_80013A5C();
extern s32 func_80013B60();
extern s32 func_800140C4();
extern s32 func_80013894();
extern void func_80016214();
extern void func_80016474();
s32 func_80016540(s32 a0) {
    s32 *p;
    s32 val;
    s32 *q;
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 *e;
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 *e2;
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 *cd_error_ptr;
    s32 v;
    s32 *ptr;
    s32 t;
    int val2;
    u8 buf[4];
    func_80013B38(0);
    func_80013B4C(0);
    p = D_8001B7AC;
    p = (s32 *)(((s32)p) + a0);
    p = (s32 *)(((s32)p) - a0);
    if ((*p) & 1) {
        func_80013F7C(0);
    }
    if (func_800139B4() & 16) {
        v = vsync_main(-1);
        if (!(v & 63)) {
            func_80013894(&D_8001CF60);
        }
        func_80013C9C(1, 0);
        t = vsync_main(-1);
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
        func_80013894(&D_8001CF78);
        func_80013B60(9, 0, 0);
        v = func_800139E4();
        if (!func_80013B60(2, v, 0)) {
            e2 = p - 12;
            e2 = (s32 *)(((s32)e2) + a0);
            e2 = (s32 *)(((s32)e2) - a0);
            val = -1;
            e2[5] = val;
            return p[-7];
        }
    }
    func_80013A5C();
    q = D_8001B788;
    q = (s32 *)(((s32)q) + a0);
    q = (s32 *)(((s32)q) - a0);
    buf[0] = (val2 = *q);
    val2 = val2 & 255;
    if ((val2 != func_800139C4()) || a0) {
        if (!func_80013B60(14, buf, 0)) {
            e = q - 3;
            e = (s32 *)(((s32)e) + val2);
            e = (s32 *)(((s32)e) - val2);
            val = -1;
            e[5] = val;
            return e[5];
        }
    }
    v = func_800140C4(func_800139E4());
    p = D_8001B77C;
    p = (s32 *)(((s32)p) + v);
    ((s32 *)(((s32)p) - v))[8] = v;
    func_80013B4C(func_80016214);
    ptr = (s32 *)(((s32)p) - v);
    if (ptr[12] & 1) {
        func_80013F7C(func_80016474);
    }
    ptr[2] = ptr[1];
    func_80013C9C(6, 0);
    ptr[5] = ptr[0];
    ptr[6] = vsync_main(-1);
    return ptr[5];
}
#endif

#if N2O_FUNCTION == 0x80016730
// 0x80016730
/* identical to func_8002CAB8 (matched), with its names changed by decomp.wtf */
extern void D_8001B7A0(void);
void func_80016730(void)
{
  s32 *p = (s32 *) (((u8 *) D_8001B7A0) + 12);
  s32 *q;
  if ((*p) & 1)
  {
    func_80013FA0(0);
    q = p - 12;
  }
  else
  {
    q = p - 12;
  }
  q[5] = 0;
  func_80013B38(p[-3]);
  func_80013B4C(p[-2]);
  if ((*p) & 1)
  {
    p = q;
    func_80013F7C(p[11]);
  }
  func_80013C9C(9, 0);
}
#endif

#if N2O_FUNCTION == 0x800167C4
// 0x800167C4
struct Unk_800167C4 {
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unk0; /* off 0x0 */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unk4; /* off 0x4 */
    char pad_08[0x4];  /* off 0x8 */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unkC; /* off 0xC */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unk10; /* off 0x10 */
    char pad_14[0x8];   /* off 0x14 */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unk1C; /* off 0x1C */
    char pad_20[0x4];   /* off 0x20 */
    s32 unk24;          /* off 0x24 */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unk28; /* off 0x28 */
    s32 unk2C;          /* off 0x2C */
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 unk30; /* off 0x30 */
};

extern volatile s32 D_8001B77C[];
s32 func_800139B4(void);
s32 func_80013B38(s32);
s32 func_80013B4C(s32);
s32 func_80013F7C(s32);
s32 func_80013DD0(s32, s32, s32);
s32 func_80016540(s32);

s32 func_800167C4(s32 arg0, s32 arg1, s32 arg2) {
    struct Unk_800167C4 *ptr;
    struct Unk_800167C4 *ptr2;
    s32 value;
    s32 value2;

    ptr = (struct Unk_800167C4 *)D_8001B77C;
    ptr = (struct Unk_800167C4 *)((s32)ptr + arg2);
    ptr = (struct Unk_800167C4 *)((s32)ptr - arg2);
    ptr->unkC = arg2;
    value = ptr->unkC & 0x30;
    if (value == 0) {
        goto zero;
    }
    if (value == 0x20) {
        goto twenty;
    }
    value2 = 0x246;
    goto other;
zero:
    ptr->unk10 = 0x200;
    goto done;
twenty:
    ptr->unk10 = 0x249;
    goto done;
other:
    value = (s32)D_8001B77C;
    value += arg1;
    value -= arg1;
    ((struct Unk_800167C4 *)value)->unk10 = value2;
done:
    ptr2 = (struct Unk_800167C4 *)D_8001B77C;
    ptr2 = (struct Unk_800167C4 *)((s32)ptr2 + (s32)ptr);
    ptr2 = (struct Unk_800167C4 *)((s32)ptr2 - (s32)ptr);
    ptr2->unkC |= 0x20;
    ptr2->unk4 = arg1;
    ptr2->unk0 = arg0;
    ptr2->unk24 = func_80013B38(0);
    ptr2->unk28 = func_80013B4C(0);
    if (ptr2->unk30 & 1) {
        ptr2->unk2C = func_80013F7C(0);
    }
    ptr2->unk1C = vsync_main(-1);
    if (func_800139B4() & 0xE0) {
        func_80013DD0(9, 0, 0);
    }
    return func_80016540(0) > 0;
}
#endif

#if N2O_FUNCTION == 0x800168C4
// 0x800168C4
extern s32 vsync_main(s32);
extern void func_80013B18(s32,s32);
extern void func_80016540(s32);
extern s32 D_8001B790[];
s32 func_800168C4(s32 arg0,s32 arg1) {
s32 *p=&D_8001B790[2]; s32 r;
do {r=-1;
if(vsync_main(-1)<=p[0]+0x4B0){
if(p[-2]<0 || vsync_main(-1)>p[-1]+0x3C){
func_80016540(1);r=p[-7];
}else r=p[-2];
}
}while(arg0==0 && r>0);
func_80013B18(1,arg1);return r;
}
#endif

#if N2O_FUNCTION == 0x8001698C
// 0x8001698C
struct Unk_8001698C {
    char pad_00[0x5A0]; /* off 0x0 */
    s32 unk5A0;         /* off 0x5A0 */
};
extern s32 D_8001B1D8;
s32 func_8001698C(s32 arg0) {
    struct Unk_8001698C *ptr = (struct Unk_8001698C *)&D_8001B1D8;
    s32 value = ptr->unk5A0;
    ptr->unk5A0 = arg0;
    return value;
}
#endif

#if N2O_FUNCTION == 0x800169A0
// 0x800169A0
struct Unk_800169A0 {
    volatile s32 unk0; /* off 0x0 */
};

extern struct Unk_800169A0 D_8001B7AC[];

void func_800169A0(s32 arg0) {
    long value;
    int value_2;
    int value_3;
    int value_5;
    int value_6;
    int value_7;
    struct Unk_800169A0 *ptr;
    unsigned int value_8;
    int value_9;
    s32 value_10;
    s32 value_11;
    int value_13;
    unsigned int value_14;
    s32 value_15;
    int value_16;
    struct Unk_800169A0 *ptr_2;
    s32 old;
    value = arg0;
    value_15 = (long long)0x30;
    old = 1;
    value_7 = 0x30;

    value_9 = 4;
    old = value_9;
    value_16 = value_15;

    value_15 = value_7;
    ptr = &D_8001B7AC[value_15 / 4];
    value_9 = value_16;
    value_10 = old;
    value_9 = value_9 / value_10;
    value_3 = value_9;
    value_11 = value;
    old = value_11;
    {
        value_2 = -value_3;
        value_6 = value_2;
        ptr = ptr + value_6;
        value_14 = old;
        ptr_2 = ptr;
        value_3 = value_6;
        value_5 = value_3;
        value_5 = (value_15 = ptr_2->unk0);
        value_8 = value_5;
        old = value_5;
        value_13 = value_3;
        ptr = value_13 + ptr;
    }
    (ptr + value_9)->unk0 = value_14;
}
#endif

#if N2O_FUNCTION == 0x800169C4
// 0x800169C4
/* identical to func_800235BC (matched), with its names changed by decomp.wtf */
u16 func_800169C4(s32 a0, s32 mode, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    s16 sp[4];

    sp[0] = a3;
    sp[1] = a4;
    sp[3] = a6;
    switch (mode) {
    case 0:
        sp[2] = a5 / 4;
        break;
    case 1:
        sp[2] = a5 / 2;
        break;
    case 2:
        sp[2] = a5;
        break;
    }
    func_8001796C(sp, a0);
    return func_80016C64(mode, a2, a3, a4);
}
#endif

#if N2O_FUNCTION == 0x80016AAC
// 0x80016AAC
/* identical to func_800236A4 (matched), with its names changed by decomp.wtf */
extern s32 D_80016CA0(s32, s32);
extern s32 D_8001796C(s16 *, s32);
extern void func_800215F4(void *, s32, s32, s32);
extern void func_80022CCC(s32, s32);
extern char D_8002F0AC[];
extern char func_8005AF88[];

u16 func_80016AAC(s32 a, s32 b, s32 c) {
    s16 v[4];
    v[2] = 0x100;
    v[0] = b;
    v[1] = c;
    v[3] = 1;
    D_8001796C(v, a);
    return D_80016CA0(b, c);
}
#endif

#if N2O_FUNCTION == 0x80016B10
// 0x80016B10
/* identical to func_80023708 (matched), with its names changed by decomp.wtf */
extern s32 D_80016CA0(s32, s32);
extern s32 D_8001796C(s16 *, s32);

u16 func_80016B10(s32 a, s32 b, s32 c) {
    s16 v[4];
    v[2] = 0x10;
    v[0] = b;
    v[1] = c;
    v[3] = 1;
    D_8001796C(v, a);
    return D_80016CA0(b, c);
}
#endif

#if N2O_FUNCTION == 0x80016B74
// 0x80016B74
/* identical to func_8002376C (matched), with its names changed by decomp.wtf */
struct Unk_80016B74 {
    s16 unkF002; /* off 0x0 */
    s16 unkF003; /* off 0x2 */
    s16 unkF004; /* off 0x4 */
    s16 unkF005; /* off 0x6 */
    s16 unkF006; /* off 0x8 */
    s16 unkF007; /* off 0xA */
    s16 unkF008; /* off 0xC */
    s16 unkF009; /* off 0xE */
    s16 unkF00A; /* off 0x10 */
    s16 unkF00B; /* off 0x12 */
    s16 unkF00C; /* off 0x14 */
    u8 unkF00D;  /* off 0x16 */
    u8 unkF00E;  /* off 0x17 */
    u8 unkF011;  /* off 0x18 */
    u8 unkF012;  /* off 0x19 */
    u8 unkF014;  /* off 0x1A */
    u8 unkF016;  /* off 0x1B */
};
extern s32 func_8001B1C8();
s16 *func_80016B74(s16 *arg0, s16 arg1, s16 arg2, s16 arg3, s32 arg4) {
    s32 value = func_8001B1C8();

    ((struct Unk_80016B74 *)arg0)->unkF002 = arg1;
    ((struct Unk_80016B74 *)arg0)->unkF003 = arg2;
    ((struct Unk_80016B74 *)arg0)->unkF004 = arg3;
    ((struct Unk_80016B74 *)arg0)->unkF008 = 0;
    ((struct Unk_80016B74 *)arg0)->unkF009 = 0;
    ((struct Unk_80016B74 *)arg0)->unkF00A = 0;
    ((struct Unk_80016B74 *)arg0)->unkF00B = 0;
    ((struct Unk_80016B74 *)arg0)->unkF012 = 0;
    ((struct Unk_80016B74 *)arg0)->unkF014 = 0;
    ((struct Unk_80016B74 *)arg0)->unkF016 = 0;
    ((struct Unk_80016B74 *)arg0)->unkF00D = 1;
    ((struct Unk_80016B74 *)arg0)->unkF005 = arg4;
    if (value != 0) {
        ((struct Unk_80016B74 *)arg0)->unkF00E = arg4 < 0x121;
    } else {
        ((struct Unk_80016B74 *)arg0)->unkF00E = arg4 < 0x101;
    }
    ((struct Unk_80016B74 *)arg0)->unkF006 = arg1;
    ((struct Unk_80016B74 *)arg0)->unkF007 = arg2;
    ((struct Unk_80016B74 *)arg0)->unkF00C = 10;
    ((struct Unk_80016B74 *)arg0)->unkF011 = 0;
    return arg0;
}
#endif

#if N2O_FUNCTION == 0x80016C28
// 0x80016C28
/* identical to func_80023820 (matched), with its names changed by decomp.wtf */
Unk086 *func_80016C28(Unk086 *p, s16 a, s16 b, s16 c, s32 d) {
    p->a = a;
    p->b = b;
    p->c = c;
    p->e = 0;
    p->f = 0;
    p->g = 0;
    p->h = 0;
    p->j = 0;
    p->i = 0;
    p->l = 0;
    p->k = 0;
    p->d = d;
    return p;
}
#endif

#if N2O_FUNCTION == 0x80016C64
// 0x80016C64
/* identical to func_8002385C (matched), with its names changed by decomp.wtf */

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

s32 func_80016C64(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return ((arg0 & 3) << 7) | ((arg1 & 3) << 5) | ((s32) (arg3 & 0x100) >> 4) | ((s32) (arg2 & 0x3FF) >> 6) | ((arg3 & 0x200) * 4);
}
#endif

#if N2O_FUNCTION == 0x80016CA0
// 0x80016CA0
s32 func_80016CA0(s32 arg0, s32 arg1) {
    return (((arg1 << 6) | (((arg0 >> 4) & 0x3F))) & 0xffff);
}
#endif

#if N2O_FUNCTION == 0x80016CB8
// 0x80016CB8

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 (*D_8001B804)(s32 *, s32, s32, s32, s32);
extern s32 D_8001CF98;

void func_80016CB8(s32 arg0) {
    u32 tmp1;

    tmp1 = arg0 & 0xFFFF;
    D_8001B804(&D_8001CF98, (tmp1 >> 7) & 3, (tmp1 >> 5) & 3, (tmp1 << 6) & 0x7C0,
               ((tmp1 * 0x10) & 0x100) | ((tmp1 >> 2) & 0x200));
}
#endif

#if N2O_FUNCTION == 0x80016D18
// 0x80016D18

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

extern M2C_UNK (*D_8001B804)(M2C_UNK *, s32, u32);
extern M2C_UNK D_8001CFB0;

void func_80016D18(s32 arg0) {
    D_8001B804(&D_8001CFB0, (arg0 & 0x3F) * 0x10, (u32) (arg0 & 0xFFFF) >> 6);
}
#endif

#if N2O_FUNCTION == 0x80016D58
// 0x80016D58
/* identical to func_80023950 (matched), with its names changed by decomp.wtf */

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

s32 func_80016D58(s32 *arg0) {
    return (*arg0 & 0xFFFFFF) | 0x80000000;
}
#endif

#if N2O_FUNCTION == 0x80016D74
// 0x80016D74
/* identical to func_8002396C (matched), with its names changed by decomp.wtf */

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

s32 func_80016D74(s32 *arg0) {
    return (*arg0 & 0xFFFFFF) == 0xFFFFFF;
}
#endif

#if N2O_FUNCTION == 0x80016D90
// 0x80016D90
/* identical to func_80023988 (matched), with its names changed by decomp.wtf */

void func_80016D90(Unk066 *ot, Unk066 *p) {
    p->unk0 = (p->unk0 & 0xFF000000U) | (ot->unk0 & 0x00FFFFFFU);
    ot->unk0 = (ot->unk0 & 0xFF000000U) | (((u32)p) & 0x00FFFFFFU);
}
#endif

#if N2O_FUNCTION == 0x80016DCC
// 0x80016DCC
/* identical to func_800239C4 (matched), with its names changed by decomp.wtf */

void func_80016DCC(Unk066 *a0, u32 a1, Unk066 *a2) {
    a2->unk0 = (a2->unk0 & 0xFF000000U) | (a0->unk0 & 0x00FFFFFFU);
    a0->unk0 = (a0->unk0 & 0xFF000000U) | ((a1) & 0x00FFFFFFU);
}
#endif

#if N2O_FUNCTION == 0x80016E08
// 0x80016E08
/* identical to func_80023A00 (matched), with its names changed by decomp.wtf */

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

void func_80016E08(s32 *arg0, s32 arg1) {
    *arg0 = (*arg0 & 0xFF000000) | (arg1 & 0xFFFFFF);
}
#endif

#if N2O_FUNCTION == 0x80016E2C
// 0x80016E2C
/* identical to func_80023A24 (matched), with its names changed by decomp.wtf */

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

void func_80016E2C(s32 *arg0) {
    *arg0 |= 0xFFFFFF;
}
#endif

#if N2O_FUNCTION == 0x80016E44
// 0x80016E44
void func_80016E44(u8 *p, s32 v) {
    if (v != 0) {
        p[7] |= 2;
    } else {
        p[7] &= ~2;
    }
}
#endif

#if N2O_FUNCTION == 0x80016E6C
// 0x80016E6C
void func_80016E6C(u8 *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0[7] |= 1;
    } else {
        arg0[7] &= 0xFE;
    }
}
#endif

#if N2O_FUNCTION == 0x80016E94
// 0x80016E94
/* identical to func_80023A8C (matched), with its names changed by decomp.wtf */

void func_80016E94(void *arg0) {
    ((u8 *)arg0)[3] = 4;
    ((u8 *)arg0)[7] = 0x20;
}
#endif

#if N2O_FUNCTION == 0x80016EA8
// 0x80016EA8
/* identical to func_80023AA0 (matched), with its names changed by decomp.wtf */

void func_80016EA8(void *arg0) {
    ((u8 *)arg0)[3] = 7;
    ((u8 *)arg0)[7] = 0x24;
}
#endif

#if N2O_FUNCTION == 0x80016EBC
// 0x80016EBC
/* identical to func_80023AB4 (matched), with its names changed by decomp.wtf */

void func_80016EBC(void *arg0) {
    ((u8 *)arg0)[3] = 6;
    ((u8 *)arg0)[7] = 0x30;
}
#endif

#if N2O_FUNCTION == 0x80016ED0
// 0x80016ED0
void func_80016ED0(void *arg0) {
    ((s8 *)arg0)[3] = 9;
    ((s8 *)arg0)[7] = 0x34;
}
#endif

#if N2O_FUNCTION == 0x80016EE4
// 0x80016EE4
void func_80016EE4(void *arg0) {
    ((u8 *)arg0)[3] = 5;
    ((u8 *)arg0)[7] = 0x28;
}
#endif

#if N2O_FUNCTION == 0x80016F0C
// 0x80016F0C
void func_80016F0C(void *arg0) {
    ((u8 *)arg0)[3] = 8;
    ((u8 *)arg0)[7] = 0x38;
}
#endif

#if N2O_FUNCTION == 0x80016F20
// 0x80016F20
/* identical to func_80023B18 (matched), with its names changed by decomp.wtf */

void func_80016F20(void *arg0) {
    ((u8 *)arg0)[3] = 0xC;
    ((u8 *)arg0)[7] = 0x3C;
}
#endif

#if N2O_FUNCTION == 0x80016F34
// 0x80016F34
void func_80016F34(void *arg0) {
    ((u8 *)arg0)[3] = 3;
    ((u8 *)arg0)[7] = 0x74;
}
#endif

#if N2O_FUNCTION == 0x80016F48
// 0x80016F48
void func_80016F48(void *arg0) {
    ((u8 *)arg0)[3] = 3;
    ((u8 *)arg0)[7] = 0x7C;
}
#endif

#if N2O_FUNCTION == 0x80016F5C
// 0x80016F5C
void func_80016F5C(void *arg0) {
    ((u8 *)arg0)[3] = 4;
    ((u8 *)arg0)[7] = 0x64;
}
#endif

#if N2O_FUNCTION == 0x80016F70
// 0x80016F70
void func_80016F70(void *arg0) {
    ((u8 *)arg0)[3] = 2;
    ((u8 *)arg0)[7] = 0x68;
}
#endif

#if N2O_FUNCTION == 0x80016F84
// 0x80016F84
void func_80016F84(void *arg0) {
    ((u8 *)arg0)[3] = 2;
    ((u8 *)arg0)[7] = 0x70;
}
#endif

#if N2O_FUNCTION == 0x80016F98
// 0x80016F98
void func_80016F98(void *arg0) {
    ((u8 *)arg0)[3] = 2;
    ((u8 *)arg0)[7] = 0x78;
}
#endif

#if N2O_FUNCTION == 0x80016FAC
// 0x80016FAC
void func_80016FAC(void *arg0) {
    ((u8 *)arg0)[3] = 3;
    ((u8 *)arg0)[7] = 0x60;
}
#endif

#if N2O_FUNCTION == 0x80016FC0
// 0x80016FC0
void func_80016FC0(void *arg0) {
    ((u8 *)arg0)[3] = 3;
    ((u8 *)arg0)[7] = 0x40;
}
#endif

#if N2O_FUNCTION == 0x80016FD4
// 0x80016FD4
void func_80016FD4(void *arg0) {
    ((u8 *)arg0)[3] = 4;
    ((u8 *)arg0)[7] = 0x50;
}
#endif

#if N2O_FUNCTION == 0x80016FE8
// 0x80016FE8
/* identical to func_80023BE0 (matched), with its names changed by decomp.wtf */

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

void func_80016FE8(Unk095 *arg0) {
    arg0->unk3 = 5;
    arg0->unk7 = 0x48;
    arg0->unk14 = 0x55555555;
}
#endif

#if N2O_FUNCTION == 0x80017008
// 0x80017008
/* identical to func_80023C00 (matched), with its names changed by decomp.wtf */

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

void func_80017008(Unk096 *arg0) {
    arg0->unk3 = 7;
    arg0->unk7 = 0x58;
    arg0->unk1C = 0x55555555;
}
#endif

#if N2O_FUNCTION == 0x80017028
// 0x80017028
/* identical to func_80023C20 (matched), with its names changed by decomp.wtf */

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

void func_80017028(Unk097 *arg0) {
    arg0->unk3 = 6;
    arg0->unk7 = 0x4C;
    arg0->unk18 = 0x55555555;
}
#endif

#if N2O_FUNCTION == 0x80017048
// 0x80017048
void func_80017048(Unk098 *arg0) {
            arg0->unk3 = 0x9;
            arg0->unk7 = 0x5C;
            arg0->unk24 = 0x55555555;
}
#endif

#if N2O_FUNCTION == 0x80017068
// 0x80017068
void func_80017068(u8 *p, s32 dfe, s32 dtd, s32 tpage)
{
    p[3] = 1;
    *(u32 *)(p + 4) = 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}
#endif

#if N2O_FUNCTION == 0x80017094
// 0x80017094


void func_80017094(Unk062 *p, Unk081 *rect, s32 x, s32 y)
{
    s32 len = 5;

    if (rect->w == 0 || rect->h == 0) {
        len = 0;
    }
    p->code[0] = 0x01000000;
    p->code[1] = 0x80000000;
    ((u8 *)p)[3] = len;
    p->code[2] = *(u32 *)&rect->x;
    p->code[3] = (y << 16) | (x & 0xFFFF);
    p->code[4] = *(u32 *)&rect->w;
}
#endif

#if N2O_FUNCTION == 0x800170F4
// 0x800170F4
struct Unk_800170F4 {
    char pad_00[3]; /* off 0x0 */
    u8 unk03;       /* off 0x3 */
    s32 unk04;      /* off 0x4 */
    s32 unk08;      /* off 0x8 */
    s32 unk0C;      /* off 0xC */
};

struct Unk_800170F4_2 {
    union {
        s16 unk00[4];    /* off 0x0 */
        s32 unkF002[2]; /* off 0x0 */
    } u;
};

void func_800170F4(struct Unk_800170F4 *p, struct Unk_800170F4_2 *q) {
    s32 t = (q->u.unk00[2] * q->u.unk00[3] + 1) / 2;
    s32 n = t + 4;
    if ((u32)t >= 13)
        n = 0;
    p->unk03 = n;
    p->unk04 = 0xA0000000;
    p->unk08 = q->u.unkF002[0];
    p->unk0C = q->u.unkF002[1];
    *(s32 *)(((u8 *)p) + (n << 2)) = 0x01000000;
}
#endif

#if N2O_FUNCTION == 0x80017160
// 0x80017160
/* identical to func_80023D58 (matched), with its names changed by decomp.wtf */
s32 func_80017160(u8 *a, s32 *b) {
    s32 n = a[3] + ((u8 *)b)[3] + 1;
    if (n >= 0x11) {
        return -1;
    }
    a[3] = n;
    *b = 0;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80017198
// 0x80017198
extern char D_8001CFC0[];
extern char D_8001CFD8[];
extern char D_8001CFE8[];
extern char D_8001D000[];
extern char D_8001D00C[];
extern char D_8001CF98[];
extern int (* volatile D_8001B804)(void *, ...);
void print_draw_environment(Unk063 *s)
{
  char (*new_var6)[];
  char (*new_var4)[];
  s32 c;
  s16 new_var3;
  s32 d;
  int new_var5;
  s32 b;
  int new_var;
  s32 new_var8;
  register s32 page __asm__("$3");
  register int (*print)(void *, ...) __asm__("$2");
  s16 *new_var2;
  int new_var7;
  ;
  new_var5 = s->a;
  b = s->b;
  c = s->c;
  new_var3 = (*s).d;
  new_var2 = &s->f;
  d = new_var3;
  D_8001B804(D_8001CFC0, new_var5, b, c, d);
 ;
  ;
  b = *new_var2;
  {
  }
  new_var4 = &D_8001CFD8;
  D_8001B804(*new_var4, (*s).e, b);
  new_var5 = s->g;
  b = s->h;
  c = s->i;
  new_var7 = 3;
  d = s->j;
  new_var8 = b;
  D_8001B804(D_8001CFE8, new_var5, new_var8, c, d);
  D_8001B804(D_8001D000, s->dtd);
  D_8001B804(*(new_var6 = &D_8001D00C), s->dfe);
  page = s->tpage;
  ;
  print = D_8001B804;
  print(D_8001CF98, (page >> 7) & new_var7, (page >> 5) & new_var7, (page << 6) & 0x7c0, ((page << 4) & 0x100) + ((page >> 2) & 0x200));
}
#endif

#if N2O_FUNCTION == 0x8001729C
// 0x8001729C
extern int (*volatile D_8001B804)(void *, ...);
extern char D_8001D018[], D_8001D034[], D_8001D050[], D_8001D05C[];
void print_display_environment(Unk025 *arg0) {
    s32 value0, value1, value2, value3;
    value0 = arg0->a;
    value1 = arg0->b;
    value2 = arg0->c;
    value3 = arg0->d;
    D_8001B804(D_8001D018, value0, value1, value2, value3);
    value0 = arg0->e;
    value1 = arg0->f;
    value2 = arg0->g;
    value3 = arg0->h;
    D_8001B804(D_8001D034, value0, value1, value2, value3);
    D_8001B804(D_8001D050, arg0->i);
    D_8001B804(D_8001D05C, arg0->j);
}
#endif

#if N2O_FUNCTION == 0x800174B8
// 0x800174B8
extern u8 D_8001B80A[];
extern void (*D_8001B804)();
extern char D_8001D0D0[];
register u8 * volatile debug_bytes __asm__("$3");
u8 gpu_set_debug_level_main(u8 level) {
 u8 old;
 debug_bytes = D_8001B80A;
 old = debug_bytes[0];
 debug_bytes[0] = level;
 if(level) D_8001B804(D_8001D0D0,debug_bytes[0],debug_bytes[-2],debug_bytes[1]);
 return old;
}
#endif

#if N2O_FUNCTION == 0x80017514
// 0x80017514
extern Unk068 *D_8001B800;
extern void (*D_8001B804)(char *, ...);
extern u8 D_8001B809[];
extern char D_8001D0FC[];
extern void func_8001A6B4();
s32 SetGraphQueue(int arg0) {
    u8 *ptr;
    int val;
    u8 *p = D_8001B809;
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
            {
            }
            lvl = p[1];
            D_8001B804(D_8001D0FC, arg0);
        } else if (val2) {

            D_8001B804(D_8001D0FC, arg0);

        } else {
            D_8001B804(D_8001D0FC, arg0);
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
        fn342 = D_8001B800->fn34;
        fn342(1);
        val3 = 2;
        p[0] = arg0;
        func_8001A6B4(val3, 0);
    }
    return old;
}
#endif

#if N2O_FUNCTION == 0x800175B8
// 0x800175B8
/* identical to func_800241B0 (matched), with its names changed by decomp.wtf */


extern u8 D_8001B80A;

u8 func_800175B8(void) {
    return D_8001B80A;
}
#endif

#if N2O_FUNCTION == 0x800175C8
// 0x800175C8
extern volatile u8 D_8001B80A[];
extern void (*D_8001B804)(char *, ...);
extern char D_8001D110[];

s32 DrawSyncCallback(s32 func) {
    s32 *p;
    s32 old;
    p = (s32 *)D_8001B80A;
    if (D_8001B80A[0] >= 2) {
        D_8001B804(D_8001D110, func);
    }
    old = *(s32 *)(0xA + D_8001B80A);
    p = (s32 *)(0xA + D_8001B80A);
    *p = func;
    return old;
}
#endif

#if N2O_FUNCTION == 0x80017628
// 0x80017628
extern u8 D_8001B80A[];
extern u8 D_8001D12C[];
extern void (*D_8001B804)(void *, s32);
extern void (**D_8001B800)(s32);
extern void func_8001A264(void *, s32, s32);

void func_80017628(s32 a0)
{
    if (D_8001B80A[0] >= 2) {
        D_8001B804(D_8001D12C, a0);
    }

    if (a0 == 0) {
        func_8001A264(&D_8001B80A[0x6A], -1, 0x14);
    }

    D_8001B800[4](a0 ? 0x3000000 : 0x3000001);
}
#endif

#if N2O_FUNCTION == 0x800176C0
// 0x800176C0
/* identical to func_800242B8 (matched), with its names changed by decomp.wtf */
extern void D_8001D10C(s32);
extern char D_80017A9C[];
void func_800176C0(s32 a) {
    if (((Unk169 *)D_80017A9C)->unk3D6E >= 2) {
        (*(void (**)(void *, s32))(D_80017A9C + 0x3D68))((char *)&D_8001D10C + 0x34, a);
    }
    (*(Unk075 **)(D_80017A9C + 0x3D64))->fn(a);
}
#endif

#if N2O_FUNCTION == 0x80017728
// 0x80017728
/* libmatch: identical to slus-01320-fe/DebugPrintRect (matched), names swapped */
typedef union {
    u8 level;
    s16 bounds[3];
} DebugState;
extern DebugState D_8001B80A;
extern s32 (*D_8001B804)();
extern char D_8001D154[];
extern char D_8001D174[];
extern char D_8001D160[];
void func_80017728(char *name, s16 *r) {
    DebugState *cur;
    DebugState *state;
    int idx_w;
    s16 *rect;
    DebugState *base;
    s16 *rect2;
    char *label;
    int idx_x;
    s16 rect_y;
    int key;
    char *fmt;
    s16 rect_w;
    DebugState *alt_state;

    rect = r;
    state = &D_8001B80A;
    base = &D_8001B80A;
    if (state) {
        /* FAKE: empty do{}while(0) kept: removing it changes the compiled code */
        do {
        } while (0);
    } else {
        state = (alt_state = base);
    }
    key = state->level;
    switch (key) {
    case 1:
        cur = state;
        rect_w = rect[2];
        if (rect[2] > state->bounds[1] || (rect[2] + rect[0]) > cur->bounds[1] || rect[1] > cur->bounds[2] ||
            (rect[key] + rect[3]) > cur->bounds[2] || rect_w <= 0 || (key = rect[0]) < 0 || rect[1] < 0 || r[3] <= 0) {
            fmt = D_8001D154;
        } else {
            key = 1;
            return;
        }
        break;

    case 2:
        fmt = D_8001D174;
        break;

    default:
        return;
    }

    label = name;
    rect2 = r;
    D_8001B804(fmt, label);
    rect_y = rect2[1];
    idx_x = 0;
    idx_w = 2;
    {
        int x = r[idx_x];
        int y = rect_y;
        int w = r[idx_w];
        int h = r[3];
        if (r) {
            D_8001B804(D_8001D160, x, y, w, h);
        } else {
            D_8001B804(D_8001D160, x, y, w, h);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80017844
// 0x80017844
extern s32 D_8001D170;
extern char D_80017A9C[];
extern s32 D_80017728(void *, s32);

struct Unk_80017844_3 {
    char pad_00[0x8];                     /* off 0x0 */
    void (*unk08)(void *, s32, s32, s32); /* off 0x8 */
    void *unk0C;                          /* off 0xC */
};

struct Unk_80017844 {
    char pad_00[0x3D64];            /* off 0x0 */
    struct Unk_80017844_3 *unk3D64; /* off 0x3D64 */
};

struct Unk_80017844_2 {
    char pad_00[0x8]; /* off 0x0 */
    s32 unk08;        /* off 0x8 */
};

void func_80017844(s32 arg0, u8 arg1, u8 arg2, u8 arg3) {
    struct Unk_80017844 *ptr = (struct Unk_80017844 *)D_80017A9C;
    struct Unk_80017844_2 *value = (struct Unk_80017844_2 *)&D_8001D170;
    struct Unk_80017844_3 *obj;

    D_80017728(&value->unk08, arg0);
    obj = ptr->unk3D64;
    obj->unk08(obj->unk0C, arg0, 8, (arg3 << 16) | (arg2 << 8) | arg1);
}
#endif

#if N2O_FUNCTION == 0x800178D4
// 0x800178D4
/* identical to func_800244CC (matched), with its names changed by decomp.wtf */
extern s32 D_8001D170;
extern char D_80017A9C[];
extern s32 D_80017728(void *, s32);

void func_800178D4(s32 a, u8 b, u8 c, u8 d) {
    Unk073 *o;
    s32 w, t;
    D_80017728((char *)&D_8001D170 + 0x14, a);
    t = d << 16;
    w = 0x80000000 | (c << 8);
    o = *(Unk073 **)(D_80017A9C + 0x3D64);
    o->fn(o->a0C, a, 8, (t | w) | b);
}
#endif

#if N2O_FUNCTION == 0x8001796C
// 0x8001796C
extern s32 D_8001D170;
extern char D_80017A9C[];
extern s32 D_80017728(void *, void *);

typedef struct Unk_8001796C {
    char pad_00[8];                          /* off 0x0 */
    s32 (*vtable[1])(s32, void *, s32, s32); /* off 0x8 */
    char pad_0C[0x14];                       /* off 0xC */
    s32 unk20;                               /* off 0x20 */
} Unk_8001796C;

typedef struct Unk_80017A9C {
    char pad_00[0x3D64];   /* off 0x0 */
    Unk_8001796C *unk3D64; /* off 0x3D64 */
} Unk_80017A9C;

typedef struct Unk_8001D170 {
    char pad_00[0x20]; /* off 0x0 */
    char unk20;        /* off 0x20 */
} Unk_8001D170;

void func_8001796C(s32 arg0, s32 arg1) {
    Unk_8001796C *ptr;
    D_80017728(&((Unk_8001D170 *)&D_8001D170)->unk20, (void *)arg0);
    ptr = ((Unk_80017A9C *)D_80017A9C)->unk3D64;
    ptr->vtable[0](ptr->unk20, (void *)arg0, 8, arg1);
}
#endif

#if N2O_FUNCTION == 0x800179CC
// 0x800179CC
/* identical to func_800245C4 (matched), with its names changed by decomp.wtf */
extern s32 D_8001D170;
extern char D_80017A9C[];
extern s32 func_80017728(void *, void *);
struct Unk_800179CC {
    char pad_00[0x2C]; /* off 0x0 */
    s32 unk2C;         /* off 0x2C */
};
struct Unk_800179CC_2 {
    char pad_00[0x3D64];            /* off 0x0 */
    struct Unk_800179CC_3 *unk3D64; /* off 0x3D64 */
};
struct Unk_800179CC_3 {
    char pad_00[0x8];                        /* off 0x0 */
    void (*unk08)(void *, void *, s32, s32); /* off 0x8 */
    char pad_0C[0x10];                       /* off 0xC */
    void *unk1C;                             /* off 0x1C */
};

void func_800179CC(s32 arg0, s32 arg1) {
    struct Unk_800179CC_3 *obj;

    func_80017728(&((struct Unk_800179CC *)&D_8001D170)->unk2C, (void *)arg0);
    obj = ((struct Unk_800179CC_2 *)D_80017A9C)->unk3D64;
    obj->unk08(obj->unk1C, (void *)arg0, 8, arg1);
}
#endif

#if N2O_FUNCTION == 0x80017A2C
// 0x80017A2C
extern s32 D_8001B8A8[];
/* identical to func_80024624 (matched), with its names changed by decomp.wtf */
extern s32 D_8001D170;
extern void func_80017728(void *, void *);
extern Unk076 *D_8001B800;
s32 gpu_move_image(Unk072 *m, s32 x, s32 y) {
    long aux1;
    s32 aux2;
    s32 aux3;
    int *aux4;
    int aux5;
    char *aux6;
    s32 aux7;
    unsigned int aux8;
    int aux9;
    s32 *aux10;
    int aux11;
    int aux12;
    long aux13;
    int *aux14;
    int aux15;
    int aux16;
    func_80017728(((char *)(&D_8001D170)) + 0x38, m);
    aux15 = 1;
    aux9 = -1;
    if (m->b == 0) {
        if (aux15) {
        }
        if (aux15) {
            if (aux15) {
                return -1;
            }
        }
    }

    aux10 = &(*((s32 *)(&m->b)));
    aux12 = 2;
    aux5 = (aux16 = (unsigned char)(m->c != 0));
    aux1 = aux16;
    aux13 = aux1;
    aux8 = y;
    aux8 = aux8 << 16;
    if (aux13) {

        aux2 = (*m).a;
        D_8001B8A8[aux15] = y << 16;
        D_8001B8A8[aux15] = D_8001B8A8[aux15] | (0xFFFF & x);
        D_8001B8A8[0] = (aux8 = (y = (0, aux2)));

        aux7 = *(&(*((s32 *)(&m->b))));
        D_8001B8A8[aux12] = aux7;

        aux6 = (char *)D_8001B8A8;
        return D_8001B800->fn(D_8001B800->a18, aux6 + -8, 0x14, 0);
    }

    /* FAKE: empty do{}while(0) kept: removing it changes the compiled code */
    do {
    } while (0);
    if (aux15) {
    }

    return aux9;
}
#endif

#if N2O_FUNCTION == 0x80017AE4
// 0x80017AE4
extern u8 D_8001B80A;
extern int (*D_8001B804)();
extern u32 D_8001B8B4[],D_8001B8C8[];
extern char D_8001D1B4[];
u32 *clear_ordering_table_forward(u32 *a,s32 b) {
u32 low,high;
if(D_8001B80A>=2) D_8001B804(D_8001D1B4,a,b);
if(--b) {
low=0xFFFFFF; high=0xFF000000;
do {
u32 *next=a+1;
--b;
((u8*)a)[3]=0;
*a=(*a&high)|((u32)next&low);
a=next;
}while(b);
}
D_8001B8C8[0]=((u32)D_8001B8B4&0xFFFFFF)|0x04000000;
*a=(u32)D_8001B8C8&0xFFFFFF;
return a;
}
#endif

#if N2O_FUNCTION == 0x80017BAC
// 0x80017BAC
extern u8 D_8001B80A;
extern u32 D_8001B8B4[], D_8001B8C8[];
extern void (**D_8001B800)();
extern int (*D_8001B804)();
extern char D_8001D1CC[];

u32 *clear_ordering_table_reverse(u32 *arg0, s32 arg1) {
    if (D_8001B80A >= 2)
        D_8001B804(D_8001D1CC, arg0, arg1);
    D_8001B800[11](arg0, arg1);
    D_8001B8C8[0] = ((u32)D_8001B8B4 & 0xFFFFFF) | 0x04000000;
    *arg0 = (u32)D_8001B8C8 & 0xFFFFFF;
    return arg0;
}
#endif

#if N2O_FUNCTION == 0x80017C58
// 0x80017C58
struct Unk_80017C58 {
    char pad_00[0x3];    /* off 0x0 */
    unsigned char unk03; /* off 0x3 */
    char unk04[1];       /* off 0x4 */
};
struct Unk_80017C58_2 {
    char pad_00[0x14];                    /* off 0x0 */
    void (*unk14)(void *, unsigned char); /* off 0x14 */
    char pad_18[0x24];                    /* off 0x18 */
    int (*unk3C)(int);                    /* off 0x3C */
};
extern struct Unk_80017C58_2 *D_8001B800;
void func_80017C58(struct Unk_80017C58 *arg0) {
    unsigned char value = arg0->unk03;
    D_8001B800->unk3C(0);
    D_8001B800->unk14(&arg0->unk04, value);
}
#endif

#if N2O_FUNCTION == 0x80017CB4
// 0x80017CB4
typedef struct {
    char pad_00[8];                     /* off 0x0 */
    s32 (*unk08)(s32 *, s32, s32, s32); /* off 0x8 */
    char pad_0C[0xC];                   /* off 0xC */
    s32 *unk18;                         /* off 0x18 */
} Unk_80017CB4;

extern Unk_80017CB4 *D_8001B800;
extern s32 (*D_8001B804)(s32 *, s32);
extern u8 D_8001B80A;
extern s32 D_8001D1E4;

void func_80017CB4(s32 arg0) {
    if ((u8)D_8001B80A >= 2U) {
        D_8001B804(&D_8001D1E4, arg0);
    }
    D_8001B800->unk08(D_8001B800->unk18, arg0, 0, 0);
}
#endif

#if N2O_FUNCTION == 0x80017D24
// 0x80017D24
typedef struct {
    s32 pad[2];
    void (*fn8)(s32, void *, s32, s32);
    s32 pad2[3];
    s32 val18;
} Unk205;

typedef struct {
    u8 pad[0x1C];
    u32 f1C;
} Unk004;

extern u8 D_8001B80A[];
extern char D_8001D1F8[];
extern void (*D_8001B804)(char *, ...);
extern Unk205 *D_8001B800;
extern void func_8001871C(void *, void *);
extern void func_8001A2F4(void *, void *, s32);

void *func_80017D24(Unk004 *arg0)
{
    u8 *p = D_8001B80A;
    if (p[0] >= 2) {
        D_8001B804(D_8001D1F8, arg0);
    }
    func_8001871C(&arg0->f1C, arg0);
    arg0->f1C |= 0xFFFFFF;
    D_8001B800->fn8(D_8001B800->val18, &arg0->f1C, 0x40, 0);
    func_8001A2F4(p + 0xE, arg0, 0x5C);
    return arg0;
}
#endif

#if N2O_FUNCTION == 0x80017DE4
// 0x80017DE4
/* identical to func_800249DC (matched), with its names changed by decomp.wtf */
extern u8 D_80017A9C[];
extern u8 D_8001D1F8[];
s32 D_8001871C(void *, void *);
s32 D_8001A2F4(void *, void *, s32);

void func_80017DE4(u32 arg0, u32 *arg1) {
    u8 *p = &((Unk169 *)D_80017A9C)->unk3D6E;
    void *s0;
    if (*p >= 2) {
        (*(void (**)(void *, u32, u32 *))&((Unk169 *)D_80017A9C)->putDrawEnvFn)(&D_8001D1F8[0x18], arg0, arg1);
    }
    s0 = arg1 + 7;
    D_8001871C(s0, arg1);
    arg1[7] = (arg1[7] & 0xFF000000) | (arg0 & 0xFFFFFF);
    {
        Unk078 *q = *(Unk078 **)&D_80017A9C[0x3D64];
        q->fn(q->arg, s0, 0x40, 0);
    }
    D_8001A2F4(p + 0xE, arg1, 0x5C);
}
#endif

#if N2O_FUNCTION == 0x80017EBC
// 0x80017EBC
/* identical to func_80024AB4 (matched), with its names changed by decomp.wtf */
extern char D_80017A9C[];
extern void D_8001A2F4();

s32 func_80017EBC(s32 a) {
    D_8001A2F4(a, D_80017A9C + 0x3D7C, 0x5C);
    return a;
}
#endif

#if N2O_FUNCTION == 0x80018324
// 0x80018324
/* identical to func_80024F1C (matched), with its names changed by decomp.wtf */
extern s32 D_80017A9C;
extern void D_8001A2F4();
s32 func_80018324(s32 a) { D_8001A2F4(a, (char *)&D_80017A9C + 0x3DD8, 0x14); return a; }
#endif

#if N2O_FUNCTION == 0x80018358
// 0x80018358
struct Unk_80018358 {
    char pad_00[0x3D64]; /* off 0x0 */
    void *unk3D64;       /* off 0x3D64 */
};
struct Unk_80018358_2 {
    char pad_00[0x38];           /* off 0x0 */
    unsigned int (*unk38)(void); /* off 0x38 */
};
extern s32 D_80017A9C;
u32 func_80018358(void) {
    struct Unk_80018358 *base = (struct Unk_80018358 *)&D_80017A9C;
    struct Unk_80018358_2 *obj = (struct Unk_80018358_2 *)base->unk3D64;
    return obj->unk38() >> 31;
}
#endif

#if N2O_FUNCTION == 0x80018388
// 0x80018388
/* identical to func_80024F80 (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 D_80018AF8(s32); /* extern */

void func_80018388(Unk100 *arg0, s32 arg1) {
    arg0->unk3 = 2;
    arg0->unk4 = D_80018AF8(arg1);
    arg0->unk8 = 0;
}
#endif

#if N2O_FUNCTION == 0x800183C0
// 0x800183C0
u32 gpu_encode_draw_area_top_left(s32, s32); /* 0x800189AC */
typedef struct Unk_800183C0 {
    char pad_00[3]; /* off 0x0 */
    u8 unk3;        /* off 0x3 */
    s32 unk4;       /* off 0x4 */
    s32 unk8;       /* off 0x8 */
} Unk_800183C0;

typedef struct Unk_800183C0_2 {
    s16 unk0; /* off 0x0 */
    s16 unk2; /* off 0x2 */
    u16 unk4; /* off 0x4 */
    u16 unk6; /* off 0x6 */
} Unk_800183C0_2;

s32 D_80018A44(s16, s16); /* extern */

void func_800183C0(Unk_800183C0 *arg0, Unk_800183C0_2 *arg1) {
    arg0->unk3 = 2;
    arg0->unk4 = gpu_encode_draw_area_top_left(arg1->unk0, arg1->unk2);
    arg0->unk8 = D_80018A44((s16)(((u16)arg1->unk0 + arg1->unk4) - 1), (s16)(((u16)arg1->unk2 + arg1->unk6) - 1));
}
#endif

#if N2O_FUNCTION == 0x80018440
// 0x80018440
/* identical to func_80025038 (matched), with its names changed by decomp.wtf */

s32 D_80018ADC(s16, s16); /* extern */

void func_80018440(Unk103 *obj, void *src) {
    s16 *pair = (s16 *)src;

    obj->unk3 = 2;
    obj->unk4 = D_80018ADC(pair[0], pair[1]);
    obj->unk8 = 0;
}
#endif

#if N2O_FUNCTION == 0x80018480
// 0x80018480
/* identical to func_80025078 (matched), with its names changed by decomp.wtf */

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

void func_80018480(Unk104 *arg0, s32 arg1, s32 arg2) {
    s32 var_v1;

    arg0->unk3 = 2;
    var_v1 = 0xE6000000;
    if (arg1 != 0) {
        var_v1 = 0xE6000002;
    }
    arg0->unk4 = (s32) (var_v1 | (arg2 != 0));
    arg0->unk8 = 0;
}
#endif

#if N2O_FUNCTION == 0x800184A8
// 0x800184A8
void func_800184A8(u8 *p, s32 arg1) {
    p[3] = 2;
    if (arg1 != 0) {
        *(s32 *)(p + 4) = 0xE6000001;
    } else {
        *(s32 *)(p + 4) = 0xE6000000;
    }
    *(s32 *)(p + 8) = 0;
}
#endif

#if N2O_FUNCTION == 0x800184D0
// 0x800184D0
/* identical to func_800250C8 (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 D_8001898C(s32, s32, s32); /* extern */
s32 D_80018AF8(s32);           /* extern */

void func_800184D0(Unk105 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg0->unk3 = 2;
    arg0->unk4 = D_8001898C(arg1, arg2, arg3 & 0xFFFF);
    arg0->unk8 = D_80018AF8(arg4);
}
#endif

#if N2O_FUNCTION == 0x80018524
// 0x80018524
typedef struct {
    Unk083 r;
    s16 ox, oy;
    Unk083 tw;
    u16 page;
    u8 dtd, dfe, bg, red, g, b;
} Unk040;
extern s16 D_8001B80C, D_8001B80E;
void func_80018524(u32 *packet, Unk040 *env) {
    Unk040 *e = env;
    u32 *p = packet;
    Unk083 r;
    int n;
    int color;
    int c;
    u16 m, h, w;
    p[1] = gpu_encode_draw_area_top_left(e->r.x, e->r.y);
    p[2] = func_80018A44((s16)(e->r.w + e->r.x - 1), (s16)(e->r.y + e->r.h - 1));
    p[3] = func_80018ADC(e->ox, e->oy);
    p[4] = func_8001898C(e->dfe, e->dtd, e->page);
    p[5] = func_80018AF8(&e->tw);
    p[6] = 0xE6000000;
    n = 7;
    if (e->bg) {
        r.x = e->r.x;
        r.y = e->r.y;
        r.w = w = e->r.w;
        r.h = e->r.h;
        /* FAKE: volatile temp kept: removing it changes the compiled code */
        r.w = r.w < 0 ? 0
                      /* FAKE: volatile temp kept: removing it changes the compiled code */
                      : (c = r.w > D_8001B80C - 1, m = c ? *(volatile u16 *)&D_8001B80C : *(volatile u16 *)&D_8001B80C,
                         c ? m - 1 : w);
        /* FAKE: volatile temp kept: removing it changes the compiled code */
        h = *(volatile u16 *)&r.h;
        /* FAKE: volatile temp kept: removing it changes the compiled code */
        r.h = r.h < 0 ? 0
                      /* FAKE: volatile temp kept: removing it changes the compiled code */
                      : (c = r.h > D_8001B80E - 1, m = c ? *(volatile u16 *)&D_8001B80E : *(volatile u16 *)&D_8001B80E,
                         c ? m - 1 : h);
        {
            u32 offset = n++ << 2;
            u32 *dest = (u32 *)(offset + (u32)p);
            r.x -= e->ox;
            r.y -= e->oy;
            color = 0x60000000;
            {
                u32 blue = e->b << 16;
                u32 green = (e->g << 8) | color;
                *dest = blue | green | e->red;
            }
        }
        p[n++] = *(u32 *)&r;
        p[n++] = *((u32 *)&r + 1);
    }
    ((u8 *)p)[3] = n - 1;
    return;
}
#endif

#if N2O_FUNCTION == 0x8001871C
// 0x8001871C
typedef struct {
    char pad_00[4]; /* off 0x0 */
    s32 unkF004; /* off 0x4 */
    s32 unkF006; /* off 0x8 */
    s32 unkF008; /* off 0xC */
    s32 unkF00A; /* off 0x10 */
    s32 unkF00C; /* off 0x14 */
    u32 unkF011; /* off 0x18 */
} Unk_8001871C;
/* cc-variant: cc281 */
extern s16 D_8001B80C,D_8001B80E;
void func_8001871C(u8 *out,u8 *input) {
Unk_8001871C *dst = (Unk_8001871C *)out;
struct {s16 x,y,w,h;} rect; s32 n; u8 *p,*r;
r=input;p=out;
dst->unkF004 = gpu_encode_draw_area_top_left(*(s16*)r,*(s16*)(r+2));
dst->unkF006 = func_80018A44((s16)(*(u16*)(r+4)+*(u16*)r-1),(s16)(*(u16*)(r+2)+*(u16*)(r+6)-1));
dst->unkF008 = func_80018ADC(*(s16*)(r+8),*(s16*)(r+10));
dst->unkF00A = func_8001898C(r[23],r[22],*(u16*)(r+20));
dst->unkF00C = func_80018AF8(r+12);
dst->unkF011 = 0xE6000000;
n=7;
if(r[24]){
rect.x=*(u16*)r;rect.y=*(u16*)(r+2);rect.w=*(u16*)(r+4);rect.h=*(u16*)(r+6);
rect.w=rect.w<0?0:rect.w>D_8001B80C-1?*(u16*)&D_8001B80C-1:(u16)rect.w;
rect.h=rect.h<0?0:rect.h>D_8001B80E-1?*(u16*)&D_8001B80E-1:(u16)rect.h;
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

#if N2O_FUNCTION == 0x8001898C
// 0x8001898C
u32 func_8001898C(s32 dfe, s32 dtd, s32 tpage)
{
    return 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}
#endif

#if N2O_FUNCTION == 0x800189AC
// 0x800189AC
extern s16 D_8001B80C, D_8001B80E;
extern u16 width_u __asm__("D_8001B80C");
extern u16 height_u __asm__("D_8001B80E");
u32 gpu_encode_draw_area_top_left(s32 x,s32 y) {
 register s32 a __asm__("$2");
 register s32 b __asm__("$6");
 register s32 test __asm__("$2");
 test=x<<16; b=test>>16;
 a=0;
 if (b >= 0) {
 test=b > D_8001B80C-1;
 b=width_u;
 if (test) a=b-1;
 else a=x;
 }
 x=a;
 test=y<<16; b=test>>16;
 if (b >= 0) {
 test=b > D_8001B80E-1;
 b=height_u;
 if(test) y=b-1;
 } else y=0;
 { register u32 c __asm__("$3"); c=y&1023; c=c<<10; a=x&1023; x=0xE3000000; a=a|x; return c|a; }
}
#endif

#if N2O_FUNCTION == 0x80018A44
// 0x80018A44
extern s16 D_8001B80C, D_8001B80E;
extern u16 width_u __asm__("D_8001B80C");
extern u16 height_u __asm__("D_8001B80E");

u32 func_80018A44(s32 x, s32 y) {
    s32 a;
    s32 b;
    s32 test;
    u32 c;
    u32 d;

    b = (s16)x;
    a = 0;
    if (b >= 0) {
        test = b > D_8001B80C - 1;
        b = width_u;
        if (!test) {
            a = x;
        } else {
            a = b - 1;
        }
    }
    x = a;

    b = (s16)y;
    if (b >= 0) {
        test = b > D_8001B80E - 1;
        b = height_u;
        if (test) {
            y = b - 1;
        }
    } else {
        y = 0;
    }

    c = (u32)(y & 0x3FF) << 10;
    d = (x & 0x3FF) | 0xE4000000;
    return c | d;
}
#endif

#if N2O_FUNCTION == 0x80018ADC
// 0x80018ADC
/* identical to func_800256D4 (matched), with its names changed by decomp.wtf */
s32 func_80018ADC(s32 arg0, s32 arg1) {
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

#if N2O_FUNCTION == 0x80018AF8
// 0x80018AF8
/* identical to func_800256F0 (matched), with its names changed by decomp.wtf */

u32 func_80018AF8(Unk084 *arg0) {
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

#if N2O_FUNCTION == 0x80018B78
// 0x80018B78
struct Unk_80018B78 {
    char pad_00[0x3E44]; /* off 0x0 */
    s32 *unk3E44;        /* off 0x3E44 */
};

extern s32 D_80017A9C;

s32 func_80018B78(void) {
    struct Unk_80018B78 *ptr = (struct Unk_80018B78 *)&D_80017A9C;
    return *ptr->unk3E44;
}
#endif

#if N2O_FUNCTION == 0x80018B90
// 0x80018B90
/* identical to func_80025788 (matched), with its names changed by decomp.wtf */
extern char D_80017A9C[];
extern void D_80019C0C(void);
extern s32 D_80019C40(void);

s32 func_80018B90(s32 *arg0, s32 arg1) {
    *((Unk169 *)D_80017A9C)->unk3E60 |= 0x08000000;
    *((Unk169 *)D_80017A9C)->dmaChannelControl = 0;
    *((Unk169 *)D_80017A9C)->unk3E54 = arg0 + (arg1 - 1);
    *((Unk169 *)D_80017A9C)->unk3E58 = arg1;
    *((Unk169 *)D_80017A9C)->dmaChannelControl = 0x11000002;
    D_80019C0C();
    while (*((Unk169 *)D_80017A9C)->dmaChannelControl & 0x01000000) {
        if (D_80019C40() != 0) {
            return -1;
        }
    }
    return arg1;
}
#endif

#if N2O_FUNCTION == 0x80018EA0
// 0x80018EA0
typedef union Unk_80018EA0_2 {
    s16 unk0;             /* off 0x0 */
    volatile u16 unkF001; /* off 0x0 */
} Unk_80018EA0_2;

typedef union Unk_80018EA0_3 {
    s16 unk0;             /* off 0x0 */
    volatile u16 unkF001; /* off 0x0 */
} Unk_80018EA0_3;

typedef union Unk_80018EA0 {
    s16 unk0[4];              /* off 0x0 */
    u32 unkF001[2];           /* off 0x0 */
    volatile u16 unkF002[4]; /* off 0x0 */
} Unk_80018EA0;

extern Unk_80018EA0_2 D_8001B80C;
extern Unk_80018EA0_3 D_8001B80E;
extern volatile u32 *volatile D_8001B8DC;
extern volatile u32 *volatile D_8001B8E0;
extern volatile u32 *volatile D_8001B8E4;
extern volatile u32 *volatile D_8001B8E8;
extern volatile u32 *D_8001B8EC;

s32 func_80018EA0(Unk_80018EA0 *arg0, u32 *arg1) {
    s32 value0, value1, count0, count, value2, value3;
    u16 value;
    Unk_80018EA0 *ptr;
    u16 sample;

    func_80019C0C();

    value3 = arg0->unk0[2];
    value2 = 0;
    sample = arg0->unkF002[2];
    if (value3 >= 0) {
        value = sample;
        sample = D_8001B80C.unkF001;
        if (value3 > D_8001B80C.unk0) {
            value = sample;
        }
    } else {
        value = 0;
    }
    arg0->unk0[2] = value;

    value3 = arg0->unk0[3];
    sample = arg0->unkF002[3];
    if (value3 >= 0) {
        value = sample;
        sample = D_8001B80E.unkF001;
        if (value3 > D_8001B80E.unk0) {
            value = sample;
        }
    } else {
        value = 0;
    }
    arg0->unk0[3] = value;

    value0 = arg0->unk0[2] * arg0->unk0[3] + 1;
    value0 += (u32)value0 >> 31;
    value1 = value0 >> 1;
    count = value0 >> 5;

    if (value1 <= 0) {
        return -1;
    }

    value0 = count;
    value3 = value0;
    count = value1 - (value3 << 4);
    count0 = value3;

    while (!(*D_8001B8E0 & 0x04000000)) {
        if (gpu_check_timeout()) {
            return -1;
        }
    }

    *D_8001B8E0 = 0x04000000;
    *D_8001B8DC = 0x01000000;
    *D_8001B8DC = value2 ? 0xb0000000 : 0xa0000000;
    *D_8001B8DC = (ptr = arg0)->unkF001[0];
    *D_8001B8DC = arg0->unkF001[1];

    while (--count != -1) {
        *D_8001B8DC = *arg1++;
    }

    if (count0) {
        *D_8001B8E0 = 0x04000002;
        *D_8001B8E4 = (u32)arg1;
        *D_8001B8E8 = ((count0 << 1) << 15) | 16;
        *D_8001B8EC = 0x01000201;
    }

    return 0;
}
#endif

#if N2O_FUNCTION == 0x800190DC
// 0x800190DC
typedef struct Unk_800190DC {
    u32 unk0; /* off 0x0 */
    union {
        u32 unk4;       /* off 0x4 */
        s16 unkF049[2]; /* off 0x4 */
    } unkF049;          /* off 0x4 */
} Unk_800190DC;

void func_80019C0C(void);
s32 func_800190DC(Unk_800190DC *rect, u32 *data);
s32 gpu_check_timeout(void);
extern s16 D_8001B80C, D_8001B80E;
extern volatile u32 *volatile D_8001B8DC, *volatile D_8001B8E0, *volatile D_8001B8E4, *volatile D_8001B8E8, *D_8001B8EC;
s32 func_800190DC(Unk_800190DC *r, u32 *data) {
    s32 aux, words, blocks, remain, n;
    u16 value, sample, above;
    func_80019C0C();
    n = r->unkF049.unkF049[0];
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    sample = *(volatile u16 *)&r->unkF049.unkF049[0];
    if (n >= 0) {
        value = sample;
        /* FAKE: volatile temp kept: removing it changes the compiled code */
        sample = *(volatile u16 *)&D_8001B80C;
        if (n > D_8001B80C)
            value = sample;
    } else
        value = 0;
    r->unkF049.unkF049[0] = value;
    n = r->unkF049.unkF049[1];
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    sample = *(volatile u16 *)&r->unkF049.unkF049[1];
    if (n >= 0) {
        value = sample;
        above = n > D_8001B80E;
        /* FAKE: volatile temp kept: removing it changes the compiled code */
        sample = *(volatile u16 *)&D_8001B80E;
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
    while (!(*D_8001B8E0 & 0x04000000))
        if (gpu_check_timeout())
            return -1;
    *D_8001B8E0 = 0x04000000;
    *D_8001B8DC = 0x01000000;
    *D_8001B8DC = 0xC0000000;
    *D_8001B8DC = r->unk0;
    *D_8001B8DC = r->unkF049.unk4;
    while (!(*D_8001B8E0 & 0x08000000))
        if (gpu_check_timeout())
            return -1;
    {
        int end = (int)data - 1;
        end -= (int)data;
        if (--remain != -1)
            do {
                *data++ = *D_8001B8DC;
            } while (--remain != end);
    }
    if (blocks) {
        *D_8001B8E0 = 0x04000003;
        *D_8001B8E4 = (u32)data;
        *D_8001B8E8 = (blocks << 16) | 16;
        *D_8001B8EC = 0x01000200;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8001935C
// 0x8001935C
extern s32 *D_8001B8E0;
extern u8 D_8001F7B4[];
void func_8001935C(u32 arg0) {
    s32 *p = D_8001B8E0;
    *p = arg0;
    D_8001F7B4[arg0 >> 24] = arg0;
}
#endif

#if N2O_FUNCTION == 0x80019380
// 0x80019380

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 D_8001F7B4;

u8 func_80019380(s32 arg0) {
    return *(s32 *)((s8 *)&D_8001F7B4 + arg0);
}
#endif

#if N2O_FUNCTION == 0x80019394
// 0x80019394
extern volatile u32 *D_8001B8E0;
extern volatile u32 *D_8001B8DC;
s32 func_80019394(u32 *arg0, s32 arg1) {
    s32 n = arg1 - 1;
    *D_8001B8E0 = 0x04000000;
    if (arg1 != 0) {
        do {
            u32 temp = *arg0++;
            n -= 1;
            *D_8001B8DC = temp;
        } while (n != -1);
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x800193D4
// 0x800193D4
extern char D_80017A9C[];

struct Unk_800193D4 {
    char pad_00[0x3E44]; /* off 0x0 */
    s32 *unkF043;     /* off 0x3E44 */
    s32 *unk3E48;     /* off 0x3E48 */
    s32 *unk3E4C;     /* off 0x3E4C */
    s32 *unk3E50;     /* off 0x3E50 */
};

void func_800193D4(s32 arg0) {
    struct Unk_800193D4 *ptr = (struct Unk_800193D4 *)D_80017A9C;

    *ptr->unkF043 = 0x04000002;
    *ptr->unk3E48 = arg0;
    *ptr->unk3E4C = 0;
    *ptr->unk3E50 = 0x01000401;
}
#endif

#if N2O_FUNCTION == 0x8001941C
// 0x8001941C
struct Unk_8001941C {
    char pad_00[0x3E40]; /* off 0x0 */
    s32 *unk3E40;     /* off 0x3E40 */
    s32 *unkF043;     /* off 0x3E44 */
};

extern s32 D_80017A9C;

s32 func_8001941C(s32 arg0) {
    struct Unk_8001941C *ptr = (struct Unk_8001941C *)&D_80017A9C;
    *ptr->unkF043 = arg0 | 0x10000000;
    return *ptr->unk3E40 & 0xFFFFFF;
}
#endif

#if N2O_FUNCTION == 0x8001944C
// 0x8001944C
/* identical to func_80026044 (matched), with its names changed by decomp.wtf */
extern s32 D_80019470();
s32 func_8001944C(s32 a, s32 b, s32 c) { return D_80019470(a, b, 0, c); }
#endif

#if N2O_FUNCTION == 0x80019470
// 0x80019470
extern s32 D_8001B8E0;
extern u8 D_8001F8C0[];
extern u8 D_8001F8C4[];
extern u8 D_8001F8C8[];
extern s32 D_8001F8CC[];
extern Unk080 D_8001B808;
extern vs32 D_8001B900;
extern vs32 D_8001B904;
extern vs32 D_8001B908;
extern vu32 *D_8001B8EC;
void func_80019C0C(void);
s32 gpu_check_timeout(void);
void func_80019720(void);
s32 func_8001A7D0(s32);
void func_8001A6B4(s32, void (*)(void));
s32 func_80019470(void (*fn)(s32 *, s32), s32 *buf, s32 len, s32 arg) {
    u8 *ptr;
    unsigned long val;
    int val2;
    s32 i;
    u8 *ptr2;
    s32 val3;
    unsigned char enabled;
    Unk080 *q;
    s32 *ptr3;
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 *ptr4;
    s32 val4;
    vs32 *ptr5;
    s32 s;
    func_80019C0C();
    while (((D_8001B900 + 1) & 0x3F) == D_8001B904) {
        if (gpu_check_timeout()) {
            return -1;
        }
        func_80019720();
    }

    if (!D_8001F8C4) {
        s = func_8001A7D0(0);
        q = &D_8001B808;
    } else {
        s = func_8001A7D0(0);
        q = &D_8001B808;
    }
    D_8001B908 = s;
    enabled = q->b;
    q->c = 1;
    if (!enabled || (D_8001B900 == D_8001B904 && !(*D_8001B8EC & 0x1000000) && !q->d)) {
        while (!(val2 = (val = *(ptr5 = &(*((vu32 *)D_8001B8E0)))) & 0x4000000)) {
        }

        val3 = arg;
        fn(buf, val3);
        func_8001A7D0(D_8001B908);
        return 0;
    }
    func_8001A6B4(2, func_80019720);
    if (len) {
        for (i = 0; (len / 4) > i; i++) {
            u8 *base = (3 * (32 * D_8001B900)) + (ptr = D_8001F8CC);
            s32 off = i * 4;
            s32 value = buf[i];
            ptr4 = (s32 *)(0 ^ (off + ((int)base)));
            *ptr4 = buf[i];
        }
        ptr2 = D_8001F8C4 + (D_8001B900 * 96);
        ptr3 = D_8001F8CC + (24 * D_8001B900);
        *((s32 **)ptr2) = ptr3;
    } else {
        *((s32 **)(D_8001F8C4 + D_8001B900 * 96)) = buf;
    }
    buf = (ptr5 = &D_8001B900);
    *((s32 *)(D_8001F8C8 - (-((*buf) * 96)))) = arg;
    *((void (**)(s32 *, s32))(D_8001F8C0 + D_8001B900 * 96)) = fn;
    val3 = D_8001B908;
    D_8001B900 = (val4 = 1 + (*buf)) & 0x3F;
    func_8001A7D0(val3);
    func_80019720();
    return 63 & (D_8001B900 - D_8001B904);
}
#endif

#if N2O_FUNCTION == 0x80019720
// 0x80019720
extern volatile Unk079 D_8001F8C0[];
extern vu32 *D_8001B8E0, *D_8001B8EC;
extern vs32 D_8001B900, D_8001B904;
extern void (*volatile D_8001B814)(void);
extern vs32 D_8001B810;
extern s32 D_8001B90C;
extern void func_8001A6B4(s32, s32);
s32 func_8001A7D0(s32);

s32 func_80019720(void) {
    u32 mask, busy;
    vs32 *c, *p;
    void (*f)(void);
    if (*D_8001B8EC & 0x1000000) return 1;
    D_8001B90C = func_8001A7D0(0);
    if (D_8001B900 != D_8001B904 && !(*D_8001B8EC & 0x1000000)) {
        mask = 0x4000000;
        busy = 0x1000000;
        do {
            if (((D_8001B904 + 1) & 63) == D_8001B900 && D_8001B814 == 0) func_8001A6B4(2, 0);
            {
                vu32 *q = D_8001B8E0;
                if (!(*q & mask)) {
                    u32 m = 0x4000000;
                    do {} while (!(*q & m));
                }
            }
            D_8001F8C0[D_8001B904].func(D_8001F8C0[D_8001B904].param, D_8001F8C0[D_8001B904].size);
            D_8001B904 = (D_8001B904 + 1) & 63;
        } while (D_8001B900 != D_8001B904 && !(*D_8001B8EC & busy));
    }
    func_8001A7D0(D_8001B90C);
    if (D_8001B900 == D_8001B904 && !(*D_8001B8EC & 0x1000000)) {
        c = &D_8001B810;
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
    return (D_8001B900 - D_8001B904) & 63;
}
#endif

#if N2O_FUNCTION == 0x80019980
// 0x80019980
/* cc-variant: cc281 */
extern s32 *D_8001B8EC;
extern s32 *D_8001B8FC;
extern s32 *D_8001B8E0;
extern s32 D_8001B900;
extern vs32 D_8001B904;
extern s32 D_8001B910;
extern s32 D_8001F7B4;
extern s32 D_8001F8C0;
s32 func_8001A7D0(s32);
void func_8001A264(void *, s32, s32);

s32 func_80019980(s32 arg0) {
    s32 t = func_8001A7D0(0);
    D_8001B904 = 0;
    D_8001B910 = t;
    D_8001B900 = D_8001B904;
    switch (arg0 & 7) {
    case 0:
    case 5:
        *D_8001B8EC = 0x401;
        *D_8001B8FC |= 0x800;
        *D_8001B8E0 = 0;
        func_8001A264(&D_8001F7B4, 0, 0x100);
        func_8001A264(&D_8001F8C0, 0, 0x1800);
        break;
    case 1:
    case 3:
        *D_8001B8EC = 0x401;
        *D_8001B8FC |= 0x800;
        *D_8001B8E0 = 0x2000000;
        *D_8001B8E0 = 0x1000000;
        break;
    }
    func_8001A7D0(D_8001B910);
    if ((arg0 & 7) == 0) {
        return func_80019D84(arg0);
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80019AD0
// 0x80019AD0
extern s32 D_8001B900;
extern s32 D_8001B904;
extern vu32 *D_8001B8EC;
extern vu32 *D_8001B8E0;
extern void func_80019720(void);
extern void func_80019C0C(void);
extern s32 gpu_check_timeout(void);
s32 gpu_draw_sync(s32 arg0) {
    s32 n;
    if (arg0 == 0) {
        func_80019C0C();
        while (D_8001B900 != D_8001B904) {
            func_80019720();
            if (gpu_check_timeout() != 0) return -1;
        }
        while ((*D_8001B8EC & 0x1000000) || !(*D_8001B8E0 & 0x4000000)) {
            if (gpu_check_timeout() != 0) return -1;
        }
        return 0;
    }
    n = (D_8001B900 - D_8001B904) & 0x3F;
    if (n != 0) func_80019720();
    if ((*D_8001B8EC & 0x1000000) || !(*D_8001B8E0 & 0x4000000)) {
        if (n == 0) return 1;
    }
    return n;
}
#endif

#if N2O_FUNCTION == 0x80019C0C
// 0x80019C0C
/* identical to func_80026804 (matched), with its names changed by decomp.wtf */
extern s32 D_8001A424(s32);
extern s32 D_8001B914;
extern s32 D_8001B918;

void func_80019C0C(void) {
    D_8001B914 = D_8001A424(-1) + 0xF0;
    D_8001B918 = 0;
}
#endif

#if N2O_FUNCTION == 0x80019C40
// 0x80019C40
extern s32 vsync_main(s32);
extern s32 func_8001389C(s32,...);
extern s32 func_8001A7D0(s32);
extern s32 D_8001B914;
extern vs32 D_8001B900,D_8001B904;
extern s32 D_8001B910;
extern vs32 *D_8001B8E0,*D_8001B8E4,*D_8001B8EC,*D_8001B8FC;
extern s32 D_8001B918[];
extern char D_8001D244[];
s32 gpu_check_timeout(void) {
s32 t; vs32 *p; s32 old; s32 count;
if(D_8001B914 < vsync_main(-1) || (count=D_8001B918[0],old=count,D_8001B918[0]=++count,old>0xF0000)) {
p=D_8001B8E0; *p;
((s32 (*)())func_8001389C)(D_8001D244,(D_8001B900-D_8001B904)&0x3F,*p,*D_8001B8EC,*D_8001B8E4);
t=func_8001A7D0(0);D_8001B904=0;D_8001B910=t;D_8001B900=D_8001B904;
*D_8001B8EC=0x401;*D_8001B8FC|=0x800;*D_8001B8E0=0x02000000;*D_8001B8E0=0x01000000;
func_8001A7D0(D_8001B910);return -1;
}return 0;
}
#endif

#if N2O_FUNCTION == 0x80019D84
// 0x80019D84
extern u8 D_8001B80A;
extern u32 D_8001B8B4[], D_8001B8C8[];
extern void (**D_8001B800)();
extern int (*D_8001B804)();
extern char D_8001D1CC[];
extern u16 D_8001B80C, D_8001B80E;
extern volatile u32 *D_8001B8DC, *D_8001B8E0;
s32 func_80019D84(s32 a) {
    *D_8001B8E0 = 0x10000007;
    if ((*D_8001B8DC & 0xFFFFFF) != 2) {
        *D_8001B8DC = (*D_8001B8E0 & 0x3FFF) | 0xE1001000;
        *D_8001B8DC;
        return 0;
    }
    switch (a & 8) {
    case 0:
        return 1;
    default:
        *D_8001B8E0 = 0x09000001;
        return 2;
    }
}
#endif

#if N2O_FUNCTION == 0x80019E24
// 0x80019E24
extern s32 vsync_main(s32);
extern vu32 *D_8001B8EC;
extern vu32 *D_8001B8E0;
extern s32 D_8001B914;
extern s32 D_8001B918;
extern s32 *D_8001B800;
extern char D_8001D278[];
extern void func_8001A23C(void);
extern s32 gpu_check_timeout();
extern void func_80017728(void *, s32);
extern void func_8001A6B4(s32, void *);
s32 gpu_load_image2(s32 a0, s32 a1) {
 func_80017728(D_8001D278,a0);
 D_8001B914=vsync_main(-1)+0xF0;
 D_8001B918=0;
 while (*D_8001B8EC & 0x1000000 || !(*D_8001B8E0 & 0x4000000)) {
 if(gpu_check_timeout()!=0) return -1;
 }
 func_8001A6B4(2,func_8001A23C);
 ((void (*)(s32,s32))D_8001B800[8])(a0,a1);
 return 0;
}
#endif

#if N2O_FUNCTION == 0x80019F10
// 0x80019F10
extern s32 vsync_main(s32);
extern vu32 *D_8001B8EC;
extern vu32 *D_8001B8E0;
extern s32 D_8001B914;
extern s32 D_8001B918;
extern s32 *D_8001B800;
extern char D_8001D19C[];
extern void func_8001A23C(void);
extern s32 gpu_check_timeout();
extern void func_80017728(void *, s32);
extern void func_8001A6B4(s32, void *);
s32 gpu_store_image(s32 a0, s32 a1) {
 func_80017728(D_8001D19C,a0);
 D_8001B914=vsync_main(-1)+0xF0;
 D_8001B918=0;
 while (*D_8001B8EC & 0x1000000 || !(*D_8001B8E0 & 0x4000000)) {
 if(gpu_check_timeout()!=0) return -1;
 }
 func_8001A6B4(2,func_8001A23C);
 ((void (*)(s32,s32))D_8001B800[7])(a0,a1);
 return 0;
}
#endif

#if N2O_FUNCTION == 0x80019FFC
// 0x80019FFC
extern s32 vsync_main(s32);
extern char D_8001D1A8[];
extern s32 D_8001B8A8[];
extern void func_80017728(void *, void *);
extern s32 gpu_check_timeout(void);
extern void func_8001A23C(void);
extern void func_8001A6B4(s32, void *);
extern Unk188 *D_8001B800;
extern vu32 *D_8001B8E0,*D_8001B8EC;
extern s32 D_8001B914,D_8001B918;
struct Unk213 {s32 a,b,c;};
register struct Unk213 *packet_base __asm__("$4");
s32 func_80019FFC(Unk059 *arg,s32 a1,s32 a2) {
func_80017728(D_8001D1A8,arg);
D_8001B914=vsync_main(-1)+0xF0;D_8001B918=0;
while ((*D_8001B8EC & 0x1000000)||!(*D_8001B8E0 & 0x4000000)) {if(gpu_check_timeout())return -1;}
func_8001A6B4(2,func_8001A23C);
if(arg->b==0)return -1;
if(arg->c!=0) {
Unk188 *table=D_8001B800;
s32 packed=(a2<<16)|(a1&0xffff);
s32 first=arg->a;
packet_base=(struct Unk213 *)D_8001B8A8;
packet_base->b=packed;packet_base->a=first;packet_base->c=*(s32 *)&arg->b;
table->fn((char*)packet_base-8);
return 0;
}
return -1;
}
#endif

#if N2O_FUNCTION == 0x8001A140
// 0x8001A140
extern u8 D_8001B80A;
extern int (* volatile D_8001B804)(void*,...);
extern u8 D_8001D1E4[];
extern s32 vsync_main(s32);
s32 gpu_check_timeout(void);
s32 func_8001A6B4(s32, void*);
extern u8 func_8001A23C[];
extern vu32 *D_8001B8EC, *D_8001B8E0;
extern s32 D_8001B914,D_8001B918;
extern u8 *D_8001B800;
s32 gpu_draw_ordering_table(s32 arg0) {
if(D_8001B80A>=2) D_8001B804(D_8001D1E4,arg0);
D_8001B914=vsync_main(-1)+0xF0;
D_8001B918=0;
while((*D_8001B8EC&0x1000000)||!(*D_8001B8E0&0x4000000)){
if(gpu_check_timeout()!=0)return -1;
}
func_8001A6B4(2,func_8001A23C);
(*(void (**)(s32))(D_8001B800+0x18))(arg0);
return 0;
}
#endif

#if N2O_FUNCTION == 0x8001A23C
// 0x8001A23C
/* identical to func_80026E34 (matched), with its names changed by decomp.wtf */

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

M2C_UNK D_8001A6B4(M2C_UNK, M2C_UNK *);          /* extern */
extern M2C_UNK D_80019720;

void func_8001A23C(void) {
    D_8001A6B4(2, &D_80019720);
}
#endif

#if N2O_FUNCTION == 0x8001A264
// 0x8001A264
void func_8001A264(s8 *arg0, s8 arg1, s32 arg2) {
    s32 count;
    s8 *ptr;

    ptr = arg0;
    count = arg2 - 1;
    if (arg2 != 0) {
        do {
            *ptr = arg1;
            count -= 1;
            ptr += 1;
        } while (count != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x8001A294
// 0x8001A294
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_8001A294(void) { bios_entry=(void *)0xA0; bios_selector=0x39; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001A2A4
// 0x8001A2A4
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_8001A2A4(void) { bios_entry=(void *)0xA0; bios_selector=0x43; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001A2B4
// 0x8001A2B4
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_8001A2B4(void) { bios_entry=(void *)0xA0; bios_selector=0x49; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001A2C4
// 0x8001A2C4
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_8001A2C4(void) { bios_entry=(void *)0xA0; bios_selector=0xA0; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001A2D4
// 0x8001A2D4
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void bios_deliver_event(void) { bios_entry=(void *)0xB0; bios_selector=7; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001A2E4
// 0x8001A2E4
void func_8001A2E4(void) {
    asm("li $a0, 1\n\tsyscall 0");
}
#endif

#if N2O_FUNCTION == 0x8001A2F4
// 0x8001A2F4
u8 *func_8001A2F4(u8 *arg0, u8 *arg1, s32 arg2) {
    s32 count;
    u8 *ptr;
    u8 *p;
    u8 *q;
    u8 *result;
    u8 value;

    p = arg0;
    q = arg1;
    count = arg2;
    result = NULL;
    if (p != NULL) {
        ptr = p;
        if (count > 0) {
            do {
                value = *q;
                q += 1;
                count -= 1;
                *p = value;
                p += 1;
            } while (count > 0);
        }
        result = ptr;
    }
    return result;
}
#endif

#if N2O_FUNCTION == 0x8001A334
// 0x8001A334
int func_8001A334(char *s1, char *s2)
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

#if N2O_FUNCTION == 0x8001A3A4
// 0x8001A3A4
/* identical to func_8002C51C (matched), with its names changed by decomp.wtf */
s32 func_8001A3A4(s8 *a, s8 *b, s32 n) {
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

#if N2O_FUNCTION == 0x8001A424
// 0x8001A424
extern vu32 *D_8001B930, *D_8001B934;
extern vu32 D_8001B938;
extern vs32 D_8001B93C, D_8001CA68;
s32 func_8001A59C(s32, s32);
s32 vsync_main(s32 mode) {
vs32 v; u32 stat; u32 diff; register s32 a0 __asm__("$2"); s32 a1;
stat = *D_8001B930;
do { v = *D_8001B934; } while (v != *D_8001B934);
diff = (v - D_8001B938) & 0xFFFF;
if (mode < 0) return D_8001CA68;
if ((u32)mode != 1) {
if (mode > 0) { a0 = D_8001B93C; a0--; a0 += mode; } else { a0 = D_8001B93C; }
a1 = 0; if (mode > 0) a1 = mode - 1;
func_8001A59C(a0,a1);
stat = *D_8001B930;
func_8001A59C(D_8001CA68 + 1, 1);
if (stat & 0x400000) {
if ((s32)(stat ^ *D_8001B930) >= 0) {
do {} while (!((stat ^ *D_8001B930) & 0x80000000));
}}
D_8001B93C = D_8001CA68;
do { D_8001B938 = *D_8001B934; } while (D_8001B938 != *D_8001B934);
}
return diff;
}
#endif

#if N2O_FUNCTION == 0x8001A59C
// 0x8001A59C
extern volatile s32 D_8001CA68;
extern char D_8001D288[];
void func_80013894(void *);
void bios_change_clear_pad(s32);
void bios_change_clear_root_counter(s32, s32);

void func_8001A59C(s32 arg0, s32 arg1) {
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 value = arg1 << 15;
    while (D_8001CA68 < arg0) {
        if (--value == -1) {
            func_80013894(D_8001D288);
            bios_change_clear_pad(0);
            bios_change_clear_root_counter(3, 0);
            return;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8001A634
// 0x8001A634
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
s32 bios_change_clear_pad(void) { bios_entry=(void *)0xB0; bios_selector=0x5B; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001A644
// 0x8001A644
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
s32 bios_change_clear_root_counter(void) { bios_entry=(void *)0xC0; bios_selector=0xA; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001A654
// 0x8001A654
struct Unk_8001A654 {
    char pad_00[0xC];        /* off 0x0 */
    void (*vtable[1])(void); /* off 0xC */
};
extern struct Unk_8001A654 *D_8001CA28;

void func_8001A654(void) {
    D_8001CA28->vtable[0]();
}
#endif

#if N2O_FUNCTION == 0x8001A684
// 0x8001A684
struct Unk_8001A684_2 {
    char pad_00[8];     /* off 0x0 */
    void (*unk8)(void); /* off 0x8 */
};
struct Unk_8001A684 {
    char pad_00[0x7C];            /* off 0x0 */
    struct Unk_8001A684_2 *unk7C; /* off 0x7C */
};
extern s32 D_8001C9AC;
void func_8001A684(void) {
    struct Unk_8001A684 *ptr = (struct Unk_8001A684 *)&D_8001C9AC;
    ptr->unk7C->unk8();
}
#endif

#if N2O_FUNCTION == 0x8001A6B4
// 0x8001A6B4
extern s32 D_8001C508;

struct Unk_8001A6B4 {
    char pad_00[0x520]; /* off 0x0 */
    void **unkF04D;   /* off 0x520 */
};

struct Unk_8001A6B4_2 {
    char pad_00[0x4];      /* off 0x0 */
    void (*unkF049)(void); /* off 0x4 */
};

void func_8001A6B4(void) {
    struct Unk_8001A6B4 *ptr = (struct Unk_8001A6B4 *)&D_8001C508;
    struct Unk_8001A6B4_2 *target = (struct Unk_8001A6B4_2 *)ptr->unkF04D;

    target->unkF049();
}
#endif

#if N2O_FUNCTION == 0x8001A6E4
// 0x8001A6E4
struct Unk_8001A6E4 {
    char pad_00[0x14];      /* off 0x0 */
    s32 (*unk14)(s32, s32); /* off 0x14 */
};

extern void *D_8001CA28;

void func_8001A6E4(s32 arg0) {
    struct Unk_8001A6E4 *ptr = (struct Unk_8001A6E4 *)D_8001CA28;
    ptr->unk14(4, arg0);
}
#endif

#if N2O_FUNCTION == 0x8001A718
// 0x8001A718
/* identical to func_80027300 (matched), with its names changed by decomp.wtf */
extern s32 D_8001C508;
void func_8001A718(void) {
    void **p = *(void ***)((char *)&D_8001C508 + 0x520);
    ((void (*)(void))p[5])();
}
#endif

#if N2O_FUNCTION == 0x8001A748
// 0x8001A748
struct Unk_8001A748 {
    char pad_00[0x10];   /* off 0x0 */
    void (*unk10)(void); /* off 0x10 */
};
extern struct Unk_8001A748 *D_8001CA28;
void func_8001A748(void) {
    D_8001CA28->unk10();
}
#endif

#if N2O_FUNCTION == 0x8001A778
// 0x8001A778
extern void *D_8001CA28;

struct Unk_8001A778 {
    char pad_00[0x18];   /* off 0x0 */
    void (*unk18)(void); /* off 0x18 */
};

void func_8001A778(void) {
    struct Unk_8001A778 *ptr = (struct Unk_8001A778 *)D_8001CA28;
    ptr->unk18();
}
#endif

#if N2O_FUNCTION == 0x8001A7A8
// 0x8001A7A8
struct Unk_8001A7A8 {
    char pad_00[0x3F16]; /* off 0x0 */
    u16 unk3F16;         /* off 0x3F16 */
};

extern char D_80017A8C[];

u16 func_8001A7A8(void) {
    return ((struct Unk_8001A7A8 *)D_80017A8C)->unk3F16;
}
#endif

#if N2O_FUNCTION == 0x8001A7B8
// 0x8001A7B8
extern u16 *D_8001CA30;
u16 func_8001A7B8(void) { return *D_8001CA30; }
#endif

#if N2O_FUNCTION == 0x8001A7D0
// 0x8001A7D0
extern u16 *D_8001CA30;
u16 func_8001A7D0(u16 a) {
    u16 old = *D_8001CA30;
    *D_8001CA30 = a;
    return old;
}
#endif

#if N2O_FUNCTION == 0x8001A7E8
// 0x8001A7E8
extern u16 D_8001B9A0[];
extern u8 D_8001B9DC[];
extern u16 *D_8001CA2C;
extern vu16 *D_8001CA30;
extern s32 *D_8001CA34;
extern s32 *D_8001CA28;
void func_8001AD64(void);
void dispatch_interrupts_main(void);
void func_8001ACF0(u16 *, s32);
s32 func_8001AD74(u8 *);
void func_8001AD1C(s32 *);
void func_8001AD54(u8 *);
s32 init_interrupt_callbacks(void);
s32 func_8001AF14(void);
u8 *func_8001A7E8(void) {
 u16 *a; vu16 *b;
 if (D_8001B9A0[0] != 0) return 0;
 a=D_8001CA2C; b=D_8001CA30;
 *b=0; *a=*b;
 *D_8001CA34=0x33333333;
 func_8001ACF0(D_8001B9A0,0x41A);
 if(func_8001AD74((u8*)D_8001B9A0+0x38)!=0) dispatch_interrupts_main();
 *(u8**)D_8001B9DC=D_8001B9DC+0xFDC;
 func_8001AD54(D_8001B9DC-4);
 *(u16*)(D_8001B9DC-0x3C)=1;
 D_8001CA28[5]=init_interrupt_callbacks();
 D_8001CA28[1]=func_8001AF14();
 func_8001AD1C(D_8001CA28);
 func_8001AD64();
 return D_8001B9DC-0x3C;
}
#endif

#if N2O_FUNCTION == 0x8001A8C0
// 0x8001A8C0
extern Unk071 D_8001B9A0;
extern char D_8001D2CC[], D_8001D2E8[];
extern s32 func_8001389C();
extern void func_8001AD34(void);
extern vu16 *D_8001CA2C, *D_8001CA30;
extern s32 D_8001CA38[];
extern s32 intr_timeout_count __asm__("D_8001CA38");
void dispatch_interrupts_main(void) {
    vu16 *ptr, *val;
    unsigned short en2;
    s32 i, cnt, n;
    short pending;
    u16 mask;
    if (D_8001B9A0.en == 0) {
        en2 = D_8001B9A0.en;
        if (!en2) {
            val = D_8001CA2C;
            func_8001389C(D_8001D2CC, *val);
            func_8001AD34();
        } else {
            func_8001389C(D_8001D2CC, *D_8001CA2C);
            func_8001AD34();
        }
    }
    D_8001B9A0.busy = 1;
    while ((mask = (D_8001B9A0.mask & (*(ptr = D_8001CA2C))) & *D_8001CA30) != 0) {
        for (i = 0; mask && i <= 10; i++, (float)(mask = mask >> 1)) {
            if (mask & 1) {
                *D_8001CA2C = ~(1 << i);
                if (D_8001B9A0.h[i]) {
                    (*(&D_8001B9A0.h))[i]();
                }
            }
        }
    }
    mask = (*D_8001CA2C & *D_8001CA30);
    pending = mask;
    if (pending) {
        n = D_8001CA38[0];
        cnt = n++;
        D_8001CA38[0] = n;
        if (cnt > 0x800) {
            func_8001389C(D_8001D2E8, *D_8001CA2C, *D_8001CA30);
            intr_timeout_count = 0;
            *D_8001CA2C = 0;
        }
    } else {
        intr_timeout_count = 0;
    }
    D_8001B9A0.busy = 0;
    func_8001AD34();
}
#endif

#if N2O_FUNCTION == 0x8001AA90
// 0x8001AA90
extern s32 D_8001B9A4[];
extern volatile u16 *D_8001CA30;
void bios_change_clear_pad(s32);
void bios_change_clear_root_counter(s32, s32);
register s32 * volatile irqbase2 __asm__("$5");

s32 func_8001AA90(s32 index, s32 callback) {
 register s32 *base __asm__("$5");
 register u8 *state __asm__("$6");
 register u32 offset __asm__("$2");
 s32 *entry;
 s32 old;
 u32 mask;
 irqbase2=D_8001B9A4;
 base=irqbase2; offset=index<<2; entry=(s32 *)(offset+(u32)base); old=*entry;
 if(callback!=old) {
 state=(u8 *)base-4;
 if(*(u16 *)((u8 *)base-4)) {
 mask=*D_8001CA30;
 *D_8001CA30=0;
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
 bios_change_clear_pad(callback==0);
 bios_change_clear_root_counter(3,callback==0);
 }
 if(index==4)bios_change_clear_root_counter(0,callback==0);
 if(index==5)bios_change_clear_root_counter(1,callback==0);
 if(index==6)bios_change_clear_root_counter(2,callback==0);
 *D_8001CA30=mask;
 }
 } return old;
}
#endif

#if N2O_FUNCTION == 0x8001ABD8
// 0x8001ABD8
typedef struct Unk_8001B9A0 {
    u16 unk00;     /* off 0x0 */
    u8 pad_02[48]; /* off 0x2 */
    u16 unk32;     /* off 0x32 */
    u32 unk34;     /* off 0x34 */
} Unk_8001B9A0;

extern Unk_8001B9A0 D_8001B9A0;
extern volatile u16 *D_8001CA30;
extern volatile u16 *D_8001CA2C;
extern volatile u32 *D_8001CA34;
void func_8001A2E4(void);
void func_8001AD44(void);

Unk_8001B9A0 *func_8001ABD8(void) {
    Unk_8001B9A0 *entry = &D_8001B9A0;
    u16 *ptr_a;
    u16 *ptr_b;

    if (entry->unk00 != 0) {
        while (entry->unk00 == 0) {
            entry++;
        }
        func_8001A2E4();
        ptr_a = D_8001CA30;
        entry->unk32 = *ptr_a;
        entry->unk34 = *D_8001CA34;
        ptr_b = D_8001CA2C;
        *D_8001CA30 = 0;
        *ptr_b = *ptr_a;
        *D_8001CA34 = (*D_8001CA34) & 0x77777777;
        func_8001AD44();
        entry->unk00 = 0;
        return entry;
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8001AC78
// 0x8001AC78
extern u8 D_8001B9A0[];
extern s32 D_8001CA30;
extern s32 D_8001CA34;
extern void func_8001AD54(u8 *);
extern void func_8001AD64();
u8 *func_8001AC78(void) {
    u8 *ptr;
    u8 *ptr2;
    u8 *ptr3;
    int val;
    u8 *ptr4;
    long val2;
    u8 *p = D_8001B9A0;
    u8 *ptr5;
    u16 *ptr6;
    u8 *ptr7;
    u16 *ptr8;
    if ((*((u16 *)p)) == 0) {
        ptr3 = 0x32 + p;
        ptr6 = ptr3;
        if (D_8001CA34) {
            ptr2 = 0x38 + p;
            func_8001AD54(ptr2);
            val = -0x34;
            *((u16 *)p) = 1;
            *((u16 *)D_8001CA30) = *ptr6;
            ptr4 = p;
            *((s32 *)D_8001CA34) = *((s32 *)(ptr4 - val));
            func_8001AD64();
            return p;
        } else {
            ptr = (ptr7 = p + 0x38);
            ptr5 = p;
            func_8001AD54(ptr);
            val = -0x34;
            ptr8 = (u16 *)(p + 0x32);
            *((u16 *)p) = 1;
            *((u16 *)(val2 = D_8001CA30)) = *ptr8;
            ptr4 = p;
            *((s32 *)D_8001CA34) = *((s32 *)(ptr4 - val));
            func_8001AD64();
            return ptr5;
        }
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8001ACF0
// 0x8001ACF0
/* identical to func_800278D8 (matched), with its names changed by decomp.wtf */
void func_8001ACF0(s32 *a, s32 n) {
    s32 i = n - 1;
    if (n != 0) {
        do {
            *a++ = 0;
        } while (--i != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x8001AD1C
// 0x8001AD1C
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
s32 func_8001AD1C(void) { bios_entry=(void *)0xA0; bios_selector=0x72; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001AD34
// 0x8001AD34
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
s32 func_8001AD34(void) { bios_entry=(void *)0xB0; bios_selector=0x17; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001AD44
// 0x8001AD44
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
s32 func_8001AD44(void) { bios_entry=(void *)0xB0; bios_selector=0x18; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001AD54
// 0x8001AD54
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_8001AD54(void) { bios_entry=(void *)0xB0; bios_selector=0x19; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8001ADA8
// 0x8001ADA8
/* identical to func_80022118 (matched), with its names changed by decomp.wtf */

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

void func_8001ADA8(void) {

}
#endif

#if N2O_FUNCTION == 0x8001ADF4
// 0x8001ADF4
extern void (*D_8001CA48[8])(void);
extern s32 D_8001CA68;
extern volatile s32 *D_8001CA6C;
extern void func_8001AEE4(void *, s32);
extern void func_8001A684(s32, void *);
void dispatch_interrupt_callbacks(void);
void *set_interrupt_callback(s32, void *);

void *init_interrupt_callbacks(void) {
    void *result;

    *D_8001CA6C = 0x107;
    D_8001CA68 = 0;

    func_8001AEE4(D_8001CA48, 8);
    func_8001A684(0, dispatch_interrupt_callbacks);

    result = set_interrupt_callback;
    return result;
}
#endif

#if N2O_FUNCTION == 0x8001AE4C
// 0x8001AE4C
extern void (*D_8001CA48[8])(void);
extern s32 D_8001CA68;
extern volatile s32 *D_8001CA6C;
extern void func_8001AEE4(void *, s32);
extern void func_8001A684(s32, void *);
void dispatch_interrupt_callbacks(void);
void *set_interrupt_callback(s32, void *);
void dispatch_interrupt_callbacks(void) {
    void (**p)(void);
    s32 i = 0;
    p = D_8001CA48;
    D_8001CA68++;
    for (; i < 8; i++, p++)
        if (*p)
            (*p)();
}
#endif

#if N2O_FUNCTION == 0x8001AEB8
// 0x8001AEB8
/* v1.00 */
extern void (*D_8001CA48[8])(void);

void *set_interrupt_callback(s32 arg0, void *arg1) {
    void *result = D_8001CA48[arg0];

    if (arg1 != result) {
        D_8001CA48[arg0] = arg1;
    }
    return result;
}
#endif

#if N2O_FUNCTION == 0x8001AEE4
// 0x8001AEE4
/* identical to func_800278D8 (matched), with its names changed by decomp.wtf */
void func_8001AEE4(s32 *a, s32 n) {
    s32 i = n - 1;
    if (n != 0) {
        do {
            *a++ = 0;
        } while (--i != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x8001AF14
// 0x8001AF14
typedef void (*DmaHandler)(void);
extern volatile s32 *D_8001CA78;
extern DmaHandler D_8001CA7C[8];
extern s32 *D_8001CA9C;
extern char D_8001D308[];
extern char D_8001D324[];
void func_8001B18C(void *, s32);
void func_8001A684(s32, void *);
void func_8001389C(char *, ...);
void func_8001AF60(void);
DmaHandler func_8001B0E0(s32 idx, DmaHandler h);

void *func_8001AF14(void)
{
    func_8001B18C(&D_8001CA7C, 8);
    *D_8001CA78 = 0;
    func_8001A684(3, func_8001AF60);
    return (void *)func_8001B0E0;
}

void func_8001AF60(void);

DmaHandler func_8001B0E0(s32 idx, DmaHandler h);
#endif

#if N2O_FUNCTION == 0x8001AF60
// 0x8001AF60
extern volatile u32 *D_8001CA78;
extern void (*D_8001CA7C[])();
extern u32 *D_8001CA9C;
extern char D_8001D308[],D_8001D324[];
extern int func_8001389C();
void func_8001AF60(void) {
 int i;
 u32 pending;
 void (**cb)();
 void (**base)();
 pending=(*D_8001CA78 >>24)&127;
 if(pending) {
 do {
  for(i=0;pending;i++,pending>>=1) {
   if(i>=7) break;
   if(pending&1) {
    *D_8001CA78 &= (1 << (i+24)) | 0xffffff;
    if(D_8001CA7C[i]) D_8001CA7C[i]();
   }

  }
  pending=(*D_8001CA78 >>24)&127;
 } while(pending);
 }
 if((*D_8001CA78 & 0xff000000)==0x80000000 || (*D_8001CA78 & 0x8000)) {
  func_8001389C(D_8001D308,*D_8001CA78);
  i=0;
  do { func_8001389C(D_8001D324,i,D_8001CA9C[i*4]); i++; } while(i<7);
 }
}
#endif

#if N2O_FUNCTION == 0x8001B18C
// 0x8001B18C
/* identical to func_800278D8 (matched), with its names changed by decomp.wtf */
void func_8001B18C(s32 *a, s32 n) {
    s32 i = n - 1;
    if (n != 0) {
        do {
            *a++ = 0;
        } while (--i != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x8001B1B4
// 0x8001B1B4
/* identical to func_80027D0C (matched), with its names changed by decomp.wtf */
extern s32 D_8001C508;

s32 func_8001B1B4(s32 arg0) {
    s32 prev;

    prev = *(s32 *)((s8 *)&D_8001C508 + 0x5A0);
    *(s32 *)((s8 *)&D_8001C508 + 0x5A0) = arg0;
    return prev;
}
#endif

#if N2O_FUNCTION == 0x8001B1C8
// 0x8001B1C8
extern int D_8001CAA8[];
int func_8001B1C8(void) { return D_8001CAA8[0]; }
#endif
