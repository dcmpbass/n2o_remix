/* See decomp/LICENSE for the terms for this file.
 */

#include "board_context.h"

#ifndef N2O_FUNCTION
#error Define N2O_FUNCTION to the original virtual address
#endif

#if N2O_FUNCTION == 0x800217EC
// 0x800217EC
extern void *D_8002F07C;
extern s32 func_80028E1C(u8 *, void *);
extern void *func_8002BBAC(void *, u8 *);
void *lookup_dir_entry_by_basename(void *out, u8 *name) {
 u8 *base = D_8002F07C, *entry, *shortname = name, *scan;
 u32 count;
 register u32 i __asm__("$16");
 s32 result;
 s8 c;
 char pad[8];
 if (*(s32 *)base) {
 entry = base + 12;
 if (name) {
 scan = name;
 do {
 c = *scan++;
 if (c == 0x5C) shortname = scan;
 entry = base + 12;
 } while (c);
 }
 count = ((Unk181 *)base)->unk4;
 i = 0;
 if (count) {
 do {
 result = func_80028E1C(shortname, entry + 8);
 if (!result) break;
 i++;
 entry += 24;
 } while (i < count);
 if (result) goto fallback;
 *(Unk195 *)out = *(Unk195 *)entry;
 *(s32 *)((u8 *)out + 4) = *(s32 *)(entry + 4);
 return entry;
 }
 }
fallback:
 return func_8002BBAC(out, name);
}
#endif

#if N2O_FUNCTION == 0x800218F0
// 0x800218F0
typedef struct Unk_800218F0 {
    s32 unk0;            /* off 0x0 */
    s32 unk4;            /* off 0x4 */
    s32 unk8;            /* off 0x8 */
    char pad_0C[0x1E0];  /* off 0xC */
    s32 unk1EC;          /* off 0x1EC */
    char pad_1F0[0x190]; /* off 0x1F0 */
    s32 unk380;          /* off 0x380 */
} Unk_800218F0;

