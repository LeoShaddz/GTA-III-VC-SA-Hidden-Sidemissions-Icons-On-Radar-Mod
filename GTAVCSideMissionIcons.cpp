// GTAVCSideMissionIcons.asi - GTA Vice City 1.0 (PC)
//
// Mostra no radar e no mapa um icone (helicoptero, carro, controle ou trofeu, conforme a categoria) no local onde comecam as missoes secundarias:
//
//   Chopper Checkpoints: Ocean Beach, Vice Point, Little Haiti, Downtown
//   Off-Road:            PCJ Playground, Cone Crazy, Trial by Dirt, Test Track
//   RC:                  RC Bandit Race, RC Baron Race, RC Raider Pickup
//   Hyman Memorial Stadium: Hotring, Bloodring, Dirtring (um icone so, 20:00-23:59)
//
// Regras (iguais as da versao do GTA III):
//   EdgeMode: 0 = nada preso na borda do radar; 1 = so o Hyman; 2 (padrao) = a PRIMEIRA missao ainda nao
//             completada de cada categoria (Chopper, Off-Road, RC) + o Hyman; 3 = todos presos na borda.
//   HideCompleted: 0 = completadas continuam; 1 = completadas somem; 2 = somem e, quando TODAS as missoes da
//             categoria estao completas, os icones dela voltam (sem ficar presos na borda).
//             No Hyman so vale depois de completar as TRES provas: HideCompleted=1 esconde o icone de vez; 0 e 2 mantem (20h-23:59).
//   IgnoreRequirements=1: ignora "The Party", "Rub Out", "G-Spotlight" e "Phnom Penh '86" (icones desde o inicio do jogo, mas nunca durante missoes).
//   Sem IgnoreRequirements: NENHUM icone aparece antes de completar "The Party" (inclui o Hyman Stadium);
//             Ocean Beach, Vice Point e Little Haiti Chopper exigem tambem "Rub Out"; Downtown Chopper exige "G-Spotlight";
//             Trial by Dirt, Test Track e RC Raider Pickup exigem tambem "Phnom Penh '86".
//
// Hyman Memorial Stadium: as tres provas comecam no mesmo lugar, entao ha um icone so, da proxima prova
// ainda nao completada (Hotring -> Bloodring -> Dirtring), das 20h as 23:59 do relogio do jogo; depois da
// terceira o icone some (HideCompleted=1) ou continua (HideCompleted=0 ou 2).
// Trial by Dirt e Test Track comecam no mesmo ponto (o script escolhe pela moto): se uma delas ainda esta
// disponivel o icone aparece; so some quando as duas somem.
//
// Variaveis de "missao completada" (ScriptSpace + offset em bytes, tiradas do main.scm do VC 1.0):
//   Chopper: Ocean Beach 6340, Vice Point 6344, Little Haiti 6348, Downtown 6336
//   Off-Road: PCJ Playground 1356, Cone Crazy 1404, Trial by Dirt 1452, Test Track 1456
//   RC: Bandit Race 32964, Baron Race 33940, Raider Pickup 32624
//   Hyman: Hotring 6388, Bloodring 6392, Dirtring 220;  The Party: 896;  Rub Out: 956;  G-Spotlight: 1040;  Phnom Penh '86: 3388;  jogador em missao: 1252
//
// Como funciona: o mod desvia a ENTRADA de CRadar::DrawBlips (0x4C4200). Durante cada chamada, coloca blips
// temporarios de coordenada nas vagas livres do array de blips do jogo e depois restaura as vagas. Assim o jogo
// desenha o icone com a mesma matematica do radar (posicao, zoom, rotacao, borda) e no mapa do menu
// (inclusive no Interactive Menu Map, que chama a mesma funcao). Nada fica salvo no savegame e nenhuma
// vaga fica ocupada fora do desenho. Cada tipo de icone (helicoptero, carro, controle, trofeu) usa um id livre (1..39, que nenhum blip do jogo esteja usando
// naquele quadro), mapeado numa copia da tabela RadarSprites para o seu .txd.
// "Borda": blip de longo alcance (+0x28 = 0) fica preso na borda do radar; curto alcance (1) some quando longe.
//
// Enderecos (gta-vc.exe 1.0):
//   0x4C4200 DrawBlips (entrada: 53 55 83 EC 20), 0x4C2E0D e 0x4C4A5B = imediatos da tabela RadarSprites (0x68F960)
//   0x7D7D38 blips (75 x 0x38), 0xA10994 / 0xA10A40 lista da legenda do mapa, 0x821280 ScriptSpace, 0xA10B6B hora
//   0x6459C0 RwStreamOpen, 0x6458F0 RwStreamClose, 0x64FAC0 RwStreamFindChunk, 0x61E4E0 TexDictionaryGtaStreamRead
//   0x64E100 / 0x64E0E0 TexDictionaryGetCurrent/SetCurrent, 0x5789E0 CSprite2d::SetTexture
//
// Compilar (x86, MSVC):  cl /nologo /O2 /MD /LD /W3 GTAVCSideMissionIcons.cpp /Fe:GTAVCSideMissionIcons.asi /link /DLL

#define _CRT_SECURE_NO_WARNINGS
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

static const DWORD VERSION_ADDR   = 0x601048;
static const DWORD VERSION_VC_1_0 = 0x53FF1B8B;

static const DWORD ADDR_DRAWBLIPS      = 0x004C4200;
static const DWORD ADDR_TABLE_IMM_A    = 0x004C2E0D;   // imediato da tabela em DrawRadarSprite
static const DWORD ADDR_TABLE_IMM_B    = 0x004C4A5B;   // imediato da tabela na legenda
static const DWORD ADDR_SPRITE_TABLE   = 0x0068F960;
static const DWORD ADDR_BLIPS          = 0x007D7D38;
static const DWORD ADDR_LEGEND_LIST    = 0x00A10994;   // 75 words
static const DWORD ADDR_LEGEND_COUNT   = 0x00A10A40;   // word
static const DWORD ADDR_SCRIPTSPACE    = 0x00821280;
static const DWORD ADDR_CLOCK_HOURS    = 0x00A10B6B;
static const DWORD ADDR_RWSTREAMOPEN   = 0x006459C0;
static const DWORD ADDR_RWSTREAMCLOSE  = 0x006458F0;
static const DWORD ADDR_RWFINDCHUNK    = 0x0064FAC0;
static const DWORD ADDR_TXD_STREAMREAD = 0x0061E4E0;
static const DWORD ADDR_TXD_GETCUR     = 0x0064E100;
static const DWORD ADDR_TXD_SETCUR     = 0x0064E0E0;
static const DWORD ADDR_SPRITE_SETTEX  = 0x005789E0;

