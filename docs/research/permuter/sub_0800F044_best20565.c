
typedef int __int32_t;
typedef unsigned int __uint32_t;
typedef long int ptrdiff_t;
typedef unsigned long int size_t;
typedef int wchar_t;
void *memchr(const void *, int, size_t);
int memcmp(const void *, const void *, size_t);
void *memcpy(void *, const void *, size_t);
void *memmove(void *, const void *, size_t);
void *memset(void *, int, size_t);
char *strcat(char *, const char *);
char *strchr(const char *, int);
int strcmp(const char *, const char *);
int strcoll(const char *, const char *);
char *strcpy(char *, const char *);
size_t strcspn(const char *, const char *);
char *strerror(int);
size_t strlen(const char *);
char *strncat(char *, const char *, size_t);
int strncmp(const char *, const char *, size_t);
char *strncpy(char *, const char *, size_t);
char *strpbrk(const char *, const char *);
char *strrchr(const char *, int);
size_t strspn(const char *, const char *);
char *strstr(const char *, const char *);
char *strtok(char *, const char *);
size_t strxfrm(char *, const char *, size_t);
char *strtok_r(char *, const char *, char **);
int bcmp(const char *, const char *, size_t);
void bcopy(const char *, char *, size_t);
void bzero(char *, size_t);
int ffs(int);
char *index(const char *, int);
void *memccpy(void *, const void *, int, size_t);
char *rindex(const char *, int);
int strcasecmp(const char *, const char *);
char *strdup(const char *);
int strncasecmp(const char *, const char *, size_t);
char *strsep(char **, const char *);
char *strlwr(char *);
char *strupr(char *);
typedef signed char int8_t;
typedef short int16_t;
typedef int int32_t;
typedef long long int64_t;
typedef unsigned char uint8_t;
typedef unsigned short uint16_t;
typedef unsigned int uint32_t;
typedef unsigned long long uint64_t;
typedef signed char int_least8_t;
typedef short int_least16_t;
typedef int int_least32_t;
typedef long long int_least64_t;
typedef unsigned char uint_least8_t;
typedef unsigned short uint_least16_t;
typedef unsigned int uint_least32_t;
typedef unsigned long long uint_least64_t;
typedef int int_fast8_t;
typedef int int_fast16_t;
typedef int int_fast32_t;
typedef long long int_fast64_t;
typedef unsigned int uint_fast8_t;
typedef unsigned int uint_fast16_t;
typedef unsigned int uint_fast32_t;
typedef unsigned long long uint_fast64_t;
typedef int intptr_t;
typedef unsigned int uintptr_t;
typedef long long intmax_t;
typedef unsigned long long uintmax_t;
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;
typedef int8_t s8;
typedef int16_t s16;
typedef int32_t s32;
typedef int64_t s64;
typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile u64 vu64;
typedef volatile s8 vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;
typedef volatile s64 vs64;
typedef float f32;
typedef double f64;
typedef u8 bool8;
typedef u16 bool16;
typedef u32 bool32;
struct BgCnt
{
  u16 priority : 2;
  u16 charBaseBlock : 2;
  u16 dummy : 2;
  u16 mosaic : 1;
  u16 palettes : 1;
  u16 screenBaseBlock : 5;
  u16 areaOverflowMode : 1;
  u16 screenSize : 2;
};
typedef volatile struct BgCnt vBgCnt;
struct PlttData
{
  u16 r : 5;
  u16 g : 5;
  u16 b : 5;
  u16 unused_15 : 1;
};
typedef union 
{
  struct 
  {
    u32 y : 8;
    u32 affineMode : 2;
    u32 objMode : 2;
    u32 mosaic : 1;
    u32 bpp : 1;
    u32 shape : 2;
    u32 x : 9;
    u32 matrixNum : 5;
    u32 size : 2;
    u16 tileNum : 10;
    u16 priority : 2;
    u16 paletteNum : 4;
    u16 fractional : 8;
    u16 integer : 7;
    u16 sign : 1;
  } split;
  struct 
  {
    u16 attr0;
    u16 attr1;
    u16 attr2;
    u16 affineParam;
  } all;
} OamData;
struct BgAffineSrcData
{
  s32 texX;
  s32 texY;
  s16 scrX;
  s16 scrY;
  s16 sx;
  s16 sy;
  u16 alpha;
};
struct BgAffineDstData
{
  s16 pa;
  s16 pb;
  s16 pc;
  s16 pd;
  s32 dx;
  s32 dy;
};
struct ObjAffineSrcData
{
  s16 xScale;
  s16 yScale;
  u16 rotation;
};
struct SioNormalCnt
{
  u16 sck_I_O : 1;
  u16 sck : 1;
  u16 ackRecv : 1;
  u16 ackSend : 1;
  u16 unused_6_4 : 3;
  u16 enable : 1;
  u16 unused_11_8 : 4;
  u16 mode : 2;
  u16 ifEnable : 1;
  u16 unused_15 : 1;
  u8 data;
  u8 unused_31_24;
};
struct SioMultiCnt
{
  u16 baudRate : 2;
  u16 si : 1;
  u16 sd : 1;
  u16 id : 2;
  u16 error : 1;
  u16 enable : 1;
  u16 unused_11_8 : 4;
  u16 mode : 2;
  u16 ifEnable : 1;
  u16 unused_15 : 1;
  u16 data;
};
struct SioUartCnt
{
  u16 baudRate : 2;
  u16 ctsEnable : 1;
  u16 paritySelect : 1;
  u16 transDataFull : 1;
  u16 recvDataEmpty : 1;
  u16 error : 1;
  u16 length : 1;
  u16 fifoEnable : 1;
  u16 parityEnable : 1;
  u16 transEnable : 1;
  u16 recvEnable : 1;
  u16 mode : 2;
  u16 ifEnable : 1;
  u16 unused_15 : 1;
  u8 data;
  u8 unused_31_24;
};
struct JoyCnt
{
  u8 ifReset : 1;
  u8 ifRecv : 1;
  u8 ifSend : 1;
  u8 unused_5_3 : 3;
  u8 ifEnable : 1;
  u8 unused_7 : 1;
};
struct JoyStat
{
  u8 unused_0 : 1;
  u8 recv : 1;
  u8 unused_2 : 1;
  u8 send : 1;
  u8 flags : 2;
  u8 unused_7_6 : 2;
};
struct RCnt
{
  u8 sc : 1;
  u8 sd : 1;
  u8 si : 1;
  u8 so : 1;
  u8 sc_i_o : 1;
  u8 sd_i_o : 1;
  u8 si_i_o : 1;
  u8 so_i_o : 1;
  u8 ifEnable : 1;
  u8 unused_13_9 : 5;
  u8 sioModeMaster : 2;
};
struct MultiBootParam
{
  u32 system_work[5];
  u8 handshake_data;
  u8 padding;
  u16 handshake_timeout;
  u8 probe_count;
  u8 client_data[3];
  u8 palette_data;
  u8 response_bit;
  u8 client_bit;
  u8 reserved1;
  const u8 *boot_srcp;
  const u8 *boot_endp;
  const u8 *masterp;
  u8 *reserved2[3];
  u32 system_work2[4];
  u8 sendflag;
  u8 probe_target_bit;
  u8 check_wait;
  u8 server_type;
};
void SoftReset(u32 resetFlags);
void RegisterRamReset(u32 resetFlags);
void VBlankIntrWait(void);
u16 Sqrt(u32 num);
u16 ArcTan2(s16 x, s16 y);
void CpuSet(const void *src, void *dest, u32 control);
void CpuFastSet(const void *src, void *dest, u32 control);
void BgAffineSet(struct BgAffineSrcData *src, struct BgAffineDstData *dest, s32 count);
void ObjAffineSet(struct ObjAffineSrcData *src, void *dest, s32 count, s32 offset);
void LZ77UnCompWram(const u32 *src, void *dest);
void LZ77UnCompVram(const u32 *src, void *dest);
void RLUnCompWram(const void *src, void *dest);
void RLUnCompVram(const void *src, void *dest);
int MultiBoot(struct MultiBootParam *mp);
s32 Div(s32 num, s32 denom);
s32 Mod(s32 num, s32 denom);
void SoundBiasReset(void);
void SoundBiasSet(void);
inline static void CpuSet2(const void *src, void *dest, u32 control)
{
  CpuSet(src, dest, control);
}