extern u8 *D_8002F07C;
extern u8 *D_8002F080[];
s32 func_8002BBAC(void *, u8 *);
s32 func_8002996C(void *);
s32 func_8002A3CC(void *);
typedef struct {
    s32 w[6];
} Unk021;
void func_800218F0(void) {
    u8 *ptr;
    Unk_800218F0 *p = (Unk_800218F0 *)D_8002F07C;
    Unk021 *src;
    u8 **tbl;
    Unk021 buf;
    s32 i;
    s32 count;
    s32 n;
    s32 off;
    u32 j;
    if (p->unk8 != 0x430) {
        p->unk0 = 0;
    }
    if ((p->unk0) == 0) {
        i = (p->unk380 = 0);
        src = (Unk021 *)(((u8 *)p) + 0xC);
        tbl = D_8002F080;
        for (;;) {
            s32 *e = *(tbl++);
            if ((e == 0) || ((*((s8 *)e)) == 0)) {
                break;
            }
            n = 6;
            while (func_8002BBAC(&buf, (u8 *)e) == 0) {
                if ((--n) == 0) {
                    break;
                }
            }

            *src = buf;
            i++;
            src++;
        }

        count = func_8002996C(((u8 *)p) + 0x1F0);
        if (count < 0) {
            count = 0;
        }
        p->unk1EC = count;
        for (j = 0; j < ((u32)count); j++) {
            *((s32 *)((((u8 *)p) + 0x1F4) + (j * 4))) = func_8002A3CC((((u8 *)p) + 0x1F4) + (j * 4)) + 0xA;
        }

        *((s32 *)((((u8 *)p) + 0x1F4) - (-(count * 4)))) = func_8002A3CC(((u8 *)p) + 0x1F0) + 0xA;
        if (i != 0) {
            p->unk0 = 1;
            p->unk4 = i;
            p->unk8 = 0x430;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x80021A6C
// 0x80021A6C
extern s32 D_8005EB94;

void func_80021A6C(void) {
    D_8005EB94++;
}
#endif

#if N2O_FUNCTION == 0x80021A8C
// 0x80021A8C
/* identical to load_tim_image (matched), with its names changed by decomp.wtf */
void func_80024564(Unk081 *, u32 *);
s32 func_800242B8(s32);

s32 func_80021A8C(s32 *p, Unk081 *prect, Unk081 *crect, s32 sync)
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
        func_80024564(crect, (u32 *)(p + 3));
        func_800242B8(0);
        p = (s32 *)((u8 *)p + p[0]);
    }
    prect->w = ((u16 *)p)[4];
    prect->h = ((u16 *)p)[5];
    prect->x = 0x280;
    prect->y = 0;
    func_80024564(prect, (u32 *)(p + 3));
    if (sync) {
        func_800242B8(0);
    }
    return ret;
}
#endif

#if N2O_FUNCTION == 0x80021B8C
// 0x80021B8C
void func_80021B8C(Unk107 *arg0, Unk108 *arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5) {
    s32 val1;
    s32 val2;
    s32 val3;

    val1 = arg4;
    val2 = 0x14;
    val3 = 0x100;

    if (arg5 != 0) {
        val2 = 0;
        val3 = 0xF0;
    }

    func_8002376C(arg0, 0, arg3, arg2, val3);
    func_80023820(arg1, 0, arg3, arg2, val3);

    arg1->unkE = 0xF0;
    arg1->unkC = 0x100;
    arg1->unk8 = (s16)val1;
    arg1->unkA = (s16)val2;
    arg0->unk6 = (s16)(arg3 + 0xFF);
    arg0->unk2 = (s16)arg3;
    arg0->unk18 = 0;
    arg0->unk17 = 1;
    arg0->unk19 = 0;
    arg0->unk1A = 0;
    arg0->unk1B = 0;
    arg0->unk14 = 0;
}
#endif

#if N2O_FUNCTION == 0x80021F7C
// 0x80021F7C
extern void func_80023584();
extern void func_8002723C();
extern void func_800240B0(int);
extern void gpu_reset_graph_new(int);
extern void func_80027D0C(int);
extern void func_80029BBC();
extern void func_80029D84(int);
extern void func_80026EA4();
extern void func_80022120(void *);
extern void func_80022E6C(void *);
extern void func_800218F0();
extern void func_8002291C(int, int, void *, int);
extern void func_800272CC(void *);
extern void func_80022224(int, int, int);
extern void initialize_display_and_fade_in_new(void *, int, int);
extern void func_8002359C_syscall();
extern void func_8002358C();
extern void func_800235AC_syscall();
extern void func_8002218C();
extern void func_80027330();
extern void func_80021A6C();
extern void func_8005AF88();

int func_80021F7C(void)
{
    char buf[0xCBBF8];
    char *s0;
    s32 s1;

    func_80023584();
    s0 = buf;
    *(char **)((char *)func_8005AF88 + 0x3BE8) = s0;
    s1 = *(s32 *)((u8 *)*(void **)0x8002F07C + 0x388);
    func_8002723C();
    func_800240B0(0);
    gpu_reset_graph_new(3);
    func_80027D0C(0);
    func_80029BBC();
    func_80029D84(0);
    func_800240B0(0);
    func_80026EA4();
    func_80022120(s0);
    func_80022E6C(s0);
    if (!s1) {
        func_800218F0();
    }
    func_8002291C(0, 0, s0, 1);
    func_800272CC(func_80021A6C);
    if (!s1) {
        func_80022224(0, 0, 0x10);
        func_80022224(1, 0, 0x10);
        func_80022224(3, 0, 0x10);
    } else {
        func_80022224(2, 0, 0x10);
    }
    func_800272CC(0);
    vsync_overlay_new(0);
    initialize_display_and_fade_in_new(s0, 1, s1);
    *(s32 *)((u8 *)*(void **)0x8002F07C + 0x388) = s1 + 1;
    func_8002359C_syscall();
    func_8002358C();
    func_800235AC_syscall();
    func_800272CC(0);
    func_8002218C();
    func_80027330();
    func_8002359C_syscall();
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80022100
// 0x80022100
s32 func_80022100(s32 a, ...) { return 0; }
#endif

#if N2O_FUNCTION == 0x80022118
// 0x80022118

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

void func_80022118(void) {

}
#endif

#if N2O_FUNCTION == 0x80022120
// 0x80022120
void func_80022120(Unk109 *p) {
    func_8002EEFC(((u8 *)p) + 0x90, 0x22, ((u8 *)p) + 0xB2, 0x22);
    func_8002EF1C();
    p->unk4C = 1;
    p->unk4D = 0x73;
    p->unk4F = 0;
    p->unk4E = 0;
    func_8002EF5C((u8 *)&p->unk4C, 7, ((u8 *)p) + 0x2A, 0x22);
}
#endif

#if N2O_FUNCTION == 0x8002218C
// 0x8002218C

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

M2C_UNK func_8002EF3C();                            /* extern */

void func_8002218C(void) {
    func_8002EF3C();
}
#endif

#if N2O_FUNCTION == 0x800221AC
// 0x800221AC
u32 func_800221AC(u8 *arg0) {
    u32 result = 0xFFFF;
    s32 val1 = 0xFFFF;
    u8 *ptr;
    u8 val;

    if (arg0[0x90] != 0xFF) {
        u32 tmp1;
        val = arg0[0x91];
        tmp1 = val >> 4;
        ptr = arg0 + 0x92;
        switch (tmp1) {
        case 4:
            result = *((u16 *)ptr);
            if (!(result & 0x2000)) {
                result &= 0xBFFF;
            }
            break;
        case 7:
            result = *((u16 *)ptr);
            break;
        default:
            val1 = 0;
            break;
        }
    } else {
        val1 = 0;
    }
    val1 <<= 16;
    val1 |= result;
    return ~val1;
}
#endif

#if N2O_FUNCTION == 0x80022224
// 0x80022224
extern void *D_8005EB70;
extern s32 D_8005EB74[];
extern s32 D_8005EB8C;
extern s32 D_8005EB90;
extern s32 D_8005EB94;
extern u8 func_80022688[];

void func_80022AC4(void);
s32 lookup_dir_entry_by_basename(void *, s32);
void func_80028F0C(s32);
void func_800291A8(void *);
void func_80022350(s32, void *);
void func_8002A0D8(s32, s32, s32);
void func_8002CE5C(void);
void func_80029BBC(void);
void func_80029D84(s32);
void func_80024220(s32);

void func_80022224(s32 arg0) {
    u8 *s1 = D_8005EB70;
    D_8005EB8C = arg0;
    D_8005EB90 = 0;
    D_8005EB94 = 0;
    *(s32 *)(s1 + 0x1DC) = 0;
    *(s32 *)(s1 + 0x1D8) = 0;
    func_80022AC4();
    if (lookup_dir_entry_by_basename(s1 + 0x1C0, D_8005EB74[arg0]) != 0) {
        func_80028F0C(0);
        func_800291A8(func_80022688 + 0x44);
        ((void (*)(void *))func_80022688)(s1);
        func_80022350(0, s1);
    }
    func_8002A0D8(9, 0, 0);
    func_8002CE5C();
    func_800291A8(NULL);
    func_80029BBC();
    func_80029D84(0);
    vsync_overlay_new(0);
    func_80024220(0);
}
#endif

#if N2O_FUNCTION == 0x80022308
// 0x80022308
void func_80022308(void) {
    u16 buf[4];

    buf[1] = 0;
    buf[0] = 0;
    buf[2] = 0x200;
    buf[3] = 0x200;
    func_8002443C(buf, 0, 0, 0);
    func_800242B8(0);
}
#endif

#if N2O_FUNCTION == 0x80022350
// 0x80022350
typedef struct Unk_80022350_2 {
    char unk0[0x5C]; /* off 0x0 */
} Unk_80022350_2;

typedef struct Unk_80022350_3 {
    char unk0[0x14]; /* off 0x0 */
} Unk_80022350_3;

typedef struct Unk_80022350_4 {
    char unk0[0x1C200]; /* off 0x0 */
} Unk_80022350_4;

typedef struct Unk_80022350 {
    s32 unk0;                 /* off 0x0 */
    s32 unk4;                 /* off 0x4 */
    char pad_08[0xCC];        /* off 0x8 */
    vu16 unkD4;               /* off 0xD4 */
    volatile s16 unkD6;       /* off 0xD6 */
    vu16 unkD8;               /* off 0xD8 */
    volatile s16 unkDA;       /* off 0xDA */
    vu16 unkDC;               /* off 0xDC */
    vu8 unkDE;                /* off 0xDE */
    vu8 unkDF;                /* off 0xDF */
    Unk_80022350_2 unkE0[2];  /* off 0xE0 */
    Unk_80022350_3 unk198[2]; /* off 0x198 */
    char unk1C0[1];           /* off 0x1C0 */
    char pad_1C1[0xBF];       /* off 0x1C1 */
    Unk_80022350_4 unk280[2]; /* off 0x280 */
    char unk38680[1];         /* off 0x38680 */
} Unk_80022350;
extern u32 D_8005EB8C;
extern u32 D_8005EB90;
extern u32 D_8005EB94;
extern void func_8002CD4C(s32);
extern void func_80022308(void);
extern void func_80024220(s32);
extern void func_800242B8(s32);
extern void func_8002A0D8(s32, void *, s32);
extern u8 func_80022824(void *);
extern s32 func_800221AC(void *);
extern void func_80029070(void *, s32);
extern void func_800290EC(void *, s32);
extern void func_8002CDFC(void);
extern void func_8002491C(void *);
extern void put_display_env_new(void *);

void func_80022350(s32 arg0, Unk_80022350 *p) {
    s32 count = 0;
    s32 n;
    s32 flags;
    s32 value2;

    vsync_overlay_new(0);
    func_80024220(0);
    func_800242B8(0);
    func_80022308();
    func_800242B8(0);
    p->unkDC = 0;
    p->unkDA = p->unkDC;
    p->unkDE = 0;
    p->unkD6 = 0;
    func_8002CDFC();
    func_8002A0D8(0x15, p->unk1C0, 0);
    func_8002CD4C(0x1C8);
    p->unkDF = func_80022824(p);
    for (;;) {
        s32 value = 0;
        if (p->unkDA != 1) {
            value = p->unkDC == 0;
        }
        if (!value) {
            break;
        }
        p->unk4 = p->unk0;
        p->unk0 = func_800221AC(p);
        flags = p->unk0 & ~p->unk4;
        if (D_8005EB94 >= 0xB5 && (flags & 0x4008)) {
            p->unkDC = 1;
        }
        if (D_8005EB8C == 3 && D_8005EB90 >= 0x120) {
            break;
        }
        value = 0;
        if (p->unkDF) {
            value = (u16)p->unkDA == 0;
        }
        if (value) {
            func_80029070(p->unk280[p->unkDE].unk0, 1);
            D_8005EB90++;
        } else if ((u16)p->unkDA == 0) {
            if (++count == 10) {
                p->unkDA = 1;
                continue;
            }
        }
        value = 0;
        if (p->unkDF) {
            value = (u16)p->unkDA == 0;
        }
        if (value) {
            p->unkD8 = 0;
            p->unkD4 = 0;
            func_800290EC(p->unk38680, 0xB40);
        }
        if ((u16)p->unkDA == 0) {
            p->unkDF = func_80022824(p);
        }
        n = 0x7FFFFF;
        do {
            --n;
            value2 = 0;
            if (n) {
                value2 = p->unkD8 == 0;
            }
        } while (value2);
        if (p->unkD8) {
            func_800242B8(0);
            vsync_overlay_new(0);
            p->unkD6 ^= 1;
            put_display_env_new(p->unk198[p->unkD6].unk0);
            func_8002491C(p->unkE0[p->unkD6].unk0);
            D_8005EB94++;
            func_80024220(1);
        }
        if (p->unkDA == 2) {
            p->unkDA = 1;
        }
    }
    func_8002A0D8(9, 0, 0);
    func_80024220(0);
}
#endif

#if N2O_FUNCTION == 0x80022824
// 0x80022824
struct Unk_80022824 {
    char pad_00[0x10]; /* off 0x0 */
    u16 unk10;         /* off 0x10 */
    u16 unk12;         /* off 0x12 */
};

struct Unk_80022824_2 {
    char pad_00[0xDA];       /* off 0x0 */
    volatile u16 unkDA;      /* off 0xDA */
    char pad_DC[2];          /* off 0xDC */
    volatile u8 unkDE;       /* off 0xDE */
    char pad_DF[0x1A1];      /* off 0xDF */
    char unk280[2][0x1C200]; /* off 0x280 */
};

u16 func_80022824(void *arg0) {
    struct Unk_80022824_2 *self = (struct Unk_80022824_2 *)arg0;
    s32 a;
    void *p;
    s32 i;
    u8 idx;
    struct Unk_80022824 *obj;

    i = 0x7FFFFF;
    do {
        if (func_8002D14C(&a, &p) == 0) {
            goto found;
        }
    } while (--i != 0);
    return 0;

found:
    obj = (struct Unk_80022824 *)p;
    if (obj->unk10 == 0x10 || obj->unk12 == 0x10) {
        func_8002A0D8(9, 0, 0);
        {
            s32 value = a;
            self->unkDA = 2;
            func_8002D05C(value);
        }
        return 0;
    }
    idx = self->unkDE;
    idx ^= 1;
    self->unkDE = idx;
    idx = self->unkDE;
    func_800295CC(a, self->unk280[idx]);
    func_8002D05C(a);
    return 1;
}
#endif

#if N2O_FUNCTION == 0x8002291C
// 0x8002291C

typedef struct {
    Unk081 clip;
    s16 ofs[2];
    Unk081 tw;
    u16 tpage;
    u8 dtd;
    u8 dfe;
    u8 isbg;
    u8 r0, g0, b0;
    u8 dr_env[0x40];
} Unk028;

typedef struct {
    Unk081 disp;
    Unk081 screen;
    u8 isinter;
    u8 isrgb24;
    u8 pad12[2];
} Unk026;

typedef struct {
    u8 pad0[0xE0];
    Unk028 draw[2];
    Unk026 disp[2];
    u8 pad1C0[0x20];
    Unk081 rects[20];
} Unk005;

extern s32 func_8005AF88[];
extern void func_8002376C(Unk028 *, s16, s16, s16, s32);
extern void func_80023820(Unk026 *, s16, s16, s16, s32);

void func_8002291C(s32 arg0, s32 arg1, Unk005 *arg2, s32 arg3) {
    s32 i;
    s32 gap;

    gap = 0x1A;
    if (arg3 != 0) {
        ((s32 *)((u8 *)func_8005AF88 + 0x3BFC))[0] = 0xF0;
        gap = 2;
    }

    for (i = 0; i < 0x14; i++) {
        arg2->rects[i].x = 0;
        arg2->rects[i].y = 0;
        arg2->rects[i].w = 0x18;
        arg2->rects[i].h = 0xF0;
    }

    for (i = 0; i < 2; i++) {
        func_8002376C(&arg2->draw[i], 0, (i != 0) ? 0xF0 : 0, 0x140, 0xF0);
        func_80023820(&arg2->disp[i], 0, (i == 0) ? 0xF0 : 0, 0x140, 0xF0);
        arg2->draw[i].r0 = 0;
        arg2->draw[i].g0 = 0;
        arg2->draw[i].b0 = 0;
        arg2->disp[i].screen.x = arg0;
        arg2->disp[i].screen.y = arg1 + gap;
        arg2->disp[i].screen.w = 0x100;
        arg2->disp[i].screen.h = 0xF0;
        arg2->disp[i].isrgb24 = 1;
        arg2->draw[i].clip.w = 0x1E0;
        arg2->draw[i].clip.x = 0;
        arg2->draw[i].clip.y = i * 0xF0;
        arg2->draw[i].clip.h = 0xF0;
        arg2->rects[i].x = 0;
        arg2->rects[i].y = 0;
        arg2->rects[i].w = 0x18;
        arg2->rects[i].h = 0xF0;
    }
    arg2->draw[0].ofs[1] = 0;
    arg2->draw[1].ofs[0] = 0x100;
}
#endif

#if N2O_FUNCTION == 0x80022AC4
// 0x80022AC4
typedef struct {
    s32 mask;
    s16 a;
    s16 b;
    u8 pad8[8];
    s16 c;
    s16 d;
    u8 pad14[4];
    s32 e;
    u8 pad1C[0xC];
} Unk249;

extern void func_8002A0D8(s32, void *, s32);
extern void func_80028A3C(void);
extern void func_80027E24(void);
extern void func_80028A5C(void *);
extern void func_8002A224(void *);

void func_80022AC4(void)
{
    u8 buf[2];
    Unk249 s;
    u8 c[4];

    buf[0] = 1;
    buf[1] = 1;
    func_8002A0D8(0xD, buf, 0);
    func_80028A3C();
    func_80027E24();
    s.mask = 0x2C3;
    s.c = 0x7FFF;
    s.d = 0x7FFF;
    s.e = 1;
    s.a = 0x3FFF;
    s.b = 0x3FFF;
    func_80028A5C(&s);
    c[0] = 0x80;
    c[1] = 0;
    c[2] = 0x80;
    c[3] = 0;
    func_8002A224(c);
}
#endif

#if N2O_FUNCTION == 0x80022B54
// 0x80022B54
Unk088 *func_80022B54(Unk088 *p, s16 x, s16 y, s16 z, s32 w) {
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

#if N2O_FUNCTION == 0x80022BA8
// 0x80022BA8

Unk085 *func_80022BA8(Unk085 *p, s16 a, s16 b, s16 c, s32 d) {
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

#if N2O_FUNCTION == 0x80022BEC
// 0x80022BEC
extern s32 D_8005EBA8;
s32 func_80022BEC(s32 arg0) {
    D_8005EBA8 = arg0;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80022BFC
// 0x80022BFC
/* v1.00 attempt 1 for func_80022BFC (glm-tier-1g5-1): hand decompile, switch(t) with shared advance tail */
extern u8 func_8005AF88[];

s32 *func_80022BFC(s32 *arg0)
{
  s32 *p;
  s32 t;

  p = *(s32 **) &((Unk169 *)func_8005AF88)->unk3C20;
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
  *(s32 **) &((Unk169 *)func_8005AF88)->unk3C20 = p;
  return arg0;
}
#endif

#if N2O_FUNCTION == 0x80022CCC
// 0x80022CCC
s32 func_80022CCC(s32 a0, s32 n) {
    s32 buf[6];
    s32 *p;
    s32 count = 0;

    if (func_80022BEC() != 0) {
        return 0;
    }
    do {
        p = func_80022BFC(buf);
        if (p == 0) {
            return count;
        }
        if (p[2] != 0) {
            func_800242B8(0);
            func_80024564(p[1], p[2]);
        }
        if (p[4] != 0) {
            func_800242B8(0);
            func_80024564(p[3], p[4]);
            count++;
        }
    } while (--n != 0);
    func_800242B8(0);
    return count;
}
#endif

#if N2O_FUNCTION == 0x80022D8C
// 0x80022D8C
extern char func_8003F87C[];
extern u32 D_8005EBA4_s[] __asm__("func_8005AF88+0x3C1C");
extern u8 D_8005EC64_s[] __asm__("func_8005AF88+0x3CDC");
extern s16 D_8005EC6E_s[] __asm__("func_8005AF88+0x3CE6");

void func_80024220(s32);
void func_800215F4(void *, s32);
s32 func_80022CCC(s32, s32);
void *func_80022BA8(void *, s16, s16, s16, s32);
void put_display_env_new(void *);

void func_80022D8C(s32 arg0) {
    u8 buf[8];
    s32 s0;
    u8 *s1;
    u32 i;

    buf[3] = 1;
    *(u32 *)(buf + 4) = 0xE1000200;
    D_8005EBA4_s[0] = 0xE1000200;
    func_80024220(0);
    s0 = arg0 + 0x280;
    func_800215F4(func_8003F87C + 0x830, s0);
    func_80022CCC(s0, 1);
    s1 = D_8005EC64_s;
    func_80022BA8(s1, 0, 0, 0x280, 0x1E0);
    D_8005EC6E_s[0] = 2;
    for (i = 0; i < 0x10; i++) {
        vsync_overlay_new(0);
        *(s16 *)(s1 + 0xE) = 0;
        put_display_env_new(s1);
        func_80024220(1);
    }
    vsync_overlay_new(0x1F4);
    func_80024220(0);
}
#endif

#if N2O_FUNCTION == 0x80022E6C
// 0x80022E6C
extern void func_800215F4(void *, s32);
extern void func_80022CCC(s32, u32);
extern char D_8002F0AC[];
extern char func_8005AF88[];

void func_80022E6C(s32 arg0) {
    s32 s0 = arg0 + 0x280;
    u8 buf[8];

    buf[3] = 1;
    *(u32 *)(buf + 4) = 0xE1000200;
    *(u32 *)(func_8005AF88 + 0x3C1C) = 0xE1000200;
    func_800215F4(D_8002F0AC, s0);
    func_80022CCC(s0, 0x13);
}
#endif

#if N2O_FUNCTION == 0x800231F0
// 0x800231F0
extern u8 func_8005AF88[];
extern s32 func_80022B54(void *, s32, s32, s32, s32);
extern s32 func_80022BA8(void *, s32, s32, s32, s32);

void func_800231F0(s32 arg0, s32 arg1) {
    s32 limit;
    s32 y;
    u32 i;
    s32 offB;
    s32 offA;
    u8 *a;
    u8 *b;

    limit = *(s32 *)&((Unk169 *)func_8005AF88)->unk3BFC;
    y = 0;
    i = 0;
    offB = 0;
    offA = 0;
loop:
    if (i < 2) {
        a = (u8 *)&((Unk169 *)func_8005AF88)->unk3C24;
        a = (u8 *)((s32)a + offA);
        b = (u8 *)((s32)&((Unk169 *)func_8005AF88)->unk3CDC + offB);
        func_80022B54(a, 0, y, 0x140, limit);
        func_80022BA8(b, 0, y, 0x140, limit);
        a[0x18] = 0;
        *(s16 *)&b[0xA] = arg1 ? 2 : 0x14;
        y = 0x100;
        offB += 0x14;
        offA += 0x5C;
        i++;
        goto loop;
    }
}
#endif

#if N2O_FUNCTION == 0x800232E0
// 0x800232E0
 extern s32 D_8005EBA0;
extern char D_8005EBAC[];
extern char D_8005EC64[];
extern s32 D_8005EC8C[];
extern s32 D_8005EC94;
void func_800232E0(s32 a, s32 b) {
    s32 t;
    s32 off;
    vsync_overlay_new(0);
    func_800242B8(0);
    put_display_env_new(D_8005EC64 + (D_8005EBA0 ^ 1) * 0x14);
    func_8002491C(D_8005EBAC + D_8005EBA0 * 0x5C);
    func_800248AC(D_8005EC8C + D_8005EBA0);
    t = D_8005EBA0 ^ 1;
    off = (t & 1) * 0x1C200 + 0x280;
    D_8005EBA0 = t;
    func_80022EC8(a + off, b);
    D_8005EC94 += 2;
}
#endif

#if N2O_FUNCTION == 0x800233EC
// 0x800233EC
extern s32 D_8005EBA0;
extern s32 D_8005EC94;
extern s32 D_8005EC9C;
extern s32 D_8005ECA0;
/* FAKE: permuter temps (new_var) steer register allocation */
s32 initialize_display_and_fade_in_new(s32 a0, s32 a1, s32 a2) {
    int val;
    unsigned int val2;
    u32 s0;
    int val3;
    s32 t;
    D_8005EC9C = 4;
    if (a2 == 0) {
        func_80022D8C();
    }
    D_8005EC94 = -0x70;
    val = -0x280;
    val3 = a1;
    D_8005ECA0 = val3;
    func_80022E6C(a0);
    func_800231F0(a0, val3);
    val3 = D_8005EBA0 & 1;
    val3 = a0 + ((val3 * 0x1C200) - val);
    val2 = 8;
    func_80022EC8(val3, 0);
    s0 = val2;
    t = D_8005EBA0;
    t = t ^ 1;
    val = ((t & 1) * 0x1C200) + 0x280;
    D_8005EBA0 = t;
    func_80022EC8(a0 + val, 0);
    func_80024220(0);
    func_800232E0(a0, 0);
    func_800232E0(a0, 0);
    func_80024220(1);
    do {
        func_800232E0(a0, s0);
        s0 += 8;
    } while (s0 < 0x100);
    while (D_8005EC94 < 0x14A) {
        func_800232E0(s0 = (s0 = a0), 0x100);
    }
    func_800242B8(0);
    (*(s32 **)0x8002F07C)[0xE0] = 0;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80023584
// 0x80023584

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

void func_80023584(void) {

}
#endif

#if N2O_FUNCTION == 0x8002358C
// 0x8002358C
/* libmatch: identical to slus-01320/bios_flush_cache (matched), names swapped */
register s32 bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_8002358C(void) { bios_entry=(void *)0xA0; bios_selector = 0x44; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x800235BC
// 0x800235BC
u16 func_800235BC(s32 a0, s32 mode, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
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
    func_80024564(sp, a0);
    return func_8002385C(mode, a2, a3, a4);
}
#endif

#if N2O_FUNCTION == 0x800236A4
// 0x800236A4
extern s32 func_80023898(s32, s32);
extern s32 func_80024564(s16 *, s32);
extern void func_800215F4(void *, s32, s32, s32);
extern void func_80022CCC(s32, s32);
extern char D_8002F0AC[];
extern char func_8005AF88[];

u16 func_800236A4(s32 a, s32 b, s32 c) {
    s16 v[4];
    v[2] = 0x100;
    v[0] = b;
    v[1] = c;
    v[3] = 1;
    func_80024564(v, a);
    return func_80023898(b, c);
}

void func_80022E6C(s32 a) {
    s32 s0 = a + 0x280;
    u8 buf[8];
    buf[3] = 1;
    *(s32*)(buf + 4) = 0xE1000200;
    ((Unk169 *)func_8005AF88)->drawModeCommand = 0xE1000200;
    func_800215F4(D_8002F0AC, s0, 1, 0xE1000200);
    func_80022CCC(s0, 0x13);
}
#endif

#if N2O_FUNCTION == 0x80023708
// 0x80023708
extern s32 func_80023898(s32, s32);
extern s32 func_80024564(s16 *, s32);

void func_80023C8C(u8 *p, s16 *q, u16 a, u16 b) {
    s32 n = 5;
    s32 *w = (s32*)p;
    if (q[2] == 0 || q[3] == 0) n = 0;
    w[1] = 0x01000000;
    w[2] = 0x80000000;
    w[4] = (b << 16) | a;
    w[3] = *(s32*)q;
    w[5] = *(s32*)(q+2);
    p[3] = n;
}

u16 func_80023708(s32 a, s32 b, s32 c) {
    s16 v[4];
    v[2] = 0x10;
    v[0] = b;
    v[1] = c;
    v[3] = 1;
    func_80024564(v, a);
    return func_80023898(b, c);
}
#endif

#if N2O_FUNCTION == 0x8002376C
// 0x8002376C
extern s32 func_80027D20();
s16 *func_8002376C(s16 *p, s16 a, s16 b, s16 c, s32 d) {
    s32 r = func_80027D20();
    p[0] = a;
    p[1] = b;
    p[2] = c;
    p[6] = 0;
    p[7] = 0;
    p[8] = 0;
    p[9] = 0;
    ((u8 *)p)[0x19] = 0;
    ((u8 *)p)[0x1A] = 0;
    ((u8 *)p)[0x1B] = 0;
    ((u8 *)p)[0x16] = 1;
    p[3] = d;
    if (r != 0) {
        ((u8 *)p)[0x17] = d < 0x121;
    } else {
        ((u8 *)p)[0x17] = d < 0x101;
    }
    p[4] = a;
    p[5] = b;
    p[10] = 10;
    ((u8 *)p)[0x18] = 0;
    return p;
}
#endif

#if N2O_FUNCTION == 0x80023820
// 0x80023820
Unk086 *func_80023820(Unk086 *p, s16 a, s16 b, s16 c, s32 d) {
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

#if N2O_FUNCTION == 0x8002385C
// 0x8002385C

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

s32 func_8002385C(s32 arg0, s32 arg1, s32 arg2, s32 arg3) {
    return ((arg0 & 3) << 7) | ((arg1 & 3) << 5) | ((s32) (arg3 & 0x100) >> 4) | ((s32) (arg2 & 0x3FF) >> 6) | ((arg3 & 0x200) * 4);
}
#endif

#if N2O_FUNCTION == 0x800238B0
// 0x800238B0
extern s32 (*D_8005ECF0)(void *, s32, s32, s32, s32);
extern char D_80071F08[];

void func_800238B0(u32 tpage) {
    u32 t = tpage & 0xFFFF;
    D_8005ECF0(D_80071F08, (t >> 7) & 3, (t >> 5) & 3, (t << 6) & 0x7C0, ((t << 4) & 0x100) | ((t >> 2) & 0x200));
}
#endif

#if N2O_FUNCTION == 0x80023910
// 0x80023910
extern void (*D_8005ECF0)(void *, s32, s32);
extern char D_80071F20[];
void func_80023910(u32 a) {
    D_8005ECF0(D_80071F20, (a & 0x3F) << 4, (a & 0xFFFF) >> 6);
}
#endif

#if N2O_FUNCTION == 0x80023950
// 0x80023950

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

s32 func_80023950(s32 *arg0) {
    return (*arg0 & 0xFFFFFF) | 0x80000000;
}
#endif

#if N2O_FUNCTION == 0x8002396C
// 0x8002396C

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

s32 func_8002396C(s32 *arg0) {
    return (*arg0 & 0xFFFFFF) == 0xFFFFFF;
}
#endif

#if N2O_FUNCTION == 0x80023988
// 0x80023988

void func_80023988(Unk066 *ot, Unk066 *p) {
    p->unk0 = (p->unk0 & 0xFF000000U) | (ot->unk0 & 0x00FFFFFFU);
    ot->unk0 = (ot->unk0 & 0xFF000000U) | (((u32)p) & 0x00FFFFFFU);
}
#endif

#if N2O_FUNCTION == 0x800239C4
// 0x800239C4

void func_800239C4(Unk066 *a0, u32 a1, Unk066 *a2) {
    a2->unk0 = (a2->unk0 & 0xFF000000U) | (a0->unk0 & 0x00FFFFFFU);
    a0->unk0 = (a0->unk0 & 0xFF000000U) | ((a1) & 0x00FFFFFFU);
}
#endif

#if N2O_FUNCTION == 0x80023A00
// 0x80023A00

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

void func_80023A00(s32 *arg0, s32 arg1) {
    *arg0 = (*arg0 & 0xFF000000) | (arg1 & 0xFFFFFF);
}
#endif

#if N2O_FUNCTION == 0x80023A24
// 0x80023A24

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

void func_80023A24(s32 *arg0) {
    *arg0 |= 0xFFFFFF;
}
#endif

#if N2O_FUNCTION == 0x80023A3C
// 0x80023A3C
void func_80023A3C(u8 *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0[7] = arg0[7] | 2;
    } else {
        arg0[7] &= 0xFD;
    }
}
#endif

#if N2O_FUNCTION == 0x80023A64
// 0x80023A64
void func_80023A64(u8 *arg0, s32 arg1) {
    if (arg1 != 0) {
        arg0[7] |= 1;
        return;
    }
    arg0[7] &= 0xFE;
}
#endif

#if N2O_FUNCTION == 0x80023A8C
// 0x80023A8C
void func_80023A8C(void *arg0) {
    ((u8 *)arg0)[3] = 4;
    ((u8 *)arg0)[7] = 0x20;
}
#endif

#if N2O_FUNCTION == 0x80023AA0
// 0x80023AA0
void func_80023AA0(void *arg0) {
    ((u8 *)arg0)[3] = 7;
    ((u8 *)arg0)[7] = 0x24;
}
#endif

#if N2O_FUNCTION == 0x80023AB4
// 0x80023AB4
void func_80023AB4(void *arg0) {
    ((u8 *)arg0)[3] = 6;
    ((u8 *)arg0)[7] = 0x30;
}
#endif

#if N2O_FUNCTION == 0x80023AC8
// 0x80023AC8
void func_80023AC8(void *arg0) {
    ((u8 *)arg0)[3] = 9;
    ((u8 *)arg0)[7] = 0x34;
}
#endif

#if N2O_FUNCTION == 0x80023ADC
// 0x80023ADC
void func_80023ADC(void *arg0) {
    ((u8 *)arg0)[3] = 5;
    ((u8 *)arg0)[7] = 0x28;
}
#endif

#if N2O_FUNCTION == 0x80023AF0
// 0x80023AF0
void func_80023AF0(void *arg0) {
    ((u8 *)arg0)[3] = 9;
    ((u8 *)arg0)[7] = 0x2C;
}
#endif

#if N2O_FUNCTION == 0x80023B04
// 0x80023B04
void func_80023B04(void *arg0) {
    ((u8 *)arg0)[3] = 8;
    ((u8 *)arg0)[7] = 0x38;
}
#endif

#if N2O_FUNCTION == 0x80023B18
// 0x80023B18
void func_80023B18(void *arg0) {
    ((u8 *)arg0)[3] = 0xC;
    ((u8 *)arg0)[7] = 0x3C;
}
#endif

#if N2O_FUNCTION == 0x80023B2C
// 0x80023B2C
void func_80023B2C(void *arg0) {
    ((u8 *)arg0)[3] = 3;
    ((u8 *)arg0)[7] = 0x74;
}
#endif

#if N2O_FUNCTION == 0x80023B40
// 0x80023B40
void func_80023B40(void *arg0) {
    ((u8 *)arg0)[3] = 3;
    ((u8 *)arg0)[7] = 0x7C;
}
#endif

#if N2O_FUNCTION == 0x80023B54
// 0x80023B54
void func_80023B54(void *arg0) {
    ((u8 *)arg0)[3] = 4;
    ((u8 *)arg0)[7] = 0x64;
}
#endif

#if N2O_FUNCTION == 0x80023B68
// 0x80023B68
void func_80023B68(void *arg0) {
    ((u8 *)arg0)[3] = 2;
    ((u8 *)arg0)[7] = 0x68;
}
#endif

#if N2O_FUNCTION == 0x80023B7C
// 0x80023B7C
void func_80023B7C(void *arg0) {
    ((u8 *)arg0)[3] = 2;
    ((u8 *)arg0)[7] = 0x70;
}
#endif

#if N2O_FUNCTION == 0x80023B90
// 0x80023B90
void func_80023B90(void *arg0) {
    ((u8 *)arg0)[3] = 2;
    ((u8 *)arg0)[7] = 0x78;
}
#endif

#if N2O_FUNCTION == 0x80023BA4
// 0x80023BA4
void func_80023BA4(void *arg0) {
    ((u8 *)arg0)[3] = 3;
    ((u8 *)arg0)[7] = 0x60;
}
#endif

#if N2O_FUNCTION == 0x80023BB8
// 0x80023BB8
void func_80023BB8(void *arg0) {
    ((u8 *)arg0)[3] = 3;
    ((u8 *)arg0)[7] = 0x40;
}
#endif

#if N2O_FUNCTION == 0x80023BCC
// 0x80023BCC
void func_80023BCC(void *arg0) {
    ((u8 *)arg0)[3] = 4;
    ((u8 *)arg0)[7] = 0x50;
}
#endif

#if N2O_FUNCTION == 0x80023BE0
// 0x80023BE0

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

void func_80023BE0(Unk110 *arg0) {
    arg0->unk3 = 5;
    arg0->unk7 = 0x48;
    arg0->unk14 = 0x55555555;
}
#endif

#if N2O_FUNCTION == 0x80023C00
// 0x80023C00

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

void func_80023C00(Unk111 *arg0) {
    arg0->unk3 = 7;
    arg0->unk7 = 0x58;
    arg0->unk1C = 0x55555555;
}
#endif

#if N2O_FUNCTION == 0x80023C20
// 0x80023C20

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

void func_80023C20(Unk112 *arg0) {
    arg0->unk3 = 6;
    arg0->unk7 = 0x4C;
    arg0->unk18 = 0x55555555;
}
#endif

#if N2O_FUNCTION == 0x80023C60
// 0x80023C60
void func_80023C60(u32 *p, s32 dfe, s32 dtd, s32 tpage)
{
    ((u8 *)p)[3] = 1;
    p[1] = 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}
#endif

#if N2O_FUNCTION == 0x80023C8C
// 0x80023C8C


void func_80023C8C(Unk062 *p, Unk081 *rect, s32 x, s32 y)
{
    s32 len = 5;

    if (rect->w == 0 || rect->h == 0) {
        len = 0;
    }
    ((u8 *)p)[3] = len;
    p->code[0] = 0x01000000;
    p->code[1] = 0x80000000;
    p->code[2] = *(u32 *)&rect->x;
    p->code[3] = (y << 16) | (x & 0xFFFF);
    p->code[4] = *(u32 *)&rect->w;
}
#endif

#if N2O_FUNCTION == 0x80023CEC
// 0x80023CEC
extern s32 func_80023898(s32, s32);
extern s32 func_80024564(s16 *, s32);

void func_80023C8C(u8 *p, s16 *q, u16 a, u16 b) {
    s32 n = 5;
    if (q[2] == 0 || q[3] == 0) n = 0;
    ((Unk113 *)p)->unk4 = 0x01000000;
    ((Unk113 *)p)->unk8 = 0x80000000;
    p[3] = n;
    ((Unk113 *)p)->unk10 = (b << 16) | a;
    ((Unk113 *)p)->unkC = *(s32*)q;
    ((Unk113 *)p)->unk14 = *(s32*)(q+2);
}

void func_80023CEC(Unk114 *p, s16 *q) {
    s32 t = (q[2] * q[3] + 1) / 2;
    s32 n = t + 4;
    if ((u32)t >= 13) n = 0;
    ((u8 *)p)[3] = n;
    p->unk4 = 0xA0000000;
    p->unk8 = *(s32*)q;
    p->unkC = *(s32*)(q+2);
    *(s32*)(((u8 *)p) + (n << 2)) = 0x01000000;
}

u16 func_80023708(s32 a, s16 b, s16 c) {
    s16 v[4];
    v[2] = 0x10;
    v[0] = b;
    v[1] = c;
    v[3] = 1;
    func_80024564(v, a);
    return func_80023898(b, c);
}
#endif

#if N2O_FUNCTION == 0x80023D58
// 0x80023D58
s32 func_80023D58(u8 *a, s32 *b) {
    s32 n = a[3] + ((u8 *)b)[3] + 1;
    if (n >= 0x11) {
        return -1;
    }
    a[3] = n;
    *b = 0;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80023D90
// 0x80023D90
extern char D_80071F30[];
extern char D_80071F48[];
extern char D_80071F58[];
extern char D_80071F70[];
extern char D_80071F7C[];
extern char D_80071F08[];
extern int (* volatile D_8005ECF0)(void *, ...);
void func_80023D90(Unk063 *s)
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
  D_8005ECF0(D_80071F30, new_var5, b, c, d);
 ;
  ;
  b = *new_var2;
  {
  }
  new_var4 = &D_80071F48;
  D_8005ECF0(*new_var4, (*s).e, b);
  new_var5 = s->g;
  b = s->h;
  c = s->i;
  new_var7 = 3;
  d = s->j;
  new_var8 = b;
  D_8005ECF0(D_80071F58, new_var5, new_var8, c, d);
  D_8005ECF0(D_80071F70, s->dtd);
  D_8005ECF0(*(new_var6 = &D_80071F7C), s->dfe);
  page = s->tpage;
  ;
  print = D_8005ECF0;
  print(D_80071F08, (page >> 7) & new_var7, (page >> 5) & new_var7, (page << 6) & 0x7c0, ((page << 4) & 0x100) + ((page >> 2) & 0x200));
}
#endif

#if N2O_FUNCTION == 0x80023E94
// 0x80023E94
typedef struct { s16 a,b,c,d,e,f,g,h; u8 i,j; } Unk233;
extern char func_80071F88[],func_80071FA4[],func_80071FC0[],func_80071FCC[];
extern int (* volatile D_8005ECF0)(void*,...);
void func_80023E94(Unk233 *s) {
s32 a,b,c,d;
a=s->a;b=s->b;c=s->c;d=s->d;
D_8005ECF0(func_80071F88,a,b,c,d);
a=s->e;b=s->f;c=s->g;d=s->h;
D_8005ECF0(func_80071FA4,a,b,c,d);
D_8005ECF0(func_80071FC0,s->i);
D_8005ECF0(func_80071FCC,s->j);
}
#endif

#if N2O_FUNCTION == 0x800240B0
// 0x800240B0
extern u32 D_8005ECF0;
extern char func_8007201C[];
u8 func_800240B0(u8 x) {
    u8 *ptr;
    void (**ret)(void *, u8, u8, u8);
    int val;
    char *ptr2;
    u8 *p = ((u8 *)D_8005AF88) + 0x3D6E;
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

    if (D_8005AF88 || val4) {
        ptr6 = (vu8 *)(((u8 *)D_8005AF88) + 0x3D6E);
        ptr3 = ptr6;
        val3 = x;
        val7 = 0x3D68;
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
        ret = (void (**)(void *, u8, u8, u8))(((u8 *)D_8005AF88) + val7);
        val9 = ret;
        val10 = val9;
        ptr2 = func_8007201C + 0x24;
        ptr5 = (u8 *)D_8005AF88;
        val3 = ptr6[val5];
        val = 0x3D6E;
        val6 = val10;
        val2 = *val6;
        ptr = ptr5;
        ptr = ptr + val;
        val2((void *)ptr2, ptr[0], val3, (((u8 *)D_8005AF88) + 0x3D6E)[1]);
    }
    return old;
}
#endif

#if N2O_FUNCTION == 0x8002410C
// 0x8002410C
extern Unk068 *D_8005ECEC;
extern void (*D_8005ECF0)(char *, ...);
extern u8 D_8005ECF5[];
extern char D_8007206C[];
extern void func_8002729C();
s32 func_8002410C(int arg0) {
    u8 *ptr;
    int val;
    u8 *p = D_8005ECF5;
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
            D_8005ECF0(D_8007206C, arg0);
        } else if (val2) {

            D_8005ECF0(D_8007206C, arg0);

        } else {
            D_8005ECF0(D_8007206C, arg0);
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
        fn342 = D_8005ECEC->fn34;
        fn342(1);
        val3 = 2;
        p[0] = arg0;
        func_8002729C(val3, 0);
    }
    return old;
}
#endif

#if N2O_FUNCTION == 0x800241B0
// 0x800241B0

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

extern M2C_UNK func_8005AF88;

u8 func_800241B0(void) {
    return M2C_FIELD(&func_8005AF88, u8 *, 0x3D6E);
}
#endif

#if N2O_FUNCTION == 0x800241C0
// 0x800241C0
extern char func_8005AF88[];
extern s32 func_80024320(void *, s32);
void func_8002443C(s32 a, s32 b, s32 c, s32 d);
void func_800244CC(s32 a, s32 b, s32 c, s32 d);
s32 func_800241C0(s32 a) {
    volatile u8 *p = func_8005AF88 - (-0x3D6E);
    char(*val)[];
    volatile s32 *ptr;
    volatile u8 *ptr2;
    volatile s32 *ptr3;
    void (*val2)(void *, s32);
    int val3;
    unsigned short val4;
    int pad;
    volatile u8 *ptr4;
    char *ptr5;
    void (*val5)(void *, s32);
    char(*val6)[];
    int val7;
    char(*val8)[];
    int val9;
    void (*val10)(void *, s32);
    void (**val11)(void *, s32);
    long val12;
    char(*val13)[];
    volatile u8 *ptr6;
    int val14;
    unsigned short val15;
    char(*ptr7)[];
    char *ptr8;
    int val16;
    int val17;
    int val18;
    void (*ptr9)(s32);
    char(*val19)[];
    s32 val20;
    int val21;
    s32 old;
    unsigned long long val22;
    int val23;
    int val24;
    unsigned int val25;
    ptr7 = &func_8005AF88;
    ptr = (s32 *)(p + 0xA);
    val19 = ptr7;
    ptr3 = &(*ptr);
    val6 = (val13 = (val8 = val19));
    val = val6;
    val24 = (val18 = 2);
    val3 = val24;
    val17 = 0x3D68;
    val18 = (val23 = val3);
    val12 = (val12 = val17);
    val18 -= 1;
    val14 = 1;
    ptr2 = p;
    ptr4 = ptr2;
    val9 = 4;
    if (((unsigned int)(*ptr4)) >= ((val21 = val14) + val18)) {
        int val26;
        val10 = val2;
        val26 = val9;

        val15 = val12;
        val11 = (ptr5 = (*(&func_8005AF88)) + val15);

        val5 = *val11;
        val2 = (val10 = val5);
        val12 = val24;
        ptr9 = &func_8007207C;
        ptr6 = (ptr8 = (char *)ptr9);
        val10(ptr6 - (-((unsigned long long)val26)), a);
    }
    {

        val12 = *ptr3;
        val24 = (unsigned short)ptr4;

        /* FAKE: do { } while (0) wrapper kept: removing it changes the compiled code */
        do {

            {
            }

        } while (0);
    }
    val24 = (val16 = val4);
    val25 = a;
    *ptr = val25;
    return old = val12;
    ptr = val16 + 0xA;
}
#endif

#if N2O_FUNCTION == 0x80024220
// 0x80024220
extern u8 D_8005ECF6_arr[] __asm__("D_8005ECF6");
extern void (*D_8005ECF0p)(void *, s32) __asm__("D_8005ECF0");
extern u8 func_8005AF88[];
extern void func_80026E5C(void *, s32, s32);

void func_80024220(s32 a)
{
    u8 *p = D_8005ECF6_arr;
    if (p[0] >= 2U) {
        D_8005ECF0p((void *)((u8 *)func_8007207C + 0x20), a);
    }
    if (a == 0) {
        func_80026E5C(p + 0x6A, -1, 0x14);
    }
    ((void (*)(s32))((s32 *)*(s32 **)((u8 *)func_8005AF88 + 0x3D64))[4])(a != 0 ? 0x3000000 : 0x3000001);
}
#endif

#if N2O_FUNCTION == 0x800242B8
// 0x800242B8
extern char func_8005AF88[];
void func_800242B8(s32 a) {
    if (((Unk169 *)func_8005AF88)->unk3D6E >= 2) {
        (*(void (**)(void *, s32))(func_8005AF88 + 0x3D68))((char *)&func_8007207C + 0x34, a);
    }
    (*(Unk075 **)(func_8005AF88 + 0x3D64))->fn(a);
}
#endif

#if N2O_FUNCTION == 0x80024320
// 0x80024320
/* libmatch: identical to slus-01320-fe/DebugPrintRect (matched), names swapped */
typedef union {
    u8 level;
    s16 bounds[3];
} DebugState;
extern s32 (*D_8005ECF0)();
extern char D_800720C4[];
extern char D_800720E4[];
extern char D_800720D0[];
void func_80024320(char *name, s16 *r) {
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
    ptr2 = &D_8005ECF6;
    ptr4 = &D_8005ECF6;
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
            fmt = D_800720C4;
        } else {
            level2 = 1;
            return;
        }
        break;

    case 2:
        fmt = D_800720E4;
        break;

    default:
        return;
    }

    ptr6 = name;
    ptr5 = r;
    D_8005ECF0(fmt, ptr6);
    val3 = ptr5[1];
    val2 = 0;
    val = 2;
    {
        int x = r[val2];
        int y = val3;
        int w = r[val];
        int h = r[3];
        if (r) {
            D_8005ECF0(D_800720D0, x, y, w, h);
        } else {
            D_8005ECF0(D_800720D0, x, y, w, h);
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8002443C
// 0x8002443C
extern char func_8005AF88[];
extern s32 func_80024320(void *, s32);

void func_8002443C(s32 a, u8 b, u8 c, u8 d) {
    Unk073 *o;
    func_80024320((char *)&func_800720E0 + 8, a);
    o = *(Unk073 **)(func_8005AF88 + 0x3D64);
    o->fn(o->a0C, a, 8, (d << 16) | (c << 8) | b);
}

s32 func_800241C0(s32 a) {
    Unk093 *p = (Unk093 *)(func_8005AF88 + 0x3D6E);
    s32 old;
    if (p->cnt >= 2) {
        (*(void (**)(void *, s32))(func_8005AF88 + 0x3D68))((char *)&func_8007207C + 4, a);
    }
    old = p->last;
    p->last = a;
    return old;
}
#endif

#if N2O_FUNCTION == 0x800244CC
// 0x800244CC
extern char func_8005AF88[];
extern s32 func_80024320(void *, s32);

void func_800244CC(s32 a, u8 b, u8 c, u8 d) {
    Unk073 *o;
    s32 w, t;
    func_80024320((char *)&func_800720E0 + 0x14, a);
    t = d << 16;
    w = 0x80000000 | (c << 8);
    o = *(Unk073 **)(func_8005AF88 + 0x3D64);
    o->fn(o->a0C, a, 8, (t | w) | b);
}
#endif

#if N2O_FUNCTION == 0x80024564
// 0x80024564
extern char func_8005AF88[];
extern s32 func_80024320(void *, void *);

void func_80024564(s32 a, s32 b) {
    Unk074 *o;
    func_80024320((char *)&func_800720E0 + 0x20, (void *)a);
    o = *(Unk074 **)(func_8005AF88 + 0x3D64);
    o->fn(o->a20, (void *)a, 8, b);
}

void func_800245C4(s32 a, s32 b) {
    Unk074 *o;
    func_80024320((char *)&func_800720E0 + 0x2C, (void *)a);
    o = *(Unk074 **)(func_8005AF88 + 0x3D64);
    o->fn(o->a1C, (void *)a, 8, b);
}

s32 func_80024624(Unk072 *m, u16 x, s32 y) {
    s32 *p;
    Unk074 *o;
    func_80024320((char *)&func_800720E0 + 0x38, m);
    if (m->b == 0) return -1;
    if (m->c == 0) return -1;
    p = (s32 *)(func_8005AF88 + 0x3E0C);
    p[1] = (y << 16) | x;
    p[0] = m->a;
    p[2] = *(s32 *)&m->b;
    o = *(Unk074 **)(func_8005AF88 + 0x3D64);
    return o->fn(o->a18, p - 2, 0x14, 0);
}
#endif

#if N2O_FUNCTION == 0x800245C4
// 0x800245C4
extern char func_8005AF88[];
extern s32 func_80024320(void *, void *);

void func_80024564(s32 a, s32 b) {
    Unk074 *o;
    func_80024320((char *)&func_800720E0 + 0x20, (void *)a);
    o = *(Unk074 **)(func_8005AF88 + 0x3D64);
    o->fn(o->a20, (void *)a, 8, b);
}

void func_800245C4(s32 a, s32 b) {
    Unk074 *o;
    func_80024320((char *)&func_800720E0 + 0x2C, (void *)a);
    o = *(Unk074 **)(func_8005AF88 + 0x3D64);
    o->fn(o->a1C, (void *)a, 8, b);
}

s32 func_80024624(Unk072 *m, u16 x, s32 y) {
    s32 *p;
    Unk074 *o;
    func_80024320((char *)&func_800720E0 + 0x38, m);
    if (m->b == 0) return -1;
    if (m->c == 0) return -1;
    p = (s32 *)(func_8005AF88 + 0x3E0C);
    p[1] = (y << 16) | x;
    p[0] = m->a;
    p[2] = *(s32 *)&m->b;
    o = *(Unk074 **)(func_8005AF88 + 0x3D64);
    return o->fn(o->a18, p - 2, 0x14, 0);
}
#endif

#if N2O_FUNCTION == 0x80024624
// 0x80024624
extern void func_80024320(void *, void *);
extern Unk076 *D_8005ECEC;
s32 func_80024624(Unk072 *m, s32 x, s32 y) {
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
    func_80024320(((char *)(&func_800720E0)) + 0x38, m);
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
        D_8005ED94[aux15] = y << 16;
        D_8005ED94[aux15] = D_8005ED94[aux15] | (0xFFFF & x);
        D_8005ED94[0] = (aux8 = (y = (0, aux2)));

        aux7 = *(&(*((s32 *)(&m->b))));
        D_8005ED94[aux12] = aux7;

        aux6 = (char *)D_8005ED94;
        aux3 = aux2;
        if (!aux3) {
            goto dummy_label_416929;
        } else {
            goto dummy_label_416929;
        }
    dummy_label_416929:;
        return D_8005ECEC->fn(D_8005ECEC->a18, aux6 + -8, 0x14, 0);
    }

    /* FAKE: empty do{}while(0) kept: removing it changes the compiled code */
    do {
    } while (0);
    if (aux15) {
    }

    return aux9;
}
#endif

#if N2O_FUNCTION == 0x800246DC
// 0x800246DC
extern u8 D_8005ECF6;
extern int (*D_8005ECF0)();
extern u32 D_8005EDA0[], D_8005EDB4[];
extern char D_80072124[];

u32 *func_800246DC(u32 *a, s32 b) {
    u32 low, high;
    if (D_8005ECF6 >= 2) D_8005ECF0(D_80072124, a, b);
    if (--b) {
        low = 0xFFFFFF;
        high = 0xFF000000;
        do {
            u32 *next = a + 1;
            --b;
            ((u8 *)a)[3] = 0;
            *a = (*a & high) | ((u32)next & low);
            a = next;
        } while (b);
    }
    D_8005EDB4[0] = ((u32)D_8005EDA0 & 0xFFFFFF) | 0x04000000;
    *a = (u32)D_8005EDB4 & 0xFFFFFF;
    return a;
}
#endif

#if N2O_FUNCTION == 0x800247A4
// 0x800247A4
extern u8 D_8005ECF6;
extern u32 D_8005EDB4[];
extern u32 D_8005EDA0[];
extern u8 D_8007213C[];
extern void (**D_8005ECEC)();
extern int (*D_8005ECF0)();
u32 *clear_ordering_table_reverse_ovl_new(u32 *a, s32 b)
{
  if (D_8005ECF6 >= 2) D_8005ECF0(D_8007213C, a, b);
  if (D_8005ECF6) {
    D_8005ECEC[11](a, b);
    D_8005EDB4[0] = ((u32)D_8005EDA0 & 0xFFFFFF) | 0x04000000;
    *a = (u32)D_8005EDB4 & 0xFFFFFF;
    return a;
  } else {
    D_8005ECEC[11](a, b);
    D_8005EDB4[0] = ((u32)D_8005EDA0 & 0xFFFFFF) | 0x04000000;
    *a = (u32)D_8005EDB4 & 0xFFFFFF;
    return a;
  }
}
#endif

#if N2O_FUNCTION == 0x80024850
// 0x80024850

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 func_8005AF88;

void func_80024850(void *arg0) {
    u8 tmp1;

    tmp1 = M2C_FIELD(arg0, u8 *, 3);
    M2C_FIELD(M2C_FIELD(&func_8005AF88, void **, 0x3D64), s32(**)(s32), 0x3C)(0);
    M2C_FIELD(M2C_FIELD(&func_8005AF88, void **, 0x3D64), s32(**)(void *, u8), 0x14)(arg0 + 4, tmp1);
}
#endif

#if N2O_FUNCTION == 0x800248AC
// 0x800248AC
typedef struct {
    s32 pad0[2];
    void (*unk8)(s32, s32, s32, s32);
    s32 padC[2];
    void (*unk14)(void *, u8);
    s32 unk18;
    s32 pad1C[4];
    void (*unk2C)(void *, void *);
    s32 pad30[3];
    void (*unk3C)(s32);
} Unk027;

typedef struct {
    u32 unk0;
    u8 unk3;
} Unk056;

extern Unk027 *D_8005ECEC;
extern void (*D_8005ECF0)();
extern u8 D_8005ECF6;
extern s32 D_8005EDB4;
extern u8 D_8005EDA0;
extern u8 D_80072124;
extern u8 D_8007213C;
extern u8 D_80072154;

void func_800248AC(s32 arg0) {
    if (D_8005ECF6 >= 2U) {
        D_8005ECF0(&D_80072154, arg0);
    }
    D_8005ECEC->unk8(D_8005ECEC->unk18, arg0, 0, 0);
}

void func_80024850(Unk056 *arg0) {
    u8 temp_s1 = arg0->unk3;

    D_8005ECEC->unk3C(0);
    D_8005ECEC->unk14((void *)((s8 *)arg0 + 4), temp_s1);
}

void clear_ordering_table_reverse_ovl_new(Unk056 *arg0, s32 arg1) {
    if (D_8005ECF6 >= 2U) {
        D_8005ECF0(&D_8007213C, arg0, arg1);
    }
    D_8005ECEC->unk2C(arg0, arg1);
    D_8005EDB4 = ((u32)&D_8005EDA0 & 0xFFFFFF) | 0x04000000;
    arg0->unk0 = (u32)&D_8005EDB4 & 0xFFFFFF;
}
#endif

#if N2O_FUNCTION == 0x800249DC
// 0x800249DC
extern u8 func_8005AF88[];
extern u8 func_80072168[];
s32 func_80025314(void *, void *);
s32 func_80028DDC(void *, void *, s32);

void func_800249DC(u32 arg0, u32 *arg1) {
    u8 *p = &((Unk169 *)func_8005AF88)->unk3D6E;
    void *s0;
    if (*p >= 2) {
        (*(void (**)(void *, u32, u32 *))&((Unk169 *)func_8005AF88)->putDrawEnvFn)(&func_80072168[0x18], arg0, arg1);
    }
    s0 = arg1 + 7;
    func_80025314(s0, arg1);
    arg1[7] = (arg1[7] & 0xFF000000) | (arg0 & 0xFFFFFF);
    {
        Unk078 *q = *(Unk078 **)&func_8005AF88[0x3D64];
        q->fn(q->arg, s0, 0x40, 0);
    }
    func_80028DDC(p + 0xE, arg1, 0x5C);
}
#endif

#if N2O_FUNCTION == 0x80024AB4
// 0x80024AB4
extern char func_8005AF88[];
extern void func_80028DDC();

s32 func_80024AB4(s32 a) {
    func_80028DDC(a, func_8005AF88 + 0x3D7C, 0x5C);
    return a;
}
#endif

#if N2O_FUNCTION == 0x80024F1C
// 0x80024F1C
extern s32 func_8005AF88;
extern void func_80028DDC();
s32 func_80024F1C(s32 a) { func_80028DDC(a, (char *)&func_8005AF88 + 0x3DD8, 0x14); return a; }
#endif

#if N2O_FUNCTION == 0x80024F50
// 0x80024F50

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

extern M2C_UNK func_8005AF88;

u32 func_80024F50(void) {
    return M2C_FIELD(M2C_FIELD(&func_8005AF88, void **, 0x3D64), u32 (**)(), 0x38)() >> 0x1F;
}
#endif

#if N2O_FUNCTION == 0x80024F80
// 0x80024F80

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_800256F0(s32); /* extern */

void func_80024F80(Unk115 *arg0, s32 arg1) {
    arg0->unk3 = 2;
    arg0->unk4 = func_800256F0(arg1);
    arg0->unk8 = 0;
}
#endif

#if N2O_FUNCTION == 0x80024FB8
// 0x80024FB8
s32 func_800255A4(s16, s16);
s32 func_8002563C(s16, s16);

void func_80024FB8(Unk116 *dst, Unk117 *src) {
    dst->unk3 = 2;
    dst->unk4 = func_800255A4(*(s16 *)src, src->unk2);
    dst->unk8 = func_8002563C((s16)(((u16) * (u16 *)src + src->unk4) - 1), (s16)(((u16)src->unk2 + src->unk6) - 1));
}
#endif

#if N2O_FUNCTION == 0x80025038
// 0x80025038
s32 func_800256D4(s16, s16); /* extern */

void func_80025038(Unk118 *obj, s16 *coords) {
    obj->unk3 = 2;
    obj->unk4 = func_800256D4(coords[0], coords[1]);
    obj->unk8 = 0;
}
#endif

#if N2O_FUNCTION == 0x80025078
// 0x80025078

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

void func_80025078(Unk119 *arg0, s32 arg1, s32 arg2) {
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

#if N2O_FUNCTION == 0x800250A0
// 0x800250A0
void func_800250A0(Unk120 *arg0, s32 arg1) {
    arg0->unk3 = 2;
    if (arg1 != 0) {
        arg0->unk4 = 0xE6000001;
    } else {
        arg0->unk4 = 0xE6000000;
    }
    arg0->unk8 = 0;
}
#endif

#if N2O_FUNCTION == 0x800250C8
// 0x800250C8

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80025584(s32, s32, s32); /* extern */
s32 func_800256F0(s32);           /* extern */

void func_800250C8(Unk121 *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    arg0->unk3 = 2;
    arg0->unk4 = func_80025584(arg1, arg2, arg3 & 0xFFFF);
    arg0->unk8 = func_800256F0(arg4);
}
#endif

#if N2O_FUNCTION == 0x8002511C
// 0x8002511C
/* cc-variant: cc281 */
typedef struct { u16 x,y,w,h; } Unk230;
extern s16 func_8005ECF8,func_8005ECFA;
s32 func_80025584(u8,u8,u16);
s32 func_800255A4(s16,s16),func_8002563C(s16,s16),func_800256D4(s16,s16),func_800256F0(void*);
void func_8002511C(u8 *arg0,u8 *arg1){
u8 *s=arg1,*p=arg0;
s32 n;Unk230 r;
*(s32*)(p+4)=func_800255A4(*(s16*)(s+0),*(s16*)(s+2));
*(s32*)(p+8)=func_8002563C(((Unk122 *)s)->unk4+*(u16*)(s+0)-1,((Unk122 *)s)->unk2+((Unk122 *)s)->unk6-1);
*(s32*)(p+12)=func_800256D4(((Unk122 *)s)->unk8,((Unk122 *)s)->unkA);
*(s32*)(p+16)=func_80025584(((Unk122 *)s)->unk17,((Unk122 *)s)->unk16,((Unk122 *)s)->unk14);
*(s32*)(p+20)=func_800256F0(s+12);
*(s32*)(p+24)=0xE6000000;
n=7;
if(s[24]){
r.x=*(u16*)(s+0);r.y=((Unk122 *)s)->unk2;r.w=((Unk122 *)s)->unk4;r.h=((Unk122 *)s)->unk6;
r.w=(s16)r.w<0?0:(func_8005ECF8-1<(s16)r.w?func_8005ECF8-1:r.w);
r.h=(s16)r.h<0?0:(func_8005ECFA-1<(s16)r.h?func_8005ECFA-1:r.h);
r.x-=*(u16*)(s+8);r.y-=*(u16*)(s+10);
*(s32*)(p+n*4)=(s[27]<<16)|0x60000000|(s[26]<<8)|s[25];n++;
*(s32*)(p+n*4)=*(s32*)&r;n++;
*(s32*)(p+n*4)=*((s32*)&r+1);n++;
}
p[3]=n-1;
}
#endif

#if N2O_FUNCTION == 0x80025314
// 0x80025314
/* libmatch: identical to slus-01320/func_801E1898 (matched), names swapped */
/* libmatch: identical to slus-00637/func_80073F44 (matched), names swapped */
/* cc-variant: cc281 */
s32 func_80025584(u8,u8,u16);
s32 func_800255A4(s16,s16);
s32 func_8002563C(s16,s16);
s32 func_800256D4(s16,s16);
s32 func_800256F0(void *);
extern s16 D_8005ECF8,D_8005ECFA;
void func_80025314(u8 *out,u8 *input) {
struct {s16 x,y,w,h;} rect; s32 n; u8 *p,*r;
r=input;p=out;
*(s32*)(p+4)=func_800255A4(*(s16*)r,*(s16*)(r+2));
*(s32*)(p+8)=func_8002563C(*(u16*)(r+4)+*(u16*)r-1,*(u16*)(r+2)+*(u16*)(r+6)-1);
*(s32*)(p+12)=func_800256D4(*(s16*)(r+8),*(s16*)(r+10));
*(s32*)(p+16)=func_80025584(r[23],r[22],*(u16*)(r+20));
*(s32*)(p+20)=func_800256F0(r+12);
*(u32*)(p+24)=0xE6000000;
n=7;
if(r[24]){
rect.x=*(u16*)r;rect.y=*(u16*)(r+2);rect.w=*(u16*)(r+4);rect.h=*(u16*)(r+6);
rect.w=rect.w<0?0:rect.w>D_8005ECF8-1?*(u16*)&D_8005ECF8-1:(u16)rect.w;
rect.h=rect.h<0?0:rect.h>D_8005ECFA-1?*(u16*)&D_8005ECFA-1:(u16)rect.h;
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

#if N2O_FUNCTION == 0x80025584
// 0x80025584
u32 func_80025584(s32 dfe, s32 dtd, s32 tpage)
{
    return 0xE1000000 | (dtd ? 0x200 : 0) | (dfe ? 0x400 : 0) | (tpage & 0x9FF);
}
#endif

#if N2O_FUNCTION == 0x800255A4
// 0x800255A4
extern s16 D_8005ECF8, D_8005ECFA;
extern u16 width_u __asm__("D_8005ECF8");
extern u16 height_u __asm__("D_8005ECFA");
u32 func_800255A4(s32 x,s32 y) {
 register s32 a __asm__("$2");
 register s32 b __asm__("$6");
 register s32 test __asm__("$2");
 test=x<<16; b=test>>16;
 a=0;
 if (b >= 0) {
 test=b > D_8005ECF8-1;
 b=width_u;
 if (test) a=b-1;
 else a=x;
 }
 x=a;
 test=y<<16; b=test>>16;
 if (b >= 0) {
 test=b > D_8005ECFA-1;
 b=height_u;
 if(test) y=b-1;
 } else y=0;
 { register u32 c __asm__("$3"); c=y&1023; c=c<<10; a=x&1023; x=0xE3000000; a=a|x; return c|a; }
}
#endif

#if N2O_FUNCTION == 0x8002563C
// 0x8002563C
/* libmatch: identical to slus-01320/gpu_encode_draw_area_bottom_right (matched), names swapped */
/* libmatch: identical to slus-00637/gpu_encode_draw_area_top_left (matched), names swapped */
extern s16 D_8005ECF8, D_8005ECFA;
extern u16 width_u __asm__("D_8005ECF8");
extern u16 height_u __asm__("D_8005ECFA");
u32 func_8002563C(s32 x,s32 y) {
 register s32 a __asm__("$2");
 register s32 b __asm__("$6");
 register s32 test __asm__("$2");
 test=x<<16; b=test>>16;
 a=0;
 if (b >= 0) {
 test=b > D_8005ECF8-1;
 b=width_u;
 if (test) a=b-1;
 else a=x;
 }
 x=a;
 test=y<<16; b=test>>16;
 if (b >= 0) {
 test=b > D_8005ECFA-1;
 b=height_u;
 if(test) y=b-1;
 } else y=0;
 { register u32 c __asm__("$3"); c=y&1023; c=c<<10; a=x&1023; x=0xE4000000; a=a|x; return c|a; }
}
#endif

#if N2O_FUNCTION == 0x800256D4
// 0x800256D4
s32 func_800256D4(s32 arg0, s32 arg1) {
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

#if N2O_FUNCTION == 0x800256F0
// 0x800256F0

u32 func_800256F0(Unk084 *arg0) {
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

#if N2O_FUNCTION == 0x80025770
// 0x80025770
extern s32 D_8005EDCC;

s32 func_80025770(void) {
    return *(s32 *)D_8005EDCC;
}
#endif

#if N2O_FUNCTION == 0x80025788
// 0x80025788
extern char func_8005AF88[];
extern void func_80026804(void);
extern s32 func_80026838(void);

s32 func_80025788(s32 *arg0, s32 arg1) {
    *((Unk169 *)func_8005AF88)->unk3E60 |= 0x08000000;
    *((Unk169 *)func_8005AF88)->dmaChannelControl = 0;
    *((Unk169 *)func_8005AF88)->unk3E54 = arg0 + (arg1 - 1);
    *((Unk169 *)func_8005AF88)->unk3E58 = arg1;
    *((Unk169 *)func_8005AF88)->dmaChannelControl = 0x11000002;
    func_80026804();
    while (*((Unk169 *)func_8005AF88)->dmaChannelControl & 0x01000000) {
        if (func_80026838() != 0) {
            return -1;
        }
    }
    return arg1;
}
#endif

#if N2O_FUNCTION == 0x80025F54
// 0x80025F54
extern u32* D_8005EDCC;
extern u8 func_800728E8[];

void func_80025F54(u32 a) {
    *D_8005EDCC = a;
    func_800728E8[0x88 + (a >> 24)] = a;
}
#endif

#if N2O_FUNCTION == 0x80025F78
// 0x80025F78
u8 func_80025F78(s32 arg0) {
    return *(u8*)((s32)&func_8007289C + 0xD4 + arg0);
}
#endif

#if N2O_FUNCTION == 0x80025F8C
// 0x80025F8C
extern vu32 *D_8005EDC8;
extern vu32 *D_8005EDCC;

s32 gpu_send_list(u32 *a, s32 n) {
    s32 i = n - 1;
    *D_8005EDCC = 0x04000000;
    if (n != 0) {
        do {
            u32 v = *a++;
            i--;
            *D_8005EDC8 = v;
        } while (i != -1);
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80025FCC
// 0x80025FCC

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

extern M2C_UNK func_8005AF88;

void func_80025FCC(s32 arg0) {
    *M2C_FIELD(&func_8005AF88, s32 **, 0x3E44) = 0x04000002;
    *M2C_FIELD(&func_8005AF88, s32 **, 0x3E48) = arg0;
    *M2C_FIELD(&func_8005AF88, s32 **, 0x3E4C) = 0;
    *M2C_FIELD(&func_8005AF88, s32 **, 0x3E50) = 0x01000401;
}
#endif

#if N2O_FUNCTION == 0x80026014
// 0x80026014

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

extern M2C_UNK func_8005AF88;

s32 func_80026014(s32 arg0) {
    *M2C_FIELD(&func_8005AF88, s32 **, 0x3E44) = arg0 | 0x10000000;
    return *M2C_FIELD(&func_8005AF88, s32 **, 0x3E40) & 0xFFFFFF;
}
#endif

#if N2O_FUNCTION == 0x80026044
// 0x80026044
extern s32 func_80026068();
s32 func_80026044(s32 a, s32 b, s32 c) { return func_80026068(a, b, 0, c); }
#endif

#if N2O_FUNCTION == 0x80026068
// 0x80026068
extern u8 D_80074F28[];
extern u8 D_80074F2C[];
extern u8 D_80074F30[];
extern s32 D_80074F34[];
extern Unk080 D_8005ECF4;
extern vs32 D_8005EDEC;
extern vs32 D_8005EDF0;
extern vs32 D_8005EDF4;
extern vu32 *D_8005EDD8;
extern s32 *D_8005EDCC;
void func_80026804(void);
s32 func_80026838(void);
void func_80026318(void);
void func_8002729C(s32, void (*)(void));
s32 func_80026068(void (*fn)(s32 *, s32), s32 *buf, s32 len, s32 arg) {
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
    func_80026804();
    while (((D_8005EDEC + 1) & 0x3F) == D_8005EDF0) {
        if (func_80026838()) {
            return -1;
        }
        func_80026318();
    }

    if (!D_80074F2C) {
        s = interrupt_set_mask(0);
        q = &D_8005ECF4;
    } else {
        s = interrupt_set_mask(0);
        q = &D_8005ECF4;
    }
    D_8005EDF4 = s;
    enabled = q->b;
    q->c = 1;
    if (!enabled || (D_8005EDEC == D_8005EDF0 && !(*D_8005EDD8 & 0x1000000) && !q->d)) {
        while (!(val2 = (val = *(ptr5 = &(*((vu32 *)D_8005EDCC)))) & 0x4000000)) {
        }

        val3 = arg;
        fn(buf, val3);
        interrupt_set_mask(D_8005EDF4);
        return 0;
    }
    func_8002729C(2, func_80026318);
    if (len) {
        for (i = 0; (len / 4) > i; i++) {
            u8 *base = (3 * (32 * D_8005EDEC)) + (ptr = (u8 *)D_80074F34);
            s32 off = i * 4;
            s32 value = buf[i];
            ptr4 = (volatile s32 *)(0 ^ (off + ((int)base)));
            *ptr4 = buf[i];
        }
        ptr2 = D_80074F2C + (D_8005EDEC * 96);
        ptr3 = D_80074F34 + (24 * D_8005EDEC);
        *((s32 **)ptr2) = ptr3;
    } else {
        *((s32 **)(D_80074F2C + D_8005EDEC * 96)) = buf;
    }
    buf = (ptr5 = &D_8005EDEC);
    *((s32 *)(D_80074F30 - (-((*buf) * 96)))) = arg;
    *((void (**)(s32 *, s32))(D_80074F28 + D_8005EDEC * 96)) = fn;
    val3 = D_8005EDF4;
    D_8005EDEC = (val4 = 1 + (*buf)) & 0x3F;
    interrupt_set_mask(val3);
    func_80026318();
    return 63 & (D_8005EDEC - D_8005EDF0);
}
#endif

#if N2O_FUNCTION == 0x80026318
// 0x80026318
extern volatile Unk079 D_80074F28[];
extern vu32 *D_8005EDCC, *D_8005EDD8;
extern vs32 D_8005EDEC, D_8005EDF0;
extern void (*volatile D_8005ED00)(void);
extern vs32 D_8005ECFC;
extern s32 D_8005EDF8;
extern void func_8002729C(s32, s32);

s32 func_80026318(void) {
    u32 mask, busy;
    vs32 *c, *p;
    void (*f)(void);
    if (*D_8005EDD8 & 0x1000000) return 1;
    D_8005EDF8 = interrupt_set_mask(0);
    if (D_8005EDEC != D_8005EDF0 && !(*D_8005EDD8 & 0x1000000)) {
        mask = 0x4000000;
        busy = 0x1000000;
        do {
            if (((D_8005EDF0 + 1) & 63) == D_8005EDEC && D_8005ED00 == 0) func_8002729C(2, 0);
            {
                vu32 *q = D_8005EDCC;
                if (!(*q & mask)) {
                    u32 m = 0x4000000;
                    do {} while (!(*q & m));
                }
            }
            D_80074F28[D_8005EDF0].func(D_80074F28[D_8005EDF0].param, D_80074F28[D_8005EDF0].size);
            D_8005EDF0 = (D_8005EDF0 + 1) & 63;
        } while (D_8005EDEC != D_8005EDF0 && !(*D_8005EDD8 & busy));
    }
    interrupt_set_mask(D_8005EDF8);
    if (D_8005EDEC == D_8005EDF0 && !(*D_8005EDD8 & 0x1000000)) {
        c = &D_8005ECFC;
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
    return (D_8005EDEC - D_8005EDF0) & 63;
}
#endif

#if N2O_FUNCTION == 0x80026578
// 0x80026578
/* libmatch: identical to slus-01320/func_801E2AFC (matched), names swapped */
/* cc-variant: cc281 */
s32 func_8002697C(s32);
s32 func_80026E5C(void *, s32, s32);
s32 interrupt_set_mask(s32);
extern volatile s32 *D_8005EDCC, *D_8005EDD8, *D_8005EDE8;
extern s32 D_8005EDEC, D_8005EDFC;
extern volatile s32 D_8005EDF0;
extern s32 D_80072970, D_80074F28;
s32 func_80026578(s32 arg0) {
s32 old = interrupt_set_mask(0);
D_8005EDF0=0;
D_8005EDEC=D_8005EDF0;
D_8005EDFC=old;
switch(arg0 & 7) {
case 0: case 5:
*D_8005EDD8=0x401;
*D_8005EDE8 |= 0x800;
*D_8005EDCC=0;
func_80026E5C(&D_80072970,0,0x100);
func_80026E5C(&D_80074F28,0,0x1800);
break;
case 1: case 3:
*D_8005EDD8=0x401;
*D_8005EDE8 |= 0x800;
*D_8005EDCC=0x02000000;
*D_8005EDCC=0x01000000;
break;
}
interrupt_set_mask(D_8005EDFC);
if (!(arg0 & 7)) return func_8002697C(arg0);
return 0;
}
#endif

#if N2O_FUNCTION == 0x800266C8
// 0x800266C8
extern s32 D_8005EDEC;
extern s32 D_8005EDF0;
extern vu32 *D_8005EDD8;
extern vu32 *D_8005EDCC;
extern void func_80026318(void);
extern void func_80026804(void);
extern s32 func_80026838(void);

s32 func_800266C8(s32 arg0) {
    s32 n;

    if (arg0 == 0) {
        func_80026804();
        while (D_8005EDEC != D_8005EDF0) {
            func_80026318();
            if (func_80026838() != 0) {
                return -1;
            }
        }
        while ((*D_8005EDD8 & 0x1000000) || !(*D_8005EDCC & 0x4000000)) {
            if (func_80026838() != 0) {
                return -1;
            }
        }
        return 0;
    }
    n = (D_8005EDEC - D_8005EDF0) & 0x3F;
    if (n != 0) {
        func_80026318();
    }
    if ((*D_8005EDD8 & 0x1000000) || !(*D_8005EDCC & 0x4000000)) {
        if (n == 0) {
            return 1;
        }
    }
    return n;
}
#endif

#if N2O_FUNCTION == 0x80026804
// 0x80026804
s32 vsync_overlay_new(s32 arg);
extern s32 D_8005EE00;
extern s32 D_8005EE04;

void func_80026804(void) {
    D_8005EE00 = vsync_overlay_new(-1) + 0xF0;
    D_8005EE04 = 0;
}
#endif

#if N2O_FUNCTION == 0x80026838
// 0x80026838
extern s32 D_8005EE00;
extern vs32 D_8005EDEC, D_8005EDF0;
extern s32 D_8005EDFC;
extern vs32 *D_8005EDCC, *D_8005EDD0, *D_8005EDD8, *D_8005EDE8;
extern s32 D_8005EE04[];
s32 func_80026838(void) {
 s32 t; vs32 *p; s32 old; s32 count;
 if(D_8005EE00 < vsync_overlay_new(-1) || (count=D_8005EE04[0], old=count, D_8005EE04[0]=++count, old > 0xF0000)) {
 p=D_8005EDCC; *p;
 ((s32 (*)())func_80022100)((char*)D_80072168+0x4C,(D_8005EDEC-D_8005EDF0)&0x3F,*p,*D_8005EDD8,*D_8005EDD0);
 t=interrupt_set_mask(0); D_8005EDF0=0; D_8005EDFC=t; D_8005EDEC=D_8005EDF0;
 *D_8005EDD8=0x401; *D_8005EDE8|=0x800; *D_8005EDCC=0x02000000; *D_8005EDCC=0x01000000;
 interrupt_set_mask(D_8005EDFC); return -1;
 } return 0;
}
#endif

#if N2O_FUNCTION == 0x80026A1C
// 0x80026A1C
extern vu32 *D_8005EDD8;
extern vu32 *D_8005EDCC;
extern s32 D_8005EE00;
extern s32 D_8005EE04;
extern s32 *D_8005ECEC;
extern void func_80026E34(void);
extern s32 func_80026838();
extern void func_80024320(void *, s32);
extern void func_8002729C(s32, void *);

s32 func_80026A1C(s32 a0, s32 a1) {
    func_80024320((char *)D_80072168 + 0x80, a0);
    D_8005EE00 = vsync_overlay_new(-1) + 0xF0;
    D_8005EE04 = 0;
    while (*D_8005EDD8 & 0x1000000 || !(*D_8005EDCC & 0x4000000)) {
        if (func_80026838() != 0) {
            return -1;
        }
    }
    func_8002729C(2, func_80026E34);
    ((void (*)(s32, s32))((s32 *)D_8005ECEC)[8])(a0, a1);
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80026B08
// 0x80026B08
extern volatile u32 *D_8005EDD8;
extern volatile u32 *D_8005EDCC;
extern s32 D_8005EE00;
extern s32 D_8005EE04;
extern s32 *D_8005ECEC;
extern void func_80026E34(void);
s32 func_80024320();
s32 func_80026838();
s32 func_8002729C();

s32 func_80026B08(s32 a, s32 b) {
    func_80024320(&func_800720E0 + 0xB, a);
    D_8005EE00 = vsync_overlay_new(-1) + 0xF0;
    D_8005EE04 = 0;
    while ((*D_8005EDD8 & 0x1000000) || !(*D_8005EDCC & 0x4000000)) {
        if (func_80026838() != 0) {
            return -1;
        }
    }
    func_8002729C(2, func_80026E34);
    ((void (*)(s32, s32))((s32 *)D_8005ECEC)[7])(a, b);
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80026BF4
// 0x80026BF4
extern void func_80024320(void *, void *);
extern s32 func_80026838(void);
extern void func_80026E34(void);
extern void func_8002729C(s32, void *);
extern Unk188 *D_8005ECEC;
extern vu32 *D_8005EDCC,*D_8005EDD8;
extern s32 D_8005EE00,D_8005EE04;
struct Unk213 {s32 a,b,c;};
register struct Unk213 *packet_base __asm__("$4");
s32 func_80026BF4(Unk059 *arg,s32 a1,s32 a2) {
func_80024320((char *)&func_800720E0+0x38,arg);
D_8005EE00=vsync_overlay_new(-1)+0xF0;D_8005EE04=0;
while ((*D_8005EDD8 & 0x1000000)||!(*D_8005EDCC & 0x4000000)) {if(func_80026838())return -1;}
func_8002729C(2,func_80026E34);
if(arg->b==0)return -1;
if(arg->c!=0) {
Unk188 *table=D_8005ECEC;
s32 packed=(a2<<16)|(a1&0xffff);
s32 first=arg->a;
packet_base=(struct Unk213 *)D_8005ED94;
packet_base->b=packed;packet_base->a=first;packet_base->c=*(s32 *)&arg->b;
table->fn((char*)packet_base-8);
return 0;
}
return -1;
}
#endif

#if N2O_FUNCTION == 0x80026D38
// 0x80026D38
extern u8 func_8005AF88[];
extern u8 func_80072140[];
s32 func_80026838(void);
s32 func_8002729C(s32, void*);
extern u8 func_80026E34[];
extern void (*D_8005ECF0)(void*,s32);
extern vu32 *D_8005EDD8, *D_8005EDCC;
extern s32 D_8005EE00,D_8005EE04;
s32 func_80026D38(s32 arg0) {
if(D_8005ECF6>=2) D_8005ECF0(func_80072140+0x14,arg0);
D_8005EE00=vsync_overlay_new(-1)+0xF0;
D_8005EE04=0;
while((*D_8005EDD8&0x1000000)||!(*D_8005EDCC&0x4000000)){
if(func_80026838()!=0)return -1;
}
func_8002729C(2,func_80026E34);
(*(void (**)(s32))(*(u8**)&func_8005AF88[0x3D64]+0x18))(arg0);
return 0;
}
#endif

#if N2O_FUNCTION == 0x80026E34
// 0x80026E34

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

M2C_UNK func_8002729C(M2C_UNK, M2C_UNK *);          /* extern */
extern M2C_UNK func_80026318;

void func_80026E34(void) {
    func_8002729C(2, &func_80026318);
}
#endif

#if N2O_FUNCTION == 0x80026E5C
// 0x80026E5C

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void func_80026E5C(s8 *arg0, s8 arg1, s32 arg2) {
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

#if N2O_FUNCTION == 0x8002700C
// 0x8002700C
s32 func_80027184(s32, s32);
s32 vsync_overlay_new(s32 mode) {
    vs32 v;
    u32 stat;
    u32 diff;
    register s32 a0 __asm__("$2");
    s32 a1;
    stat = *D_8005EE2C;
    do {
        v = *D_8005EE30;
    } while (v != *D_8005EE30);
    diff = (v - D_8005EE34) & 0xFFFF;
    if (mode < 0) {
        return D_8005FF64;
    }
    if ((u32)mode != 1) {
        if (mode > 0) {
            a0 = D_8005EE38;
            a0--;
            a0 += mode;
        } else {
            a0 = D_8005EE38;
        }
        a1 = 0;
        if (mode > 0) {
            a1 = mode - 1;
        }
        func_80027184(a0, a1);
        stat = *D_8005EE2C;
        func_80027184(D_8005FF64 + 1, 1);
        if (stat & 0x400000) {
            if ((s32)(stat ^ *D_8005EE2C) >= 0) {
                do {
                } while (!((stat ^ *D_8005EE2C) & 0x80000000));
            }
        }
        D_8005EE38 = D_8005FF64;
        do {
            D_8005EE34 = *D_8005EE30;
        } while (D_8005EE34 != *D_8005EE30);
    }
    return diff;
}
#endif

#if N2O_FUNCTION == 0x80027184
// 0x80027184
extern s32 D_8005FF64;
extern char D_800721F8[];
void func_80022118(void *);
void func_8002721C(s32);
void func_8002722C(s32, s32);
#define G (*(volatile s32 *)&D_8005FF64)

void func_80027184(s32 a, s32 b) {
    volatile s32 n = b << 15;
    while (G < a) {
        if (--n == -1) {
            func_80022118(D_800721F8);
            func_8002721C(0);
            func_8002722C(3, 0);
            return;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8002721C
// 0x8002721C
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
s32 func_8002721C(void) { bios_entry=(void *)0xB0; bios_selector=0x5B; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8002722C
// 0x8002722C
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
s32 func_8002722C(void) { bios_entry=(void *)0xC0; bios_selector=0xA; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8002723C
// 0x8002723C
typedef void (**Unk256)(void);
void func_8002723C(void) {
    (*(Unk256 *)((char *)&D_8005FA04 + 0x520))[3]();
}
void func_80027268(void) {
    (*(Unk256 *)((char *)&D_8005FA04 + 0x520))[2]();
}
#endif

#if N2O_FUNCTION == 0x8002726C
// 0x8002726C
void stray_80027268_nop(void) {
    void (**ptr)(void);
    ptr = (void (**)())(*(int**)((char*)&D_8005FA04 + 0x520) + 2);
    (*ptr)();
}
#endif

#if N2O_FUNCTION == 0x8002729C
// 0x8002729C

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

extern M2C_UNK D_8005FA04;

void func_8002729C(void) {
    M2C_FIELD(M2C_FIELD(&D_8005FA04, void **, 0x520), M2C_UNK (**)(), 4)();
}
#endif

#if N2O_FUNCTION == 0x800272CC
// 0x800272CC
void func_800272CC(s32 a) {
    void **p = *(void ***)((char *)&D_8005FA04 + 0x520);
    ((void (*)(s32, s32))p[5])(4, a);
}
void func_800272FC(void) {
    void **p = *(void ***)((char *)&D_8005FA04 + 0x520);
    ((void (*)(void))p[5])();
}
#endif

#if N2O_FUNCTION == 0x80027300
// 0x80027300
void func_80027300(void) {
    void **p = *(void ***)((char *)&D_8005FA04 + 0x520);
    ((void (*)(void))p[5])();
}
#endif

#if N2O_FUNCTION == 0x80027330
// 0x80027330
void func_80027330(void)
{
    (*(void (**)(void))(*(s8 **)((s8 *)&D_8005FA04 + 0x520) + 0x10))();
}
#endif

#if N2O_FUNCTION == 0x80027360
// 0x80027360


void func_80027360(void)
{
    (*(void (**)(void))(*(s8 **)((s8 *)&D_8005FA04 + 0x520) + 0x18))();
}
#endif

#if N2O_FUNCTION == 0x80027390
// 0x80027390
extern char func_8005AF88[];
extern u16 *D_8005FF2C;
u16 func_80027390(void) { return ((Unk169 *)func_8005AF88)->unk3F16; }
u16 func_800273A0(void) { return *D_8005FF2C; }
#endif

#if N2O_FUNCTION == 0x800273A0
// 0x800273A0
extern char func_8005AF88[];
extern u16 *D_8005FF2C;
u16 func_80027390(void) { return ((Unk169 *)func_8005AF88)->unk3F16; }
u16 func_800273A0(void) { return *D_8005FF2C; }
#endif

#if N2O_FUNCTION == 0x800273B8
// 0x800273B8
s32 interrupt_set_mask(s32 x) {
    u16 *mask = *(u16 **)((u8 *)&D_8005FA04 + 0x528);
    u16 old = *mask;
    *mask = x;
    return old;
}
#endif

#if N2O_FUNCTION == 0x800273D0
// 0x800273D0
extern u16 D_8005EE9C[];
extern u8 D_8005EED8[];
extern u16 *D_8005FF28;
#define D_8005FF2C (*(vu16 **)0x8005FF2C)
s32 func_80027A6C(void);
extern s32 *D_8005FF30;
extern s32 *D_8005FF24;
void func_800235AC_syscall(void);
void func_800274A8(void);
void func_800278D8(u16 *, s32);
s32 func_80028E8C(u8 *);
void func_80027904(s32 *);
void func_8002793C(u8 *);
s32 func_8002794C(void);

u8 *func_800273D0(void) {
    u16 *a;
    vu16 *b;
    if (D_8005EE9C[0] != 0) {
        return 0;
    }
    a = D_8005FF28;
    b = D_8005FF2C;
    *b = 0;
    *a = *b;
    *D_8005FF30 = 0x33333333;
    func_800278D8(D_8005EE9C, 0x41A);
    if (func_80028E8C((u8 *)D_8005EE9C + 0x38) != 0) {
        func_800274A8();
    }
    *(u8 **)D_8005EED8 = D_8005EED8 + 0xFDC;
    func_8002793C(D_8005EED8 - 4);
    *(u16 *)(D_8005EED8 - 0x3C) = 1;
    D_8005FF24[5] = func_8002794C();
    D_8005FF24[1] = ((s32 (*)(void))func_80027A6C)();
    func_80027904(D_8005FF24);
    func_800235AC_syscall();
    return D_8005EED8 - 0x3C;
}
#endif

#if N2O_FUNCTION == 0x800274A8
// 0x800274A8
extern s32 irqCounterArray[] __asm__("D_8005FA04+0x530");
typedef struct {
    u16 en;
    u16 busy;
    void (*h[11])(void);
    u16 mask;
} Unk054;
extern Unk054 intrEnv_800274A8 __asm__("D_8005EE9C");
extern char D_8008DD28[] __asm__("func_80072180+0xBC");
extern char D_8008DD44[] __asm__("dispatch_interrupts_overlay");
extern s32 printIrq() __asm__("func_80022100");
extern void func_8002791C(void);
#define ISTAT (*(volatile u16 **)((u8 *)&D_8005FA04 + 0x524))
#define IMASK (*(volatile u16 **)0x8005FF2C)
#define PCR (*(s32 *)((u8 *)&D_8005FA04 + 0x530))
void func_800274A8(void) {
    vu16 *ptr;
    unsigned short en2;
    vu16 *ptr2;
    vu16 *ptr3;
    s32 i;
    int val;
    u16 mask;
    short val2;
    s32 *cp;
    s32 n;
    s32 old;
    if (intrEnv_800274A8.en == 0) {
        en2 = intrEnv_800274A8.en;

        if (!en2) {
            ptr2 = ISTAT;
            printIrq(D_8008DD28, *ptr2);
            func_8002791C();
        } else {
            printIrq(D_8008DD28, *ISTAT);
            func_8002791C();
        }
    }
    intrEnv_800274A8.busy = 1;
    while ((mask = (intrEnv_800274A8.mask & (*(ptr = ISTAT))) & (*IMASK)) != 0) {
        for (i = 0; mask && (i <= (11 - 1)); i++, (float)(mask = mask >> 1)) {
            if (mask & 1) {
                *ISTAT = ~(1 << i);
                if (intrEnv_800274A8.h[i]) {
                    (*(&intrEnv_800274A8.h))[i]();
                }
            }
        }
    }
    mask = (mask = (*ISTAT) & (*IMASK));
    val2 = mask;
    val = 1;
    if (val2) {
        if (en2 = val) {
        }
        cp = irqCounterArray;
        n = *cp;
        old = n++;
        *cp = n;
        if (old > 0x800) {
            ptr3 = &(*IMASK);
            ptr = D_8008DD44;
            printIrq(ptr, *ISTAT, *ptr3);
            PCR = 0;
            *ISTAT = 0;
        }
    } else {
        PCR = 0;
    }
    (&intrEnv_800274A8)->busy = 0;
    func_8002791C();
}
#endif

#if N2O_FUNCTION == 0x80027678
// 0x80027678
extern s32 D_8005EEA0[];
void func_8002721C(s32, void *, void *);
void func_8002722C(s32, s32);
register s32 * volatile irqbase __asm__("$5");

s32 set_interrupt_callback_overlay(s32 index, s32 callback) {
 register s32 *base __asm__("$5");
 register u8 *state __asm__("$6");
 register u32 offset __asm__("$2");
 s32 *entry;
 s32 old;
 u32 mask;
 irqbase=D_8005EEA0;
 base=irqbase; offset=index<<2; entry=(s32 *)(offset+(u32)base); old=*entry;
 if(callback!=old) {
 state=(u8 *)base-4;
 if(*(u16 *)((u8 *)base-4)) {
 mask=**(volatile u16 **)(0x8005FF2C);
 **(volatile u16 **)(0x8005FF2C)=0;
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
 func_8002721C(callback==0,base,state);
 func_8002722C(3,callback==0);
 }
 if(index==4)func_8002722C(0,callback==0);
 if(index==5)func_8002722C(1,callback==0);
 if(index==6)func_8002722C(2,callback==0);
 **(volatile u16 **)(0x8005FF2C)=mask;
 }
 } return old;
}
#endif

#if N2O_FUNCTION == 0x800277C0
// 0x800277C0
void *func_800277C0(void) {
    u16 *ptr;
    u8 *ptr2;
    int val;
    s32 *ptr3;
    u8 *ptr4;
    volatile u16 *ptr5;
    int val2;
    s32 *ptr6;
    u16 *ptr7;
    u8 *ptr8;
    volatile u16 **ptr9;
    u16 *ptr10;
    volatile u16 **ptr11;
    u8 *base = (u8 *)D_8005EE9C;
    u8 *ptr12;
    volatile u16 *ptr13;
    volatile u16 *ack;
    val2 = 0;
    ptr = (u16 *)((u8 *)D_8005EE9C);
    if (*ptr) {
        volatile s32 *q;
        volatile u16 *p;
        ptr3 = &D_8005FA04;
        ptr = (u16 *)(((u8 *)D_8005EE9C) + 0x32);
        ptr12 = (ptr2 = (u8 *)ptr3) + 0x524;

        ack = ptr12;
        ptr11 = &(*((volatile u16 **)ack));
        q = (s32 *)(((u8 *)D_8005EE9C) - -0x34);
        func_8002359C_syscall();
        p = *((volatile u16 **)0x8005FF2C);
        ack = ptr;
        *ack = *p;
        val = 0x52c;
        ptr8 = (u8 *)ptr3;
        ptr8 = ptr8 + val;
        ptr6 = q;
        ptr4 = ptr8;
        *ptr6 = *(*((volatile s32 **)ptr4));
        ack = *(ptr9 = ptr11);

        if (val) {
            *p = 0;
            ptr13 = ack;
            *ptr13 = *p;
            q = *((volatile s32 **)(val + ptr2));
            ptr7 = (u16 *)base;
            ack = (ptr5 = (p = (void *)q));
            ack = ack;
            ptr10 = ptr7;
            *q &= 0x77777777;
            func_8002792C(ack);
            *ptr10 = 0;
            return (u8 *)D_8005EE9C;
        } else {
            *p = 0;
            ptr13 = ack;
            *ptr13 = *p;
            q = *((volatile s32 **)(val + ptr2));
            ptr7 = (u16 *)base;
            ack = (ptr5 = (p = (void *)q));
            ack = ack;
            ptr10 = ptr7;
            *q &= 0x77777777;
            func_8002792C(ack);
            *ptr10 = 0;
            return (u8 *)D_8005EE9C;
        }
    }
    return val2;
}
#endif

#if N2O_FUNCTION == 0x80027860
// 0x80027860
#define D_80084984 ((Unk089 *)D_8005EE9C)
#define func_80085990 ((u8 *)&D_8005FA04 + 0x4A4)
void func_8002793C(void *);
void func_800235AC_syscall(void *);
Unk089 *func_80027860(void) {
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
    func_8002793C(f382);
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
    func_800235AC_syscall(a);
    return D_80084984;
}
#endif

#if N2O_FUNCTION == 0x800278D8
// 0x800278D8
void func_800278D8(s32 *a, s32 n) {
    s32 i = n - 1;
    if (n != 0) {
        do {
            *a++ = 0;
        } while (--i != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x8002792C
// 0x8002792C
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
s32 func_8002792C(void) { bios_entry=(void *)0xB0; bios_selector=0x18; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8002793C
// 0x8002793C
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_8002793C(void) { bios_entry=(void *)0xB0; bios_selector=0x19; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8002794C
// 0x8002794C
typedef s32 M2C_UNK;
typedef s8 M2C_UNK8;
typedef s16 M2C_UNK16;
typedef s32 M2C_UNK32;
M2C_UNK clear_words(void *, M2C_UNK);
M2C_UNK stray_80027268_nop(M2C_UNK, M2C_UNK *);
extern M2C_UNK D_8005FA04;
extern M2C_UNK dispatch_interrupt_callbacks_new;
void *func_8002794C(void) {
    s8 *ptr;
    int val;
    s8 *ptr2;
    *(*((s32 **)((ptr2 = (s8 *)(&D_8005FA04)) + 0x564))) = 0x107;
    val = 0;
    *((s32 *)(((s8 *)(&D_8005FA04)) + 0x560)) = 0;
    ptr = &D_8005FA04;
    clear_words(ptr + 0x540, 8);
    stray_80027268_nop(val, &dispatch_interrupt_callbacks_new);
    ptr2 = &dispatch_interrupt_callbacks_new;
    return ptr2 + 0x6C;
}
#endif

#if N2O_FUNCTION == 0x800279A4
// 0x800279A4
void dispatch_interrupt_callbacks_new(void) {
    void (**p)(void);
    s32 i = 0;
    p = (void (**)(void))((s8 *)&D_8005FA04 + 0x540);
    *(s32 *)((s8 *)&D_8005FA04 + 0x560) += 1;
    for (; i < 8; i++, p++)
        if (*p) (*p)();
}
#endif

#if N2O_FUNCTION == 0x80027A10
// 0x80027A10
extern void (*D_8005FF44[8])(void);
void set_interrupt_callback_new(s32 index, void (*callback)(void)) {
    if (callback != D_8005FF44[index]) D_8005FF44[index] = callback;
}
#endif

#if N2O_FUNCTION == 0x80027A3C
// 0x80027A3C
void clear_words(s32 *p, s32 n) {
    s32 i = n - 1;
    if (n != 0) {
        do {
            *p++ = 0;
        } while (--i != -1);
    }
}
#endif

#if N2O_FUNCTION == 0x80027A6C
// 0x80027A6C
extern u32 *D_8005FF74;
extern s32 D_8005FF78[];
void func_80027CE4(s32 *, s32);
void func_8002726C(s32, void *);
void func_80027AB8();
s32 func_80027C38(s32 a, s32 b);
void *func_80027A6C(void)
{
    func_80027CE4(D_8005FF78, 8);
    *D_8005FF74 = 0;
    func_8002726C(3, func_80027AB8);
    return func_80027C38;
}
#endif

#if N2O_FUNCTION == 0x80027CE4
// 0x80027CE4
void func_80027CE4(s32 *arg0, s32 arg1) {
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

#if N2O_FUNCTION == 0x80027D0C
// 0x80027D0C
extern s32 D_8005FA04;

s32 func_80027D0C(s32 value) {
    s32 old;

    old = *(s32 *)((s8 *)&D_8005FA04 + 0x5A0);
    *(s32 *)((s8 *)&D_8005FA04 + 0x5A0) = value;
    return old;
}
#endif

#if N2O_FUNCTION == 0x80027D20
// 0x80027D20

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

extern M2C_UNK D_8005FA04;

s32 func_80027D20(void) {
    return M2C_FIELD(&D_8005FA04, s32 *, 0x5A0);
}
#endif

#if N2O_FUNCTION == 0x80027D3C
// 0x80027D3C
typedef struct {
    s32 w0;
    u16 h4;
    u16 h6;
    s32 w8;
    volatile s32 wC;
    s32 w10;
    s32 w14;
    u16 arr[24];
} Unk251;

void func_80027D3C(s32 arg0) {
    unsigned long val2;
    void *ptr;
    Unk251 *ptr2;
    s32 i;
    u16 *p;
    Unk251 *s;
    s32 tmp;
    u8 *ptr3;
    s32 val3;
    int pad2;
    int pad;
    int val4;
    int val5;
    Unk251 *ptr4;

    func_8002723C();
    func_80027EBC(arg0);

    if (arg0 == 0) {
        u16 val = 0xC000;
        i = 0x17;
        ptr3 = (u8 *)&D_8005FA04 + 0x5D4;
        p = (u16 *)(ptr3 + 0x46);
        do {
            *(p--) = val;
            i--;
        } while (i >= 0);
    }

    ptr = (u8 *)&D_8005FA04 + 0x5D4;
    { func_80027E24(); }
    val3 = arg0;
    s = (Unk251 *)ptr;
    s = (Unk251 *)(((s32)s) + arg0);
    s = (Unk251 *)(((s32)s) - val3);
    tmp = *(s32 *)((u8 *)&func_80060484 + 0x20);
    *(s32 *)((u8 *)&D_8005FA04 + 0x5C4) = 0;
    *(s32 *)((u8 *)&D_8005FA04 + 0x5C8) = 0;
    pad = 0;
    s->w0 = 0;
    ptr4 = s;
    val4 = 0;
    s->h4 = pad;
    ptr4->h6 = 0;
    s->w8 = pad;
    s->wC = val4;
    *(s32 *)((u8 *)&D_8005FA04 + 0x5CC) = tmp;
    { func_800287C8(0xD1, tmp, pad); }
    val5 = pad;
    val2 = val4;
    *(s32 *)((u8 *)&func_80060484 + 0x10) = val5;
    *(s32 *)((u8 *)&func_80060484 + 0x14) = val2;
    *(s32 *)((u8 *)&func_80060484 + 0x18) = val2;
    *(s32 *)((u8 *)&D_8005FA04 + 0x5C0) = val5;
    *(s32 *)((u8 *)&func_800603B8 + 0x98) = val2;
    *(s32 *)((u8 *)&D_8005FA04 + 0x5BC) = pad;
    ((Unk251 *)ptr)->w14 = val5;
    ptr2 = (Unk251 *)ptr;
    ptr2->w10 = val2;
    *(s32 *)((u8 *)&func_800603B8 + 0x68) = val5;
}
#endif

#if N2O_FUNCTION == 0x80027E24
// 0x80027E24
extern u8 D_800282FC[];
s32 func_80027E9C(s32, s32, s32, s32);
s32 func_80027EAC(s32);
s32 func_8002359C_syscall();
s32 func_800235AC_syscall();
s32 func_80028A0C(void *);

void func_80027E24(void) {
    if (*(s32 *)((char *)&func_800603B8 + 0x6C) == 0) {
        *(s32 *)((char *)&func_800603B8 + 0x6C) = 1;
        func_8002359C_syscall();
        func_80028A0C((char *)D_800282FC);
        *(s32 *)((char *)&D_8005FA04 + 0x5B8) = func_80027E9C(0xF0000009, 0x20, 0x2000, 0);
        func_80027EAC(*(s32 *)((char *)&D_8005FA04 + 0x5B8));
        func_800235AC_syscall();
    }
}
#endif

#if N2O_FUNCTION == 0x80027E9C
// 0x80027E9C
/* libmatch: identical to slus-01320/func_801E9D98 (matched), names swapped */
register s32 bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_80027E9C(void) { bios_entry=(void *)0xB0; bios_selector = 0x8; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x80027EBC
// 0x80027EBC
typedef struct {
    vu16 f[0x1C0 / 2];
} Unk231;
extern vu32 *D_80060444;
extern s32 D_80060450;
extern s32 D_80060454;
extern u16 D_8006044C;
extern Unk231 *D_80060434;
extern s32 D_80060458;
extern s32 D_8006045C;
extern s32 D_80060460;
extern s32 D_80060464;
extern s32 D_80060468;
extern vs32 D_8006046C;
extern vs32 D_80060470;
extern s32 D_80060474[];
extern vu16 D_80074EF4[];
extern s32 D_800722A8;
extern s32 D_800722B8;
extern void func_80028994();
extern void func_8002813C(void *, s32);

s32 func_80027EBC(s32 arg0) {
    s32 i;
    u32 n;
    vu16 *p;
    vu32 *hw = D_80060444;

    *hw |= 0xB0000;
    D_80060450 = 0;
    D_80060454 = 0;
    D_8006044C = 0;
    D_80060434->f[0x180 / 2] = 0;
    D_80060434->f[0x182 / 2] = 0;
    D_80060434->f[0x1AA / 2] = 0;
    func_80028994(hw);
    D_80060434->f[0x180 / 2] = 0;
    D_80060434->f[0x182 / 2] = 0;
    if ((D_80060434->f[0x1AE / 2] & 0x7FF) != 0) {
        n = 0;
        do {
            n++;
            if (n >= 0xF01) {
                func_80022100(&D_800722A8, &D_800722B8);
                break;
            }
        } while ((D_80060434->f[0x1AE / 2] & 0x7FF) != 0);
    }
    i = 0;
    p = D_80074EF4;
    D_80060458 = 2;
    D_8006045C = 3;
    D_80060460 = 8;
    D_80060464 = 7;
    D_80060434->f[0x1AC / 2] = 4;
    D_80060434->f[0x184 / 2] = 0;
    D_80060434->f[0x186 / 2] = 0;
    D_80060434->f[0x18C / 2] = 0xFFFF;
    D_80060434->f[0x18E / 2] = 0xFFFF;
    D_80060434->f[0x198 / 2] = 0;
    D_80060434->f[0x19A / 2] = 0;
    do {
        *p = 0;
        i++;
        p++;
    } while (i < 10);
    if (arg0 == 0) {
        D_8006044C = 0x200;
        D_80060434->f[0x190 / 2] = 0;
        D_80060434->f[0x192 / 2] = 0;
        D_80060434->f[0x194 / 2] = 0;
        D_80060434->f[0x196 / 2] = 0;
        D_80060434->f[0x1B0 / 2] = 0;
        D_80060434->f[0x1B2 / 2] = 0;
        D_80060434->f[0x1B4 / 2] = 0;
        D_80060434->f[0x1B6 / 2] = 0;
        func_8002813C(D_80060474, 0x10);
        {
            vu16 *q = (vu16 *)D_80060434;
            for (i = 0; i < 0x18; i++) {
                q[0] = 0;
                q[1] = 0;
                q[2] = 0x3FFF;
                q[3] = 0x200;
                q[4] = 0;
                q[5] = 0;
                q += 8;
            }
        }
        D_80060434->f[0x188 / 2] = 0xFFFF;
        D_80060434->f[0x18A / 2] = 0xFF;
        func_80028994();
        func_80028994();
        func_80028994();
        func_80028994();
        D_80060434->f[0x18C / 2] = 0xFFFF;
        D_80060434->f[0x18E / 2] = 0xFF;
        func_80028994();
        func_80028994();
        func_80028994();
        func_80028994();
    }
    D_80060468 = 1;
    D_80060434->f[0x1AA / 2] = 0xC000;
    D_8006046C = 0;
    D_80060470 = 0;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8002813C
// 0x8002813C
extern char D_800722A8[];
extern char D_800722C8[];
extern char D_800722DC[];
extern void func_80028994();

void func_8002813C(u16 *input, u32 n) {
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
    u16 t;
    u16 idx;
    src = input;
    idx = 0x7FF;
    idx = HW->r1AE & idx;
    HW->r1A6 = HW_S;
    func_80028994();
    while (n != 0) {
        cnt = 0x40;
        if (n < 0x41) {
            cnt = n;
        }
        aux1 = 0;
        for (i = aux1; i < cnt; i += 2) {
            HW->r1A8 = *(src++);
        }

        t = HW->r1AA;
        HW->r1AA = (t & 0xFFCF) | 0x10;
        func_80028994();
        j = HW->r1AE;
        if (j & 0x400) {
            j = (aux2 = 0);
            while (1) {
                j++;
                if (j >= 0xF01) {
                    func_80022100((s32)D_800722A8, (s32)D_800722C8);
                    break;
                }
                if (!(HW->r1AE & 0x400)) {
                    break;
                }
            }
        }
        aux3 = cnt;
        func_80028994();
        n = n - aux3;
        func_80028994();
    }

    t = HW->r1AA;
    j = 0;
    HW->r1AA = (aux4 = t) & 0xFFCF;
    aux3 = 0xFFFF;
    aux6 = (HW->r1AE & 0x7FF) != idx;
    if (aux6) {
        while (1) {
            cnt = idx;
            j++;
            if (j >= 0xF01) {
                func_80022100((s32)D_800722A8, (s32)D_800722DC);
                break;
            }
            aux5 = 0x7FF;
            aux1 = HW->r1AE;
            aux1 = aux1 & aux5;
            if (aux1 == (cnt & aux3)) {
                break;
            }
        }
    }
}
#endif

#if N2O_FUNCTION == 0x800283B8
// 0x800283B8

#define HW (*(Unk077 **)((u8 *)&func_800603B8 + 0x7C))
#define P0 (*(vs32 **)((u8 *)&func_800603B8 + 0x80))
#define P1 (*(vs32 **)((u8 *)&func_800603B8 + 0x84))
#define P2 (*(vs32 **)((u8 *)&func_800603B8 + 0x88))

extern s32 func_80060484;
extern void func_8002896C(void);
extern void func_80028994(void);

void func_800283B8(s32 a, s16 b, s32 c) {
    HW->a6 = b;
    func_80028994();
    HW->aa |= 0x30;
    func_80028994();
    func_8002896C();
    *P0 = a;
    *P1 = (c << 16) | 0x10;
    func_80060484 = 1;
    *P2 = 0x1000200;
}
#endif

#if N2O_FUNCTION == 0x800286E0
// 0x800286E0
extern u16 D_8006044C;
extern s32 D_80060450;
extern s32 D_8006045C;
void func_80028460();
void func_8002813C(s32, s32);

s32 func_800286E0(s32 a, s32 b) {
    if (D_80060450 == 0) {
        func_80028460(2, D_8006044C << D_8006045C);
        func_80028460(1);
        func_80028460(3, a, b);
    } else {
        func_8002813C(a, b);
    }
    return b;
}
#endif

#if N2O_FUNCTION == 0x80028764
// 0x80028764
extern u16 D_8006044C;
extern s32 D_8006045C;
void func_80028460();

s32 func_80028764(s32 a, s32 b) {
    func_80028460(2, D_8006044C << D_8006045C);
    func_80028460(0);
    func_80028460(3, a, b);
    return b;
}
#endif

#if N2O_FUNCTION == 0x800287C8
// 0x800287C8
extern u16 *D_80060434;
extern u32 D_8006045C;

void func_800287C8(s32 a, u32 b, s32 c) {
    if (c == 0) {
        D_80060434[a] = b;
    } else {
        D_80060434[a] = b >> D_8006045C;
    }
}
#endif

#if N2O_FUNCTION == 0x8002880C
// 0x8002880C
extern u32 D_80060458;
extern u32 D_8006045C;
extern u32 D_80060460;
extern u32 D_80060464;
extern u16 *D_80060434;
u32 func_8002880C(s32 arg0, u32 arg1) {
    int val;
    u32 val2;
    u16 val3;
    long val4;
    u16 val5;
    u32 value;
    if (D_80060458) {
        u32 align = D_80060460;
        if (arg1 % align) {
            arg1 += align;
            val = ~D_80060464;
            align = val;
            val4 = align;
            arg1 &= val4;
        }
    }
    val2 = arg1;
    value = val2;
    value = value >> D_8006045C;
    val5 = (u16)value;
    switch (arg0) {
    case -1:
        val3 = val5;
        return val3;

    case -2:
        if (arg0 || D_80060458) {
            return val2;
        } else {
            /* FAKE: empty do{}while(0) kept: removing it changes the compiled code */
            do {
            } while (0);
            return val2;
        }

    default:
        D_80060434[arg0] = value;
        return val2;
    }
}
#endif

#if N2O_FUNCTION == 0x800288B0
// 0x800288B0
extern s32 D_8006045C;
extern u16 *D_80060434;
s32 func_800288B0(s32 index, s32 mode)
{
    u16 v;
    v = D_80060434[index];
    if (mode == -1) {
        return v;
    }
    return v << D_8006045C;
}
#endif

#if N2O_FUNCTION == 0x800288EC
// 0x800288EC
extern u32 *D_80060444;

void func_800288EC(s32 a) {
    *D_80060444 &= 0xFFF8FFFF;
    if (a != 0) {
        *D_80060444 |= 0x30000;
    } else {
        *D_80060444 |= 0x50000;
    }
}
#endif

#if N2O_FUNCTION == 0x80028944
// 0x80028944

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

extern M2C_UNK func_800603B8;

void func_80028944(void) {
    *M2C_FIELD(&func_800603B8, s32 **, 0x90) = (*M2C_FIELD(&func_800603B8, s32 **, 0x90) & 0xF0FFFFFF) | 0x20000000;
}
#endif

#if N2O_FUNCTION == 0x8002896C
// 0x8002896C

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

extern M2C_UNK func_800603B8;

void func_8002896C(void) {
    *M2C_FIELD(&func_800603B8, s32 **, 0x90) = (*M2C_FIELD(&func_800603B8, s32 **, 0x90) & 0xF0FFFFFF) | 0x22000000;
}
#endif

#if N2O_FUNCTION == 0x80028994
// 0x80028994
/* identical to func_8007A494 (matched), with its names changed by decomp.wtf */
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

void func_80028994(void) {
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

#if N2O_FUNCTION == 0x80028A0C
// 0x80028A0C
void func_80028A0C(s32 a) {
    func_8002729C(4, a);
}

void func_80028A3C(void) {
    func_80027D3C(0);
}
#endif

#if N2O_FUNCTION == 0x80028A3C
// 0x80028A3C
void func_80028A0C(s32 a) {
    func_8002729C(4, a);
}

void func_80028A3C(void) {
    func_80027D3C(0);
}
#endif

#if N2O_FUNCTION == 0x80028DDC
// 0x80028DDC

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

u8 *func_80028DDC(u8 *arg0, u8 *arg1, s32 arg2) {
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

#if N2O_FUNCTION == 0x80028E1C
// 0x80028E1C
/* identical to func_8001A334 (matched), with its names changed by decomp.wtf */
int func_80028E1C(char *s1, char *s2)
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

#if N2O_FUNCTION == 0x80028F0C
// 0x80028F0C
void func_8002723C();
void func_800291CC(void *p);

void func_80028F0C(void *p) {
    if (p == 0) {
        func_8002723C();
    }
    func_800291CC(p);
}
#endif

#if N2O_FUNCTION == 0x80028F40
// 0x80028F40
extern int D_800607A8[];
extern int D_800607E8[];
extern int D_8006082C[];

int *func_80028F40(int *p) {
    int *d; int *s; int i;
    d = p; s = D_800607A8;
    for (i = 15; i != -1; i--) *d++ = *s++;
    d = p + 16; s = D_800607E8;
    for (i = 15; i != -1; i--) *d++ = *s++;
    d = p + 32; s = D_8006082C;
    for (i = 31; i != -1; i--) *d++ = *s++;
    return p;
}
#endif

#if N2O_FUNCTION == 0x80028FCC
// 0x80028FCC
void func_800292BC(s32 *, s32);

extern s32 D_800607A4[];
extern s32 D_800607A8[];
extern s32 D_800607E8[];
extern s32 D_80060828[];

s32 *func_80028FCC(s32 *arg0)
{
    s32 *ret = arg0;
    s32 *dst;
    s32 i;

    dst = D_800607A8;
    for (i = 15; i != -1; i--)
    {
        *dst++ = *arg0++;
    }
    dst = D_800607E8;
    arg0 = ret + 16;
    for (i = 15; i != -1; i--)
    {
        *dst++ = *arg0++;
    }
    func_800292BC(D_800607A4, 0x20);
    func_800292BC(D_80060828, 0x20);
    return ret;
}
#endif

#if N2O_FUNCTION == 0x80029064
// 0x80029064
u16 func_80029064(u16 *p)
{
    return *p;
}
#endif

#if N2O_FUNCTION == 0x80029070
// 0x80029070
 extern s32 func_800292BC();
void func_80029070(u32 *a, s32 b) {
    if (b & 1) {
        *a &= 0xF7FFFFFF;
    } else {
        *a |= 0x08000000;
    }
    if (b & 2) {
        *a |= 0x02000000;
    } else {
        *a &= 0xFDFFFFFF;
    }
    func_800292BC(a, *(u16 *)a);
}
#endif

#if N2O_FUNCTION == 0x800290EC
// 0x800290EC
void func_8002934C(void);
u32 func_800293D8(void);
u32 func_8002946C(void);
u32 func_80029500(void);
void func_8002729C(s32 a, s32 b);

void func_800290EC(void) {
    func_8002934C();
}

u32 func_8002910C(s32 a0) {
    if (a0 == 0) {
        return func_800293D8();
    }
    return (func_80029500() >> 29) & 1;
}

u32 func_80029148(s32 a0) {
    if (a0 == 0) {
        return func_8002946C();
    }
    return (func_80029500() >> 24) & 1;
}

void func_80029184(s32 a0) {
    func_8002729C(0, a0);
}
#endif

#if N2O_FUNCTION == 0x8002910C
// 0x8002910C
u32 func_800293D8(void);
u32 func_80029500(void);

u32 func_8002910C(s32 a0) {
    if (a0 != 0) {
        return (func_80029500() >> 29) & 1;
    }
    return func_800293D8();
}
#endif

#if N2O_FUNCTION == 0x80029148
// 0x80029148
u32 func_8002946C(void);
u32 func_80029500(void);
void func_8002729C(s32 a, s32 b);

u32 func_80029148(s32 a0) {
    if (a0 != 0) {
        return (func_80029500() >> 24) & 1;
    }
    return func_8002946C();
}
#endif

#if N2O_FUNCTION == 0x80029184
// 0x80029184
void func_80029184(s32 arg0) {
    s32 tmp1;

    tmp1 = arg0;

    func_8002729C(0, tmp1);
}
#endif

#if N2O_FUNCTION == 0x800291A8
// 0x800291A8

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

M2C_UNK func_8002729C(M2C_UNK, s32);                /* extern */

void func_800291A8(s32 arg0) {
    func_8002729C(1, arg0);
}
#endif

#if N2O_FUNCTION == 0x800291CC
// 0x800291CC
extern vu32 *D_800608E8;
extern vu32 *D_800608BC;
extern vu32 *D_800608C8;
extern char D_800607A4[];
extern char D_80060828[];
extern char D_80072338[];
extern s32 func_800292BC();
extern s32 func_80022100();

void func_800291CC(s32 a) {
    switch (a) {
    case 0:
        *D_800608E8 = 0x80000000;
        *D_800608BC = 0;
        *D_800608C8 = 0;
        *D_800608E8 = 0x60000000;
        func_800292BC(D_800607A4, 0x20);
        func_800292BC(D_80060828, 0x20);
        break;
    case 1:
        *D_800608E8 = 0x80000000;
        *D_800608BC = 0;
        *D_800608C8 = 0;
        (void)*D_800608C8;
        *D_800608E8 = 0x60000000;
        break;
    default:
        func_80022100(D_80072338, a);
        break;
    }
}
#endif

#if N2O_FUNCTION == 0x800292BC
// 0x800292BC
struct Unk_800292BC {
    char pad_00[0xF0]; /* off 0x0 */
    s32 *unkF0;        /* off 0xF0 */
    s32 *unkF4;        /* off 0xF4 */
    s32 *unkF8;        /* off 0xF8 */
};

struct Unk_800292BC_2 {
    char pad_00[0x10]; /* off 0x0 */
    s32 *unk10;        /* off 0x10 */
    char pad_14[4];    /* off 0x14 */
    s32 *unk18;        /* off 0x18 */
};

extern s32 func_800607C4;
extern s32 func_800608D4;

void func_800292BC(s32 *arg0, u32 arg1) {
    struct Unk_800292BC *obj_c = (struct Unk_800292BC *)&func_800607C4;
    struct Unk_800292BC_2 *obj_d = (struct Unk_800292BC_2 *)&func_800608D4;

    func_800293D8();
    *obj_d->unk18 |= 0x88;
    *obj_c->unkF0 = (unsigned)(arg0 + 1);
    *obj_c->unkF4 = ((arg1 >> 5) << 0x10) | 0x20;
    *obj_d->unk10 = *arg0;
    *obj_c->unkF8 = 0x01000201;
}
#endif

#if N2O_FUNCTION == 0x8002934C
// 0x8002934C
extern s32 func_8002946C();
extern char func_800607C4;
extern char func_800608D4;
#define F(e, t, o) (*(t)((char *)(e) + (o)))

void func_8002934C(s32 arg0, u32 arg1) {
    func_8002946C();
    *F(&func_800608D4, s32 **, 0x18) |= 0x88;
    *F(&func_800607C4, s32 **, 0x104) = 0;
    *F(&func_800607C4, s32 **, 0xFC) = arg0;
    *F(&func_800607C4, s32 **, 0x100) = ((arg1 >> 5) << 16) | 0x20;
    *F(&func_800607C4, s32 **, 0x104) = 0x1000200;
}
#endif

#if N2O_FUNCTION == 0x800293D8
// 0x800293D8
extern vu32 *D_800608E8;
extern char D_80072354[];
s32 func_80029518();

s32 func_800293D8(void) {
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 n = 0x100000;
    while (*D_800608E8 & 0x20000000) {
        if (--n == -1) {
            func_80029518(D_80072354);
            return -1;
        }
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8002946C
// 0x8002946C
extern vu32 *D_800608C8;
extern char D_80072364[];
s32 func_80029518();

s32 func_8002946C(void) {
    /* FAKE: volatile temp kept: removing it changes the compiled code */
    volatile s32 n = 0x100000;
    while (*D_800608C8 & 0x1000000) {
        if (--n == -1) {
            func_80029518(D_80072364);
            return -1;
        }
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x80029500
// 0x80029500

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

extern M2C_UNK func_800608D4;

struct Unk_80029500 {
    char pad_00[0x14]; /* off 0x0 */
    s32 *unk14;        /* off 0x14 */
};

s32 func_80029500(void) {
    return ((struct Unk_80029500 *)&func_800608D4)->unk14[0];
}
#endif

#if N2O_FUNCTION == 0x80029518
// 0x80029518
extern int D_80072374[];
extern volatile u32 *D_800608E8;
extern volatile u32 *D_800608BC;
extern volatile u32 *D_800608C8;

s32 func_80029518(s32 arg0) {
    func_80022100(D_80072374, arg0);
    *D_800608E8 = 0x80000000;
    *D_800608BC = 0;
    *D_800608C8 = 0;
    *D_800608C8;
    *D_800608E8 = 0x60000000;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8002993C
// 0x8002993C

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

M2C_UNK func_8002CDFC();                            /* extern */
extern M2C_UNK func_80076708;

void func_8002993C(s32 arg0, s32 arg1) {
    M2C_FIELD(&func_80076708, s32 *, 0x40) = arg0;
    M2C_FIELD(&func_80076708, s32 *, 0x44) = arg1;
    func_8002CDFC();
}
#endif

#if N2O_FUNCTION == 0x8002996C
// 0x8002996C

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

M2C_UNK func_80029990(M2C_UNK, s32);                /* extern */

void func_8002996C(s32 arg0) {
    func_80029990(1, arg0);
}
#endif

#if N2O_FUNCTION == 0x80029CBC
// 0x80029CBC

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

extern M2C_UNK func_80071670;

u8 func_80029CBC(void) {
    return M2C_FIELD(&func_80071670, u8 *, 0x35C);
}
#endif

#if N2O_FUNCTION == 0x80029CCC
// 0x80029CCC
extern u8 func_80071670[];

u8 func_80029CCC(void)
{
    return *(u8 *)((s8 *)&func_80071670 + 0x36C);
}
#endif

#if N2O_FUNCTION == 0x80029CDC
// 0x80029CDC
extern u8 func_80071670[];

u8 func_80029CDC(void)
{
    return *(u8 *)((s8 *)&func_80071670 + 0x36D);
}
#endif

#if N2O_FUNCTION == 0x80029CEC
// 0x80029CEC
extern s32 func_80071670[];

s32 *func_80029CEC(void) {
    return &func_80071670[0x368 / sizeof(s32)];
}
#endif

#if N2O_FUNCTION == 0x80029CF8
// 0x80029CF8
/* identical to func_800139F0 (matched), with its names changed by decomp.wtf */
register volatile s32 cd_status __asm__("$3");
s32 func_80029CF8(s32 arg0) {
 if(arg0==2) { D_8002B548(); return 1; }
 if(func_8002B594()!=0) return 0;
 if(arg0==1) {
 cd_status=func_8002B458();
 if(cd_status!=0) return 0;
 }
 return 1;
}
#endif

#if N2O_FUNCTION == 0x80029D64
// 0x80029D64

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

M2C_UNK func_8002B384();                            /* extern */

void func_80029D64(void) {
    func_8002B384();
}
#endif

#if N2O_FUNCTION == 0x80029D84
// 0x80029D84
extern s32 D_800719C8;
extern void *D_800719E4[];
extern void *D_80071A64[];
extern char D_800723E8[];
extern void func_8002A9A8();

s32 func_80029D84(s32 a) {
    s32 t = D_800719C8;
    D_800719C8 = a;
    return t;
}

void *func_80029D98(u8 a) {
    if (a < 0x1C) return D_800719E4[a];
    return D_800723E8;
}

void *func_80029DCC(u8 a) {
    if (a < 7) return D_80071A64[a];
    return D_800723E8;
}

void func_80029E00(void) {
    func_8002A9A8();
}
#endif

#if N2O_FUNCTION == 0x80029D98
// 0x80029D98
extern void *D_800719E4[];
extern char D_800723E8[];

void *func_80029D98(u8 a) {
    void *r;
    if (a < 0x1C) {
        r = D_800719E4[a];
    } else {
        r = D_800723E8;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x80029DCC
// 0x80029DCC
extern void *D_80071A64[];
extern char D_800723E8[];

void *func_80029DCC(u8 a) {
    void *r;
    if (a < 7) {
        r = D_80071A64[a];
    } else {
        r = D_800723E8;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x80029E00
// 0x80029E00
void func_80029E00(void) {
    func_8002A9A8();
}
#endif

#if N2O_FUNCTION == 0x80029E20
// 0x80029E20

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

M2C_UNK cd_ready_overlay_new();                            /* extern */

void func_80029E20(void) {
    cd_ready_overlay_new();
}
#endif

#if N2O_FUNCTION == 0x80029E40
// 0x80029E40

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

extern s32 func_80071670;

s32 func_80029E40(s32 arg0) {
    s32 tmp1;

    tmp1 = M2C_FIELD(&func_80071670, s32 *, 0x34C);
    M2C_FIELD(&func_80071670, s32 *, 0x34C) = arg0;
    return tmp1;
}
#endif

#if N2O_FUNCTION == 0x80029E54
// 0x80029E54
extern s32 D_800719C0;

s32 func_80029E54(s32 value) {
    s32 prev;

    prev = D_800719C0;
    D_800719C0 = value;
    return prev;
}
#endif

#if N2O_FUNCTION == 0x80029E68
// 0x80029E68
extern u8 D_800719CC;
extern s32 D_80071934[], D_800719BC;
s32 func_8002AEF0(s32, s32, s32, s32);
s32 func_80029E68(char a0, s32 a1, s32 a2) {
    u32 c = a0 & 255;
    unsigned long val;
    s32 *tbl = D_80071934;
    s32 saved = D_800719BC;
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
        D_800719BC = 0;
        if ((c != 1) && (16 & D_800719CC)) {
            func_8002AEF0(1, (unsigned int)0, 0, 0);
        }
        val2 = 0;
        val5 = a2;
        if (((a1 == (val5 * ((long long)0))) || ((*p) == 0)) || (func_8002AEF0(2, a1, val5, val2) == val2)) {
            val7 = saved;
            D_800719BC = val7;
            val3 = (unsigned short)0;
            val = a0;
            val4 = val & 255;
            if (func_8002AEF0(val4, a1, a2, 0) == val3)
                goto done;
        }
    } while ((--i) != m);
    D_800719BC = (val2 = saved);
    r = -1;
done:
    return r + 1;
}
#endif

#if N2O_FUNCTION == 0x80029FA4
// 0x80029FA4
extern s32 D_800719BC;
extern u8 D_800719CC;
extern s32 D_80071934[];
extern s32 func_8002AEF0(s32,s32,s32,s32);
s32 func_80029FA4(unsigned char a,s32 b) {
s32 i; u32 id=a & 255; s32 *tbl=D_80071934; s32 saved=D_800719BC; s32 one; s32 neg; s32 *p; s32 r;
i=3; one=1; p=tbl+id; r=0; neg=-one;
do {
D_800719BC=0;
if(id!=one && (D_800719CC&16)) func_8002AEF0(1,0,0,0);
if(b && *p && func_8002AEF0(2,b,0,0)) continue;
D_800719BC=saved;
if(!func_8002AEF0((u8)a,b,0,1)) goto done;
}while(--i!=neg);
D_800719BC=saved; r=-1;
done: return r+1;
}
#endif

#if N2O_FUNCTION == 0x8002A0D8
// 0x8002A0D8
extern s32 D_80071934[];
extern s32 D_800719BC;
extern u8 D_800719CC;
s32 func_8002A9A8(s32, s32);
s32 func_8002AEF0(s32, s32, s32, s32);
s32 func_8002A0D8(s32 a0, s32 a1, s32 a2) {
    s32 val;
    s32 one = 1;
    s32 idx = a0 & 255;
    s32 saved = D_800719BC;
    s32 n;
    s32 neg = -1;
    s32 r;
    unsigned long val2;
    val = a0;
    n = 3;
    do {
        D_800719BC = 0;
        if ((idx != ((short)one)) && (D_800719CC & 16)) {
            func_8002AEF0(1, 0, 0, 0);
        }
        val2 = idx;
        if (((a1 == 0) || (D_80071934[val2] == 0)) || (func_8002AEF0(2, a1, a2, 0) == 0)) {
            D_800719BC = saved;
            if (func_8002AEF0(val & 255, a1, a2, 0) == 0) {
                r = 0;
                goto done;
            }
        }
        n -= 1;
    } while (n != ((short)neg));
    r = -1;
    D_800719BC = saved;
done:
    if (r == 0) {
        r = func_8002A9A8(0, a2) == 2;
    } else {
        r = 0;
    }

    return r;
}
#endif

#if N2O_FUNCTION == 0x8002A224
// 0x8002A224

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

M2C_UNK func_8002B2FC();                            /* extern */

s32 func_8002A224(void) {
    func_8002B2FC();
    return 1;
}
#endif

#if N2O_FUNCTION == 0x8002A244
// 0x8002A244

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

s32 func_8002B8DC();                                /* extern */

s32 func_8002A244(void) {
    return func_8002B8DC() == 0;
}
#endif

#if N2O_FUNCTION == 0x8002A264
// 0x8002A264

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

s32 func_8002B9DC();                                /* extern */

s32 func_8002A264(void) {
    return func_8002B9DC() == 0;
}
#endif

#if N2O_FUNCTION == 0x8002A284
// 0x8002A284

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

M2C_UNK func_8002729C(M2C_UNK, s32);                /* extern */

void func_8002A284(s32 arg0) {
    func_8002729C(3, arg0);
}
#endif

#if N2O_FUNCTION == 0x8002A2A8
// 0x8002A2A8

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

M2C_UNK cd_data_sync_overlay_new();                            /* extern */

void func_8002A2A8(void) {
    cd_data_sync_overlay_new();
}
#endif

#if N2O_FUNCTION == 0x8002A2C8
// 0x8002A2C8
u8 *func_8002A2C8(s32 i, u8 *p) {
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

#if N2O_FUNCTION == 0x8002A3CC
// 0x8002A3CC
s32 func_8002A3CC(void *arg0) {
    u8 b0;
    u8 b1;
    u8 b2;

    b0 = *(u8 *)arg0;
    b1 = *(u8 *)(arg0 + 1);
    b2 = *(u8 *)(arg0 + 2);
    return (((((((b0 >> 4) * 0xA) + (b0 & 0xF)) * 0x3C) + (((b1 >> 4) * 0xA) + (b1 & 0xF))) * 0x4B) +
            (((b2 >> 4) * 0xA) + (b2 & 0xF))) -
           0x96;
}
#endif

#if N2O_FUNCTION == 0x8002AC28
// 0x8002AC28
extern s32 D_800719BC;
/* libmatch: identical to slus-01320-fe/func_800B3A54 (matched), names swapped */
/* libmatch: identical to slus-00637/cd_ready_main (matched), names swapped */
/* Main executable VSync samples GPU status/root counter and waits for an interval. */
s32 vsync_overlay_new(s32 mode);
s32 vsync_overlay_new(s32 mode);
s32 func_80022118(char *);

s32 func_8002A44C(void);
void func_8002B384(void);
s32 vsync_overlay_new(s32);
s32 func_80027390(void);
extern u8 D_80072A98[];
extern void (*D_800719C0)(u8, u8 *);
extern u8 D_800719DD;
extern char *D_800719E4[];
extern char *D_80071A64[];

extern char D_80072534[];
extern char D_80072544[];
extern char D_800725C4[];
extern u8 D_80072A88[];
extern u8 D_80072A90[];
extern volatile s32 D_80072AA0;
extern s32 D_80072AA4;
extern char *D_80072AA8;

s32 cd_ready_overlay_new(s32 mode, u8 *result) {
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

    if (!((volatile u8 *)D_80071C6C + 0x30)) {
    }

    aux10 = D_800719E4;
    D_80072AA0 = vsync_overlay_new(-1) + 0x3C0;
    cmd = aux10;
    intr_s = D_80071A64;
    st = ((volatile u8 *)D_80071C6C + 0x30);
    st1 = st + 1;
    st2 = st + 2;
    two = 2;
    aux4 = D_800725C4;
    D_80072AA4 = 0;
    D_80072AA8 = aux4;

    while (1) {
        if ((D_80072AA0 < vsync_overlay_new(-1)) ||
            ((cnt = D_80072AA4, old = cnt++, D_80072AA4 = cnt, old > 0x3C0000))) {
            func_80022118(D_80072534);
            aux1 = D_80072544;
            x = st[0];
            y = st[1];
            aux2 = &D_80072AA8;
            aux8 = intr_s[y];
            z = aux8;
            func_80022100(aux1, *aux2, cmd[D_800719DD], intr_s[x], z);
            func_8002B384();
            ret = -1;
        } else {
            ret = 0;
        }

        if (ret) {
            return -1;
        }

        if (func_80027390()) {
            ostat = (aux11 = *cd_index_reg_ptr_new);
            aux6 = 3;
            ostat = ostat & aux6;

            while (intr = func_8002A44C()) {
                if ((intr & 4) && D_800719C0) {
                    D_800719C0(*st1, D_80072A90);
                }
                if ((2 & intr) && D_800719BC) {
                    ((void (*)(u8, u8 *))D_800719BC)(*st, D_80072A88);
                }
            }

            if (st) {
                *cd_index_reg_ptr_new = ostat;
            } else {
                *cd_index_reg_ptr_new = ostat;
            }
        }

        c = *st2;
        if (c) {
            st[2] = 0;
            src = D_80072A98;
            if (result) {
                dst = result;
                for (i = 7; i != -1; i--)
                    *dst++ = *src++;
            }
            return c;
        }

        c = st2[-1];
        if (c) {
            st[1] = 0;
            dst = result;
            src = D_80072A90;
            if (dst) {
                for (i = 7; i != -1; i--)
                    *dst++ = *src++;
            }
            return c;
        }

        if (mode) {
            return 0;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8002B2FC
// 0x8002B2FC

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

extern M2C_UNK func_80071C6C;

s32 func_8002B2FC(Unk124 *arg0) {
    *M2C_FIELD(&func_80071C6C, s8 **, 0x18) = 2;
    *M2C_FIELD(&func_80071C6C, u8 **, 0x20) = M2C_FIELD(arg0, u8 *, 0);
    *M2C_FIELD(&func_80071C6C, u8 **, 0x24) = arg0->unk1;
    *M2C_FIELD(&func_80071C6C, s8 **, 0x18) = 3;
    *M2C_FIELD(&func_80071C6C, u8 **, 0x1C) = arg0->unk2;
    *M2C_FIELD(&func_80071C6C, u8 **, 0x20) = arg0->unk3;
    *M2C_FIELD(&func_80071C6C, u8 **, 0x24) = 0x20;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8002B384
// 0x8002B384
extern Unk024 cd_response_irq_types_new;
extern u8 *volatile D_80071C8C;
void func_8002B384(void) {
    int aux1;
    Unk024 *p;
    vu8 *q;
    unsigned int aux2;
    unsigned int aux3;
    u8 one;
    u8 seven;
    vu8 **aux4;
    vu8 **aux5;
    *cd_index_reg_ptr_new = 1;
    aux3 = 1;
    aux5 = &D_80071C90;
    if (((*(*((u8 *volatile *)(&D_80071C90)))) & 7) != 0) {
        one = aux3;
        seven = 7;
        do {
            *(*((u8 *volatile *)(&cd_index_reg_ptr_new))) = one;
            aux4 = &D_80071C90;

            aux4 = &(*((u8 *volatile *)aux4));
            *(*aux4) = seven;

            *D_80071C8C = seven;
        } while (((*(*(&D_80071C90))) & 7) != 0);
        p = &cd_response_irq_types_new;
    } else {
        aux1 = aux3;

        if (aux1) {
            p = &cd_response_irq_types_new;
        } else {
            p = &cd_response_irq_types_new;
        }
    }
    if (D_80071C8C) {
        p->c = 0;
        p->b = p->c;
        q = cd_index_reg_ptr_new;
        p->a = 2;
        aux2 = 0;
        *q = aux2;
        *(*((u8 *volatile *)aux5)) = aux2;
        *D_80071C94 = 0x1325;
    } else {
        p->c = 0;
        p->b = p->c;
        q = cd_index_reg_ptr_new;
        aux4 = &D_80071C90;
        (*p).a = 2;
        *q = 0;
        *(*((u8 *volatile *)aux4)) = 0;
        *D_80071C94 = 0x1325;
    }
}
#endif

#if N2O_FUNCTION == 0x8002B548
// 0x8002B548
extern s32 D_800719BC;
extern s32 D_800719C0;
extern s32 D_800719CC;
extern s32 D_800719D0;
extern void func_8002723C();
extern void stray_80027268_nop();
extern void func_8002BAD4();

void func_8002B548(void) {
    D_800719C0 = 0;
    D_800719BC = 0;
    D_800719D0 = 0;
    D_800719CC = 0;
    func_8002723C();
    stray_80027268_nop(2, func_8002BAD4);
}
#endif

#if N2O_FUNCTION == 0x8002B594
// 0x8002B594
s32 func_80022118(s32 *);
s32 func_8002723C();
s32 stray_80027268_nop(s32, s32 *);
s32 func_8002A9A8(s32, s32);
extern s32 D_80072624;
extern s32 D_80072630;
extern s32 D_800719BC;
extern s32 D_800719C0;
extern s32 D_800719CC;
extern s32 D_800719D0;
extern s8 D_800719DC;
extern s8 D_800719DD;
extern s8 *D_80071C8C;
extern s32 D_80071CA0;
extern s32 func_8002BAD4;
#define D_8001B718 (*(s8 **)&cd_index_reg_ptr_new)
#define D_8001B724 (*(u8 **)&D_80071C90)
#define D_8001B728 (*(s32 **)&D_80071C94)
#define D_8001B720 D_80071C8C
#define D_8001B730 cd_response_irq_types_new
s32 func_8002B594(void) {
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
    func_80022118(&D_80072624);
    aux26 = &func_8002BAD4;
    aux25 = (s8 *)&D_80071CA0;
    aux21 = aux25;
    {
        func_80022100((s32)&D_80072630, aux21);
        aux20 = (aux24 = 0);
        aux2 = (aux37 = (D_800719DD = aux20));
        aux23 = (D_800719BC = (D_800719C0 = (aux44 = (D_800719DC = aux2))));
        D_800719CC = (D_800719D0 = aux23);
    };
    {
        aux16 = 0;
        func_8002723C();
        stray_80027268_nop(2, aux26);
        aux6 = (*D_8001B718 = (unsigned long)1);
        aux42 = (s8 *)(&D_8001B730);
        aux4 = 2;
        aux29 = aux6;
        aux30 = (aux41 = aux42);
        aux12 = aux30;
        aux15 = *D_8001B724;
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
                        *D_8001B718 = 1;
                        *D_8001B724 = (unsigned char)7;
                        *D_8001B720 = 7;
                    }
                } while (7 & (*D_8001B724));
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
        aux25 = D_8001B718;
        aux29 = (aux35 = 0U);
        aux9 = aux12;
        *aux7 = 2;
        *aux25 = 0;
        *D_8001B724 = (aux16 = 0);
        aux35++;
        aux35--;
        *D_8001B728 = 0x1325;
        func_8002AEF0(1, aux13 = aux35 * 0, 0, 0);
        aux17 = aux32;
        aux19 = 0;
        if (0x10 & D_800719CC) {

            if (aux7 = D_8001B724) {
                func_8002AEF0(aux13 = 1, aux16, 0, 0);
            } else {
                func_8002AEF0(1, aux19, 0, 0);
            }
        }
        aux23 = (int)0xC;
        aux29 = aux23;
        aux44 = func_8002AEF0(0xA, 0, 0, 0);
        aux33 = aux12;
        if (aux44 == 0) {
            aux15 = 0;
            aux29 = func_8002AEF0(aux29, aux15, aux15, aux15);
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
                if (2 == func_8002A9A8(aux35, 0)) {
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
            D_800719CC++;
            D_800719CC--;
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

#if N2O_FUNCTION == 0x8002B774
// 0x8002B774
s32 vsync_overlay_new(s32);
void func_80022118(void *);

void func_8002B384(void);

extern u8 D_800719DD;
extern char *D_800719E4[];
extern char *D_80071A64[];
#define STATUS_BYTES ((volatile u8 *)&cd_response_irq_types_new)
extern char D_80072534[];
extern char D_80072544[];
extern char D_8007263C[];
extern volatile s32 D_80072AA0;
extern s32 D_80072AA4;
extern char *D_80072AA8;
s32 cd_data_sync_overlay_new(s32 mode) {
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
    D_80072AA0 = vsync_overlay_new(-1) + 0x3C0;
    lim = 0x3C0000;
    cmd = D_800719E4;
    st = STATUS_BYTES;
    intr_s = D_80071A64;
    D_80072AA4 = 0;
    D_80072AA8 = D_8007263C;
    while (1) {
        if ((D_80072AA0 < vsync_overlay_new(-1)) || ((cnt = D_80072AA4, old = cnt++, D_80072AA4 = cnt, old > lim))) {
            func_80022118(D_80072534);
            ptr = &D_80072AA8;
            x = st[0];
            y = st[1];
            z = intr_s[y];
            func_80022100((s32)D_80072544, *ptr, cmd[D_800719DD], intr_s[x], z);
            func_8002B384();
            ret = -1;
        } else {
            ret = 0;
        }
        if (ret) {
            return -1;
        }
        if ((*D_80071CC8) & 0x1000000) {
            if (mode) {
                return 1;
            }
        } else {
            return 0;
        }
    }
}
#endif

#if N2O_FUNCTION == 0x8002B8DC
// 0x8002B8DC
extern vu8 *cd_index_reg_ptr_new;
extern vu8 *D_80071C90;
extern vu32 *D_80071C94;
extern vu32 *D_80071CB8;
extern vu32 *D_80071CBC;
extern vu32 *D_80071CC0;
extern vu32 *D_80071CC4;
extern vu32 *D_80071CC8;

s32 func_8002B8DC(s32 arg0, s32 arg1) {
    *cd_index_reg_ptr_new = 0;
    *D_80071C90 = 0x80;
    *D_80071CB8 = 0x20943;
    *D_80071C94 = 0x1323;
    *D_80071CBC |= 0x8000;
    *D_80071CC0 = arg0;
    *D_80071CC4 = arg1 | 0x10000;
    while (!(*cd_index_reg_ptr_new & 0x40)) {
    }
    *D_80071CC8 = 0x11000000;
    if (*D_80071CC8 & 0x1000000) {
        do {
        } while (*D_80071CC8 & 0x1000000);
    }
    *D_80071C94 = 0x1325;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8002B9DC
// 0x8002B9DC
s32 func_8002B9DC(s32 a0, s32 a1) {
    vu32 sp;
    *cd_index_reg_ptr_new = 0;
    *D_80071C90 = 0x80;
    *D_80071CB8 = 0x21020843;
    *D_80071C94 = 0x1325;
    *D_80071CBC |= 0x8000;
    *D_80071CC0 = a0;
    *D_80071CC4 = a1 | 0x10000;
    while (!(*cd_index_reg_ptr_new & 0x40)) {
    }
    *D_80071CC8 = 0x11400100;
    sp = *D_80071CC8;
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8002BAD4
// 0x8002BAD4
extern u8 D_80071C9D[];
extern void (*D_800719C0)(s32, void *);
extern void (*D_800719BC)(s32, void *);
extern char D_80072A90[];
extern char D_80072A88[];
extern s32 func_8002A44C(void);

void func_8002BAD4(void) {
    s32 r;
    u8 m;
    u8 *p;
    u8 *q;

    m = *cd_index_reg_ptr_new & 3;
    p = D_80071C9D;
    q = p - 1;
    while ((r = func_8002A44C()) != 0) {
        if (r & 4) {
            if (D_800719C0 != 0) {
                D_800719C0(*p, D_80072A90);
            }
        }
        if (r & 2) {
            if (D_800719BC != 0) {
                D_800719BC(*q, D_80072A88);
            }
        }
    }
    *cd_index_reg_ptr_new = m;
}
#endif

#if N2O_FUNCTION == 0x8002BBAC
// 0x8002BBAC
/* via=libmatch:exact:owner-alternate-sles-008-09/CdSearchFile */
/* libmatch: identical to owner-alternate-sles-008-09/CdSearchFile (matched), names swapped */
/* Ensure the directory's CD file records are cached; 1 on success, -1 on failure. */
s32 func_8002C20C(s32 directory);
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
extern int D_80071CD8;
extern int D_800719D4;
extern int D_800719C8;
extern char D_80072648[];
extern char D_80072664[];
extern char D_8007267C[];
extern char D_80072698[];
extern char D_800726B8[];
extern char D_800726C4[];
extern Unk016 D_80072AB8[];
int func_8002BEA4();
int func_8002C168(int dir, s8 *name);
int func_8002C20C(int dir);
int func_8002BE84(s8 *a, s8 *b);
int func_80022100();
/* FAKE: permuter temps (new_var) steer register allocation; no-op expressions steer instruction selection/scheduling; register keyword steers allocation; volatile casts of locals/fields force loads/stores */
Unk016 *func_8002BBAC(Unk016 *fp, s8 *name) {
    s8 *p;
    s8 *q;
    s8 buf[16];
    int val;
    int dir;
    int i;
    u8 c;
    int sep;
    int fail;
    if (D_80071CD8 != D_800719D4) {
        if (func_8002BEA4() == 0) {
            return 0;
        }
        D_80071CD8 = D_800719D4;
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
        dir = func_8002C168(dir, buf);
        if (dir == fail) {
            buf[0] = 0;
            break;
        }
        i++;
    } while (i < 8);
out:
    if (i >= 8) {
        if (D_800719C8 > 0) {
            func_80022100(D_80072648, name, i);
        }
        if (i) {
            return 0;
        } else {
            return 0;
        }
    }

    if (buf[0] == 0) {
        if (D_800719C8 > 0) {

            func_80022100(D_80072664, name);
        }
        return 0;
    }
    *q = 0;
    val = dir;
    if (func_8002C20C(val) == 0) {
        if (D_800719C8 > 0) {
            func_80022100(D_8007267C);
        }
        return 0;
    }
    if (D_800719C8 > 1) {
        func_80022100(D_80072698, buf);
    }
    for (i = 0; i < 64; i++) {
        if (D_80072AB8[i].name[0] == 0) {
            break;
        }
        if (func_8002BE84(D_80072AB8[i].name, buf)) {
            if (1 < D_800719C8) {
                func_80022100(D_800726B8, buf);
            }
            *fp = D_80072AB8[i];
            return &D_80072AB8[i];
        }
    }

    if (D_800719C8 > 0) {
        func_80022100(D_800726C4, buf);
    }
    return 0;
}
#endif

#if N2O_FUNCTION == 0x8002BE84
// 0x8002BE84
s32 func_8002C51C(s32, s32, s32);
s32 func_8002BE84(s32 a, s32 b) {
    return func_8002C51C(a, b, 0xC) == 0;
}
#endif

#if N2O_FUNCTION == 0x8002C168
// 0x8002C168
s32 func_80028E1C(s32, void *);

s32 func_8002C168(s32 a, s32 b) {
    s32 i = 0;
    char *q = (char *)func_8007306C + 0x58;
    s32 off = 0;
    for (; i < 0x80; i++) {
        s32 v = *(s32 *)((char *)func_8007306C + 0x50 + off);
        if (v == 0) break;
        if (v == a) {
            if (func_80028E1C(b, q) == 0) { q += 0x2C; return i + 1; }
        }
        q += 0x2C;
        off += 0x2C;
    }
    return -1;
}
#endif

#if N2O_FUNCTION == 0x8002C20C
// 0x8002C20C
typedef struct { s32 v; } __attribute__((packed)) UnalignedWord;
extern s32 D_80071CD4, D_800719C8;
extern char D_800727B4[], D_800727F8[], D_80072814[];
extern u16 D_800727F0;
extern s16 D_800727F4;
extern s8 D_800727F6;
extern u8 D_80072AB8[], D_800746B8[], D_80074EB8[];
extern char D_80073094[];
s32 func_8002C4A8(s32,s32,void*);
void func_80028DDC(void*,void*,u8);
void func_8002A2C8(s32,void*);
s32 func_8002C20C(s32 arg0) {
u8 *s0,*s3,*q; register u8 *s5 __asm__("$21"); register u8 *s4 __asm__("$20"); s32 s1,s2; s32 h,b; UnalignedWord t;
if(arg0==D_80071CD4)return 1;
if(func_8002C4A8(1,*(s32*)(D_80073094+arg0*44),D_800746B8)!=1){
if(D_800719C8>0)func_80022100(D_800727B4); return -1;
}
s0=D_800746B8;
if(D_800719C8>=2)func_80022100(&D_800727D4);
s2=0;
if(s0<s0+0x800){
s5=D_80072AB8;s3=s5+8;s1=0;s4=s5;
while(1){
if(!*s0)break;
t=*(UnalignedWord*)(s0+2);
func_8002A2C8(t.v,s4);
q=s5+4;*(UnalignedWord*)(s1+(s32)q)=*(UnalignedWord*)(s0+10);
switch(s2){
case 0:*(u16*)(s5+8)=D_800727F0;break;
case 1:h=D_800727F4;b=D_800727F6;*(volatile s16*)(s5+32)=h;*(volatile s8*)(s5+34)=b;break;
default:func_80028DDC(s3,s0+33,s0[32]);s3[s0[32]]=0;break;
}
if(D_800719C8>=2)func_80022100(D_800727F8,D_80072AB8[s1],D_80072AB8[s1+1],D_80072AB8[s1+2],*(s32*)(D_80072AB8+s1+4),s3);
s3+=24;s1+=24;s0+=*s0;s4+=24;s2++;
if(s2>=64 || s0>=D_80074EB8)break;
}}
D_80071CD4=arg0;
if(s2<64)D_80072AB8[s2*24+8]=0;
if(D_800719C8>=2)func_80022100(D_80072814,s2);
return 1;
}
#endif

#if N2O_FUNCTION == 0x8002C4A8
// 0x8002C4A8
/* identical to func_80078D48 (matched), with its names changed by decomp.wtf */

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

s32 func_80029E68(s32, s32 *, s32); /* extern */
s32 func_8002A2C8(s32, s32 *);      /* extern */
s32 D_8002CB4C(s32, s32, s32);      /* extern */
s32 func_8002CC4C(s32, s32);        /* extern */

s32 func_8002C4A8(s32 arg0, s32 arg1, s32 arg2) {
    s32 stk1;

    func_8002A2C8(arg1, &stk1);
    func_80029E68(2, &stk1, 0);
    D_8002CB4C(arg0, arg2, 0x80);
    return func_8002CC4C(0, 0) == 0;
}
#endif

#if N2O_FUNCTION == 0x8002C51C
// 0x8002C51C
s32 func_8002C51C(s8 *a, s8 *b, s32 n) {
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

#if N2O_FUNCTION == 0x8002C7FC
// 0x8002C7FC
extern s32 D_80071CE8[];
extern void (*D_80071CE4)(s32,s32);
void func_8002C6A4_part1(void) {
volatile s32 *p = D_80071CE8;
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
func_80029E40(p[9]);
func_80029E54(p[10]);
if(p[12]&1) func_8002A284(p[11]);
func_80029FA4(9,0);
cb=D_80071CE4;
if(cb)cb(2,p[13]);
}
}
#endif

#if N2O_FUNCTION == 0x8002C8C8
// 0x8002C8C8
extern volatile s32 D_80071CE8[];
extern volatile s32 D_80071D18[];
extern volatile s32 D_80071CF4[];
extern char D_80072850[];
extern char D_80072868[];
extern s32 func_80029E40();
extern s32 func_80029E54();
extern s32 func_8002A284();
extern s32 func_80029CBC();
extern s32 func_80029CCC();
extern s32 func_80029CEC();
extern s32 func_80029D64();
extern s32 func_80029E68();
extern s32 func_8002A3CC();
extern s32 func_80022118();
extern void func_8002C59C();
extern void func_8002C7FC();
s32 func_8002C8C8(s32 a0) {
    volatile s32 *p;
    s32 aux1;
    volatile s32 *q;
    volatile s32 *e;
    volatile s32 *e2;
    volatile s32 *cd_error_ptr;
    s32 v;
    volatile s32 *aux2;
    s32 t;
    int aux3;
    u8 buf[4];
    func_80029E40(0);
    func_80029E54(0);
    p = D_80071D18;
    p = (volatile s32 *)(((s32)p) + a0);
    p = (volatile s32 *)(((s32)p) - a0);
    if ((*p) & 1) {
        func_8002A284(0);
    }
    if (func_80029CBC() & 16) {
        v = vsync_overlay_new(-1);
        if (!(v & 63)) {
            func_80022118(D_80072850);
        }
        func_80029FA4(1, 0);
        t = vsync_overlay_new(-1);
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
        func_80022118(D_80072868);
        func_80029E68(9, 0, 0);
        v = func_80029CEC();
        if (!func_80029E68(2, v, 0)) {
            e2 = p - 12;
            e2 = (volatile s32 *)(((s32)e2) + a0);
            e2 = (volatile s32 *)(((s32)e2) - a0);
            aux1 = -1;
            e2[5] = aux1;
            return p[-7];
        }
    }
    func_80029D64();
    q = D_80071CF4;
    q = (volatile s32 *)(((s32)q) + a0);
    q = (volatile s32 *)(((s32)q) - a0);
    buf[0] = (aux3 = *q);
    aux3 = aux3 & 255;
    if ((aux3 != func_80029CCC()) || a0) {
        if (!func_80029E68(14, buf, 0)) {
            e = q - 3;
            e = (volatile s32 *)(((s32)e) + aux3);
            e = (volatile s32 *)(((s32)e) - aux3);
            aux1 = -1;
            e[5] = aux1;
            return e[5];
        }
    }
    v = func_8002A3CC(func_80029CEC());
    p = D_80071CE8;
    p = (volatile s32 *)(((s32)p) + v);
    ((volatile s32 *)(((s32)p) - v))[8] = v;
    func_80029E54(func_8002C59C);
    aux2 = (volatile s32 *)(((s32)p) - v);
    if (aux2[12] & 1) {
        func_8002A284(func_8002C7FC);
    }
    aux2[2] = aux2[1];
    func_80029FA4(6, 0);
    aux2[5] = aux2[0];
    aux2[6] = vsync_overlay_new(-1);
    return aux2[5];
}
#endif

#if N2O_FUNCTION == 0x8002CAB8
// 0x8002CAB8
extern void func_80071D0C(void);
void func_8002CAB8(void)
{
  s32 *p = (s32 *) (((u8 *) func_80071D0C) + 12);
  s32 *q;
  if ((*p) & 1)
  {
    func_8002A2A8(0);
    q = p - 12;
  }
  else
  {
    q = p - 12;
  }
  q[5] = 0;
  func_80029E40(p[-3]);
  func_80029E54(p[-2]);
  if ((*p) & 1)
  {
    p = q;
    func_8002A284(p[11]);
  }
  func_80029FA4(9, 0);
}
#endif

#if N2O_FUNCTION == 0x8002CB4C
// 0x8002CB4C
extern volatile s32 D_80071CE8[];
s32 func_80029CBC(void);
s32 func_80029E40(s32);
s32 func_80029E54(s32);
s32 func_8002A284(s32);
s32 func_8002A0D8(s32, s32, s32);
s32 func_8002C8C8(s32);

#define HIDE(x, v) x = (volatile s32 *)((s32)x + v); x = (volatile s32 *)((s32)x - v)

s32 func_8002CB4C(s32 a, s32 b, s32 c)
{
    volatile s32 *p;
    volatile s32 *r;
    s32 m;
    s32 v;

    p = D_80071CE8;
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
    m = (s32)D_80071CE8;
    m += b;
    m -= b;
    ((volatile s32 *)m)[4] = v;
done:
    r = D_80071CE8;
    HIDE(r, (s32)p);
    r[3] |= 0x20;
    r[1] = b;
    r[0] = a;
    r[9] = func_80029E40(0);
    r[10] = func_80029E54(0);
    if (r[12] & 1) {
        r[11] = func_8002A284(0);
    }
    r[7] = vsync_overlay_new(-1);
    if (func_80029CBC() & 0xE0) {
        func_8002A0D8(9, 0, 0);
    }
    return func_8002C8C8(0) > 0;
}
#endif

#if N2O_FUNCTION == 0x8002CC4C
// 0x8002CC4C
extern void func_80029E20(s32,s32);
extern void func_8002C8C8(s32);
extern s32 func_80071CFC[];
s32 func_8002CC4C(s32 arg0,s32 arg1) {
s32 *p=&func_80071CFC[2]; s32 r;
do {r=-1;
if(vsync_overlay_new(-1)<=p[0]+0x4B0){
if(p[-2]<0 || vsync_overlay_new(-1)>p[-1]+0x3C){
func_8002C8C8(1);r=p[-7];
}else r=p[-2];
}
}while(arg0==0 && r>0);
func_80029E20(1,arg1);return r;
}
#endif

#if N2O_FUNCTION == 0x8002CD14
// 0x8002CD14
extern s32 D_80071CE4;

s32 exchange_cd_control_word(s32 arg0) {
    s32 temp_v0;

    temp_v0 = D_80071CE4;
    D_80071CE4 = arg0;
    return temp_v0;
}
#endif

#if N2O_FUNCTION == 0x8002CDFC
// 0x8002CDFC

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

M2C_UNK func_8002D10C(M2C_UNK, s32);                /* extern */
extern M2C_UNK func_80074C98;
extern M2C_UNK func_80076708;

void func_8002CDFC(void) {
    M2C_FIELD(&func_80076708, s32 *, 0x28) = 0;
    M2C_FIELD(&func_80076708, s32 *, 0x24) = 0;
    M2C_FIELD(&func_80076708, s32 *, 0x20) = 0;
    M2C_FIELD(&func_80074C98, s32 *, 0x27C) = 0;
    func_8002D10C(0, M2C_FIELD(&func_80076708, s32 *, 0x44));
    M2C_FIELD(&func_80074C98, s32 *, 0x258) = 0;
    M2C_FIELD(&func_80074C98, s16 *, 0x244) = 0;
    M2C_FIELD(&func_80074C98, s32 *, 0x240) = 0;
}
#endif

#if N2O_FUNCTION == 0x8002CE5C
// 0x8002CE5C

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

M2C_UNK D_8002F030(M2C_UNK);                        /* extern */
M2C_UNK D_8002F058(M2C_UNK);                        /* extern */
M2C_UNK func_8002359C_syscall();                            /* extern */
M2C_UNK func_800235AC_syscall();                            /* extern */
M2C_UNK func_80029E54(M2C_UNK);                     /* extern */
M2C_UNK func_8002A284(M2C_UNK);                     /* extern */
extern M2C_UNK func_80071670;
extern M2C_UNK func_80071D2C;
extern M2C_UNK func_80071D3C;

void func_8002CE5C(void) {
    func_8002359C_syscall();
    if (M2C_FIELD(&func_80071670, s32 *, 0x370) == 1) {
        D_8002F058(0);
        D_8002F030(0);
    } else {
        func_8002A284(0);
        func_80029E54(0);
    }
    *M2C_FIELD(&func_80071D2C, s8 **, 8) = 0;
    *M2C_FIELD(&func_80071D3C, s8 **, 4) = 0;
    func_800235AC_syscall();
}
#endif

#if N2O_FUNCTION == 0x8002CEDC
// 0x8002CEDC
typedef struct { u8 pad[0x20]; s32 a; s32 idx; u8 pad2[0x18]; u8 *tbl; } Unk236;
typedef struct { u8 pad[0x220]; Unk194 u; s32 v; u8 pad2[0x24]; s32 w; void (*fn)(void); u8 pad3[0x28]; s32 z; } Unk235;
extern Unk235 func_80074C98;
extern Unk236 func_80076708;
void func_8002CEDC(void) {
    u8 *p = func_80076708.tbl + (func_80076708.idx << 5);
    *(s16 *)p = 2;
    func_80074C98.u = *(Unk194 *)(p + 0x1C);
    func_80074C98.v = *(s32 *)(p + 8);
    func_80076708.idx = func_80076708.a;
    if (func_80074C98.fn != NULL) {
        func_80074C98.fn();
    }
    func_80074C98.z = 0;
}
#endif

#if N2O_FUNCTION == 0x8002CF68
// 0x8002CF68
extern s32 D_80074EB8;
extern s32 D_80074EBC;
extern s32 D_80074EE4;
s32 func_8002A3CC(void *);
void func_8002A2C8(s32, s32);

s32 func_8002CF68(s32 arg0) {
    s32 r;
    if (D_80074EE4 == 0) {
        func_8002A2C8(func_8002A3CC(&D_80074EB8) + 1, arg0);
        r = D_80074EBC;
    } else {
        r = -1;
    }
    return r;
}
#endif

#if N2O_FUNCTION == 0x8002CFCC
// 0x8002CFCC
extern void func_8002D20C(s32);
extern s32 func_80076708[];
extern s32 func_80074C98[688];
extern s32 func_8007289C[632];

void func_8002CFCC(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    func_8002D20C(1);
    func_80076708[12] = 0;
    func_80074C98[148] = arg3;
    func_80074C98[146] = arg0 & 1;
    func_80074C98[158] = 0;
    func_80074C98[156] = 0;
    ((s16 *)func_80074C98)[0x122] = 0;
    func_80074C98[144] = 0;
    func_80074C98[149] = arg4;
}

s32 func_8002DD1C(s32 arg0) {
    s32 temp = func_8007289C[0x19];

    func_8007289C[0x19] = arg0;
    return temp;
}
#endif

#if N2O_FUNCTION == 0x8002D05C
// 0x8002D05C
typedef struct {
    s16 a, b, c;
    u16 n;
} Unk033;
s32 func_8002D05C(s32 arg0) {
    Unk033 *e;
    s32 temp, idx, i;
    s16 n;
    s16 a;
    u16 un;
    temp = (arg0 - (s32)(D_80076748 + (D_8007674C << 5))) >> 2;
    idx = temp / 504;
    e = (Unk033 *)(D_80076748 + (idx << 5));
    a = e->a;
    un = e->n;
    if (a == 4) {
        n = (s16)un;
        i = 0;
        if (n > 0) {
            do {
                *(s16 *)(D_80076748 + ((i + idx) << 5)) = 0;
                i++;
            } while (i < n);
        }
        D_80076730 = i + idx;
        return 0;
    }
    return 1;
}
#endif

#if N2O_FUNCTION == 0x8002D10C
// 0x8002D10C
extern s32 func_80076708;
#define ENTRIES (*(s8 **)((s8 *)&func_80076708 + 0x40))

void func_8002D10C(s32 arg0, u32 arg1) {
    u32 i = 0;

    if (arg1 != 0) {
        do {
            s32 off = (i++ + arg0) * 0x20;
            *(s32 *)(off + ENTRIES) = 0;
        } while (i < arg1);
    }
}
#endif

#if N2O_FUNCTION == 0x8002D20C
// 0x8002D20C
extern s32 func_80074C98;
extern s32 func_80076708;

void func_8002D20C(s32 arg0, s32 arg1, s32 arg2) {
    *(s32 *)(((s8 *)&func_80076708) + 0x38) = arg0;
    *(s32 *)(((s8 *)&func_80074C98) + 0x274) = arg1;
    *(s32 *)(((s8 *)&func_80076708) + 0x34) = arg2;
}
#endif

#if N2O_FUNCTION == 0x8002D22C
// 0x8002D22C
typedef void (*FnPtr)(void);

#define F_S32(base, off) (*(s32 *)((u8 *)&(base) + (off)))
#define F_U32(base, off) (*(u32 *)((u8 *)&(base) + (off)))
#define F_S16(base, off) (*(s16 *)((u8 *)&(base) + (off)))
#define F_U16(base, off) (*(u16 *)((u8 *)&(base) + (off)))
#define F_PTR(base, t, off) (*(t *)((u8 *)&(base) + (off)))

extern s32 func_80071D9C;
extern s32 func_80071DAC;
extern s32 func_80071DBC;
extern s32 func_80074C98;
extern s32 func_80076708;

extern s32 func_80029E20(s32, void *);
extern void func_8002CEDC(void);
extern void func_8002D10C(s32, u32);
extern void func_8002DB48(void *, void *, u32, s32);
extern void func_8002DB74(s32, void *, s32, u32, u32, s32, s32);

void cd_stream_interrupt_handler(void) {
    vu16 pad20;
    vu16 stk1;
    vu16 stk2;
    u8 stk3[8];
    u8 stk4[8];
    u32 i;
    u32 t0;

    if (F_S32(func_80074C98, 0x27C) == 1) {
        return;
    }
    if (F_S32(func_80074C98, 0x248) != 0) {
        if (*F_PTR(func_80071DBC, vu32 *, 8) & 0x01000000) {
            F_S32(func_80074C98, 0x258) = 1;
            if (F_S32(func_80076708, 0x30) != 0) {
                F_S32(func_80074C98, 0x28C)++;
            }
            F_S32(func_80071DBC, 0x30) = 1;
            return;
        }
    }

    if (func_80029E20(1, stk4) == 5) {
        return;
    }

    stk1 = stk4[0];
    stk2 = stk4[1];
    if (stk1 & 4) {
        F_S32(func_80071DBC, 0x30) = 3;
        return;
    }

    F_PTR(func_80074C98, u8 *, 0x230) = F_PTR(func_80076708, u8 *, 0x40) + (F_S32(func_80076708, 0x20) << 5);
    if (*F_PTR(func_80074C98, u16 *, 0x230) != 0) {
        if (F_S32(func_80076708, 0x30) != 0) {
            F_S32(func_80074C98, 0x28C)++;
        }
        F_S32(func_80071DBC, 0x30) = 4;
        return;
    }

    *F_PTR(func_80071D9C, vu8 *, 8) = 0;
    *F_PTR(func_80071DAC, vu8 *, 4) = 0;
    *F_PTR(func_80071D9C, vu8 *, 8) = 0;
    *F_PTR(func_80071DAC, vu8 *, 4) = 0x80;
    *F_PTR(func_80071DAC, vu32 *, 8) = 0x20943;
    *F_PTR(func_80071DAC, vu32 *, 0xC) = 0x1323;

    i = 0;
    if (F_S32(func_80074C98, 0x24C) == 0) {
        u8 *base = stk3;
        for (; i < 4; i++) {
            u8 c = *F_PTR(func_80071DAC, vu8 *, 0);
            u8 *dst = base;
            dst += i;
            *dst = c;
        }
        for (i = 0; i < 8; i++) {
            *F_PTR(func_80071DAC, vu8 *, 0);
        }
    }

    t0 = 0x11000000;
    if (F_S32(func_80076708, 0x30) != 0) {
        func_8002DB48(F_PTR(func_80074C98, void *, 0x230),
                      (u8 *)F_S32(func_80076708, 0x30) + (F_S32(func_80074C98, 0x28C) << 11), 8, 0);
    } else {
        func_8002DB74(3, F_PTR(func_80074C98, void *, 0x230), 0, 8, t0, 0, 0);
    }

    while (*F_PTR(func_80071DBC, vu32 *, 0x18) & 0x01000000) {
    }

    {
        u32 mode = 0x20843;
        u8 *packet = F_PTR(func_80074C98, u8 *, 0x230);
        vu32 *reg = F_PTR(func_80071DAC, vu32 *, 8);
        *(Unk194 *)(packet + 0x1C) = *(Unk194 *)stk3;
        *reg = mode;
    }
    *F_PTR(func_80071DAC, vu32 *, 0xC) = 0x1325;

    if (F_S32(func_80076708, 0x38) == 1 && F_S32(func_80074C98, 0x274) != 0) {
        if (F_S32(func_80074C98, 0x274) != F_PTR(func_80074C98, u16 *, 0x230)[4]) {
            F_PTR(func_80074C98, u16 *, 0x230)[0] = 0;
            if (F_S32(func_80076708, 0x30) != 0) {
                F_S32(func_80074C98, 0x28C)++;
            }
            return;
        }
        F_S32(func_80076708, 0x38) = 0;
    }

    {
        u16 *p = F_PTR(func_80074C98, u16 *, 0x230);
        if (p[0] != 0x160 || ((p[1] >> 10) & 0x1F) != F_U32(func_80074C98, 0x278)) {
            if (F_S32(func_80076708, 0x30) != 0) {
                F_S32(func_80074C98, 0x28C) = 0;
            } else {
                (void)*(vu16 *)p;
            }
            F_S32(func_80071DBC, 0x30) = 5;
            *F_PTR(func_80074C98, u16 *, 0x230) = 0;
            return;
        }

        if (F_S16(func_80074C98, 0x244) != p[2] ||
            (F_S32(func_80074C98, 0x240) != 0 && F_S32(func_80074C98, 0x240) != p[4])) {
            F_S32(func_80074C98, 0x240) = 0;
            F_S16(func_80074C98, 0x244) = 0;
            func_8002D10C(F_S32(func_80076708, 0x24), F_S32(func_80076708, 0x20) - F_S32(func_80076708, 0x24));
            F_S32(func_80076708, 0x20) = F_S32(func_80076708, 0x24);
            *F_PTR(func_80074C98, u16 *, 0x230) = 0;
            if (F_S32(func_80076708, 0x30) != 0) {
                F_S32(func_80074C98, 0x28C)++;
            }
            F_S32(func_80071DBC, 0x30) = 6;
            return;
        }
    }

    {
        u16 *p = F_PTR(func_80074C98, u16 *, 0x230);
        if (p[2] == 0) {
            u16 id = p[4];
            F_S16(func_80074C98, 0x244) = 0;
            F_S32(func_80074C98, 0x240) = id;
            if (F_U32(func_80076708, 0x34) != 0 && id >= F_U32(func_80076708, 0x34)) {
                F_S32(func_80074C98, 0x240) = 0;
                F_S16(func_80074C98, 0x244) = 0;
                func_8002D10C(F_S32(func_80076708, 0x24), F_S32(func_80076708, 0x20) - F_S32(func_80076708, 0x24));
                F_S32(func_80076708, 0x20) = F_S32(func_80076708, 0x24);
                *F_PTR(func_80074C98, u16 *, 0x230) = 0;
                F_S32(func_80076708, 0x38) = 1;
                if (F_PTR(func_80074C98, FnPtr, 0x254) != NULL) {
                    F_PTR(func_80074C98, FnPtr, 0x254)();
                }
                if (F_S32(func_80076708, 0x30) != 0) {
                    F_S32(func_80074C98, 0x28C)++;
                }
                F_S32(func_80071DBC, 0x30) = 7;
                return;
            }
            if ((u32)(F_S32(func_80076708, 0x44) - F_S32(func_80076708, 0x20) - 1) <
                F_PTR(func_80074C98, u16 *, 0x230)[3]) {
                if (F_S32(func_80076708, 0x34) == 0) {
                    F_PTR(func_80074C98, u16 *, 0x230)[0] = 1;
                    F_S32(func_80076708, 0x38) = 1;
                    if (F_PTR(func_80074C98, FnPtr, 0x254) != NULL) {
                        F_PTR(func_80074C98, FnPtr, 0x254)();
                    }
                    if (F_S32(func_80076708, 0x30) != 0) {
                        F_S32(func_80074C98, 0x28C)++;
                    }
                    F_S32(func_80071DBC, 0x30) = 8;
                    return;
                }
                if (*F_PTR(func_80076708, s16 *, 0x40) != 0) {
                    F_PTR(func_80074C98, u16 *, 0x230)[0] = 0;
                    if (F_S32(func_80076708, 0x30) != 0) {
                        F_S32(func_80074C98, 0x28C)++;
                    }
                    F_S32(func_80071DBC, 0x30) = 9;
                    return;
                }
                {
                    u32 *dst;
                    u32 *src;
                    F_PTR(func_80074C98, u16 *, 0x230)[0] = 1;
                    dst = F_PTR(func_80076708, u32 *, 0x40);
                    src = F_PTR(func_80074C98, u32 *, 0x230);
                    i = 0;
                    F_S32(func_80076708, 0x20) = 0;
                    for (; i < 8; i++) {
                        *dst++ = *src++;
                    }
                    F_PTR(func_80074C98, u32 *, 0x230) = F_PTR(func_80076708, u32 *, 0x40);
                }
            }
            F_S32(func_80076708, 0x24) = F_S32(func_80076708, 0x20);
        }
    }

    F_S32(func_80071DBC, 0x30) = 0xA;
    F_U16(func_80074C98, 0x244) += 1;
    F_PTR(func_80076708, u8 *, 0x3C) =
        F_PTR(func_80076708, u8 *, 0x40) + (F_S32(func_80076708, 0x44) << 5) + (F_S32(func_80076708, 0x20) * 0x7E0);

    if (F_S32(func_80074C98, 0x248) != 0) {
        t0 = 0x11000000;
        *F_PTR(func_80071DAC, vu32 *, 8) = 0x20943;
        *F_PTR(func_80071DAC, vu32 *, 0xC) = 0x1323;
    } else {
        u32 mode = 0x21020843;
        t0 = 0x11400100;
        *F_PTR(func_80071DAC, vu32 *, 8) = mode;
    }

    {
        u16 *p = F_PTR(func_80074C98, u16 *, 0x230);
        if (p[3] - 1 == p[2]) {
            F_S32(func_80074C98, 0x27C) = 1;
            if (F_S32(func_80076708, 0x30) != 0) {
                func_8002DB48(F_PTR(func_80076708, void *, 0x3C),
                              (u8 *)F_S32(func_80076708, 0x30) + (F_S32(func_80074C98, 0x28C) << 11) + 0x20, 0x1F8, 1);
                F_S32(func_80074C98, 0x28C)++;
            } else {
                func_8002DB74(3, F_PTR(func_80076708, void *, 0x3C), 0, 0x1F8, t0, 1, 0);
            }
            F_S16(func_80074C98, 0x244) = 0;
            F_S32(func_80074C98, 0x240) = 0;
            F_S32(func_80074C98, 0x278) = F_S32(func_80074C98, 0x270);
        } else {
            if (F_S32(func_80076708, 0x30) != 0) {
                func_8002DB48(F_PTR(func_80076708, void *, 0x3C),
                              (u8 *)F_S32(func_80076708, 0x30) + (F_S32(func_80074C98, 0x28C) << 11) + 0x20, 0x1F8, 0);
                F_S32(func_80074C98, 0x28C)++;
            } else {
                func_8002DB74(3, F_PTR(func_80076708, void *, 0x3C), 0, 0x1F8, t0, 0, 0);
            }
        }
    }

    *F_PTR(func_80071DAC, vu32 *, 0xC) = 0x1325;
    *F_PTR(func_80074C98, u16 *, 0x230) = 3;
    F_S32(func_80076708, 0x20)++;
    if (F_S32(func_80076708, 0x30) != 0 && F_S32(func_80074C98, 0x27C) != 0) {
        func_8002CEDC();
    }
}
#endif

#if N2O_FUNCTION == 0x8002DB48
// 0x8002DB48
extern s32 func_80076708;
#define ENTRIES (*(s8 **)((s8 *)&func_80076708 + 0x40))

void func_8002D10C(s32 arg0, u32 arg1) {
    u32 i;
    for (i = 0; i < arg1; i++) {
        *(s32 *)(ENTRIES + (arg0 + i) * 0x20) = 0;
    }
}

void func_8002DB48(s32 *arg0, s32 *arg1, u32 arg2) {
    s32 *val1 = arg0;
    s32 *val2 = arg1;
    u32 val3 = 0;
    if (arg2 != 0) {
        do {
            s32 temp = *val2;
            val2 += 1;
            val3 += 1;
            *val1 = temp;
            val1 += 1;
        } while (val3 < arg2);
    }
}
#endif

#if N2O_FUNCTION == 0x8002DD1C
// 0x8002DD1C
extern s32 D_80072900;
s32 func_8002DD1C(s32 arg0) {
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
        val7 = (val7 = (unsigned int)D_80072900);

        tmp1 = val7;

    } else {
        val7 = (val7 = D_80072900);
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
    D_80072900 = val8;
    val4 = val2;
    val8 = val4;
    val6 = val8;
    val10 = val6;
    return val7 = val10;
}
#endif

#if N2O_FUNCTION == 0x8002DD34
// 0x8002DD34
/* via=libmatch:same:slus-00637/func_8007CD44 */
/* libmatch: identical to slus-00637/func_8007CD44 (matched), names swapped */
extern void *D_80071E24;
extern s32 D_800728D8;

/* FAKE: volatile locals force loads/stores */
void func_8002DD34(void)
{
    volatile s16 *p = (volatile s16 *)D_80071E24;
    p[5] = 0x40;
    p[7] = 0x88;
    p[4] = 0xD;
    p[5] = 0;
    func_8002DDA8(0xA);
    p[5] = 2;
    func_8002DDA8(0xA);
    p[5] = 0x2002;
    func_8002DDA8(0xA);
    p[5] = 0;
    D_800728D8 = 0;
}
#endif

#if N2O_FUNCTION == 0x8002DDA8
// 0x8002DDA8
void func_8002DDA8(volatile s32 n)
{
    s32 v;
    v = n;
    n = n - 1;
    while (v != 0) {
        v = n;
        n = n - 1;
    }
}
#endif

#if N2O_FUNCTION == 0x8002ED20
// 0x8002ED20
extern char func_8002EC48[];
extern char func_8002ECD8[];
extern s32 D_800728C0, D_800728C4, D_800728C8, D_800728CC;

void func_8002ED20(void) {
    D_800728C4 = (s32)func_8002EC48;
    D_800728C8 = (s32)func_8002ECD8;
    D_800728C0 = 0;
    D_800728CC = 0;
}
#endif

#if N2O_FUNCTION == 0x8002EE1C
// 0x8002EE1C
extern volatile s32 *D_80071E28;
void func_8002DD34(void);
s32 func_8002359C_syscall(void);
s32 func_8002EFDC(s32, void *);
s32 func_8002EFCC(s32, void *);
s32 func_8002DD1C(s32);
s32 func_8002722C(s32, s32);
s32 func_800235AC_syscall(void);
s32 func_8002EE1C(void)
{
    volatile s32 *p;
    func_8002DD34();
    func_8002359C_syscall();
    func_8002EFDC(1, &func_8007289C[9]);
    func_8002EFCC(1, &func_8007289C[9]);
    p = D_80071E28;
    p[0] = -2;
    p[1] |= 1;
    func_8002DD1C(0);
    func_8002722C(3, 0);
    func_800235AC_syscall();
    return 1;
}
#endif

#if N2O_FUNCTION == 0x8002EE9C
// 0x8002EE9C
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

M2C_UNK func_8002359C_syscall();                    /* extern */
M2C_UNK func_800235AC_syscall();                    /* extern */
M2C_UNK func_8002722C(M2C_UNK, M2C_UNK);            /* extern */
M2C_UNK func_8002EFDC(M2C_UNK, s32 *);              /* extern */

void func_8002EE9C(void) {
    func_8002359C_syscall();
    func_8002722C(3, 1);
    func_8002EFDC(1, &func_8007289C[9]);
    func_800235AC_syscall();
}
#endif

#if N2O_FUNCTION == 0x8002EEE0
// 0x8002EEE0
/* v1.00 regvar $14 to force addiu $t6 like target */
void func_8002EEE0(void) {
    register s32 v __asm__("$14");
    v = 1;
    func_8007289C[0xD] = v;
}
#endif

#if N2O_FUNCTION == 0x8002EEF0
// 0x8002EEF0
void func_8002EEF0(void) {
    func_8007289C[0xD] = 0;
}
#endif

#if N2O_FUNCTION == 0x8002EEFC
// 0x8002EEFC
/* cc-variant: slots */

#ifndef M2C_DEFINES
#define M2C_DEFINES
#define M2C_FIELD(expr, type_ptr, offset) (*(type_ptr)((s8 *)(expr) + (offset)))
#define M2C_BITWISE(type, expr) ((type)(expr))

#define M2C_CARRY 0
#define M2C_OVERFLOW(a) (0)
#endif

void func_8002EEFC(void) {
    ((s32(*)(void))func_8002ED54)();
}
#endif

#if N2O_FUNCTION == 0x8002EF1C
// 0x8002EF1C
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

M2C_UNK func_8002EE1C();                            /* extern */

void func_8002EF1C(void) {
    func_8002EE1C();
}
#endif

#if N2O_FUNCTION == 0x8002EF3C
// 0x8002EF3C
/* cc-variant: slots */
extern s32 func_8002EE9C();
void func_8002EF3C(void) { func_8002EE9C(); }
#endif

#if N2O_FUNCTION == 0x8002EF7C
// 0x8002EF7C
/* cc-variant: slots */
void func_8002EF7C(void) {
    func_8002EEE0();
}
#endif

#if N2O_FUNCTION == 0x8002EF9C
// 0x8002EF9C
/* cc-variant: slots */
void func_8002EF9C(void) {
    func_8002EEF0();
}
#endif

#if N2O_FUNCTION == 0x8002EFCC
// 0x8002EFCC
/* via=libmatch:exact:scus-94579/func_80058C40 */
/* libmatch: identical to scus-94579/func_80058C40 (matched), names swapped */
register int sel __asm__("$9");
register void *ent __asm__("$10");
void func_8002EFCC(void) { ent = (void *)0xC0; sel = 0x2; goto *ent; }
#endif

#if N2O_FUNCTION == 0x8002EFDC
// 0x8002EFDC
register int bios_selector __asm__("$9");
register void *bios_entry __asm__("$10");
void func_8002EFDC(void) { bios_entry=(void *)0xC0; bios_selector=0x3; goto *bios_entry; }
#endif

#if N2O_FUNCTION == 0x8002EFEC
// 0x8002EFEC
char *func_8002EFEC(char *s, int n) {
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

s32 func_8002F01C(s32 a) {
    s32 *p = (s32 *)0x80074F18;
    s32 old = *p;
    *p = a;
    return old;
}
#endif

#if N2O_FUNCTION == 0x8002F01C
// 0x8002F01C
extern char D_80074C98[];
s32 func_8002F01C(s32 a) {
    s32 *p = (s32 *)(D_80074C98 + 0x280);
    s32 t = *p;
    *p = a;
    return t;
}
#endif