static const int   BLIP_COUNT = 75;
static const int   BLIP_SIZE  = 0x38;
static const int   TABLE_REAL = 40;                    // entradas 0..39 do jogo

// variaveis globais do script (offset em bytes dentro do ScriptSpace)
static const DWORD VAR_ONMISSION   = 1252;
static const DWORD VAR_PARTY_DONE  = 896;      // The Party (missao 3 do script; vale 1 ao terminar)
static const DWORD VAR_RUBOUT_DONE = 956;      // Rub Out (missao 16; so ela grava 1 nessa global, logo antes de ASS_1 "passed")
static const DWORD VAR_GSPOT_DONE  = 1040;     // G-Spotlight (missao 30; so ela grava 1 nessa global)
static const DWORD VAR_PHNOM_DONE  = 3388;     // Phnom Penh '86
static const DWORD VAR_HOTRING     = 6388;
static const DWORD VAR_BLOODRING   = 6392;
static const DWORD VAR_DIRTRING    = 220;

enum PlaceKind { KIND_ALWAYS = 0, KIND_HYMAN = 1 };
enum Category  { CAT_NONE = 0, CAT_CHOPPER = 1, CAT_OFFROAD = 2, CAT_RC = 3, CAT_COUNT = 4 };

struct Place
{
    const char* name;
    const char* key;      // chave no .ini: Show_<key>
    float x, y;
    int   enabled;
    int   kind;
    int   category;       // a ordem da tabela dentro da categoria e a ordem em que as missoes aparecem
    DWORD doneVar;        // variavel "missao completada" (0 = nao se aplica)
    DWORD gateVar;        // variavel que precisa ser 1 para a missao aparecer (0 = nenhuma)
};

static Place g_places[] =
{
    // Chopper Checkpoints: Ocean Beach -> Vice Point -> Little Haiti -> Downtown
    { "Ocean Beach",          "ChopperOceanBeach",   28.4f, -1311.8f, 1, KIND_ALWAYS, CAT_CHOPPER, 6340, VAR_RUBOUT_DONE },
    { "Vice Point",           "ChopperVicePoint",   375.8f,   332.9f, 1, KIND_ALWAYS, CAT_CHOPPER, 6344, VAR_RUBOUT_DONE },
    { "Little Haiti",         "ChopperLittleHaiti", -886.6f,  236.6f, 1, KIND_ALWAYS, CAT_CHOPPER, 6348, VAR_RUBOUT_DONE },
    { "Downtown",             "ChopperDowntown",    -569.1f,  851.1f, 1, KIND_ALWAYS, CAT_CHOPPER, 6336, VAR_GSPOT_DONE },
    // Off-Road: PCJ Playground -> Cone Crazy -> Trial by Dirt -> Test Track
    { "PCJ Playground",       "PCJPlayground",       507.4f,  -308.8f, 1, KIND_ALWAYS, CAT_OFFROAD, 1356, 0 },
    { "Cone Crazy",           "ConeCrazy",           127.5f, -1157.5f, 1, KIND_ALWAYS, CAT_OFFROAD, 1404, 0 },
    { "Trial by Dirt",        "TrialByDirt",        -425.0f,  1410.0f, 1, KIND_ALWAYS, CAT_OFFROAD, 1452, VAR_PHNOM_DONE },
    { "Test Track",           "TestTrack",          -425.0f,  1410.0f, 1, KIND_ALWAYS, CAT_OFFROAD, 1456, VAR_PHNOM_DONE },
    // RC: Bandit Race -> Baron Race -> Raider Pickup
    { "RC Bandit Race",       "RCBanditRace",        718.5f,   701.4f, 1, KIND_ALWAYS, CAT_RC, 32964, 0 },
    { "RC Baron Race",        "RCBaronRace",         307.9f,  1254.6f, 1, KIND_ALWAYS, CAT_RC, 33940, 0 },
    { "RC Raider Pickup",     "RCRaiderPickup",    -1235.1f, -1235.7f, 1, KIND_ALWAYS, CAT_RC, 32624, VAR_PHNOM_DONE },
    // Hyman Memorial Stadium: Hotring -> Bloodring -> Dirtring
    { "Hyman Memorial Stadium", "HymanStadium",    -1110.3f,  1331.1f, 1, KIND_HYMAN, CAT_NONE, 0, 0 },
};
static const int PLACE_COUNT = (int)(sizeof(g_places) / sizeof(g_places[0]));

// ---------------------------------------------------------------- config / log
struct Config
{
    int  enabled;
    int  hideOnMission;
    int  edgeMode;
    int  hideCompleted;
    int  ignoreRequirements;
    int  hymanStartHour;     // inclusive
    int  hymanEndHour;       // exclusive (24 = ate 23:59)
    int  log;
    char txdFile[4][MAX_PATH];   // [ICON_CHOPPER], [ICON_OFFROAD], [ICON_RC], [ICON_HYMAN]
    char texName[4][64];
    int  legend;                 // 1 = uma linha por categoria na legenda do mapa
    wchar_t legendName[4][48];   // nome de cada categoria na legenda (texto do VC e wchar_t)
};

static Config  g_cfg;
static HMODULE g_hSelf = NULL;
static char    g_dir[MAX_PATH];
static char    g_iniPath[MAX_PATH];
static char    g_logPath[MAX_PATH];
static DWORD   g_t0 = 0;

static void Log(const char* fmt, ...)
{
    if (!g_cfg.log || !g_logPath[0])
        return;
    char buf[1024];
    va_list ap;
    va_start(ap, fmt);
    _vsnprintf(buf, sizeof(buf) - 1, fmt, ap);
    va_end(ap);
    buf[sizeof(buf) - 1] = 0;
    FILE* f = fopen(g_logPath, "a");
    if (f)
    {
        DWORD t = GetTickCount() - g_t0;
        fprintf(f, "[+%lu.%03lus] %s\n", (unsigned long)(t / 1000), (unsigned long)(t % 1000), buf);
        fclose(f);
    }
}

static int ReadInt(const char* section, const char* key, int def)
{
    char buf[64];
    GetPrivateProfileStringA(section, key, "", buf, sizeof(buf), g_iniPath);
    char* c = strstr(buf, " ;");
    if (c) *c = 0;
    if (!buf[0]) return def;
    return (int)strtol(buf, NULL, 0);
}

static void ReadStr(const char* section, const char* key, const char* def, char* out, int size)
{
    GetPrivateProfileStringA(section, key, def, out, size, g_iniPath);
    char* c = strstr(out, " ;");
    if (c) *c = 0;
    int n = (int)strlen(out);
    while (n > 0 && (out[n - 1] == ' ' || out[n - 1] == '\t')) out[--n] = 0;
}