void AGBPrintInit(void);
void AGBPutc(const char cChr);
void AGBPrint(const char *pBuf);
void AGBPrintf(const char *pBuf, ...);
void AGBPrintFlush1Block(void);
void AGBPrintFlush(void);
void AGBAssert(const char *pFile, int nLine, const char *pExpression, int nStopProgram);
struct WaveData
{
  u16 type;
  u16 status;
  u32 freq;
  u32 loopStart;
  u32 size;
  s8 data[1];
};
struct ToneData
{
  u8 type;
  u8 key;
  u8 length;
  u8 pan_sweep;
  struct WaveData *wav;
  u8 attack;
  u8 decay;
  u8 sustain;
  u8 release;
};
struct CgbChannel
{
  u8 sf;
  u8 ty;
  u8 rightVolume;
  u8 leftVolume;
  u8 at;
  u8 de;
  u8 su;
  u8 re;
  u8 ky;
  u8 ev;
  u8 eg;
  u8 ec;
  u8 echoVolume;
  u8 echoLength;
  u8 d1;
  u8 d2;
  u8 gt;
  u8 mk;
  u8 ve;
  u8 pr;
  u8 rp;
  u8 d3[3];
  u8 d5;
  u8 sg;
  u8 n4;
  u8 pan;
  u8 panMask;
  u8 mo;
  u8 le;
  u8 sw;
  u32 fr;
  u32 *wp;
  u32 cp;
  u32 tp;
  u32 pp;
  u32 np;
  u8 d4[8];
};
struct MusicPlayerTrack;
struct SoundChannel
{
  u8 status;
  u8 type;
  u8 rightVolume;
  u8 leftVolume;
  u8 attack;
  u8 decay;
  u8 sustain;
  u8 release;
  u8 ky;
  u8 ev;
  u8 er;
  u8 el;
  u8 echoVolume;
  u8 echoLength;
  u8 d1;
  u8 d2;
  u8 gt;
  u8 mk;
  u8 ve;
  u8 pr;
  u8 rp;
  u8 d3[3];
  u32 ct;
  u32 fw;
  u32 freq;
  struct WaveData *wav;
  u32 cp;
  struct MusicPlayerTrack *track;
  u32 pp;
  u32 np;
  u32 d4;
  u16 xpi;
  u16 xpc;
};
struct SoundInfo
{
  u32 ident;
  vu8 pcmDmaCounter;
  u8 reverb;
  u8 maxChans;
  u8 masterVolume;
  u8 freq;
  u8 mode;
  u8 c15;
  u8 pcmDmaPeriod;
  u8 maxLines;
  u8 gap[3];
  s32 pcmSamplesPerVBlank;
  s32 pcmFreq;
  s32 divFreq;
  struct CgbChannel *cgbChans;
  u32 func;
  u32 intp;
  void (*CgbSound)(void);
  void (*CgbOscOff)(u8);
  u32 (*MidiKeyToCgbFreq)(u8, u8, u8);
  u32 MPlayJumpTable;
  void *plynote;
  void (*ExtVolPit)(void);
  u8 gap2[16];
  struct SoundChannel chans[12];
  s8 pcmBuffer[1584 * 2];
};
struct SongHeader
{
  u8 trackCount;
  u8 blockCount;
  u8 priority;
  u8 reverb;
  struct ToneData *tone;
  u8 *part[1];
};
struct MusicPlayerTrack
{
  u8 flags;
  u8 wait;
  u8 patternLevel;
  u8 repN;
  u8 gateTime;
  u8 key;
  u8 velocity;
  u8 runningStatus;
  u8 keyM;
  u8 pitM;
  s8 keyShift;
  s8 keyShiftX;
  s8 tune;
  u8 pitX;
  s8 bend;
  u8 bendRange;
  u8 volMR;
  u8 volML;
  u8 vol;
  u8 volX;
  s8 pan;
  s8 panX;
  s8 modM;
  u8 mod;
  u8 modT;
  u8 lfoSpeed;
  u8 lfoSpeedC;
  u8 lfoDelay;
  u8 lfoDelayC;
  u8 priority;
  u8 echoVolume;
  u8 echoLength;
  struct SoundChannel *chan;
  struct ToneData tone;
  u8 gap[10];
  u16 unk_3A;
  u32 unk_3C;
  u8 *cmdPtr;
  u8 *patternStack[3];
};
struct MusicPlayerInfo
{
  struct SongHeader *songHeader;
  u32 status;
  u8 trackCount;
  u8 priority;
  u8 cmd;
  u8 unk_B;
  u32 clock;
  u8 gap[8];
  u8 *memAccArea;
  u16 tempoD;
  u16 tempoU;
  u16 tempoI;
  u16 tempoC;
  u16 fadeOI;
  u16 fadeOC;
  u16 fadeOV;
  struct MusicPlayerTrack *tracks;
  struct ToneData *tone;
  u32 ident;
  u32 func;
  u32 intp;
};
struct MusicPlayer
{
  struct MusicPlayerInfo *info;
  struct MusicPlayerTrack *track;
  u8 unk_8;
  u16 unk_A;
};
struct Song
{
  struct SongHeader *header;
  u16 ms;
  u16 me;
};
extern const struct MusicPlayer gMPlayTable[];
extern const struct Song gSongTable[];
extern u8 gMPlayMemAccArea[0x10];
extern char SoundMainRAM[];
typedef void (*MPlayFunc)();
extern MPlayFunc gMPlayJumpTable[36];
extern struct MusicPlayerInfo gMPlayInfo_0;
extern struct MusicPlayerInfo gMPlayInfo_1;
extern struct MusicPlayerInfo gMPlayInfo_2;
extern struct MusicPlayerInfo gMPlayInfo_3;
typedef void (*XcmdFunc)(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
extern const XcmdFunc gXcmdTable[];
extern struct CgbChannel gCgbChans[4];
extern const u8 gCgb3Vol[];
extern const u8 gScaleTable[];
extern const u32 gFreqTable[];
extern const u16 gPcmSamplesPerVBlankTable[];
extern const u8 gCgbScaleTable[];
extern const s16 gCgbFreqTable[];
extern const u8 gNoiseTable[];
extern char gNumMusicPlayers[];
extern char gMaxLines[];
u32 umul3232H32(u32 multiplier, u32 multiplicand);
void SoundMain(void);
void SoundMainBTM(void);
void TrackStop(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void MPlayMain(void);
void RealClearChain(void *x);
void MPlayContinue(struct MusicPlayerInfo *mplayInfo);
void MPlayStart(struct MusicPlayerInfo *mplayInfo, struct SongHeader *songHeader);
void MPlayStop(struct MusicPlayerInfo *mplayInfo);
void FadeOutBody(struct MusicPlayerInfo *mplayInfo);
void TrkVolPitSet(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track);
void MPlayFadeOut(struct MusicPlayerInfo *mplayInfo, u16 speed);
void ClearChain(void *x);
void Clear64byte(void *addr);
void SoundInit(struct SoundInfo *soundInfo);
void MPlayExtender(struct CgbChannel *cgbChans);
void m4aSoundMode(u32 mode);
void MPlayOpen(struct MusicPlayerInfo *mplayInfo, struct MusicPlayerTrack *track, u8 a3);
void CgbSound(void);
void CgbOscOff(u8);
u32 MidiKeyToCgbFreq(u8, u8, u8);
void nullsub_141(void);
void MPlayJumpTableCopy(MPlayFunc *);
void SampleFreqSet(u32 freq);
void m4aSoundVSyncOn(void);
void m4aSoundVSyncOff(void);
void m4aMPlayAllStop(void);
void m4aSoundVSync(void);
void m4aSoundMain(void);
void m4aSoundInit(void);
void m4aSongNumStartOrChange(u16);
void m4aMPlayFadeIn(struct MusicPlayerInfo *mplayInfo, u16 speed);
void m4aMPlayFadeOut(struct MusicPlayerInfo *mplayInfo, u16 speed);
void m4aSongNumStop(u16 n);
void m4aSongNumContinue(u16 n);
void m4aSongNumStart(u16);
void m4aMPlayTempoControl(struct MusicPlayerInfo *mplayInfo, u16 tempo);
void m4aMPlayVolumeControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u16 volume);
void m4aMPlayPitchControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s16 pitch);
void m4aMPlayPanpotControl(struct MusicPlayerInfo *mplayInfo, u16 trackBits, s8 pan);
void ClearModM(struct MusicPlayerTrack *track);
void m4aMPlayModDepthSet(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 modDepth);
void m4aMPlayLFOSpeedSet(struct MusicPlayerInfo *mplayInfo, u16 trackBits, u8 lfoSpeed);
void ply_fine(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_goto(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_patt(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_pend(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_rept(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_memacc(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_prio(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_tempo(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_keysh(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_voice(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_vol(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_pan(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_bend(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_bendr(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_lfos(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_lfodl(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_mod(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_modt(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_tune(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_port(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xcmd(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_endtie(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_note(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xxx(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xwave(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xtype(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xatta(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xdeca(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xsust(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xrele(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xiecv(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xiecl(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xleng(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
void ply_xswee(struct MusicPlayerInfo *, struct MusicPlayerTrack *);
typedef void (*HBlankFunc)(u8);
typedef void (*FuncType_030068C0)(void);
typedef u32 (*FuncType_08D5FDD4)(void);
typedef void (*IntrFunc)(void);
extern void *iwram_end;
struct Background
{
  u32 filler0;
  u32 tilesVram;
  u16 filler8;
  u16 unkA;
  u32 tilemapVram;
  uintptr_t unk10;
  u16 unk14;
  u16 unk16;
  u16 unk18;
  u16 unk1A;
  u16 unk1C;
  u16 unk1E;
  u16 unk20;
  u16 unk22;
  u16 unk24;
  u16 unk26;
  u16 unk28;
  u8 paletteOffset;
  u8 animFrameCounter;
  u8 animDelayCounter;
  u8 unk2D;
  u16 unk2E;
  u16 scrollX;
  u16 scrollY;
  u16 prevScrollX;
  u16 prevScrollY;
  u32 unk38;
  u16 unk3C;
  u16 unk3E;
};
void sub_08153060(struct Background *);
bool32 sub_08153184(void);
struct Task;
struct PaletteEffect
{
  u8 unk0;
  s8 unk1;
  s8 unk2;
  u8 unk3;
  u16 unk4;
  u16 unk6;
  u16 unk8;
  s16 unkA;
  s16 unkC;
  s16 unkE;
};
struct PaletteEffectManager
{
  struct PaletteEffect unk0[8];
  struct PaletteEffect *unk80[8];
};
extern struct Task *gPaletteEffectsTask;
extern struct PaletteEffectManager gPaletteEffectManager;
struct PaletteEffect *CreateRoomPaletteEffect(u8 slot, u16 room);
struct PaletteEffect *CreateLowPriorityRoomPaletteEffect(u8 slot, u16 room);
struct PaletteEffect *CreatePaletteFadeFromWhite(u8 slot);
struct PaletteEffect *CreatePaletteFadeToWhite(u8 slot);
struct PaletteEffect *CreateHiddenPaletteFadeToWhite(u8 slot);
struct PaletteEffect *CreatePaletteDim(u8 slot);
struct PaletteEffect *CreatePaletteUndim(u8 slot);
void EnablePaletteEffectsForCurrentRoom(void);
void BlendSpriteAnimationPalettes(u8 paletteId, u16 sourceAnim, u8 sourceVariant, u16 targetAnim, u8 targetVariant, u16 amount);
void OffsetSpriteAnimationPalette(u8 paletteId, u16 anim, u8 variant, s8 red, s8 green, s8 blue, u16 amount);
bool8 IsPaletteEffectFinished(u8 arg0);
void DestroyPaletteEffectsTask(u32 arg0);
void LoadBgPaletteAndPaletteEffectSource(const u16 *palette, u8 offset, u16 num);
void LoadLevelPaletteEffectSourcePalettes(const u16 **arg0, const u16 **arg1);
void SaveObjPaletteColors(u8 offset, u8 num);
void SaveBgPaletteColors(u8 offset, u8 num);
void BackupPaletteEffectSourcePalettes(void);
void RestorePaletteEffectSourcePalettes(void);
struct PaletteEffect *GetPaletteEffect(u8 arg0);
struct Task;
typedef void (*TaskMain)(void);
typedef void (*TaskDestructor)(struct Task *);
struct Task
{
  u16 parent;
  u16 prev;
  u16 next;
  u16 structOffset;
  TaskMain main;
  TaskDestructor dtor;
  u16 priority;
  u16 flags;
};
struct IwramNode
{
  u16 next;
  s16 state;
  u8 space[0];
};
extern struct Task gTasks[];
extern struct Task gEmptyTask;
extern struct Task *gTaskPtrs[];
extern s32 gNumTasks;
extern struct Task *gNextTaskToCheckForDestruction;
extern struct Task *gNextTask;
extern struct Task *gCurTask;
extern u32 gIwramHeap[0x2604 / 4];
extern u8 gExecSoundMain;
u32 TasksInit(void);
void TasksExec(void);
struct Task *TaskCreate(TaskMain, u16, u16, u16, TaskDestructor);
void TaskDestroy(struct Task *);
void TasksDestroyInPriorityRange(u16, u16);
struct Unk_020382A0_8_0
{
  u32 unk00;
  u8 unk04;
  u8 filler[3];
};
struct Unk_020382A0_8_1
{
  u16 unk00;
  u8 unk02;
  u16 unk04;
};
union Unk_020382A0_8
{
  struct Unk_020382A0_8_0 pat0;
  struct Unk_020382A0_8_1 pat1;
};
struct Unk_020382A0
{
  struct Task *task;
  s16 unk04;
  u16 unk06;
  union Unk_020382A0_8 unk08[4];
  u8 unk28;
  u8 unk29;
};
struct Multi_08030C94
{
  s32 (*func)(struct Multi_08030C94 *);
  union Unk_020382A0_8 unk4;
  u32 unkC;
  u16 unk10[4];
  u16 unk18;
  u16 unk1A;
  u8 unk1C;
};
struct Multi_08032B0C
{
  struct Task *task;
  s16 unk4[4];
  u16 unkC;
  u16 unkE;
  u8 unk10;
  u8 unk11;
  u8 unk12;
  u16 unk14;
  u16 unk16;
  u16 unk18;
  u16 unk1A;
  u16 unk1C;
  u16 unk1E;
  u16 unk20;
  u16 unk22[3][4];
  u32 filler3C;
  u32 unk40[4];
  u32 unk50;
  u16 unk54;
  u16 unk56;
  u16 unk58;
};
extern struct Unk_020382A0 gUnk_020382A0;
void sub_08030C94(u8, union Unk_020382A0_8 *);
u32 sub_08030D4C(s32);
void sub_08030E44(void);
u32 sub_08030FE0(void);
void sub_08031BFC(void);
void sub_08031C3C(void);
void sub_08031C54(void);
s16 sub_08031C64(void);
void sub_08031C70(u8);
void sub_08031CC8(void);
void sub_08031CD4(void);
void sub_08031CE4(u8);
struct Multi_08032B0C *sub_08032B0C(void);
u32 sub_08032B84(struct Multi_08032B0C *);
void sub_08032BA4(struct Multi_08032B0C *);
void sub_08032BBC(struct Multi_08032B0C *);
void sub_08032BD4(struct Multi_08032B0C *);
struct Unk_020382D0_sub
{
  u32 unk0;
  u16 unk4;
};
struct Unk_020382D0
{
  u32 unk0;
  u16 unk4;
  u8 unk6;
  u16 unk8[3][4];
  struct Unk_020382D0_sub unk20[0x10];
  struct Unk_020382D0_sub unkA0[4][0x10];
  u8 unk2A0[4];
  u8 unk2A4[4];
  u8 unk2A8[4];
  u8 unk2AC;
  s8 unk2AD;
};
struct Unk_030023F4
{
  s16 unk0;
  s16 unk2;
};
struct BgAffineReg
{
  u16 pa;
  u16 pb;
  u16 pc;
  u16 pd;
  u32 x;
  u32 y;
};
struct BlendRegs
{
  u16 bldCnt;
  u16 bldAlpha;
  u16 bldY;
};
struct Unk_03002EC0
{
  uintptr_t unk0;
  uintptr_t unk4;
  u16 unk8;
  u8 fillerA[2];
};
union Unk_030060A0
{
  u32 full;
  u8 parts[4];
};
struct MultiSioData_0_0
{
  u8 unk0;
  u8 unk1;
  u16 hword[6];
  u8 unkE;
  u32 unk10;
};
struct MultiSioData_0_1
{
  u8 unk0;
  u8 unk1;
  u8 unk2;
  u8 unk3;
  u8 unk4[0x10];
};
struct MultiSioData_0_2
{
  u8 unk0;
  u8 unk1;
  u16 unk2;
  union Unk_020382A0_8 unk4;
  u16 unkC;
  u8 unkE;
  u32 unk10;
};
union MultiSioData
{
  struct MultiSioData_0_0 pat0;
  struct MultiSioData_0_1 pat1;
  struct MultiSioData_0_2 pat2;
};
extern struct Unk_020382D0 gUnk_020382D0;
extern u16 gUnk_030023F0;
extern struct Unk_030023F4 gUnk_030023F4;
extern u32 gMainFlags;
extern u8 gUnk_03002450[0x20];
extern FuncType_030068C0 gUnk_03002470[4];
extern u16 gUnk_03002480;
extern u8 *gUnk_03002484;
extern u16 gVramHeapMaxTileSlots;
extern u8 gNumHBlankCallbacks;
extern union MultiSioData gMultiSioRecv[4];
extern u32 gUnk_030024E0;
extern u8 gNumHBlankIntrs;
extern struct BlendRegs gBldRegs;
extern u8 gUnk_030024F0;
extern u8 gUnk_03002514;
extern struct BgAffineReg gBgAffineRegs[2];
extern u32 gVramHeapStartAddr;
extern u16 gVramHeapState[0x200];
extern u16 gUnk_03002544;
extern u8 gUnk_03002548;
extern s16 gUnk_0300254C;
extern u8 gUnk_03002550;
extern u32 gMultiSioStatusFlags;
extern bool8 gMultiSioEnabled;
extern u8 gUnk_03002760[2][0x280] __attribute__((aligned(4)));
extern u16 gObjPalette[0x100] __attribute__((aligned(4)));
extern u32 gFrameCount;
extern u16 gWinRegs[6];
extern u8 gUnk_03002E80[4 * 4];
extern u8 gUnk_03002E82[];
extern u8 gUnk_03002E83[];
extern u16 gHeldKeys;
extern u32 gUnk_03002E94;
extern u8 gRepeatedKeysTestCounter[0x000A];
extern u8 *gUnk_03002EAC;
extern u16 gBgCntRegs[4];
extern u16 gRepeatedKeys;
extern struct Unk_03002EC0 gUnk_03002EC0[];
extern OamData gUnk_030031C0[];
extern HBlankFunc gHBlankCallbacks[4];
extern u8 gUnk_030035D4;
extern u8 gKeysFirstRepeatIntervals[0x000A];
extern u16 gReleasedKeys;
extern u32 gUnk_03003670;
extern s16 gUnk_0300367C;
extern s16 gBgScrollRegs[4][2];
extern u16 gDispCnt;
extern u8 gKeysContinuedRepeatIntervals[0x000A];
extern union MultiSioData gMultiSioSend;
extern u8 gUnk_030036C4;
extern u32 gUnk_030036C8;
extern u8 gUnk_03003790;
extern u16 gBgPalette[0x100] __attribute__((aligned(4)));
extern u8 gUnk_030039A0;
extern u8 gUnk_030039A4;
extern u16 gPrevInput;
extern u16 gUnk_030039AC;
extern u16 gPressedKeys;
extern u8 gUnk_03003A00;
extern u8 gUnk_03003A04;
extern HBlankFunc gHBlankIntrs[4];
extern u8 gUnk_03006070;
extern u16 gUnk_03006074;
extern u8 gUnk_03006078;
extern u8 gUnk_0300607C;
extern u8 gUnk_03006080[0x20];
extern union Unk_030060A0 gUnk_030060A0;
extern u16 gOamBuffer[];
extern u8 gUnk_030068B0;
extern u16 gUnk_030068B4;
extern s16 gUnk_030068B8;
extern FuncType_030068C0 gUnk_030068C0[4];
extern const u32 *gInputPlaybackData;
extern bool8 gExecSoundMain;
extern IntrFunc gIntrTable[];
extern u32 gIntrMainBuf[0x80];
extern const IntrFunc gIntrTableTemplate[];
extern void GameLoop(void);
extern void UpdateScreenDma(void);
extern void GameInit(void);
extern void WaitForInput(void);
extern void GetInput(void);
extern void UpdateScreenCpuSet(void);
extern void ClearOamBufferCpuSet(void);
extern void ClearOamBufferDma(void);
struct Sprite_20
{
  s32 unk0;
  s8 unk4;
  s8 unk5;
  s8 unk6;
  s8 unk7;
};
struct SpriteTransform
{
  u16 rotation;
  s16 qScaleX;
  s16 qScaleY;
  s16 x;
  s16 y;
};
struct Sprite
{
  u32 tilesVram;
  u32 unk4;
  u32 unk8;
  u16 animId;
  u16 animCursor;
  s16 x;
  s16 y;
  u16 unk14;
  s16 unk16;
  u16 unk18;
  u8 variant;
  u8 unk1B;
  u8 unk1C;
  u8 unk1D;
  u8 numSubframes;
  u8 palId;
  struct Sprite_20 unk20[1];
};
struct AnimCmd_GetTiles
{
  s32 cmdId;
  s32 tileIndex;
  u32 numTilesToCopy;
};
struct AnimCmd_GetPalette
{
  s32 cmdId;
  s32 palId;
  u16 numColors;
  u16 insertOffset;
};
struct AnimCmd_JumpBack
{
  s32 cmdId;
  s32 offset;
};
struct AnimCmd_4
{
  s32 cmdId;
};
struct AnimCmd_PlaySoundEffect
{
  s32 cmdId;
  u16 songId;
};
struct AnimCmd_6
{
  s32 cmdId;
  struct Sprite_20 unk4;
};
struct AnimCmd_TranslateSprite
{
  s32 cmdId;
  u16 x;
  u16 y;
};
struct AnimCmd_8
{
  s32 cmdId;
  s32 unk4;
  s32 unk8;
};
struct AnimCmd_SetIdAndVariant
{
  s32 cmdId;
  u16 animId;
  u16 variant;
};
struct AnimCmd_10
{
  s32 cmdId;
  s32 unk4;
  s32 unk8;
  s32 unkC;
};
struct AnimCmd_SetPriority
{
  s32 cmdId;
  s32 priority;
};
struct AnimCmd_12
{
  s32 cmdId;
  s32 unk4;
};
struct AnimCmd_ShowFrame
{
  s32 delay;
  s32 index;
};
union AnimCmd
{
  const struct AnimCmd_GetTiles *getTiles;
  const struct AnimCmd_GetPalette *getPalette;
  const struct AnimCmd_JumpBack *jumpBack;
  const struct AnimCmd_4 *_4;
  const struct AnimCmd_PlaySoundEffect *playSoundEffect;
  const struct AnimCmd_6 *_6;
  const struct AnimCmd_TranslateSprite *translateSprite;
  const struct AnimCmd_8 *_8;
  const struct AnimCmd_SetIdAndVariant *setIdAndVariant;
  const struct AnimCmd_10 *_10;
  const struct AnimCmd_SetPriority *setPriority;
  const struct AnimCmd_12 *_12;
  const struct AnimCmd_ShowFrame *showFrame;
  const s32 *words;
} __attribute__((transparent_union));
struct SpriteAttributes_Sub
{
  u16 bitfield;
  u16 numSubframes;
  u16 width;
  u16 height;
  s16 offsetX;
  s16 offsetY;
};
struct SpriteAttributes_Full
{
  struct SpriteAttributes_Sub sub;
  u32 unkC;
};
union SpriteAttributes
{
  const struct SpriteAttributes_Sub *sub;
  const struct SpriteAttributes_Full *full;
} __attribute__((transparent_union));
struct SpriteTables
{
  const union AnimCmd * const *anims;
  const union SpriteAttributes *attrs;
  const u16 * const *oamData;
  const u16 *palette;
  const void *tiles4bpp;
  const void *tiles8bpp;
  const s32 *unk18;
};
extern const struct SpriteTables *gSpriteTables;
extern u8 gUnk_030035F0[];
extern u8 gUnk_08D6084C[][2];
struct Background;
s32 sub_08153D78(struct Sprite *);
u32 sub_0815436C(void);
void sub_081548A8(u16, s16, s16, s16, s16, s16, s16, struct BgAffineReg *);
u32 sub_08154B14(void);
void sub_08154EA8(struct Background *, u16, u16, u8, u16, u16);
s16 sub_08154FE8(s16, s16);
s32 sub_08155128(struct Sprite *);
s32 sub_0815521C(struct Sprite *, u16);
void sub_08155604(struct Sprite *, struct SpriteTransform *);
void DisplaySprite(struct Sprite *);
void sub_081564D8(struct Sprite *);
void DrawToOamBuffer(void);
OamData *sub_08156D84(u8);
struct ObjectBase;
struct Object;
struct Kirby;
struct GameplayHud
{
  u32 unk0;
  u16 unk4;
  s8 unk6;
  u8 unk7;
  u8 filler8;
  s8 unk9;
  s8 unkA;
  u8 unkB;
  u8 unkC;
  u8 unkD;
  u8 unkE;
  u8 unkF;
  u32 unk10;
  u8 unk14;
  u8 unk15[4];
  u8 filler19[3];
  struct Object *unk1C;
  struct Sprite unk20[3][4];
};
void CreateGameplayHud(void);
void DrawHudAbilityIconRows(u8 rows);
struct GameplayHud *TryTrackHudEnemy(struct Object *object);
void DrawEnemyHealthOrAreaName(struct GameplayHud *hud);
void LoadAbilityIconGraphicsAndPalette(void *tilesVram, u8 paletteId, u8 abilityIconId);
void RefreshGameplayHud(struct Kirby *kirby);
void LoadHudAbilityIcon(u8 ability);
void StartHudAbilityIconExpansion(struct ObjectBase *object);
void HoldExpandedHudAbilityIcon(struct ObjectBase *object);
void ScheduleHudAbilityIconCollapse(struct ObjectBase *object);
void CollapseHudAbilityIcon(struct ObjectBase *object);
void ShowGameOverHud(void);
void ShowBorrowLifeHud(void);
void RestoreHudAfterLifeBorrow(void);
void ClearBorrowLifeHud(struct ObjectBase *object);
void ExpireHudEnemyHealthDelay(void);
struct Unk_02023720
{
  struct Unk_02023720 *next;
  struct Unk_02023720 *prev;
  u8 *unk08;
  u32 unk0C;
};
struct Unk_02023720_Mgr
{
  struct Unk_02023720 *first;
  struct Unk_02023720 *last;
  struct Unk_02023720 nodes[0x40];
};
struct TiledBg_082D7850
{
  u16 width;
  u16 height;
  u16 unk4;
  u8 unk6;
  u8 unk7;
  const u32 *tileset;
  u32 tilesetCompressedSize;
  const u16 *palette;
  u16 paletteOffset;
  u16 paletteSize;
  const u16 *tilemap;
};
struct RoomTiledBG
{
  u16 width;
  u16 height;
  u16 unk4;
  u8 unk6;
  u8 unk7;
  const u32 *tileset;
  u32 tilesetSize;
  const u16 *palette;
  u16 paletteOffset;
  u16 paletteSize;
  const u16 *tilemap;
  u32 unk1C;
};
struct TiledBg_082D7850_Full
{
  struct TiledBg_082D7850 unk0;
  u32 unk1C;
  u16 unk20;
  u16 unk22;
};
extern const struct RoomTiledBG * const gRoomTiledBGs[];
extern const struct RoomTiledBG * const gForegroundTilemaps[];
union LevelInfo_1E0
{
  struct Unk_0888562C *pat1;
  struct Unk_0888562C_2 *pat2;
  struct Unk_0888562C_3 *pat3;
} __attribute__((transparent_union));
struct Unk_0888562C
{
  u8 unk00;
  u8 unk01;
  u8 unk02;
  u8 unk03;
  u16 unk04;
  u16 filler06;
  u16 unk08[4];
  u8 unk10;
} __attribute__((packed, aligned(2)));
struct Unk_0888562C_2
{
  u8 unk00;
  u8 unk01;
  u8 unk02;
  u8 unk03;
  u16 unk04;
  u16 filler06;
  u8 unk08[4];
  u8 unk0C;
} __attribute__((packed, aligned(2)));
struct Unk_0888562C_3
{
  u8 unk00;
  u8 unk01;
  u8 unk02;
  u8 unk03;
  u16 unk04;
  u16 filler06;
  u16 unk08;
  u8 unk0A;
  u8 unk0B;
  u8 unk0C;
} __attribute__((packed, aligned(2)));
struct LevelInfo_1E8_14
{
  u8 unk0[0x20];
  u16 unk20;
  u16 unk22;
  u16 unk24;
  u8 filler26[0xE];
};
struct LevelInfo_1E8
{
  const void *unk0[4];
  const void *unk10;
  const struct LevelInfo_1E8_14 *unk14;
  u8 unk18;
};
struct LevelInfo_1E4
{
  const struct ObjectTemplate *unk0;
  const u8 *unk4;
  const u8 *unk8;
  u8 unkC;
  u8 unkD;
};
struct S16Vec2
{
  s16 x;
  s16 y;
};
struct S32Vec2
{
  s32 x;
  s32 y;
};
struct LevelInfo
{
  u32 unk0;
  u8 filler4[4];
  s32 unk8;
  struct S32Vec2 viewportPosition;
  struct S32Vec2 viewportPositionUnmodified;
  s32 unk1C;
  s32 unk20;
  struct S32Vec2 altViewport_24;
  s32 unk2C;
  s32 unk30;
  struct S32Vec2 altViewport_34;
  s32 unk3C;
  s32 unk40;
  u16 viewportModX_44;
  s16 viewportModY_46;
  struct S32Vec2 levelMinPosition;
  struct S32Vec2 levelMaxPosition;
  s32 unk58;
  s32 unk5C;
  s32 unk60;
  s32 unk64;
  s32 unk68;
  struct S32Vec2 unk_S32Vec2_6C;
  struct S32Vec2 unk_S32Vec2_74;
  struct S32Vec2 unk_S32Vec2_7C;
  struct S32Vec2 unk_S32Vec2_84;
  s32 unk8C;
  s32 unk90;
  s32 unk94;
  s32 unk98;
  s32 unk9C;
  s32 unkA0;
  s32 unkA4;
  s32 unkA8;
  s32 unkAC;
  s32 unkB0;
  struct S16Vec2 unk_S16Vec2_B4;
  s16 unkB8;
  s16 unkBA;
  u16 roomWidth;
  u16 roomHeight;
  struct Background unkC0[3];
  struct RoomTiledBG unk180[3];
  union LevelInfo_1E0 unk1E0;
  const struct LevelInfo_1E4 *objlistPtr;
  const struct LevelInfo_1E8 *unk1E8;
  u32 unk1EC;
  struct Unk_02023720_Mgr unk1F0;
  u16 currentRoom;
  u16 unk5FA;
  u16 unk5FC[0x10][2];
  u16 unk63C[8][2];
  u16 unk65C;
  u8 unk65E;
  u8 unk65F;
  u8 unk660;
  u8 unk661;
  s16 unk662;
  s16 unk664;
};
struct ObjectTemplate
{
  u8 spawnTable;
  u8 unk1;
  u8 unk2;
  u8 unk3;
  u8 unk4;
  u8 unk5;
  s16 x;
  s16 y;
  u8 unkA;
  u8 unkB;
  u8 type;
  u8 unkD;
  u8 subtype1;
  u8 unkF;
  u8 subtype2;
  u8 unk11;
  u16 unk12;
  u16 unk14;
  u16 unk16;
  u16 unk18;
  s16 unk1A;
  s16 unk1C;
  u16 unk1E;
  u16 unk20;
  u16 unk22;
};
struct ObjectHeader
{
  u8 kind;
  u8 unk1;
  u16 unk2;
};
struct ObjectBase
{
  struct ObjectHeader header;
  s16 counter;
  u8 filler6[2];
  u32 flags;
  u32 unkC;
  struct Sprite sprite;
  s8 unk38;
  s8 unk39;
  s8 unk3A;
  s8 unk3B;
  s8 unk3C;
  s8 unk3D;
  s8 unk3E;
  s8 unk3F;
  s32 x;
  s32 y;
  s32 unk48;
  s32 unk4C;
  s16 xspeed;
  s16 yspeed;
  s8 objBase54;
  s8 objBase55;
  u8 unk56;
  u8 unk57;
  u32 unk58;
  u32 unk5C;
  u16 roomId;
  u8 unk62;
  s8 unk63;
  s16 unk64;
  s16 unk66;
  s32 unk68;
  void *unk6C;
  void *parent;
  struct ObjectBase *unk74;
};
struct ThrowAbilityObject
{
  struct ObjectBase base;
  u32 unk78;
};
struct Object
{
  struct ObjectBase base;
  void *unk78;
  void *unk7C;
  s16 unk80;
  u8 type;
  u8 unk83;
  u8 kirbyAbility;
  u8 unk85;
  u8 unk86;
  u8 subtype;
  s32 unk88;
  void *unk8C;
  u8 unk90;
  s8 unk91;
  s8 unk92;
  s8 unk93;
  s8 unk94;
  s8 unk95;
  s8 unk96;
  s8 unk97;
  s16 unk98;
  s16 unk9A;
  u8 unk9C;
  u8 unk9D;
  u8 unk9E;
  u8 unk9F;
  s16 unkA0;
  s16 unkA2;
  s16 unkA4;
  s16 unkA6;
  s16 unkA8;
  s16 unkAA;
  struct Kirby *kirby3;
  struct ObjectTemplate *objTemplate;
};
struct EffectObject
{
  struct ObjectHeader header;
  s16 unk4;
  u16 flags;
  s16 unk8;
  struct Sprite sprite;
  s32 x;
  s32 y;
  s16 unk3C;
  s16 unk3E;
  s8 objBase54;
  s8 objBase55;
  u16 roomId;
  void *parent;
};
struct Object6
{
  u16 unk0;
  u16 unk2;
  struct Object *unk4;
};
struct Object7
{
  u8 unk0;
  u8 unk1;
  u16 unk2;
  const struct AnimInfo *unk4;
  struct Object *unk8;
};
struct Object9
{
  struct EffectObject unk0;
  s32 unk48[4][2];
  s16 unk68[4][2];
};
struct Object14
{
  struct EffectObject effectObject;
  bool8 (*func48)(struct Object14 *);
  void (*func4C)(struct Object14 *);
};
struct RoomProps
{
  u16 songIdx;
  u16 unk02;
  u16 unk04;
  s16 unkXmod_06;
  s16 unkXmod_08;
  u16 unk0A;
  u16 unk0C;
  s16 unk0E;
  s16 unk10;
  u16 priorityFlags;
  u16 pixelDataIdx;
  u16 paletteDataIdx;
  u16 mapDataIdx;
  u16 solidityMapIdx;
  u16 objectList2Idx;
  u16 backgroundIdx;
  u16 objectListIdx;
  u16 unk22;
  u16 doorsIdx;
  u8 unk26[2];
};
extern const struct RoomProps gRoomProps[];
struct Unk_02038590_4C
{
  u32 unk0;
  struct Object *unk4;
  u16 unk8;
  s16 unkA;
};
struct Unk_02038590
{
  void (*unk0[4])(struct Unk_02038590 *);
  u32 flags;
  struct LevelInfo *unk14;
  u16 unk18;
  u8 unk1A;
  u8 unk1B;
  u8 unk1C[5][5];
  u8 unk35[7];
  u16 unk3C;
  u8 unk3E;
  u8 unk3F;
  struct Kirby *unk40;
  struct Kirby *unk44;
  struct Object *unk48;
  struct Unk_02038590_4C unk4C[4];
  s32 unk7C;
  s32 unk80;
  u16 unk84;
  u16 unk86;
  u16 unk88;
  u16 unk8A;
  s32 unk8C;
  s32 unk90;
  s16 unk94;
  s16 unk96;
  u16 unk98;
  s16 unk9A;
  u16 unk9C;
  u16 unk9E;
  u16 unkA0;
  u16 unkA2;
  u16 unkA4;
  struct Kirby *unkA8;
  u16 unkAC;
  u16 unkAE;
  u16 unkB0;
  const u16 *unkB4;
  u16 unkB8;
  u16 unkBA;
  u16 unkBC;
  u16 unkBE;
  u8 fillerC0[0xC];
  u16 unkCC;
  u8 fillerCE[0xE];
  u8 unkDC;
  u8 unkDD;
  u16 unkDE;
  u16 unkE0;
  u8 fillerE2[2];
  union 
  {
    u32 data;
    void (*ptr)(struct Unk_02038590 *);
  } unkE4;
  u16 unkE8;
  u16 unkEA;
  u16 unkEC;
  u16 unkEE;
  u8 fillerF0[4];
};
struct Unk_08D60FA4
{
  u8 filler0[4];
  s32 unk4;
  u8 filler8[1];
  u8 unk9;
};
struct Unk_08351648
{
  u8 unk0;
  u8 unk1;
  u16 unk2;
  s16 unk4;
  u16 kirbyAbility;
  u16 unk8;
  u32 numTiles;
  void (*unk10)(struct Object *);
  const struct AnimInfo *unk14;
};
struct Unk_08352AD0
{
  s8 unk0;
  s8 unk1;
  s8 unk2;
  s8 unk3;
  s8 unk4;
  s8 unk5;
};
struct Unk_03000510
{
  u8 unk0[4];
  u8 unk4;
};
struct Unk_08930E00_1
{
  u8 unk00;
  u8 unk01;
  u8 unk02[2];
  s16 unk04;
  s16 unk06;
};
struct Unk_08930E00_2
{
  u8 unk00;
  u8 unk01;
  u8 unk02[2];
  u16 unk04;
  u8 unk06;
  u8 unk07;
};
union Unk_08930E00
{
  struct Unk_08930E00_1 *pat1;
  struct Unk_08930E00_2 *pat2;
} __attribute__((transparent_union));
struct Unk_08930E5C
{
  union Unk_08930E00 unk00;
  u8 unk04;
};
struct Unk_08357260
{
  u16 unk0;
  u8 unk2;
  u8 unk3;
};
extern u8 gUnk_02021580;
struct AnimInfo
{
  u16 animId;
  u8 variant;
  s8 unk3;
};
extern struct AnimInfo gUnk_02021590[4][185];
extern u32 gShadowKirbyEncounters;
extern u32 gMirraEncounters;
extern u16 gUnk_02022E60[];
extern u16 gUnk_02022E70[];
extern u32 gUnk_02022E80[];
extern u8 gUnk_02022EB0[4][2];
extern struct ObjectBase *gUnk_02022F50[];
extern u32 gUnk_02023388[][16];
extern u32 gUnk_02023488[0x20];
extern struct Task *gUnk_02023350;
extern struct Task *gUnk_02023354;
extern u8 gUnk_02023358[][4];
extern u8 gUnk_02023368[0x20];
extern u16 gUnk_02023508[];
extern u16 gUnk_02023510[];
extern u16 gUnk_02023518[];
extern u16 gUnk_02023520[][2];
extern u8 gUnk_02024ED0[4][1950];
extern u16 gUnk_02026D50[4];
extern u8 gUnk_02026D60[4][1954];
extern u8 gUnk_02028BF0[0x20];
extern u32 gUnk_02028C10[0x20];
extern u16 gVisitedDoors[0x120];
union Unk_02028EE0
{
  u8 affine[1950 * 8];
  u16 text[1950 * 4];
};
extern union Unk_02028EE0 gUnk_02028EE0[4];
extern u32 gUnk_020229D4;
extern struct ObjectTemplate gUnk_020229E0[];
extern u8 gUnk_02022EA0;
extern struct Object *gUnk_02022EC0[][8];
extern u8 gUnk_02022F40[];
extern struct LevelInfo gCurLevelInfo[4];
extern u16 gUnk_020382C8[5][4];
extern u32 gUnk_02038580;
extern struct Unk_02038590 gUnk_02038590[4];
extern s16 gUnk_0203ACB0[];
extern u32 gUnk_0203AD10;
extern u8 gUnk_0203AD14;
extern s16 gUnk_0203AD18[];
extern u8 gUnk_0203AD1C[];
extern u32 gUnk_0203AD20;
extern u8 gUnk_0203AD24;
extern u8 gNumHumanPlayers;
extern u8 gUnk_0203AD34;
extern u8 gUnk_0203AD38;
extern u8 gLocalPlayerId;
extern u32 gUnk_0203AD40;
extern u8 gNumKirbys;
extern u16 gSaveID;
extern u8 gUnk_0203AD50;
extern s16 gUnk_0203ADE0;
extern void *ewram_end;
enum StateSlotScope
{
  STATE_SLOT_ROOM = 0,
  STATE_SLOT_SESSION = 1,
  STATE_SLOT_WORLD = 2
};
enum AIKirbyState
{
  AI_KIRBY_STATE_TUTORIAL = 100,
  AI_KIRBY_STATE_CUTSCENE = 200,
  AI_KIRBY_STATE_NORMAL = 300,
  AI_KIRBY_STATE_UNK1 = 9999,
  AI_KIRBY_STATE_UNK2 = 10000
} __attribute__((packed));
extern enum AIKirbyState gAIKirbyState;
extern u32 gUnk_03000000;
extern struct Task *gUnk_03000004;
extern struct Unk_03000510 gUnk_03000510;
extern struct Task *gUnk_03000518;
extern u16 gUnk_0300051C;
extern u8 gUnk_03000524;
extern void *gUnk_03000530;
extern struct Background *gUnk_03002400[];
extern u16 gUnk_03002E20[];
union Unk_03002E60
{
  struct RoomTiledBG *x;
  const struct TiledBg_082D7850_Full *y;
  const struct TiledBg_082D7850 *z;
} __attribute__((transparent_union));
extern const union Unk_03002E60 *gUnk_03002E60;
extern struct RoomTiledBG * const gUnk_082D8D74[];
extern struct Sprite *gUnk_03006030[];
struct Unk_3007DE0
{
  s32 x;
  s32 y;
  s32 unk8;
  s32 unkC;
  s32 unk10;
  s32 unk14;
  s8 unk18;
  s8 unk19;
  s8 unk1A;
  s8 unk1B;
  s16 unk1C;
  s16 unk1E;
  s16 xspeed;
  s16 yspeed;
  s16 unk24;
  s16 unk26;
  u8 unk28;
  u8 unk29;
  u8 unk2A;
};
extern const struct TiledBg_082D7850 * const gUnk_082D7850[];
extern const u32 gCollisionAttributes[];
extern const u16 gUnk_082D8CB8[];
extern const bool32 gUnk_082D8CC0[];
extern const s32 gUnk_082D8CD0[][2];
extern const u16 gUnk_082D8CF0[];
extern const s32 gUnk_082D8D08[][2];
extern const u16 gUnk_082D8D28[];
extern const bool32 gUnk_082D8D30[];
extern const s32 gUnk_082D8D40[][2];
extern void *(* const gSpawnFuncTable2[])(const struct ObjectTemplate *, u8);
extern void *(* const gSpawnFuncTable1[])(const struct ObjectTemplate *, u8);
extern const struct Unk_08357260 gUnk_08350E34[];
extern const u16 gUnk_0835105C[];
extern const s16 gUnk_08351530[][4];
extern const s16 gUnk_08351608[][4];
extern const struct Unk_08351648 gUnk_08351648[];
struct Unk_08353510
{
  s16 unk0;
  s16 unk2;
  s16 unk4;
  s16 unk6;
  u8 unk8;
  u8 unk9;
};
extern const struct AnimInfo gUnk_08352E14[];
extern const struct AnimInfo gUnk_08352F68[];
extern const struct AnimInfo gUnk_08355578[];
extern const struct AnimInfo gUnk_08355584[];
extern const u8 gUnk_08357F24[];
extern const u8 gUnk_08357F44[];
extern const struct SpriteTables gUnk_083B909C;
extern const u16 gUnk_08932F8C[];
extern const u8 gUnk_0893CB44[][2];
extern s32 (* const gUnk_08D5FDE4[])(union AnimCmd, struct Sprite *);
extern s32 (*gUnk_08D6081C[])(union AnimCmd, struct Sprite *);
extern u16 gLanguage;
extern const struct Unk_08D60FA4 * const gUnk_08D60FA4[];
extern const struct AnimInfo * const gUnk_08D61048[];
extern const struct AnimInfo * const gUnk_08D610B4[];
extern const u8 gUnk_08D61120[];
extern const struct Unk_08353510 * const gUnk_08D6112C[];
extern const union 
{
  const struct RoomTiledBG *unk;
  const struct LevelInfo_1E4 *obj;
} __attribute__((transparent_union)) gLevelObjLists[287];
extern const struct LevelInfo_1E8 * const gUnk_08D63C28[];
extern const struct Unk_08930E5C * const gUnk_08D640A4[];
struct ForegroundInfo
{
  const u32 *tileset;
  void *unk4;
  const struct ForegroundInfo_8p *unk8;
  u16 unkC;
  u16 roomId;
};
struct ForegroundInfo_8p
{
  u32 unk0;
  u32 unk4;
  u32 unk8;
  const struct ForegroundInfo_8p_Cp *unkC;
  u16 unk10;
  u16 unk12;
};
struct ForegroundInfo_8p_Cp
{
  u32 unk0;
  u16 unk4;
};
extern const struct ForegroundInfo * const gForegroundInfo[];
struct ForegroundPalette
{
  const u16 *palette;
  struct ForegroundPalette_4pp **unk4;
  u16 unk8;
  u16 roomId;
};
struct ForegroundPalette_4pp
{
  union 
  {
    u16 **u16pp;
    u16 ***u16ppp;
  } unk0;
  u16 unk4[2];
  u16 unk8;
};
extern const struct ForegroundPalette * const gForegroundPalettes[];
struct SolidityMap
{
  void *unk0;
  union LevelInfo_1E0 unk4;
};
extern const struct SolidityMap * const gSolidityMaps[];
struct Unk_08002E48
{
  u8 unk0;
  u16 unk2;
  u16 unk4[4];
  s16 unkC[4][2];
  u16 unk1C[2];
  u8 filler20[4];
  const union Unk_03002E60 *unk24;
};
extern void (* const gUnk_082D8D60[])(struct Unk_08002E48 *, struct LevelInfo *);
struct Unk_08D6CD0C
{
  const u16 * const *unk0;
  u16 unk4[0x20];
  u16 roomId;
  u8 unk46;
  u8 unk47;
  u8 unk48;
  u8 unk49;
};
extern const struct Unk_08D6CD0C * const gUnk_08D6CD0C[];
struct Unk_08D6DCAC
{
  const u16 *unk0;
  u16 unk4;
};
extern const struct Unk_08D6DCAC * const gUnk_08D6DCAC[];
struct Unk_0800ECAC
{
  u8 unk0;
};
extern void sub_0800ECAC(u8, u16, u16);
struct ObjectBase;
struct Object;
void CreateObjectCollisionManager(void);
bool8 ObjectHitboxesOverlap(struct ObjectBase *first, struct ObjectBase *second);
bool8 ObjectOriginOverlapsRect(struct ObjectBase *object, s32 x, s32 y, s16 xOffset, s16 yOffset, u16 width, u16 height);
struct ObjectBase **GetRoomObjectCollisionList(struct ObjectBase *object);
struct Object **GetRoomSolidCollisionList(struct ObjectBase *object);
u32 VramMalloc(u32 numTiles);
void VramResetHeapState(void);
void VramFree(u32 addr);
u16 VramGetTotalAllocatedTiles(void);
void ObjectMain(void);
void ObjectDestroy(struct Task *);
void InitObject(struct Object *, struct ObjectTemplate *, u8);
void ObjectInitSprite(struct Object *);
void ObjectSetFunc(void *, s16, void *);
void *CreateEmpty(struct ObjectTemplate *, u8);
void sub_0809B1E4(struct Object *);
void sub_0809C6D0(struct Object *);
void sub_0809CFC4(struct Object *);
void sub_0809D8C8(struct ObjectBase *);
bool8 sub_0809D998(struct Object *);
void sub_0809DA30(struct Object *);
void sub_0809EF88(struct Object *);
void sub_0809F840(struct Object *);
void sub_0809C380(struct Object *);
void sub_0809E79C(struct Object *);
extern const u16 gUnk_08352D80[];
extern const s8 gUnk_08352DBE[][2];
extern const s8 gUnk_08352DD0[];
struct Kirby_110
{
  s8 unk0;
  s8 unk1;
  s8 unk2;
  u8 unk3;
  u16 unk4;
  u16 flags;
};
struct Kirby_124
{
  u8 unk0;
  u8 unk1;
  u16 filler2;
};
struct Kirby
{
  struct ObjectBase base;
  void (*stateFn)(struct Kirby *);
  struct Sprite sprites[2];
  struct Task *task;
  struct S16Vec2 movementOverride;
  u16 animationIndex;
  s16 idleTimer;
  u8 flyTimer;
  u8 unkD9;
  u8 walkTimer;
  u8 unkDB;
  u8 battery;
  u8 transitioningAbility;
  u8 inhaling;
  u8 color;
  u8 unkE0;
  u8 unkE1;
  u16 unkE2;
  u8 unkE4;
  u8 unkE5;
  s16 unkE6;
  struct Object *unkE8;
  u32 score;
  u8 unkF0;
  u8 unkF1;
  u8 unkF2;
  u8 unkF3;
  s16 unkF4;
  u16 unkF6;
  u16 unkF8;
  u16 unkFA;
  s16 unkFC;
  s16 unkFE;
  s8 hp;
  s8 maxHp;
  u8 lives;
  u8 ability;
  u16 unk104;
  u16 roomId;
  struct S16Vec2 spawnLocation;
  union LevelInfo_1E0 unk10C;
  const struct Kirby_110 *unk110;
  const struct Unk_08353510 *unk114;
  u16 movementState;
  u16 unk11A;
  u16 unk11C;
  u16 unk11E;
  u16 unk120;
  u16 unk122;
  struct Kirby_124 unk124[4];
  u8 filler134[0x6c];
  u8 unk1A0[4];
  u8 unk1A4;
  u8 unk1A5;
};
extern struct Kirby gKirbys[];
struct Kirby *FindTargetKirby(struct ObjectBase *);
struct Kirby *sub_0803D46C(struct ObjectBase *);
struct Kirby *sub_0803D5CC(struct ObjectBase *);
u16 sub_0803D6B4(struct Object *);
bool16 sub_0803D80C(struct ObjectBase *);
bool16 sub_0803D8AC(struct EffectObject *);
bool16 sub_0803D938(struct ObjectBase *);
void sub_0803D9A8(struct ObjectBase *);
void EffectObjectDisplaySprite(struct EffectObject *);
void ObjectBaseDestroy(struct Task *);
u32 sub_0803DD58(u8);
u32 sub_0803DE54(u32, u16, u8);
u8 sub_0803DF24(u16);
u8 sub_0803DFAC(u16, u8);
void sub_0803E2B0(struct ObjectBase *, s8, s8, s8, s8);
void ObjectSetBounds(struct ObjectBase *, s8, s8, s8, s8);
bool8 sub_0803E324(struct ObjectBase *);
void ClearObjectBase(struct ObjectBase *);
void ClearEffectObject(struct EffectObject *);
void sub_0803E458(void);
void sub_0803E4D4(u8);
void sub_0803E558(u8);
void sub_0803E868(u8);
void CreateKirby(u8, struct Kirby *, u16, const s32 *, bool32);
void sub_0803FE74(struct Kirby *);
void sub_0804323C(struct Kirby *);
void sub_08044EA8(struct Kirby *);
void sub_080459B8(struct Kirby *);
void sub_08047EF0(struct Kirby *);
void sub_0804A728(struct Kirby *);
bool8 sub_0804B6FC(struct Kirby *);
u8 sub_0804BAD8(struct Kirby *);
void sub_0804BD00(struct Kirby *);
bool8 sub_0804BD98(struct Kirby *, u8, u8, u8, s8, s8);
void sub_0804E09C(struct Kirby *);
bool8 sub_080510EC(struct Kirby *);
void sub_08051544(struct Kirby *);
void sub_080515D4(struct Kirby *, u16, s8, s8, u8);
bool8 sub_080525C0(struct Kirby *);
bool8 sub_080528E4(struct Kirby *);
void sub_08052BB4(struct Kirby *);
void sub_08052E2C(struct Kirby *);
void sub_080531B4(struct Kirby *, const struct Unk_08353510 *);
void sub_08053DAC(struct Kirby *, u8);
void sub_08054414(struct Kirby *, u8);
void sub_080547C4(struct Kirby *, u8);
void sub_08054C0C(struct Kirby *);
bool8 sub_080551FC(struct Kirby *, u16, u8, u8);
void sub_0805545C(struct Kirby *);
void sub_080566E0(struct Kirby *);
void KirbyStartWaterMovement(struct Kirby *);
bool8 sub_0805BD4C(struct Kirby *, u8);
void sub_0805BE64(struct Kirby *);
bool32 sub_0805BEC4(struct Kirby *);
bool32 sub_0805BDF4(struct Kirby *, u16, u8, u8);
void sub_08063D98(struct Kirby *, s32);
void sub_080641FC(struct Kirby *);
void sub_080666C0(struct Kirby *);
void sub_08067458(struct Kirby *);
void sub_0806A03C(struct Kirby *);
void sub_0806A308(struct Kirby *);
void sub_0806A798(struct Kirby *);
void sub_0806EB74(struct Kirby *);
void sub_0806F260(struct Kirby *);
void sub_0806F734(void);
extern const struct AnimInfo gUnk_0834D484[];
extern const struct AnimInfo gUnk_0834FBCC[];
extern const struct AnimInfo gUnk_0834FD70[];
extern const struct AnimInfo gUnk_0834FF14[];
extern const struct AnimInfo gUnk_083500D8[];
extern const struct AnimInfo gUnk_083502C0[];
extern const struct AnimInfo gUnk_08350474[];
extern const struct AnimInfo gUnk_08350620[];
extern const struct AnimInfo gUnk_083507F8[];
extern const struct AnimInfo gUnk_08350AAC[];
extern const struct AnimInfo gUnk_08350B30[];
struct Kirby;
struct ObjectTemplate;
struct Object;
struct Sprite;
void IntrMain(void);
void sub_08001358(u8 playerId);
void sub_08001408(u8 playerId, union LevelInfo_1E0, void *, u8 *);
void sub_080015A8(u8 playerId, u16, u16, void *);
void sub_08001678(u32, u16, u8, u32);
u32 sub_08001738(struct ObjectBase *);
u32 sub_080017E8(struct ObjectBase *);
u32 sub_08001894(struct ObjectBase *);
u32 sub_08001940(struct ObjectBase *);
void sub_080019F8(struct LevelInfo *);
void sub_08001D18(u8 playerId);
void sub_08001FF8(void);
void sub_08002118(void);
void sub_080021E4(void);
void sub_0800233C(void);
u8 sub_08002374(void);
void sub_080023A4(u8);
u8 GetCollisionTile(u8 playerId, u16 x, u16 y);
u8 sub_08002434(struct LevelInfo *, u16 x, u16 y);
u8 sub_08002470(u8 playerId, u16 x, u16 y);
u8 sub_080024F0(struct LevelInfo *, u16 x, u16 y);
u8 sub_0800255C(u8 playerId, u16 x, u16 y, u8 value);
union LevelInfo_1E0 sub_080025AC(u8 playerId, u8 x, u8 y);
union LevelInfo_1E0 sub_08002624(u8 playerId, u8 x, u8 y, u8);
u8 sub_080026A8(u8 playerId, u16 x, u16 y);
u8 sub_080026F8(u16 roomId);
u8 sub_0800271C(u16 roomId, u8);
u8 sub_08002750(u16 roomId);
u8 sub_08002774(u16 roomId, u8);
void sub_080027A8(void);
void sub_080027C8(void);
u32 sub_080027E8(u32 arg0, u16 arg1, u8 arg2);
void sub_08002848(void);
void sub_08002868(void);
u32 *GetStateSlot(enum StateSlotScope scope, u8 id, u8 roomSlot);
void sub_080028CC(u8 playerId, struct Unk_02023720 *arg1);
void sub_08002918(u8 playerId, struct Unk_02023720 *arg1);
struct Unk_02023720 *sub_08002958(u8 playerId);
struct Unk_02023720 *sub_08002984(u8 playerId, u8 *arg1);
u16 sub_080029BC(u8 arg0);
void sub_080029CC(u8 arg0, u16 arg1);
u16 sub_080029E4(u8 arg0);
void sub_080029F4(u8 arg0, u16 arg1);
u16 GetRoomMusicId(u8 roomSlot);
void SetRoomMusicId(u8 roomSlot, u16 musicId);
u16 sub_08002A2C(u8 arg0, u8 arg1);
void sub_08002A44(u8 arg0, u16 arg1, u8 arg2);
u32 sub_08002A5C(u16 arg0);
void sub_08002A80(u16 arg0);
u8 sub_08002AAC(u16 arg0);
u8 sub_08002AD0(u16 arg0);
void sub_08002B30(u16 arg0, s16 arg1, s16 arg2);
u32 sub_08002BA8(u16, u16, u8, u8);
void sub_08002C18(u16, u16, u8, u8);
void sub_08002C98(u16, u16 *, bool32 *, s32 *);
void sub_08002D40(u16, u8 *, u8 *);
void sub_08002D40(u16, u8 *, u8 *);
void sub_08002E3C(struct Task *);
void sub_08002E48(struct Task *);
void sub_08002EC4(u8 playerId, bool32);
void sub_08003028(u8 playerId, bool32);
void sub_08003108(u8 playerId, bool32);
u32 sub_080035F4(struct ObjectBase *);
bool32 sub_08003704(struct ObjectBase *);
void sub_08003438(void);
u32 sub_080035F4(struct ObjectBase *);
bool32 sub_08003704(struct ObjectBase *);
void sub_080037E8(struct ObjectBase *);
u32 sub_0800385C(struct Kirby *, u16);
bool32 sub_08004008(struct Kirby *, struct Unk_3007DE0 *);
u16 sub_080042BC(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_080047E0(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08004888(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08004998(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08004A44(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08004B58(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08004DBC(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08004FA8(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_0800520C(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_080053F8(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_0800549C(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08005544(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_080057A4(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08005A04(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08005BF8(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08005DE0(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08005FD8(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_080061C4(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_080063B0(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
u16 sub_08006598(struct Kirby *, struct Unk_3007DE0 *, u16, u8);
void sub_080097C4(struct Kirby *, u32);
void sub_080098C4(struct Kirby *, u32);
bool32 sub_08009D28(struct ObjectBase *);
bool32 sub_08009D70(struct ObjectBase *);
u8 sub_08009DD8(struct Kirby *);
u8 sub_08009DE8(struct Kirby *);
u8 sub_08009DF8(struct Kirby *);
void CreateLevelObjects(u8);
void sub_0800A6E8(void);
void sub_0800A820(void);
void sub_0800A84C(void);
void *CreateObject(u8 playerId, const struct ObjectTemplate *obj);
void sub_0800A8BC(struct Task *);
void sub_0800A8C8(u8 arg0, u8 arg1, u8 arg2);
void sub_0800A8F8(u8 arg0, u8 arg1, u8 arg2);
void sub_0800EE04(u8, u32);
u8 sub_0800EEBC(struct ObjectBase *);
void sub_08033674(u8);
void sub_0803E778(u8, u16, u8);
void sub_080A158C(struct Object *);
void sub_080A245C(struct Object *);
void sub_080BB080(struct Object *, u8);
void sub_080BB470(struct Object *);
void sub_080BB804(struct Object *, u8);
void sub_08123FD4(void);
void sub_08138B44(void);
void sub_08138D64(u8);
void sub_08145B64(u16);
void sub_0800F044(struct Unk_02038590 *a1)
{
  struct Kirby *kirby = a1->unk40;
  struct LevelInfo *li = a1->unk14;
  s16 array[4] = {li->unk_S32Vec2_6C.x >> 12, li->unk_S32Vec2_6C.y >> 12, li->unk_S32Vec2_74.x >> 12, li->unk_S32Vec2_74.y >> 12};
  u16 kirbyCellX;
  u16 new_var;
  u16 kirbyCellY;
  u8 *r5;
  u8 *q;
  bool32 onSlope;
  struct Object **objs;
  u16 kirbyPixelX;
  u16 kirbyPixelY;
  kirbyCellX = kirby->base.x >> 12;
  kirbyCellY = kirby->base.y >> 12;
  onSlope = 0;
  ((u8 (*)[5]) a1->unk1C)[2][2] = 0;
  switch (gCollisionAttributes[sub_080024F0(a1->unk14, kirbyCellX, kirbyCellY)] & 0xF0000000)
  {
    case 0x20000000:

    case 0x30000000:

    case 0x40000000:

    case 0x60000000:
      onSlope = 1;
      break;

  }

  r5 = ((u8 (*)[5]) a1->unk1C)[2];
  if ((((u16) array[0]) >= (kirbyCellX - 1)) || ((kirbyCellX - 1) >= ((u16) array[2])))
  {
    r5[1] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][2])
  {
    r5[1] = ((u8 (*)[5]) a1->unk1C)[2][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, (u16) (kirbyCellX + (-1)), kirbyCellY)];
    if (attr & 0x2000)
    {
      r5[1] = 1;
    }
    else
      if (attr & 0x200)
    {
      if (onSlope)
      {
        r5[1] = 0;
      }
      else
        if (attr & 0x1000)
      {
        r5[1] = 3;
      }
      else
      {
        r5[1] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[1] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[1] = 0;
    }
  }
  if ((((u16) array[0]) >= (kirbyCellX - 2)) || ((kirbyCellX - 2) >= ((u16) array[2])))
  {
    r5[0] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][1])
  {
    r5[0] = ((u8 (*)[5]) a1->unk1C)[2][1];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, (u16) (kirbyCellX + (-2)), kirbyCellY)];
    if (attr & 0x2000)
    {
      r5[0] = 1;
    }
    else
      if (attr & 0x200)
    {
      if (attr & 0x1000)
      {
        r5[0] = 3;
      }
      else
      {
        r5[0] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[0] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[0] = 0;
    }
  }
  if ((((u16) array[0]) >= (kirbyCellX + 1)) || ((kirbyCellX + 1) >= ((u16) array[2])))
  {
    r5[3] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][2])
  {
    r5[3] = ((u8 (*)[5]) a1->unk1C)[2][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, (u16) (kirbyCellX + 1), kirbyCellY)];
    if (attr & 0x2000)
    {
      r5[3] = 1;
    }
    else
      if (attr & 0x200)
    {
      if (onSlope)
      {
        r5[3] = 0;
      }
      else
        if (attr & 0x1000)
      {
        r5[3] = 3;
      }
      else
      {
        r5[3] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[3] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[3] = 0;
    }
  }
  q = ((u8 (*)[5]) a1->unk1C)[2];
  if ((((u16) array[0]) >= (kirbyCellX + 2)) || ((kirbyCellX + 2) >= ((u16) array[2])))
  {
    q[4] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][3])
  {
    q[4] = ((u8 (*)[5]) a1->unk1C)[2][3];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, (u16) (kirbyCellX + 2), kirbyCellY)];
    if (attr & 0x2000)
    {
      q[4] = 1;
    }
    else
      if (attr & 0x200)
    {
      if (attr & 0x1000)
      {
        q[4] = 3;
      }
      else
      {
        q[4] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      q[4] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[4] = 0;
    }
  }
  r5 = ((u8 (*)[5]) a1->unk1C)[0];
  if ((((u16) array[1]) >= (kirbyCellY - 1)) || ((kirbyCellY - 1) >= ((u16) array[3])))
  {
    r5[7] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][2])
  {
    r5[7] = ((u8 (*)[5]) a1->unk1C)[2][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, kirbyCellX, (u16) (kirbyCellY + (-1)))];
    if (attr & 0x2000)
    {
      r5[7] = 1;
    }
    else
      if (attr & 0x200)
    {
      if (attr & 0x1000)
      {
        r5[7] = 3;
      }
      else
      {
        r5[7] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[7] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[7] = 0;
    }
  }
  if ((((u16) array[1]) >= (kirbyCellY - 2)) || ((kirbyCellY - 2) >= ((u16) array[3])))
  {
    r5[2] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[1][2])
  {
    r5[2] = ((u8 (*)[5]) a1->unk1C)[1][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, kirbyCellX, (u16) (kirbyCellY + (-2)))];
    if (attr & 0x2000)
    {
      r5[2] = 1;
    }
    else
      if (attr & 0x200)
    {
      if (attr & 0x1000)
      {
        r5[2] = 3;
      }
      else
      {
        r5[2] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[2] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[2] = 0;
    }
  }
  if ((((u16) array[1]) >= (kirbyCellY + 1)) || ((kirbyCellY + 1) >= ((u16) array[3])))
  {
    r5[0x11] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][2])
  {
    r5[0x11] = ((u8 (*)[5]) a1->unk1C)[2][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, kirbyCellX, (u16) (kirbyCellY + 1))];
    if (attr & 0x2000)
    {
      r5[0x11] = 1;
    }
    else
      if (attr & 0x20C)
    {
      if (attr & 0x1000)
      {
        r5[0x11] = 3;
      }
      else
      {
        r5[0x11] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[0x11] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[0x11] = 0;
    }
  }
  if ((((u16) array[1]) >= (kirbyCellY + 2)) || ((kirbyCellY + 2) >= ((u16) array[3])))
  {
    r5[0x16] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[3][2])
  {
    r5[0x16] = ((u8 (*)[5]) a1->unk1C)[3][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, kirbyCellX, (u16) (kirbyCellY + 2))];
    if (attr & 0x2000)
    {
      r5[0x16] = 1;
    }
    else
      if (attr & 0x20C)
    {
      if (attr & 0x1000)
      {
        r5[0x16] = 3;
      }
      else
      {
        r5[0x16] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[0x16] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[0x16] = 0;
    }
  }
  if ((((((u16) array[0]) >= (kirbyCellX - 1)) || ((kirbyCellX - 1) >= ((u16) array[2]))) || (((u16) array[1]) >= (kirbyCellY - 1))) || ((kirbyCellY - 1) >= ((u16) array[3])))
  {
    r5[0x6] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][2])
  {
    r5[0x6] = ((u8 (*)[5]) a1->unk1C)[2][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, (u16) (kirbyCellX + (-1)), (u16) (kirbyCellY + (-1)))];
    if (attr & 0x2000)
    {
      r5[0x6] = 1;
    }
    else
      if (attr & 0x200)
    {
      if (attr & 0x1000)
      {
        r5[0x6] = 3;
      }
      else
      {
        r5[0x6] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[0x6] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[0x6] = 0;
    }
  }
  if ((((((u16) array[0]) >= (kirbyCellX + 1)) || ((kirbyCellX + 1) >= ((u16) array[2]))) || (((u16) array[1]) >= (kirbyCellY - 1))) || ((kirbyCellY - 1) >= ((u16) array[3])))
  {
    r5[8] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][2])
  {
    r5[8] = ((u8 (*)[5]) a1->unk1C)[2][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, (u16) (kirbyCellX + 1), (u16) (kirbyCellY + (-1)))];
    if (attr & 0x2000)
    {
      r5[8] = 1;
    }
    else
      if (attr & 0x200)
    {
      if (attr & 0x1000)
      {
        r5[8] = 3;
      }
      else
      {
        r5[8] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[8] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[8] = 0;
    }
  }
  if ((((((u16) array[0]) >= (kirbyCellX + 1)) || ((kirbyCellX + 1) >= ((u16) array[2]))) || (((u16) array[1]) >= (kirbyCellY + 1))) || ((kirbyCellY + 1) >= ((u16) array[3])))
  {
    r5[0x12] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][2])
  {
    r5[0x12] = ((u8 (*)[5]) a1->unk1C)[2][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, (u16) (kirbyCellX + 1), (u16) (kirbyCellY + 1))];
    if (attr & 0x2000)
    {
      r5[0x12] = 1;
    }
    else
      if (attr & 0x20C)
    {
      if (attr & 0x1000)
      {
        r5[0x12] = 3;
      }
      else
      {
        r5[0x12] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[0x12] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[0x12] = 0;
    }
  }
  if ((((((u16) array[0]) >= (kirbyCellX - 1)) || ((kirbyCellX - 1) >= ((u16) array[2]))) || (((u16) array[1]) >= (kirbyCellY + 1))) || ((kirbyCellY + 1) >= ((u16) array[3])))
  {
    r5[0x10] = 0xFF;
  }
  else
    if (((u8 (*)[5]) a1->unk1C)[2][2])
  {
    r5[0x10] = ((u8 (*)[5]) a1->unk1C)[2][2];
  }
  else
  {
    u32 attr = gCollisionAttributes[sub_080024F0(li, (u16) (kirbyCellX + (-1)), (u16) (kirbyCellY + 1))];
    if (attr & 0x2000)
    {
      r5[0x10] = 1;
    }
    else
      if (attr & 0x20C)
    {
      if (attr & 0x1000)
      {
        r5[0x10] = 3;
      }
      else
      {
        r5[0x10] = 2;
      }
    }
    else
      if (attr & 0x400)
    {
      r5[0x10] = (kirby->ability != 23) ? (2) : (0);
    }
    else
    {
      r5[0x10] = 0;
    }
  }
  objs = GetRoomSolidCollisionList(&kirby->base);
  kirbyPixelX = kirby->base.x >> 8;
  kirbyPixelY = kirby->base.y >> 8;
  if (kirby->base.yspeed > 0)
  {
    if (kirby->base.flags & 1)
    {
      if ((*objs) != ((void *) 0))
      {
        do
        {
          s16 rx = (*objs)->base.x >> 8;
          s16 ry = (*objs)->base.y >> 8;
          array[0] = (*objs)->base.unk3C + rx;
          array[1] = (*objs)->base.unk3D + ry;
          array[2] = (*objs)->base.unk3E + rx;
          array[3] = (*objs)->base.unk3F + ry;
          if ((array[0] <= ((s16) kirbyPixelX)) && (array[2] >= kirbyPixelX))
          {
            if (!r5[7])
            {
              if ((array[1] <= (((s16) kirbyPixelY) - 0x10)) && (array[3] >= (((s16) kirbyPixelY) - 0x10)))
              {
                r5[7] = 2;
              }
            }
            else
              if (!r5[2])
            {
              if ((array[1] <= (((s16) kirbyPixelY) - 0x20)) && (array[3] >= (((s16) kirbyPixelY) - 0x20)))
              {
                r5[2] = 2;
              }
            }
          }
          if ((array[1] <= ((s16) kirbyPixelY)) && (array[3] >= ((s16) kirbyPixelY)))
          {
            if (!r5[11])
            {
              if ((array[0] <= ((s16) (kirbyPixelX - 0x10))) && (array[2] >= ((s16) (kirbyPixelX - 0x10))))
              {
                r5[11] = 2;
              }
            }
            else
              if (!r5[10])
            {
              if ((array[0] <= ((s16) (kirbyPixelX - 0x20))) && (array[2] >= ((s16) (kirbyPixelX - 0x20))))
              {
                r5[10] = 2;
              }
            }
          }
          if (!r5[6])
          {
            u16 zz = kirbyPixelY - 0x10;
            if ((((array[0] <= ((s16) (kirbyPixelX - 0x10))) && (array[2] >= ((s16) (kirbyPixelX - 0x10)))) && (array[1] <= ((s16) zz))) && (array[3] >= ((s16) zz)))
            {
              r5[6] = 2;
            }
          }
          objs++;
        }
        while ((*objs) != ((void *) 0));
      }
    }
    else
      if ((*objs) != ((void *) 0))
    {
      do
      {
        s16 rx = (*objs)->base.x >> 8;
        s16 ry = (*objs)->base.y >> 8;
        array[0] = (*objs)->base.unk3C + rx;
        new_var = kirbyPixelX;
        array[1] = (*objs)->base.unk3D + ry;
        array[2] = (*objs)->base.unk3E + rx;
        array[3] = (*objs)->base.unk3F + ry;
        if ((array[0] <= ((s16) new_var)) && (array[2] >= new_var))
        {
          if (!r5[7])
          {
            if ((array[1] <= (((s16) kirbyPixelY) - 0x10)) && (array[3] >= (((s16) kirbyPixelY) - 0x10)))
            {
              r5[7] = 2;
            }
          }
          else
            if (!r5[2])
          {
            if ((array[1] <= (((s16) kirbyPixelY) - 0x20)) && (array[3] >= (((s16) kirbyPixelY) - 0x20)))
            {
              r5[2] = 2;
            }
          }
        }
        if ((array[1] <= ((s16) kirbyPixelY)) && (array[3] >= ((s16) kirbyPixelY)))
        {
          if (!r5[13])
          {
            if ((array[0] <= ((s16) (new_var + 0x10))) && (array[2] >= ((s16) (new_var + 0x10))))
            {
              r5[13] = 2;
            }
          }
          else
            if (!r5[14])
          {
            if ((array[0] <= ((s16) (new_var + 0x20))) && (array[2] >= ((s16) (new_var + 0x20))))
            {
              r5[14] = 2;
            }
          }
        }
        if (!r5[8])
        {
          u16 zz = kirbyPixelY - 0x10;
          if ((((array[0] <= ((s16) (new_var + 0x10))) && (array[2] >= ((s16) (new_var + 0x10)))) && (array[1] <= ((s16) zz))) && (array[3] >= ((s16) zz)))
          {
            r5[8] = 2;
          }
        }
        objs++;
      }
      while ((*objs) != ((void *) 0));
    }
  }
  else
    if (kirby->base.flags & 1)
  {
    if ((*objs) != ((void *) 0))
    {
      do
      {
        s16 rx = (*objs)->base.x >> 8;
        s16 ry = (*objs)->base.y >> 8;
        array[0] = (*objs)->base.unk3C + rx;
        array[1] = (*objs)->base.unk3D + ry;
        array[2] = (*objs)->base.unk3E + rx;
        array[3] = (*objs)->base.unk3F + ry;
        if ((array[0] <= ((s16) new_var)) && (array[2] >= new_var))
        {
          if (!r5[7])
          {
            if ((array[1] <= (((s16) kirbyPixelY) - 0x10)) && (array[3] >= (((s16) kirbyPixelY) - 0x10)))
            {
              r5[7] = 2;
            }
          }
          else
            if (!r5[2])
          {
            if ((array[1] <= (((s16) kirbyPixelY) - 0x20)) && (array[3] >= (((s16) kirbyPixelY) - 0x20)))
            {
              r5[2] = 2;
            }
          }
        }
        if ((array[1] <= ((s16) kirbyPixelY)) && (array[3] >= ((s16) kirbyPixelY)))
        {
          if (!r5[11])
          {
            if ((array[0] <= ((s16) (new_var - 0x10))) && (array[2] >= ((s16) (new_var - 0x10))))
            {
              r5[11] = 2;
            }
          }
          else
            if (!r5[10])
          {
            if ((array[0] <= ((s16) (new_var - 0x20))) && (array[2] >= ((s16) (new_var - 0x20))))
            {
              r5[10] = 2;
            }
          }
        }
        if (!r5[16])
        {
          u16 zz = kirbyPixelY + 0x10;
          if ((((array[0] <= ((s16) (new_var - 0x10))) && (array[2] >= ((s16) (new_var - 0x10)))) && (array[1] <= ((s16) zz))) && (array[3] >= ((s16) zz)))
          {
            r5[16] = 2;
          }
        }
        objs++;
      }
      while ((*objs) != ((void *) 0));
    }
  }
  else
    if ((*objs) != ((void *) 0))
  {
    do
    {
      s16 rx = (*objs)->base.x >> 8;
      s16 ry = (*objs)->base.y >> 8;
      array[0] = (*objs)->base.unk3C + rx;
      array[1] = (*objs)->base.unk3D + ry;
      array[2] = (*objs)->base.unk3E + rx;
      array[3] = (*objs)->base.unk3F + ry;
      if ((array[0] <= ((s16) new_var)) && (array[2] >= new_var))
      {
        if (!r5[7])
        {
          if ((array[1] <= (((s16) kirbyPixelY) - 0x10)) && (array[3] >= (((s16) kirbyPixelY) - 0x10)))
          {
            r5[7] = 2;
          }
        }
        else
          if (!r5[2])
        {
          if ((array[1] <= (((s16) kirbyPixelY) - 0x20)) && (array[3] >= (((s16) kirbyPixelY) - 0x20)))
          {
            r5[2] = 2;
          }
        }
      }
      if ((array[1] <= ((s16) kirbyPixelY)) && (array[3] >= ((s16) kirbyPixelY)))
      {
        if (!r5[13])
        {
          if ((array[0] <= ((s16) (new_var + 0x10))) && (array[2] >= ((s16) (new_var + 0x10))))
          {
            r5[13] = 2;
          }
        }
        else
          if (!r5[14])
        {
          if ((array[0] <= ((s16) (new_var + 0x20))) && (array[2] >= ((s16) (new_var + 0x20))))
          {
            r5[14] = 2;
          }
        }
      }
      if (!r5[18])
      {
        u16 zz = kirbyPixelY + 0x10;
        if ((((array[0] <= ((s16) (new_var + 0x10))) && (array[2] >= ((s16) (new_var + 0x10)))) && (array[1] <= ((s16) zz))) && (array[3] >= ((s16) zz)))
        {
          r5[18] = 2;
        }
      }
      objs++;
    }
    while ((*objs) != ((void *) 0));
  }
}