static void BuildPaths()
{
    char path[MAX_PATH] = { 0 };
    GetModuleFileNameA(g_hSelf, path, MAX_PATH);
    char* dot = strrchr(path, '.');
    if (!dot) dot = path + strlen(path);
    *dot = 0;
    strcpy(g_iniPath, path); strcat(g_iniPath, ".ini");
    // o log vai para a pasta %TEMP% (a pasta do jogo pode nao permitir gravar)
    char tmp[MAX_PATH] = { 0 };
    DWORD n = GetTempPathA(MAX_PATH, tmp);
    if (n > 0 && n < MAX_PATH - 40)
    {
        strcpy(g_logPath, tmp);
        strcat(g_logPath, "GTAVCSideMissionIcons.log");
    }
    else
    {
        strcpy(g_logPath, path); strcat(g_logPath, ".log");
    }

    strcpy(g_dir, path);
    char* slash = strrchr(g_dir, '\\');
    if (slash) slash[1] = 0; else g_dir[0] = 0;
}

// Texto do .ini -> wchar_t do jogo. Aceita o .ini salvo em UTF-8 ou em ANSI (Windows-1252): os caracteres ¢ (0xA2), ˜ (0x98), ž (0x9E), š (0x9A), ¦ (0xA6), ª (0xAA)
// viram o codigo da fonte do jogo (tabela Windows-1252). Tambem aceita \xHH (codigo de fonte em hexadecimal, 2 digitos) para qualquer outro
// caractere especial da fonte do jogo.
static void DecodeLegendText(const char* src, wchar_t* out, int maxChars)
{
    int n = 0;
    const unsigned char* p = (const unsigned char*)src;
    while (*p && n < maxChars - 1)
    {
        unsigned c = *p;
        if (c == '\\' && (p[1] == 'x' || p[1] == 'X') && isxdigit(p[2]) && isxdigit(p[3]))
        {
            char h[3] = { (char)p[2], (char)p[3], 0 };
            out[n++] = (wchar_t)strtoul(h, NULL, 16);
            p += 4;
        }
        else if ((c & 0xE0) == 0xC0 && (p[1] & 0xC0) == 0x80)          // UTF-8 de 2 bytes
        {
            unsigned cp = ((c & 0x1F) << 6) | (p[1] & 0x3F);
            out[n++] = (wchar_t)(cp < 0x100 ? cp : '?');
            p += 2;
        }
        else if ((c & 0xF0) == 0xE0 && (p[1] & 0xC0) == 0x80 && (p[2] & 0xC0) == 0x80)   // UTF-8 de 3 bytes
        {
            unsigned cp = ((c & 0x0F) << 12) | ((p[1] & 0x3F) << 6) | (p[2] & 0x3F);   // ex.: U+02DC (til) -> 0x98
            wchar_t wc = (wchar_t)cp; char b = 0; BOOL bad = FALSE;
            int r = WideCharToMultiByte(1252, 0, &wc, 1, &b, 1, NULL, &bad);
            out[n++] = (r == 1 && !bad) ? (wchar_t)(unsigned char)b : (wchar_t)'?';
            p += 3;
        }
        else
        {
            out[n++] = (wchar_t)c;                                      // ASCII ou byte ANSI (ex.: A2 = ¢)
            p++;
        }
    }
    out[n] = 0;
}

static void LoadConfig()
{
    g_cfg.enabled       = ReadInt("Settings", "Enabled", 1);
    g_cfg.hideOnMission = ReadInt("Settings", "HideDuringMission", 1);
    g_cfg.edgeMode      = ReadInt("Settings", "EdgeMode", 2);
    if (g_cfg.edgeMode < 0 || g_cfg.edgeMode > 3) g_cfg.edgeMode = 2;
    g_cfg.hideCompleted = ReadInt("Settings", "HideCompleted", 1);
    if (g_cfg.hideCompleted < 0 || g_cfg.hideCompleted > 2) g_cfg.hideCompleted = 1;
    g_cfg.ignoreRequirements = ReadInt("Settings", "IgnoreRequirements", 0);
    g_cfg.hymanStartHour = ReadInt("Hyman", "StartHour", 20);
    g_cfg.hymanEndHour   = ReadInt("Hyman", "EndHour", 24);
    g_cfg.log           = ReadInt("Log", "Log", 1);
    g_cfg.legend        = ReadInt("Legend", "Enabled", 1);
    {
        static const char* kLegKey[4] = { "Chopper", "OffRoad", "RC", "Stadium" };
        static const char* kLegDef[4] = { "Chopper Checkpoints", "Off-road", "RC Vehicles", "Stadium Events" };
        for (int k = 0; k < 4; k++)
        {
            char tmp[160];
            GetPrivateProfileStringA("Legend", kLegKey[k], kLegDef[k], tmp, sizeof(tmp), g_iniPath);
            if (!tmp[0]) strcpy(tmp, kLegDef[k]);
            DecodeLegendText(tmp, g_cfg.legendName[k], 48);
        }
    }
    static const char* kFileKey[4] = { "ChopperFile", "OffRoadFile", "RCFile", "HymanFile" };
    static const char* kNameKey[4] = { "ChopperName", "OffRoadName", "RCName", "HymanName" };
    static const char* kFileDef[4] = { "radar_heli.txd", "radar_offroad.txd", "radar_rc.txd", "radar_race.txd" };
    static const char* kNameDef[4] = { "radar_heli", "radar_offroad", "radar_rc", "radar_race" };
    for (int k = 0; k < 4; k++)
    {
        ReadStr("Texture", kFileKey[k], kFileDef[k], g_cfg.txdFile[k], sizeof(g_cfg.txdFile[k]));
        ReadStr("Texture", kNameKey[k], kNameDef[k], g_cfg.texName[k], sizeof(g_cfg.texName[k]));
        if (!g_cfg.txdFile[k][0]) strcpy(g_cfg.txdFile[k], kFileDef[k]);
        if (!g_cfg.texName[k][0]) strcpy(g_cfg.texName[k], kNameDef[k]);
    }

    for (int i = 0; i < PLACE_COUNT; i++)
    {
        char key[64];
        sprintf(key, "Show_%s", g_places[i].key);
        g_places[i].enabled = ReadInt("Missions", key, 1) != 0;
    }
}

// ---------------------------------------------------------------- tipos / estado
typedef void  (__cdecl* DrawBlips_t)(void);
typedef void* (__cdecl* RwStreamOpen_t)(int type, int access, const void* data);
typedef int   (__cdecl* RwStreamClose_t)(void* stream, void* data);
typedef void* (__cdecl* RwStreamFindChunk_t)(void* stream, unsigned type, unsigned* len, unsigned* ver);
typedef void* (__cdecl* TxdStreamRead_t)(void* stream);
typedef void* (__cdecl* TxdGetCurrent_t)(void);
typedef void* (__cdecl* TxdSetCurrent_t)(void* dict);
typedef void  (__fastcall* SpriteSetTexture_t)(void* sprite, void* edxUnused, const char* name);

struct Sprite2d { void* texture; };

enum IconId { ICON_CHOPPER = 0, ICON_OFFROAD = 1, ICON_RC = 2, ICON_HYMAN = 3, ICON_COUNT = 4 };
static Sprite2d    g_sprites[ICON_COUNT] = { { NULL }, { NULL }, { NULL }, { NULL } };
static bool        g_texOk[ICON_COUNT] = { false, false, false, false };
static int         g_pinId[ICON_COUNT] = { 0, 0, 0, 0 };   // id de sprite fixo de cada icone (estavel, para a legenda)
static int         g_iconId[ICON_COUNT];         // id de sprite escolhido para cada icone neste quadro (0 = sem)
static DWORD       g_table[TABLE_REAL + 1];      // copia de RadarSprites com os ids escolhidos apontando para os nossos sprites
static DrawBlips_t g_trampoline = NULL;          // DrawBlips original
static int         g_texState = 0;               // 0 = nao tentou carregar, 1 = tentou (veja g_texOk)
static bool        g_dead = false;
static bool        g_tableHooked = false;
static bool        g_loggedFirst = false;
static int         g_hymanStageLogged = -1;
static bool        g_hymanVisLogged = false;
static int         g_curLogged[CAT_COUNT] = { -2, -2, -2, -2 };

static bool SafeRead32(DWORD addr, DWORD* out)
{
    __try { *out = *(volatile DWORD*)addr; return true; }
    __except (EXCEPTION_EXECUTE_HANDLER) { return false; }
}

static bool LoadTexture(int icon)
{
    const char* txdFile = g_cfg.txdFile[icon];
    const char* texName = g_cfg.texName[icon];
    char path[MAX_PATH];
    if (strchr(txdFile, ':') || txdFile[0] == '\\' || txdFile[0] == '/')
        strcpy(path, txdFile);
    else
    {
        strcpy(path, g_dir);
        strcat(path, txdFile);
    }

    DWORD attr = GetFileAttributesA(path);
    if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY))
    {
        Log("ERRO: arquivo de textura nao encontrado: %s", path);
        return false;
    }

    void* stream = ((RwStreamOpen_t)ADDR_RWSTREAMOPEN)(2 /*rwSTREAMFILENAME*/, 1 /*rwSTREAMREAD*/, path);
    if (!stream)
    {
        Log("ERRO: RwStreamOpen falhou para %s", path);
        return false;
    }

    void* dict = NULL;
    if (((RwStreamFindChunk_t)ADDR_RWFINDCHUNK)(stream, 0x16 /*rwID_TEXDICTIONARY*/, NULL, NULL))
        dict = ((TxdStreamRead_t)ADDR_TXD_STREAMREAD)(stream);
    ((RwStreamClose_t)ADDR_RWSTREAMCLOSE)(stream, NULL);

    if (!dict)
    {
        Log("ERRO: %s nao e um TXD valido (ou o formato nao e aceito pelo jogo).", path);
        return false;
    }

    void* old = ((TxdGetCurrent_t)ADDR_TXD_GETCUR)();
    ((TxdSetCurrent_t)ADDR_TXD_SETCUR)(dict);
    ((SpriteSetTexture_t)ADDR_SPRITE_SETTEX)(&g_sprites[icon], NULL, texName);
    ((TxdSetCurrent_t)ADDR_TXD_SETCUR)(old);

    if (!g_sprites[icon].texture)
    {
        Log("ERRO: a textura \"%s\" nao existe em %s", texName, path);
        return false;
    }
    Log("textura \"%s\" carregada de %s", texName, path);
    return true;
}

// ---------------------------------------------------------------- regras
static bool IsDone(DWORD var)
{
    DWORD v = 0;
    return SafeRead32(ADDR_SCRIPTSPACE + var, &v) && v == 1;
}

// Hyman: proxima prova (1 = Hotring, 2 = Bloodring, 3 = Dirtring); 0 = todas completas. true se o icone aparece agora.
static bool HymanVisible(int* stage)
{
    *stage = 0;
    bool allDone = IsDone(VAR_HOTRING) && IsDone(VAR_BLOODRING) && IsDone(VAR_DIRTRING);
    if (allDone && g_cfg.hideCompleted == 1)
        return false;                                  // HideCompleted=1: as tres provas terminadas, some de vez
    *stage = allDone ? 0 : !IsDone(VAR_HOTRING) ? 1 : !IsDone(VAR_BLOODRING) ? 2 : 3;   // 0 = todas completas (continua com HideCompleted 0/2)
    int hour = *(volatile BYTE*)ADDR_CLOCK_HOURS;
    return hour >= g_cfg.hymanStartHour && hour < g_cfg.hymanEndHour;
}

static int CurrentOfCategory(int cat)
{
    for (int i = 0; i < PLACE_COUNT; i++)
        if (g_places[i].category == cat && !IsDone(g_places[i].doneVar))
            return i;
    return -1;
}

static bool AllDone(int cat)
{
    for (int i = 0; i < PLACE_COUNT; i++)
        if (g_places[i].category == cat && !IsDone(g_places[i].doneVar))
            return false;
    return true;
}

// Nenhum icone aparece antes de "The Party"; alguns ainda exigem tambem "Rub Out", "G-Spotlight" ou "Phnom Penh '86".
static bool GateOpen(const Place& pl)
{
    if (g_cfg.ignoreRequirements)
        return true;
    if (!IsDone(VAR_PARTY_DONE))
        return false;
    return pl.gateVar == 0 || IsDone(pl.gateVar);
}

static bool GlobalVisible()
{
    if (g_cfg.hideOnMission && IsDone(VAR_ONMISSION))
        return false;                                  // o script so inicia essas missoes fora de missao
    return true;
}

static int IconOf(const Place& pl)
{
    if (pl.kind == KIND_HYMAN) return ICON_HYMAN;
    return pl.category == CAT_CHOPPER ? ICON_CHOPPER : pl.category == CAT_RC ? ICON_RC : ICON_OFFROAD;
}

static void ComputeCurrent(int current[CAT_COUNT])
{
    for (int c = 0; c < CAT_COUNT; c++) current[c] = -1;
    for (int c = CAT_CHOPPER; c <= CAT_RC; c++)
    {
        current[c] = CurrentOfCategory(c);
        int shown = (current[c] >= 0 && GateOpen(g_places[current[c]])) ? current[c] : -1;
        if (shown != g_curLogged[c])
        {
            g_curLogged[c] = shown;
            Log("%s: missao presa na borda = %s", c == CAT_CHOPPER ? "Chopper" : c == CAT_OFFROAD ? "Off-Road" : "RC",
                shown >= 0 ? g_places[shown].name : "(nenhuma: todas completas ou bloqueada)");
        }
    }
}

static bool PlaceShown(int i, const int current[CAT_COUNT], bool* forceEdge)
{
    const Place& pl = g_places[i];
    *forceEdge = false;
    if (!pl.enabled)
        return false;

    if (pl.category != CAT_NONE)
    {
        if (g_cfg.hideCompleted == 1 && IsDone(pl.doneVar))
            return false;
        if (g_cfg.hideCompleted == 2 && IsDone(pl.doneVar) && !AllDone(pl.category))
            return false;
        if (g_cfg.edgeMode == 2 && current[pl.category] == i)
            *forceEdge = true;
    }
    if (!GateOpen(pl))
        return false;

    if (pl.kind == KIND_HYMAN)
    {
        int stage = 0;
        bool vis = HymanVisible(&stage);
        if (stage != g_hymanStageLogged || vis != g_hymanVisLogged)
        {
            g_hymanStageLogged = stage; g_hymanVisLogged = vis;
            static const char* names[] = { "(todas completas)", "Hotring", "Bloodring", "Dirtring" };
            Log("Hyman: proxima prova = %s, icone %s (hora do jogo %d)", names[stage],
                vis ? "visivel" : "oculto", (int)*(volatile BYTE*)ADDR_CLOCK_HOURS);
        }
        if (!vis)
            return false;
        if (g_cfg.edgeMode >= 1)
            *forceEdge = true;
    }
    return true;
}

// ---------------------------------------------------------------- injecao de blips temporarios
struct Injected { BYTE* entry; BYTE saved[BLIP_SIZE]; };
static Injected g_inj[BLIP_COUNT];
static int      g_injCount = 0;
static WORD     g_legendSnap[BLIP_COUNT];
static WORD     g_legendCountSnap = 0;
static const char* g_reason = "";
static int      g_mapLogCount = 0;

static void InjectBlips()
{
    g_injCount = 0;
    for (int k = 0; k < ICON_COUNT; k++) g_iconId[k] = 0;      // ids escolhidos NESTE quadro (0 = categoria nao desenhada)
    g_reason = "texturas";
    if (g_texState == 0)
    {
        g_texState = 1;
        for (int k = 0; k < ICON_COUNT; k++)
            g_texOk[k] = LoadTexture(k);
    }
    if (!g_texOk[0] && !g_texOk[1] && !g_texOk[2] && !g_texOk[3])
        return;
    g_reason = "oculto (em missao)";
    if (!GlobalVisible())
        return;
    g_reason = "nenhum local visivel";

    int current[CAT_COUNT];
    ComputeCurrent(current);

    struct Want { float x, y; bool edge; int icon; } want[16];
    int nw = 0;
    for (int i = 0; i < PLACE_COUNT && nw < 16; i++)
    {
        bool edge = false;
        if (!g_texOk[IconOf(g_places[i])] || !PlaceShown(i, current, &edge))
            continue;
        if (g_cfg.edgeMode == 3) edge = true;
        bool merged = false;
        for (int k = 0; k < nw; k++)                   // mesmo local (Trial by Dirt / Test Track): um icone so
            if (want[k].icon == IconOf(g_places[i]) && fabsf(want[k].x - g_places[i].x) < 1.0f && fabsf(want[k].y - g_places[i].y) < 1.0f)
            {
                want[k].edge = want[k].edge || edge;
                merged = true;
                break;
            }
        if (!merged) { want[nw].x = g_places[i].x; want[nw].y = g_places[i].y; want[nw].edge = edge; want[nw].icon = IconOf(g_places[i]); nw++; }
    }
    if (nw == 0)
        return;
    g_reason = "ok";

    if (!g_loggedFirst)
    {
        g_loggedFirst = true;
        Log("primeiro desenho do radar com icones (%d).", nw);
    }

    // Escolhe, para cada tipo de icone usado, um id de sprite (1..39) que NENHUM blip do jogo esteja usando agora
    // (o MenuMapVC so aceita ids 1..39). O id aponta, na tabela propria, para o nosso sprite.
    {
        bool taken[TABLE_REAL + 1];
        memset(taken, 0, sizeof(taken));
        taken[0] = true;
        for (int b = 0; b < BLIP_COUNT; b++)
        {
            BYTE* e = (BYTE*)(ADDR_BLIPS + b * BLIP_SIZE);
            if (e[0x27] != 0)
            {
                WORD sp = *(WORD*)(e + 0x34);
                if (sp < TABLE_REAL) taken[sp] = true;
            }
        }
        for (int k = 0; k < ICON_COUNT; k++) g_iconId[k] = 0;
        for (int k = 0; k < nw; k++)
        {
            int ic = want[k].icon;
            if (g_iconId[ic]) continue;
            int id = g_pinId[ic];
            if (id < 1 || id >= TABLE_REAL || taken[id])
            {
                id = 0;
                for (int c = TABLE_REAL - 1; c >= 1; c--)
                {
                    bool used = taken[c];
                    for (int o = 0; o < ICON_COUNT; o++) if (o != ic && g_pinId[o] == c) used = true;
                    if (!used) { id = c; break; }
                }
                if (!id) continue;
                g_pinId[ic] = id;
            }
            taken[id] = true;
            g_iconId[ic] = id;
            g_table[id] = (DWORD)&g_sprites[ic];
        }
    }

    memcpy(g_legendSnap, (void*)ADDR_LEGEND_LIST, sizeof(g_legendSnap));
    g_legendCountSnap = *(WORD*)ADDR_LEGEND_COUNT;

    int slot = 0;
    for (int k = 0; k < nw; k++)
    {
        if (!g_iconId[want[k].icon])
            continue;
        while (slot < BLIP_COUNT && *(BYTE*)(ADDR_BLIPS + slot * BLIP_SIZE + 0x27) != 0)
            slot++;
        if (slot >= BLIP_COUNT)
            break;
        BYTE* e = (BYTE*)(ADDR_BLIPS + slot * BLIP_SIZE);
        Injected& in = g_inj[g_injCount++];
        in.entry = e;
        memcpy(in.saved, e, BLIP_SIZE);

        memset(e, 0, BLIP_SIZE);
        *(DWORD*)(e + 0x00) = 5;                       // mesmos valores que SetCoordBlip grava
        *(DWORD*)(e + 0x04) = 4;                       // tipo: coordenada
        *(float*)(e + 0x0C) = want[k].x;
        *(float*)(e + 0x10) = want[k].y;
        *(float*)(e + 0x14) = 0.0f;
        *(float*)(e + 0x18) = want[k].x;              // SetCoordBlip grava uma segunda copia da posicao
        *(float*)(e + 0x1C) = want[k].y;
        *(float*)(e + 0x20) = 0.0f;
        *(BYTE*)(e + 0x26) = 1;
        *(BYTE*)(e + 0x27) = 1;                        // em uso
        // 0 = longo alcance (preso na borda no radar), 1 = curto alcance. No mapa nao existe borda e o jogo
        // descartava os de curto alcance, entao la todos sao de longo alcance.
        *(BYTE*)(e + 0x28) = (want[k].edge || *(volatile BYTE*)0x00869665 != 0) ? 0 : 1;
        *(float*)(e + 0x2C) = 1.0f;
        *(WORD*)(e + 0x30) = 1;
        *(WORD*)(e + 0x32) = 2;                        // exibicao: radar e mapa
        *(WORD*)(e + 0x34) = (WORD)g_iconId[want[k].icon];
        slot++;
    }
}

static bool g_legendActive = false;      // ganchos da legenda instalados e [Legend] Enabled = 1

static void RestoreBlips()
{
    for (int k = 0; k < g_injCount; k++)
        memcpy(g_inj[k].entry, g_inj[k].saved, BLIP_SIZE);

    if (g_injCount > 0 && !g_legendActive)
    {
        // legenda desligada (ou ganchos indisponiveis): tira da lista o sprite que o desenho do mapa registrou
        WORD* list = (WORD*)ADDR_LEGEND_LIST;
        WORD* cnt  = (WORD*)ADDR_LEGEND_COUNT;
        WORD n = *cnt;
        if (n > BLIP_COUNT) n = BLIP_COUNT;
        for (int ic = 0; ic < ICON_COUNT; ic++)
        {
            int id = g_iconId[ic];
            if (!id) continue;
            bool legendHadIt = false;                  // o id ja estava na legenda antes (blip original do jogo)
            for (int i = 0; i < g_legendCountSnap && i < BLIP_COUNT; i++)
                if (g_legendSnap[i] == id) legendHadIt = true;
            if (legendHadIt) continue;
            WORD n2 = *cnt;
            if (n2 > BLIP_COUNT) n2 = BLIP_COUNT;
            for (int i = 0; i < n2; i++)
            {
                if (list[i] == id)
                {
                    for (int j = i; j + 1 < n2; j++) list[j] = list[j + 1];
                    n2--;
                    list[n2] = g_legendSnap[n2];       // valor que a vaga tinha antes
                    *cnt = n2;
                    break;
                }
            }
        }
    }
    g_injCount = 0;
}

// ---------------------------------------------------------------- legenda do mapa
// A legenda e desenhada linha a linha por DrawLegend(x, y, idDoSprite) (0x4C4A10), chamada pelo menu do jogo e pelo
// MenuMapVC. O sprite sai da tabela g_table (imediato trocado) e o texto vem de CText::Get (0x584F30) com uma chave
// fixa por id. Para os ids emprestados aos nossos icones, a linha e desenhada com o nosso sprite e o nome do .ini.
typedef void (__cdecl* DrawLegend_t)(int a, int b, int id);
typedef wchar_t* (__fastcall* TextGet_t)(void* self, void* edx, const char* key);
static DrawLegend_t g_origLegend  = NULL;
static TextGet_t    g_origTextGet = NULL;
static const wchar_t* g_overrideText = NULL;

static wchar_t* __fastcall hkTextGet(void* self, void* edx, const char* key)
{
    if (g_overrideText)
        return (wchar_t*)g_overrideText;
    return g_origTextGet(self, edx, key);
}

static void __cdecl hkLegend(int a, int b, int id)
{
    int k = -1;
    if (g_legendActive && !g_dead && id >= 1 && id < TABLE_REAL)
        for (int i = 0; i < ICON_COUNT; i++)
            if (g_pinId[i] == id && g_texOk[i]) { k = i; break; }
    if (k >= 0)
    {
        g_table[id] = (DWORD)&g_sprites[k];
        g_overrideText = g_cfg.legendName[k];
    }
    g_origLegend(a, b, id);
    g_overrideText = NULL;
}

// Mantem a lista de legenda do jogo (0xA10994 / contagem 0xA10A40, persistente) em dia com os icones desenhados neste
// quadro: acrescenta o id de cada categoria visivel e retira o das que nao estao. Faz isso por conta propria porque,
// com o MenuMapVC, o registro automatico do jogo (feito ao desenhar o sprite) nao e confiavel.
static void LegendSync()
{
    if (!g_legendActive || *(volatile BYTE*)0x00869665 == 0)
        return;                                        // so com o mapa do menu aberto
    WORD* list = (WORD*)ADDR_LEGEND_LIST;
    WORD* cnt  = (WORD*)ADDR_LEGEND_COUNT;
    for (int k = 0; k < ICON_COUNT; k++)
    {
        int id = g_pinId[k];
        if (id < 1) continue;
        bool want = (g_iconId[k] == id);
        int n = *cnt;
        if (n > BLIP_COUNT) n = BLIP_COUNT;
        int pos = -1;
        for (int i = 0; i < n; i++) if (list[i] == id) pos = i;
        if (want && pos < 0 && n < BLIP_COUNT)
        {
            list[n] = (WORD)id;
            *cnt = (WORD)(n + 1);
        }
        else if (!want && pos >= 0)
        {
            bool realUse = false;                      // um blip do jogo usa o mesmo id: a linha e dele, nao mexe
            for (int b = 0; b < BLIP_COUNT; b++)
            {
                BYTE* e = (BYTE*)(ADDR_BLIPS + b * BLIP_SIZE);
                if (e[0x27] != 0 && *(WORD*)(e + 0x34) == id) realUse = true;
            }
            if (!realUse)
            {
                for (int j = pos; j + 1 < n; j++) list[j] = list[j + 1];
                list[n - 1] = 0;
                *cnt = (WORD)(n - 1);
            }
        }
    }
}

// Desvia o inicio de uma funcao do jogo (prologo de sigLen bytes, sem desvios relativos). Se outro mod ja a desviou
// (E9), encadeia por cima do desvio dele.
static bool HookFunction(DWORD addr, const BYTE* sig, int sigLen, void* hook, void** origOut, const char* what)
{
    BYTE* f = (BYTE*)addr;
    DWORD old = 0;
    if (f[0] == 0xE9)
    {
        *origOut = (void*)(addr + 5 + *(int*)(f + 1));
        if (!VirtualProtect(f + 1, 4, PAGE_EXECUTE_READWRITE, &old)) return false;
        *(int*)(f + 1) = (int)((DWORD)hook - (addr + 5));
        VirtualProtect(f + 1, 4, old, &old);
        FlushInstructionCache(GetCurrentProcess(), f, 5);
        Log("%s: encadeado sobre outro desvio em 0x%08X.", what, (unsigned)addr);
        return true;
    }
    if (memcmp(f, sig, sigLen) != 0)
    {
        Log("ERRO: inicio de %s diferente do esperado (%02X %02X %02X %02X %02X).", what, f[0], f[1], f[2], f[3], f[4]);
        return false;
    }
    BYTE* tr = (BYTE*)VirtualAlloc(NULL, 32, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (!tr || !VirtualProtect(f, 5, PAGE_EXECUTE_READWRITE, &old)) return false;
    memcpy(tr, sig, sigLen);
    tr[sigLen] = 0xE9;
    *(int*)(tr + sigLen + 1) = (int)((addr + sigLen) - ((DWORD)tr + sigLen + 5));
    *origOut = tr;
    f[0] = 0xE9;
    *(int*)(f + 1) = (int)((DWORD)hook - (addr + 5));
    VirtualProtect(f, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), f, 5);
    Log("%s: desviado (0x%08X).", what, (unsigned)addr);
    return true;
}

static void InstallLegendHooks()
{
    static const BYTE sigLegend[7]  = { 0x53, 0x56, 0x57, 0x55, 0x83, 0xEC, 0x50 };   // push ebx/esi/edi/ebp; sub esp,0x50
    static const BYTE sigTextGet[7] = { 0x53, 0x55, 0x89, 0xCB, 0x83, 0xEC, 0x40 };   // push ebx; push ebp; mov ebx,ecx; sub esp,0x40
    bool a = HookFunction(0x004C4A10, sigLegend, 7, (void*)&hkLegend, (void**)&g_origLegend, "CRadar::DrawLegend");
    bool b = a && HookFunction(0x00584F30, sigTextGet, 7, (void*)&hkTextGet, (void**)&g_origTextGet, "CText::Get");
    g_legendActive = a && b;
    Log("legenda do mapa: %s", g_legendActive ? "ativa (nome e icone proprios)" : "NAO ativada (as linhas de legenda dos icones serao removidas)");
}

// ---------------------------------------------------------------- tabela de sprites e ganchos de desenho
static void PrepareTable()
{
    // copia da tabela de sprites (sempre em dia com a do jogo); InjectBlips coloca os nossos sprites nos ids escolhidos
    memcpy(g_table, (void*)ADDR_SPRITE_TABLE, TABLE_REAL * sizeof(DWORD));
    if (!g_tableHooked)
    {
        DWORD old;
        DWORD addr[2] = { ADDR_TABLE_IMM_A, ADDR_TABLE_IMM_B };
        for (int i = 0; i < 2; i++)
        {
            VirtualProtect((void*)addr[i], 4, PAGE_EXECUTE_READWRITE, &old);
            *(DWORD*)addr[i] = (DWORD)g_table;
            VirtualProtect((void*)addr[i], 4, old, &old);
        }
        g_tableHooked = true;
    }
}

// ---- MenuMapVC.asi -------------------------------------------------------------------------------------------
// O mapa interativo desenha o proprio mapa e depois percorre ele mesmo a lista de blips do jogo (funcao em RVA
// 0x1E630, chamada em RVA 0x1FFE0, convencao thiscall sem argumentos na pilha). Os blips do DrawBlips original
// ficam por baixo da grade do mapa dele. Entao, quando o MenuMapVC esta presente, os blips temporarios sao
// colocados so durante essa funcao, e a tabela de sprites que ele le (ponteiro em RVA 0x6506C) passa a ser a nossa.
static const DWORD MM_RVA_CALL     = 0x0001FFE0;
static const DWORD MM_RVA_FUNC     = 0x0001E630;
static const DWORD MM_RVA_TABLEPTR = 0x0006506C;
typedef void (__fastcall* MMBlips_t)(void* self, void* edxUnused);
static MMBlips_t g_mmOrig      = NULL;
static DWORD*    g_mmTablePtr  = NULL;
static bool      g_mmHooked    = false;
static int       g_mmLogCount  = 0;

static void __fastcall hkMMBlips(void* self, void* edxUnused)
{
    bool injected = false;
    if (!g_dead)
    {
        __try
        {
            PrepareTable();
            if (g_mmTablePtr)
                *g_mmTablePtr = (DWORD)g_table;
            InjectBlips();
            LegendSync();
            injected = g_injCount > 0;
            if (g_mmLogCount < 3)
            {
                g_mmLogCount++;
                Log("MenuMapVC: lista de blips do mapa interativo, blips injetados=%d (%s)", g_injCount, g_reason);
            }
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            g_dead = true;
            Log("ERRO: excecao ao preparar os icones (MenuMapVC); o mod foi desativado nesta sessao.");
        }
    }

    g_mmOrig(self, edxUnused);

    if (injected || g_injCount > 0)
    {
        __try { RestoreBlips(); }
        __except (EXCEPTION_EXECUTE_HANDLER) { g_dead = true; Log("ERRO: excecao ao restaurar os blips (MenuMapVC)."); }
    }
}

static void InstallMenuMapHook()
{
    HMODULE mm = GetModuleHandleA("MenuMapVC.asi");
    if (!mm)
    {
        Log("MenuMapVC.asi nao carregado: mapa do jogo normal.");
        return;
    }
    BYTE* base = (BYTE*)mm;
    BYTE* site = base + MM_RVA_CALL;
    BYTE* func = base + MM_RVA_FUNC;
    static const BYTE funcSig[8] = { 0x53, 0x8B, 0xDC, 0x83, 0xEC, 0x08, 0x83, 0xE4 };
    bool ok = false;
    __try
    {
        ok = site[0] == 0xE8 &&
             (BYTE*)(site + 5 + *(int*)(site + 1)) == func &&
             memcmp(func, funcSig, 8) == 0 &&
             *(DWORD*)(base + MM_RVA_TABLEPTR) == ADDR_SPRITE_TABLE;
    }
    __except (EXCEPTION_EXECUTE_HANDLER) { ok = false; }
    if (!ok)
    {
        Log("MenuMapVC.asi encontrado, mas e uma versao diferente da esperada: os icones nao aparecem no mapa interativo dele.");
        return;
    }
    DWORD old = 0;
    if (!VirtualProtect(site + 1, 4, PAGE_EXECUTE_READWRITE, &old))
    {
        Log("ERRO: VirtualProtect falhou no MenuMapVC (erro %lu)", (unsigned long)GetLastError());
        return;
    }
    g_mmOrig = (MMBlips_t)func;
    g_mmTablePtr = (DWORD*)(base + MM_RVA_TABLEPTR);
    *(int*)(site + 1) = (int)((DWORD)&hkMMBlips - (DWORD)(site + 5));
    VirtualProtect(site + 1, 4, old, &old);
    FlushInstructionCache(GetCurrentProcess(), site, 5);
    g_mmHooked = true;
    Log("MenuMapVC.asi encontrado: lista de blips do mapa interativo desviada.");
}

static void __cdecl hkDrawBlips(void)
{
    if (g_dead)
    {
        g_trampoline();
        return;
    }

    static bool s_mmChecked = false;
    if (!s_mmChecked)
    {
        s_mmChecked = true;                              // aqui todos os .asi ja carregaram, qualquer que seja a ordem
        __try { InstallMenuMapHook(); }
        __except (EXCEPTION_EXECUTE_HANDLER) { Log("ERRO: excecao ao verificar o MenuMapVC."); }
    }

    bool inject = true;
    if (g_mmHooked && *(volatile BYTE*)0x00869665 != 0)
        inject = false;                                  // no mapa do MenuMapVC os blips entram em hkMMBlips

    if (inject)
    {
        __try
        {
            PrepareTable();
            InjectBlips();
            LegendSync();
        }
        __except (EXCEPTION_EXECUTE_HANDLER)
        {
            g_dead = true;
            Log("ERRO: excecao ao preparar os icones; o mod foi desativado nesta sessao.");
        }
    }

    g_trampoline();

    if (g_injCount > 0)
    {
        __try { RestoreBlips(); }
        __except (EXCEPTION_EXECUTE_HANDLER) { g_dead = true; Log("ERRO: excecao ao restaurar os blips."); }
    }
}

static bool InstallHook()
{
    static const BYTE sig[5] = { 0x53, 0x55, 0x83, 0xEC, 0x20 };
    BYTE* fn = (BYTE*)ADDR_DRAWBLIPS;
    if (memcmp(fn, sig, 5) != 0)
    {
        Log("ERRO: inicio de CRadar::DrawBlips diferente do esperado (%02X %02X %02X %02X %02X). Mod NAO ativado.",
            fn[0], fn[1], fn[2], fn[3], fn[4]);
        return false;
    }
    BYTE* tr = (BYTE*)VirtualAlloc(NULL, 16, MEM_COMMIT | MEM_RESERVE, PAGE_EXECUTE_READWRITE);
    if (!tr)
    {
        Log("ERRO: VirtualAlloc falhou.");
        return false;
    }
    memcpy(tr, sig, 5);
    tr[5] = 0xE9;
    *(int*)(tr + 6) = (int)((ADDR_DRAWBLIPS + 5) - ((DWORD)tr + 10));
    g_trampoline = (DrawBlips_t)tr;

    DWORD old = 0;
    if (!VirtualProtect(fn, 5, PAGE_EXECUTE_READWRITE, &old))
    {
        Log("ERRO: VirtualProtect falhou (erro %lu)", (unsigned long)GetLastError());
        return false;
    }
    fn[0] = 0xE9;
    *(int*)(fn + 1) = (int)((DWORD)&hkDrawBlips - (ADDR_DRAWBLIPS + 5));
    VirtualProtect(fn, 5, old, &old);
    FlushInstructionCache(GetCurrentProcess(), fn, 5);
    Log("hook instalado na entrada de CRadar::DrawBlips (0x%08X).", (unsigned)ADDR_DRAWBLIPS);
    return true;
}

static void Init()
{
    g_t0 = GetTickCount();
    BuildPaths();
    LoadConfig();

    if (g_cfg.log)
    {
        FILE* f = fopen(g_logPath, "w");
        if (f) fclose(f);
        SYSTEMTIME st;
        GetLocalTime(&st);
        Log("=== GTAVCSideMissionIcons.asi iniciado em %04d-%02d-%02d %02d:%02d:%02d ===", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond);
        Log("ini: %s (%s)", g_iniPath, GetFileAttributesA(g_iniPath) == INVALID_FILE_ATTRIBUTES ? "NAO ENCONTRADO - usando valores padrao" : "ok");
        Log("[Settings] Enabled=%d HideDuringMission=%d EdgeMode=%d HideCompleted=%d IgnoreRequirements=%d",
            g_cfg.enabled, g_cfg.hideOnMission, g_cfg.edgeMode, g_cfg.hideCompleted, g_cfg.ignoreRequirements);
        Log("texturas: Chopper=%s/%s Off-Road=%s/%s RC=%s/%s Hyman=%s/%s", g_cfg.txdFile[0], g_cfg.texName[0],
            g_cfg.txdFile[1], g_cfg.texName[1], g_cfg.txdFile[2], g_cfg.texName[2], g_cfg.txdFile[3], g_cfg.texName[3]);
        Log("[Legend] Enabled=%d", g_cfg.legend);
        Log("[Hyman] das %dh ate %dh (hora >= inicio e < fim)", g_cfg.hymanStartHour, g_cfg.hymanEndHour);
    }

    DWORD ver = 0;
    if (!SafeRead32(VERSION_ADDR, &ver) || ver != VERSION_VC_1_0)
    {
        Log("Nao e o GTA Vice City 1.0: o mod NAO foi ativado.");
        return;
    }
    if (!g_cfg.enabled)
    {
        Log("Enabled=0: mod desligado.");
        return;
    }
    if (InstallHook())
    {
        if (g_cfg.legend)
            InstallLegendHooks();
        else
            Log("[Legend] Enabled=0: os icones nao aparecem na legenda do mapa.");
        Log("inicializacao concluida.");
    }
}

BOOL APIENTRY DllMain(HMODULE hModule, DWORD reason, LPVOID)
{
    if (reason == DLL_PROCESS_ATTACH)
    {
        g_hSelf = hModule;
        DisableThreadLibraryCalls(hModule);
        Init();
    }
    return TRUE;
}
